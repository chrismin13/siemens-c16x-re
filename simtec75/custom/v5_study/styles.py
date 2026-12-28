"""Rolling-start drops for three feet, and which change is worth how much. Writes roll.json for the chart."""
from roll import *
from v5 import mk, newcal
import json
C['v5'] = newcal(mk([1.0, 1.02, 1.08, 1.15, .98, .89, .85, .82, .75]))
def fk(k, n): c = copy.copy(C[k]); c.fk = n; return c
import copy
C['v4k32'] = fk('v4', 32); C['v4k20'] = fk('v4', 20); C['v5k32'] = fk('v5', 32); C['v5k20'] = fk('v5', 20)
# revs first: median of 95 starts with reserve. together: median of the 16 rolling starts without it. gas late: same, foot 0.3 s behind
med = lambda G, f: ([k/100 for k in range(0, 121, 10)], [st.median(f(x)[x['i1']+k] for x in G if x['i1']+k < len(x['rpm'])-2) for k in range(0, 121, 10)])
P2, T2 = med(off, lambda x: x['pedal_pct']), med(off, load_)
ST = {'revs first': dict(ped=lambda t: 12.4, clutch=lambda t: ip(*TYP, t), rpm0=1370., act0=25.8),
      'light foot': dict(ped=lambda t: 8., clutch=lambda t: .8*ip(*TYP, t), rpm0=1250., act0=20.6),
      'gas and clutch together': dict(ped=lambda t: ip([0, .1, .6, 1.], [0, 4, 11, 12.4], t), clutch=lambda t: ip([0, .2, .6, 1.2, 2.6], [2, 14, 30, 38, 45], t), rpm0=1000., act0=0.)}
V = {'v4, slowed from traffic': ('v4', 'v4', 'rolling'), 'v4, after a full stop': ('v4', 'v4', 'stopped'), 'no reserve': ('v4', 'none', 'rolling'), 'v5 reserve': ('v4', 'v5', 'rolling'),
     'v2 map+filter, slowed': ('v2', 'v4', 'rolling'), 'v2, after stop': ('v2', 'v4', 'stopped'), 'v4 filter32, slowed': ('v4k32', 'v4', 'rolling'), 'v5 reserve + v5 map': ('v5', 'v5', 'rolling'), 'v5 + filter20': ('v5k20', 'v5', 'rolling'), 'v5 + filter32': ('v5k32', 'v5', 'rolling')}
if __name__ == '__main__':
    print('rolling medians: pedal', [round(v, 1) for v in P2[1]], 'clutch', [round(v) for v in T2[1]])
    for s, k in ST.items():
        print(s)
        for n, (c, m, a) in V.items():
            print('  %-26s' % n, [round(min(z[1] for z in drive(v, m, arrived=a, c=C[c], **k))) for v in range(0, 13)])
    print('sensitivity, lowest rpm at 0 / 2 / 4 / 6 km/h: v4 slowed | no reserve | v5 reserve')
    for lab, kw in (('fitted', {}), ('air slower 260/40', dict(air=(260, 40))), ('air faster 100/0', dict(air=(100, 0))), ('J 0.18', dict(j=.18)), ('J 0.25', dict(j=.25)), ('request lag 0.08', dict(lag=.08)), ('request lag 0.16', dict(lag=.16))):
        for s, k in ST.items():
            print('  %-18s %-24s' % (lab, s), *[[round(min(z[1] for z in drive(v, m, arrived=a, c=C['v4'], **k, **kw))) for v in (0, 2, 4, 6)] for m, a in (('v4', 'rolling'), ('none', 'rolling'), ('v5', 'rolling'))])
    D = {}
    for s, k in ST.items():
        D[s] = {n: [[round(z[1]) for z in drive(v, m, arrived=a, c=C['v4'], **k)[:201:4]] for v in range(0, 13)] for n, m, a in (('v4', 'v4', 'rolling'), ('v4stop', 'v4', 'stopped'), ('none', 'none', 'rolling'), ('v5', 'v5', 'rolling'))}
        D[s]['low'] = {n: [round(min(z[1] for z in drive(v/2, m, arrived=a, c=C['v4'], **k))) for v in range(0, 25)] for n, m, a in (('v4', 'v4', 'rolling'), ('v4stop', 'v4', 'stopped'), ('none', 'none', 'rolling'), ('v5', 'v5', 'rolling'))}
    json.dump(D, open(S/'roll.json', 'w'), separators=(',', ':')); print('wrote', S/'roll.json')
    for s in D: print(s, D[s]['low'])
