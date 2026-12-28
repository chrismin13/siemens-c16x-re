"""Exhaust temperature over the recorded drives from the ECU's own model (0ce92a), with the reserve as in v4, v5 and without."""
from fuel import *
import struct
from tools.drivelog.powertrain import Powertrain
sm = cal.sm; pt = Powertrain()
def t2():
    d, x, y = sm.desc(0x9209e, 3); xa = [v*32 for v in sm.axis_b(x)]; ya = sm.axis_b(y); n = len(ya)
    return xa, ya, [[v/16 for v in struct.unpack('<%dH' % n, sm.rd(d+2*i*n, 2*n))] for i in range(len(xa))]
XA, YA, ZB = t2()
d_, x_ = sm.desc(0x920aa, 2); RX = sm.axis_w(x_); RZ = [v/16 for v in struct.unpack('<%dH' % len(RX), sm.rd(d_, 2*len(RX)))]
base = lambda rpm, load: ip(XA, [ip(YA, r, load) for r in ZB], rpm)
rise = lambda nm, rpm: ip(RX, RZ, nm*rpm/64)      # DAT_00e468 = lost Nm*32 * (rpm/32*4) / 256
if __name__ == '__main__':
    for R, r in ((6.1, 780), (7.6, 780), (19, 1000), (19, 1400), (10, 2016), (100, 2400)): print('lost %.0f Nm at %d rpm: ECU map +%.0f C' % (R, r, rise(R, r)))
    o = {k: dict(all=[], act=[], steady=[]) for k in opts}
    for n in SES:
        s = load(n); Ws = {k: series(s, *v) for k, v in opts.items() if v}; T = {k: 500. for k in opts}
        T0 = s.t['rpm']; t, end = T0[0], T0[-1]
        while t < end:
            t += .1; r, q, L, p = (s.at(k, t, .3) for k in ('rpm', 'tq_target_nm', 'tq_loss_raw', 'pedal_b6'))
            if None in (r, q, L, p) or r < 500: continue
            idle, cut = s.at('can_idle', t, .3), s.at('can_cut', t, .3); ind = max(0., q+L)
            for k in opts:
                R = 7.6 if idle and r < 1000 else 0.
                if k in Ws and p > 0 and not idle and r < 2496:
                    TT, V = Ws[k]; R = max(R, (1-V[bisect.bisect_right(TT, t)-1])*RES(r, ind))
                tgt = base(r, pt.charge(int(r), min(ind+R, 170))/256)+rise(R, r)
                g = .015 if tgt > T[k] else .012
                if cut: tgt, g = 350., .006
                T[k] += (tgt-T[k])*g; o[k]['all'].append(T[k])
                if R > 8: o[k]['act'].append(T[k]); o[k]['steady'].append(rise(R, r))
    q = lambda v: [round(sorted(v)[int(f*(len(v)-1))]) for f in (.1, .5, .9, .99, 1)] if v else None
    for k, x in o.items(): print('%-14s exhaust C p10/50/90/99/max' % k, q(x['all']), 'while reserve active', q(x['act']), 'map rise', q(x['steady']))
