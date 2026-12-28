"""Reserve map C limited by road speed: fuel, and how many recorded tip-ins would have it."""
from unified import *
f = U['one map C (small)']
OPT.clear(); OPT['v5: 11/13 km/h'] = ((11, 13, 1311, 1311), NOW)
for lo, hi in ((25, 30), (35, 40), (50, 55), (70, 75), (300, 301)): OPT['map C to %d/%d' % (lo, hi)] = ((lo, hi, 1311, 1311), f)
if __name__ == '__main__':
    P = pickle.load(open(S/'prep.pkl', 'rb')); v = sorted(m['v'] for m, _, _ in P); print('tip-ins', len(v), 'speed p10/25/50/75/90', [v[int(q*(len(v)-1))] for q in (.1, .25, .5, .75, .9)])
    for lim in (13, 25, 35, 50, 70): print('  below %d km/h: %.0f%%' % (lim, 100*sum(x < lim for x in v)/len(v)))
    v5m = damp(4, 10, 24)
    for k, (fu, act) in fuel().items():
        Q = []
        for m, row, g in P:
            if m['rpm'] > 2900: continue
            y = deliver(row, v5c, v5m, OPT[k], 480, 0, m['v']); i0 = next(i for i, x in enumerate(row) if x[0] >= m['t']); w = [z for _, z in y]; z = next((i for i in range(i0, len(w)) if w[i] > 0), None)
            if z is not None: Q.append((z-i0)*10)
        print('%-20s extra fuel at most %.1f%%, active %.0f%%, median ms to pull %d' % (k, fu, act, st.median(Q)))
