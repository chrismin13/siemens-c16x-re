"""Rolling-start model: the same foot and clutch at different speeds, with the reserve as in v4, without it, and as proposed for v5.

Engine (J), air delay, request smoothing, losses and limits are fitted to recorded starts (start_fit.py, use.py). Pedal map and
anti-stall filter are the calibration's own. The clutch passes a set torque while it slips and locks when the speeds meet.
"""
from use import *
LOSS = [600, 800, 1000, 1200, 1400, 1600, 1800, 2000], [23., 22., 21., 21., 20., 19., 18., 17.]
CAPN = LOSS[0], [102.5, 103.8, 105.8, 108., 111.2, 116., 121.8, 126.3]
KMH = 7.9/1000; MASS = 1400; RR = 7.9/3.6/(1000*W); JV = MASS*RR*RR; ROAD = 170*RR     # car seen from the crank, 1st gear


def request(c, rpm, p, k):
    L, cap = ip(*LOSS, rpm), ip(*CAPN, rpm); mx = (cap+L)*c.maxk/c.capk-L; F = L*k/4096
    return min(cap, F+c.D(rpm, p*2.55)*(mx-F))


class Eng:
    """Request -> torque at the flywheel, 10 ms steps."""
    def __init__(self, c, rpm, p, w, act=None, air=None, lag=None):
        self.c, self.lag = c, lag or LAG; self.f = c.raw(8192*rpm/780); self.n = 0; self.ind = 0.
        q = request(c, rpm, p, self.f) if p > 0 else 0.; self.q = q if act is None else act
        r = (1-w)*RES(rpm, self.q+ip(*LOSS, rpm)) if p > 0 else 0.; a, b = air or AIR; self.air = Air(a, b, self.q+r, self.q+r)

    def step(self, rpm, p, w):
        c = self.c; k = c.raw(8192*rpm/780); self.n += 1; L = ip(*LOSS, rpm)
        if self.n % 4 == 0:
            d = k-self.f; self.f += (1 if d > 0 else -1)*max(1, round(abs(d)*c.fk/256)) if d else 0
        sel = k if 8192*rpm/780 < c.lo or p <= 0 else self.f
        self.req = request(c, rpm, p, sel) if p > 0 else self.q
        self.q += (self.req-self.q)*(1-2.718281828**(-.01/self.lag))
        self.res = (1-w)*RES(rpm, self.q+L) if p > 0 else 0.
        return max(-L, min(self.q, self.air.step(self.q+self.res, rpm)))


SET = {'v4': (3, 7, .05, .005), 'none': None, 'v5': (11, 13, .02, .02)}      # limits km/h, change per 20 ms


def drive(v0, mode, ped, clutch, rpm0=1370., arrived='rolling', c=None, T=2.6, air=None, j=J, act0=None, lag=None):
    """ped(t) %, clutch(t) Nm. arrived: 'rolling' = slowed down from traffic, 'stopped' = has stood still first."""
    c = c or C['v4']; o = SET[mode]
    if o is None: w = 1.
    elif v0 < o[0]: w = 0.
    elif v0 > o[1]: w = 1.
    else: w = 0. if arrived == 'stopped' or mode == 'v5' and 0 else 1.
    e = Eng(c, rpm0, ped(0), w, act0, air, lag); om, vw = rpm0*W, v0/KMH*W; lock = False; tr = []
    for i in range(round(T*100)):
        t = i*.01; rpm = om/W; v = vw/W*KMH
        if o and i % 2 == 0:
            if v < o[0]: w = max(0., w-o[2])
            elif v > o[1]: w = min(1., w+o[3])
        a = e.step(rpm, ped(t), w); k = clutch(t)
        tr.append((t, rpm, v, a, e.req, k if not lock else None, e.res))
        if not lock:
            s = 1 if om > vw else -1; om1 = om+(a-s*k)/j*.01; vw += (s*k-(ROAD if vw > 1 else 0))/JV*.01
            if (om1-vw)*s <= 0: lock = True; om = vw = (om1*j+vw*JV)/(j+JV)
            else: om = om1
        else: om += (a-ROAD)/(j+JV)*.01; vw = om
        om = max(om, 200*W)
    return tr


# median recorded start (reserve on, n = 95): pedal 12.4 %, clutch load in Nm after the revs peak
TYP = [0, .1, .2, .3, .4, .5, .6, .7, .8, .9, 1.2, 2.6], [25.8, 29.6, 32.3, 33., 35.5, 36., 37.5, 38.5, 39.1, 39.7, 41., 45.]


