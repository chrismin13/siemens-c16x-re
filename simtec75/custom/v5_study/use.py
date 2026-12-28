"""Clutch load in the recorded starts, and each recorded start replayed with the reserve switched the other way."""
from start_fit import *
import pickle
AIR = (100, 80); LAG = .12; J = .21      # start_fit.py; other air fits: (260, 40), (100, 0)
X = pickle.load(open(S/'starts.pkl', 'rb')) if (S/'starts.pkl').exists() else starts()
off = [x for x in X if x['w'][x['i1']] > .9 and x['w'][x['i2']] > .9]
on = [x for x in X if max(x['w'][x['i1']], x['w'][x['i2']]) < .3]


def load_(x, j=J):
    """What the clutch took from the engine, Nm: delivered torque minus what sped the engine up."""
    d = deriv(x['rpm'], 6); a = smooth(x['tq_actual_nm'], 3)
    return [a[i]-j*d[i]*W for i in range(len(a))]


if __name__ == '__main__':
    qs = lambda v: '%6.1f %6.1f %6.1f' % tuple(sorted(v)[int(f*(len(v)-1))] for f in (.25, .5, .75))
    for lab, G in (('on', on), ('off', off)):
        print(lab, len(G)); 
        for k in range(-30, 130, 10):
            I = [(x, x['i1']+k) for x in G if 0 <= x['i1']+k < len(x['rpm'])-2]
            if len(I) < 8: break
            print('%5d ms n%3d rpm %s | pedal %s | clutch %s | req %s | v0' % (k*10, len(I), qs([x['rpm'][i] for x, i in I]), qs([x['pedal_pct'][i] for x, i in I]), qs([load_(x)[i] for x, i in I]), qs([x['tq_target_nm'][i] for x, i in I])))
    B = {}
    for x in X:
        for i in range(0, len(x['rpm']), 5): B.setdefault(round(x['rpm'][i]/200)*200, []).append((x['tq_loss_raw'][i], x['tq_max_nm'][i]))
    print({r: (round(st.median(a for a, _ in L), 1), round(st.median(b for _, b in L), 1), len(L)) for r, L in sorted(B.items()) if len(L) > 20})
