"""One reserve map without a speed switch: fuel, tip-ins, and setting off at each rolling speed."""
import options as op
from options import *
import use, roll, styles
xt = [0, 10, 50, 75, 100, 150, 200, 250]; xr = [736, 960, 1216, 1504, 2016, 2496, 3008]      # the map's own axes
def mk_(z): return lambda r, i: ip(xr, [ip(xt, row, i) for row in z], r)
U = {'one map A': mk_([[0, 14, 14, 14, 8, 0, 0, 0], [0, 19, 19, 16, 8, 0, 0, 0], [0, 19, 19, 14, 6, 0, 0, 0], [0, 19, 14, 6, 0, 0, 0, 0], [0, 14, 4, 0, 0, 0, 0, 0], [0, 10, 0, 0, 0, 0, 0, 0], [0]*8]),
     'one map B (milder)': mk_([[0, 14, 14, 14, 8, 0, 0, 0], [0, 16, 16, 14, 6, 0, 0, 0], [0, 14, 14, 9, 3, 0, 0, 0], [0, 12, 8, 3, 0, 0, 0, 0], [0, 9, 2, 0, 0, 0, 0, 0], [0, 7, 0, 0, 0, 0, 0, 0], [0]*8]),
     'one map C (small)': mk_([[0, 10, 10, 10, 5, 0, 0, 0], [0, 10, 10, 9, 4, 0, 0, 0], [0, 10, 10, 7, 0, 0, 0, 0], [0, 10, 7, 0, 0, 0, 0, 0], [0, 8, 0, 0, 0, 0, 0, 0], [0, 7, 0, 0, 0, 0, 0, 0], [0]*8])}
OPT.clear(); OPT['v5: 11/13 km/h'] = ((11, 13, 1311, 1311), NOW); OPT['v5: half map'] = ((11, 13, 1311, 1311), lambda r, i: .5*NOW(r, i))
for k, z in U.items(): OPT[k] = ((300, 301, 3277, 1), z)
if __name__ == '__main__':
    P = pickle.load(open(S/'prep.pkl', 'rb')); fu = fuel(); v5m = damp(4, 10, 24)
    er = {}
    for mm, row, g in P:
        s = load('2026-'+mm['n']); pr = mm['n'].split('_')[2][:2]; act = [s.at('tq_actual_nm', x[0], .3) for x in row]
        if None in act: continue
        for a in (330, 400, 480, 560, 640):
            y = deliver(row, C[pr], M[pr], (None, None), a, 0, 99); e = [(v-z)**2 for (u, v), z in zip(y, act) if u >= mm['t']]; er.setdefault(a, []).append((sum(e)/len(e))**.5)
    print('filling time fit', {a: round(st.median(v), 2) for a, v in er.items()})
    for k, v in fu.items(): print('%-22s extra fuel at most %.1f%%, active %.0f%% of time' % (k, *v))
    for a, b in ((400, 0), (200, 40), (100, 80)):
        for nm, cc, m_, k in (('v4 as is', C['v4'], M['v4'], None), ('v5 maps/ramps', v5c, v5m, None), *[('v5 + '+k, v5c, v5m, k) for k in U]):
            Q = []
            for m, row, g in P:
                if m['rpm'] > 2900: continue
                y = deliver(row, cc, m_, OPT[k] if k else (None, None), a, b, m['v']); i0 = next(i for i, x in enumerate(row) if x[0] >= m['t']); v = [z for _, z in y]; z = next((i for i in range(i0, len(v)) if v[i] > 0), None)
                ac = drive(y, g); Q.append((z and (z-i0)*10, max(ac[i+6]-ac[i] for i in range(i0, len(ac)-6))/.06))
            q = sorted(x[0] for x in Q if x[0] is not None); print('  air %s %-26s ms to pull p25/50/75 %d/%d/%d jerk %.1f' % ((a, b), nm, q[len(q)//4], q[len(q)//2], q[3*len(q)//4], st.median(x[1] for x in Q)))
    old = roll.RES
    print('setting off, lowest rpm at 0,1,2,3,4,5,6,8 km/h')
    for s_, kw in styles.ST.items():
        for k in ('v4 now', 'v5: 11/13 km/h', *U):
            roll.RES = U.get(k, old); md = 'v4' if k == 'v4 now' else 'v5'
            print('  %-24s %-20s' % (s_, k), [round(min(z[1] for z in roll.drive(v, md, arrived='rolling', c=C['v4'], **kw))) for v in (0, 1, 2, 3, 4, 5, 6, 8)])