def ver(x): return 'stock' if 'stock' in x['e']['n'] else x['e']['n'].split('_')[2][:2]


def flip():
    """Each recorded start, reserve switched the other way, same clutch load and foot."""
    o = []
    for x in X:
        g = 'on' if x in on else 'off' if x in off else None
        if not g: continue
        c = C[ver(x)]; i0, i1 = x['i1'], x['i2']+1; R = {}
        for lab, w in (('on', 0.), ('off', 1.)):
            # change in delivered torque comes from the model, the recorded torque stays the base
            y = dict(x, w=[w]*len(x['w'])); R[lab] = y
        own, oth = air_replay(R[g], *AIR, 1., LAG), air_replay(R['off' if g == 'on' else 'on'], *AIR, 1., LAG); d = 0.; lo = 9e9; lo0 = 9e9
        ff = c.raw(8192*x['rpm'][i0]/780); m = 0.
        for i in range(i0, i1):
            r = x['rpm'][i]+d; p = x['pedal_pct'][i]
            dq = request(c, max(r, 300), p, ff)-request(c, x['rpm'][i], p, ff) if p > 0 else 0.       # map answers the changed revs, late
            m += (dq-m)*.01/(LAG+.1); d += (oth[i]-own[i]+m)/J*.01/W; lo = min(lo, x['rpm'][i]+d); lo0 = min(lo0, x['rpm'][i])
        o.append((g, x['e']['v0'], x['rpm'][i0], lo0, lo, st.mean(x['pedal_pct'][i0:i1])))
    return o


if __name__ == '__main__':
    ck = lambda t: ip(*TYP, t)
    for k in ('v2', 'v3', 'v4'):
        t = drive(0, 'v4', lambda t: 12.4, ck, arrived='stopped', c=C[k], act0=25.8)
        print('typical standing start on', k, [round(t[i][1]) for i in range(0, 130, 20)], ' recorded 1372 1344 1276 1213 1134 1062 1014')
    for g, G, w in (('on', on, 0.), ('off', off, 1.)):       # whole chain on each start: its own pedal and clutch load in, revs out
        E = []
        for x in G:
            if ver(x) == 'stock': continue
            i0, i1 = x['i1'], x['i2']; T = load_(x); c = C[ver(x)]
            for mode in (w, 1-w):
                e = Eng(c, x['rpm'][i0], x['pedal_pct'][i0], x['w'][i0] if mode == w else mode, x['tq_actual_nm'][i0]); om = x['rpm'][i0]*W; lo = 9e9
                for i in range(i0, i1+1):
                    om += (e.step(om/W, x['pedal_pct'][i], x['w'][i] if mode == w else mode)-T[i])/J*.01; om = max(om, 200*W); lo = min(lo, om/W)
                if mode == w: a = lo
            E.append((x['rpm'][i0]-min(x['rpm'][i0:i1+1]), x['rpm'][i0]-a, a-lo))
        q = lambda v: tuple(round(sorted(v)[int(f*(len(v)-1))]) for f in (.25, .5, .75))
        print('reserve', g, len(E), 'recorded drop', q([e[0] for e in E]), 'simulated', q([e[1] for e in E]), 'error', q([e[1]-e[0] for e in E]), 'abs', q([abs(e[1]-e[0]) for e in E]), '| extra lowest-rpm loss if switched', q([e[2] for e in E]))
    F = flip()
    for g in ('on', 'off'):
        L = [f for f in F if f[0] == g]; q = lambda v: tuple(round(sorted(v)[int(f*(len(v)-1))]) for f in (.25, .5, .75))
        print('recorded reserve', g, len(L), 'recorded lowest rpm', q([f[3] for f in L]), 'reserve switched', q([f[4] for f in L]), 'difference', q([f[4]-f[3] for f in L]))
    for name, p, sc in (('light', 8, .8), ('typical', 12.4, 1.), ('firm', 18, 1.35)):
        for m, ar in (('v4', 'rolling'), ('v4', 'stopped'), ('none', 'rolling'), ('v5', 'rolling')):
            row = []
            for v in range(0, 15, 1):
                t = drive(v, m, lambda t: p, lambda t: ip(*TYP, t)*sc, arrived=ar); row.append(round(min(z[1] for z in t)))
            print(name, m, ar, row)
