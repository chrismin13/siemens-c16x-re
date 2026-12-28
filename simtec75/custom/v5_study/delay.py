"""Where the time goes between foot and torque in recorded presses, and whether the wheels follow the ECU's torque later on LPG than on petrol."""
from ramp import *
from start_fit import even, deriv, lsq, smooth


def presses():
    """Clutch up, moving, pedal rises by >= 8 points within 0.4 s. 'overrun': foot was off before; 'on gas': it was already pulling."""
    o = []
    for n in SES:
        s = load(n)
        if 'can_clutch' not in s.t: continue
        T, P = s.t['pedal_pct'], s.v['pedal_pct']; last = 0; i = 40
        while i < len(T)-150:
            t = T[i]
            if t-last > 2 and T[i+40]-t < .6 and P[i+40]-P[i] >= 8 and P[i+3] > P[i] and max(P[i-20:i+1])-min(P[i-20:i+1]) < 1.5:
                v, r = s.at('speed_kmh', t, .6), s.at('rpm', t, .3)
                cl = s.window('can_clutch', t-.6, t+1.3)[1]
                if v and v > 12 and r and cl and not any(cl) and not any(s.window('can_brake', t+.2, t+1.2)[1]):
                    q = s.at('tq_actual_nm', t, .1)
                    k = 'overrun' if P[i] == 0 and q is not None and q < -3 else 'on gas' if P[i] > 2 and q is not None and q > 3 else None
                    if k: o.append((n, t, k, r, s.at('lpg', t, 60), P[i], P[i+40])); last = t; i += 40; continue
            i += 1
    return o


def half(y, i0, frac=.5):
    """10 ms steps until y has made half of its rise within 1.2 s."""
    a = y[i0]; b = max(y[i0:]); 
    return next((i-i0 for i in range(i0, len(y)) if y[i] >= a+frac*(b-a)), None) if b-a > 6 else None


if __name__ == '__main__':
    E = presses(); G = {}; TH = {}
    for n, t, k, r, lpg, p0, p1 in E:
        s = load(n); pr = 'stock' if 'stock' in n else n.split('_')[2][:2]
        g = {q: even(s, q, t-.3, t+1.2) for q in ('pedal_pct', 'tq_target_nm', 'tq_actual_nm', 'throttle_pct', 'rpm')} if 'even' in globals() else None
        if g is None or None in g.values(): continue
        try: tr = replay(s, M[pr], t-.3, t+1.2)
        except TypeError: continue
        j = 0; dm = []
        for i in range(151):
            while j < len(tr)-1 and tr[j+1][0] <= t-.3+.01*i: j += 1
            dm.append(tr[j][1])
        h = [half(g['pedal_pct'], 30), half(g['tq_target_nm'], 30), half(dm, 30), half(g['throttle_pct'], 30), half(g['tq_actual_nm'], 30)]
        if None in h: continue
        acc = smooth(deriv(g['rpm'], 6), 6); best = None
        for d in range(0, 31):
            x = g['tq_actual_nm'][5:115]; y = acc[5+d:115+d]
            if len(y) < 110: break
            _, _, c = lsq(x, y); best = max(best or (-9, 0), (c, d))
        G.setdefault((k, pr, '<1800' if r < 1800 else '>=1800'), []).append(h)
        TH.setdefault((k, 'LPG' if lpg else 'petrol', '<1800' if r < 1800 else '>=1800'), []).append((best[1]*10, best[0], h[4]*10-h[2]*10))
    print('median ms after the foot moves until half of the rise: pedal | request | after tip-in ramp | throttle plate | ECU torque')
    for k, L in sorted(G.items()):
        if len(L) >= 4: print('  %-8s %-5s %-7s n%3d ' % (*k, len(L)), [10*round(st.median(x[i] for x in L)) for i in range(5)], '| per press: ramp %d, ramp to torque %d' % (10*st.median(x[2]-x[1] for x in L), 10*st.median(x[4]-x[2] for x in L)))
    print('extra lag from ECU torque to engine acceleration, ms (correlation), and ramp->torque ms')
    for k, L in sorted(TH.items()):
        L = [x for x in L if x[1] > .4]
        if len(L) >= 4: v = sorted(x[0] for x in L); print('  %-8s %-6s %-7s n%3d lag p25/50/75 %d/%d/%d  r %.2f  air %d' % (*k, len(L), v[len(v)//4], v[len(v)//2], v[3*len(v)//4], st.median(x[1] for x in L), st.median(x[2] for x in L)))
