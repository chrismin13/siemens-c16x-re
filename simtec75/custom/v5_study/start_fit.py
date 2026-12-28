"""Measure what the rolling-start model needs: engine inertia, torque delay with/without the air reserve, clutch load profiles."""
from res import *   # launches (A), blend(), helpers

W = 2*3.141592653589793/60


def smooth(y, n):
    c = [0.]
    for v in y: c.append(c[-1]+v)
    return [(c[min(len(y), i+n+1)]-c[max(0, i-n)])/(min(len(y), i+n+1)-max(0, i-n)) for i in range(len(y))]


def even(s, k, a, b, dt=.01):
    """Linear resample of series k on a 10 ms grid, None if there is a gap."""
    T, V = s.window(k, a-.1, b+.1)
    if len(T) < 5 or max(y-x for x, y in zip(T, T[1:])) > .1: return None
    o = []; j = 0
    for i in range(round((b-a)/dt)+1):
        t = a+i*dt
        while j < len(T)-2 and T[j+1] < t: j += 1
        d = T[j+1]-T[j]
        o.append(V[j] if d <= 0 else V[j]+(V[j+1]-V[j])*max(0, min(1, (t-T[j])/d)))
    return o


def deriv(y, n=5, dt=.01):
    y = smooth(y, 2)
    return [(y[min(len(y)-1, i+n)]-y[max(0, i-n)])/((min(len(y)-1, i+n)-max(0, i-n))*dt) for i in range(len(y))]


def lsq(x, y):
    mx, my = st.mean(x), st.mean(y)
    b = sum((a-mx)*(c-my) for a, c in zip(x, y))/sum((a-mx)**2 for a in x)
    r = sum((a-mx)*(c-my) for a, c in zip(x, y))/(sum((a-mx)**2 for a in x)*sum((c-my)**2 for c in y))**.5
    return b, my-b*mx, r


def inertia():
    """Clutch pressed: net torque = J * angular acceleration."""
    X, Y = [], []
    for n in SES:
        s = load(n)
        if 'can_clutch' not in s.t: continue
        T, V = s.t['can_clutch'], s.v['can_clutch']; i = 0
        while i < len(T):
            if V[i]:
                j = i
                while j+1 < len(T) and V[j+1] and T[j+1]-T[j] < .3: j += 1
                a, b = T[i]+.35, T[j]-.6     # keep clear of the plates still touching
                if b-a > .5:
                    r, c = even(s, 'rpm', a, b), even(s, 'tq_actual_nm', a, b)
                    if r and c:
                        d = deriv(r); c = smooth(c, 5)
                        for k in range(10, len(r)-10, 10):
                            if r[k] > 850 and abs(d[k]) > 300: X.append(d[k]*W); Y.append(c[k])
                i = j
            i += 1
    return X, Y


def reserve_map():
    """0x922B8: air reserve in Nm for (rpm, indicated Nm), standstill weight 1. Same bytes in stock, v2, v3 and v4."""
    sm = cal.sm; d, x, y = sm.desc(0x922B8, 3); xa = [v*32 for v in sm.axis_b(x)]; ya = [v/32 for v in sm.axis_w(y)]
    n = len(ya); z = [[(v-32768)/32 for v in struct.unpack('<%dH' % n, sm.rd(d+2*i*n, 2*n))] for i in range(len(xa))]
    return lambda rpm, ind: ip(xa, [ip(ya, r, ind) for r in z], rpm)


RES = reserve_map()


class Air:
    """Torque the air allows: first-order filling plus a dead time, both in crank angle (a, b in ms at 1000 rpm)."""
    def __init__(self, a, b, y, q): self.a, self.b, self.y = a, b, y; self.h = [q]*60

    def step(self, want, rpm, dt=.01):
        self.h.append(want); self.h.pop(0)
        rpm = max(rpm, 400); n = min(59, round(self.b/rpm/dt))
        self.y += (self.h[-1-n]-self.y)*(1-2.718281828**(-dt*rpm/self.a)); return self.y


