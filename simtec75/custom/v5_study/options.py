"""Reserve shapes compared: fuel over the recorded drives, and the recorded tip-ins replayed with each."""
from sim import *
from start_fit import RES, Air, W, reserve_map
from res import series
def low(rpm, ind, top=2500, end=2500):
    """Light-torque reserve: full at 10 Nm indicated, gone at 50 Nm (map columns 10 and 50); rpm row 2016 kept to `top`, zero at `end`."""
    r = ip([736, 960, 1216, 1504, 2016, 2496, 3008], [14, 19, 19, 19, 14, 10, 0], rpm)
    return r*ip([0, 10, 50], [0, 1, 0], ind)
NOW = lambda r, i: RES(r, i)
OPT = {'no reserve': (None, None), 'v4: 3/7 km/h': ((3, 7, 3277, 328), NOW), 'v5: 11/13 km/h': ((11, 13, 1311, 1311), NOW), '20/25 km/h': ((20, 25, 1311, 1311), NOW),
       'always, today\'s map (<2500 rpm)': ((300, 301, 3277, 1), NOW), 'always, light torque only, <3000 rpm': ((300, 301, 3277, 1), low),
       'today\'s map below 11/13, light torque above': ((11, 13, 1311, 1311), 'mix')}
def R_(o, w, r, i):
    if o[0] is None: return 0.
    if o[1] == 'mix': return max((1-w)*RES(r, i), low(r, i))
    return (1-w)*o[1](r, i)
def fuel():
    tot = 0.; tt = 0.; A_ = {k: [0., 0.] for k in OPT}
    for n in SES:
        s = load(n)
        if 'can_fuel_total' not in s.t: continue
        S_ = {k: series(s, *o[0]) for k, o in OPT.items() if o[0]}; t, end = s.t['can_fuel_total'][0], s.t['can_fuel_total'][-1]-1
        while t < end:
            a, b = s.at('can_fuel_total', t, .3), s.at('can_fuel_total', t+.2, .3); r, q, L, p = (s.at(k, t+.1, .3) for k in ('rpm', 'tq_target_nm', 'tq_loss_raw', 'pedal_b6')); t += .2
            if None in (a, b, r, q, L, p) or r < 400: continue
            df = (b-a) % 65536
            if df > 5000: continue
            tot += df; tt += .2
            if p <= 0 or s.at('can_idle', t, .3) or s.at('can_cut', t, .3): continue
            i = max(0, q+L)
            for k, (T, V) in S_.items():
                x = R_(OPT[k], V[bisect.bisect_right(T, t)-1], r, i)
                if x > 3: A_[k][0] += df*x/(i+x); A_[k][1] += .2
    return {k: (100*v[0]/tot, 100*v[1]/tt) for k, v in A_.items()}
def deliver(row, c, m, o, a, b, v):
    """ramp -> air with/without reserve -> min(request, air)."""
    w = 0. if o[0] and v < o[0][0] else 1.; rp = None; y = []
    for u, r, p, L, cap, F, mx, idle in row:
        q = min(cap, F+c.D(r, p)*(mx-F))
        if rp is None: rp = Ramp(m, q); f = q; air = Air(a, b, q, q)
        d = rp.step(q, r, p, 2, L, cap+2, idle=idle); x = R_(o, w, r, max(0, d+L)) if p > 0 and not idle else 0.
        x = x if x > 3 else 0.; e = air.step(d+x, r)
        y.append((u, max(-L, min(d, e)) if x else max(-L, e)))
    return y
if __name__ == '__main__':
    f = S/'prep.pkl'; P = pickle.load(open(f, 'rb')) if f.exists() else prep(); pickle.dump(P, open(f, 'wb'))
    fit = {}
    for mm, row, g in P:
        s = load('2026-'+mm['n']); pr = mm['n'].split('_')[2][:2]; act = [s.at('tq_actual_nm', x[0], .3) for x in row]
        if None in act: continue
        for a in (60, 100, 150, 200, 260, 330, 400):
            for b in (0, 40, 80, 120, 160):
                y = deliver(row, C[pr], M[pr], OPT['no reserve'], a, b, 99); e = [(v-z)**2 for (u, v), z in zip(y, act) if u >= mm['t']]; fit.setdefault((a, b), []).append((sum(e)/len(e))**.5)
    best = sorted((st.median(v), k) for k, v in fit.items()); print('air delay on', len(P), 'tip-ins (rmse Nm, (filling, dead) ms at 1000 rpm):', [(round(v, 2), k) for v, k in best[:5]]); a, b = best[0][1]
    fu = fuel(); v5m = damp(4, 10, 24)
    print('option | extra fuel at most %, active % of time | tip-ins <2400 rpm: ms to pull, ms to half torque, jerk | all')
    for name, cc, mm_ in (('v4 map and ramps', C['v4'], M['v4']), ('v5 map and ramps', v5c, v5m), ('v2', C['v2'], M['v2'])):
        print(name)
        for k, o in OPT.items():
            out_ = []
            for sel in (lambda m: m['rpm'] < 2400, lambda m: True):
                Q = []
                for m, row, g in P:
                    if not sel(m): continue
                    y = deliver(row, cc, mm_, o, a, b, m['v']); i0 = next(i for i, x in enumerate(row) if x[0] >= m['t']); v = [z for _, z in y]
                    z = next((i for i in range(i0, len(v)) if v[i] > 0), None); pk = max(v[i0:]); h = next(i for i in range(i0, len(v)) if v[i]-v[i0] >= .5*(pk-v[i0])); ac = drive(y, g)
                    Q.append((z and (z-i0)*10, (h-i0)*10, max(ac[i+6]-ac[i] for i in range(i0, len(ac)-6))/.06))
                md = lambda j: st.median(x[j] for x in Q if x[j] is not None); out_.append('n%d %.0f %.0f %.1f' % (len(Q), md(0), md(1), md(2)))
            print('  %-46s %.1f%% %.0f%% | %s' % (k, *fu[k], ' | '.join(out_)))