def starts():
    """Every recorded first-gear start with a drop, on a 10 ms grid: dict with rpm, req, act, loss, reserve weight."""
    o = []
    for e in A:
        if e['v0'] is None or e['d'] < 80 or e['v0'] > 12: continue
        s = load('2026-'+e['n']); a, b = e['t1']-.4, max(e['t2']+.3, e['t']+.2)
        g = {k: even(s, k, a, b) for k in ('rpm', 'tq_target_nm', 'tq_actual_nm', 'tq_loss_raw', 'pedal_pct', 'tq_max_nm')}
        if None in g.values(): continue
        w = [blend(s, a+.01*i) if i % 5 == 0 else None for i in range(len(g['rpm']))]
        for i in range(len(w)): w[i] = w[i] if w[i] is not None else w[i-1]
        o.append(dict(e=e, w=w, i1=40, i2=40+round((e['t2']-e['t1'])*100), **g))
    return o


def air_replay(x, a, b, use=1., c=0.):
    """Delivered torque for a recorded request: spark lets no more through than the smoothed request (lag c, s), air no more than has arrived."""
    q, r, L = x['tq_target_nm'], x['rpm'], x['tq_loss_raw']; o = []; f = q[0]
    res = lambda i, v: use*(1-x['w'][i])*RES(r[i], v+L[i]) if x['pedal_pct'][i] > 0 else 0.
    m = Air(a, b, max(x['tq_actual_nm'][0], q[0])+res(0, f) if use and x['w'][0] < .9 else x['tq_actual_nm'][0], q[0]+res(0, f))
    for i in range(len(q)):
        f += (q[i]-f)*(1-2.718281828**(-.01/c)) if c else q[i]-f
        o.append(min(max(f, -L[i]), m.step(f+res(i, f), r[i])))
    return o


def air_err(X, a, b, use=1., c=0.):
    E = []
    for x in X:
        y = air_replay(x, a, b, use, c); u = range(x['i1'], x['i2']+1)
        d = [y[i]-x['tq_actual_nm'][i] for i in u]; E.append((st.mean(d), (sum(v*v for v in d)/len(d))**.5))
    return st.median(e[0] for e in E), st.median(e[1] for e in E)


if __name__ == '__main__':
    X, Y = inertia(); b, c, r = lsq(X, Y); b2, _, _ = lsq(Y, X)
    print('inertia: %d points, J = %.3f kgm2 (y on x), %.3f (x on y), offset %.1f Nm, r %.2f' % (len(X), b, 1/b2, c, r))
    up = [(x, y) for x, y in zip(X, Y) if x > 0]; dn = [(x, y) for x, y in zip(X, Y) if x < 0]
    for l, q in (('rising', up), ('falling', dn)): print(' ', l, len(q), 'J %.3f off %.1f r %.2f' % lsq(*zip(*q)))
    import pickle
    f = S/'starts.pkl'; X = pickle.load(open(f, 'rb')) if f.exists() else starts(); pickle.dump(X, open(f, 'wb'))
    off = [x for x in X if x['w'][x['i1']] > .9 and x['w'][x['i2']] > .9]; on = [x for x in X if max(x['w'][x['i1']], x['w'][x['i2']]) < .3]
    print('starts', len(X), 'reserve off', len(off), 'on', len(on))
    # the request lag c is what remains when the air is already there (reserve on); the air delay a, b then comes from reserve-off starts
    lagc = sorted((air_err(on, 260, 40, 1., c/100)[1], c/100) for c in range(0, 31, 2)); c = lagc[0][1]
    print('request smoothing from reserve-on starts (rmse, s):', [(round(v, 2), k) for v, k in lagc[:4]])
    half = [x for i, x in enumerate(off) if i % 2], [x for i, x in enumerate(off) if not i % 2]
    grid = [(a, b) for a in range(20, 401, 20) for b in range(0, 121, 20)]
    for lab, tr, te in (('all', off, off), ('half 1 -> 2', *half), ('half 2 -> 1', *half[::-1])):
        _, a, b = min((air_err(tr, a, b, 1., c)[1], a, b) for a, b in grid)
        print('air delay, %s: filling %d, dead time %d (ms at 1000 rpm); bias %.2f rmse %.2f Nm' % (lab, a, b, *air_err(te, a, b, 1., c)))
    _, a, b = min((air_err(off, a, b, 1., c)[1], a, b) for a, b in grid)
    print('reserve-on starts: with reserve bias %.2f rmse %.2f; if there were none bias %.2f rmse %.2f' % (*air_err(on, a, b, 1., c), *air_err(on, a, b, 0., c)))
