"""What the air reserves cost in fuel and exhaust heat, from the recorded drives.

Fuel follows air, so the share burnt for a reserve R on top of an indicated request q is at most R/(q+R): that assumes
the whole mapped reserve is admitted and all of it is thrown away by spark. The broadcast consumption counter weights it.
"""
from start_fit import *
IDLE_NM = 6.1        # measured D3E0 at warm idle, 130 readings, 2026-12-07 archive (all versions share the map)
opts = {'no reserve': None, 'v4 3/7 km/h': (3, 7, 3277, 328), 'v5 11/13 km/h': (11, 13, 1311, 1311)}


def run():
    tot = dict(t=0., f=0., km=0., it=0., if_=0., ir=0.); C_ = {k: dict(t=0., f=0., own=0., nm=[], ratio=[]) for k in opts}
    idle_rate = []; P = [0., 0.]
    for n in SES:
        s = load(n)
        if 'can_fuel_total' not in s.t: continue
        W = {k: series(s, *o) for k, o in opts.items() if o}
        t, end = s.t['can_fuel_total'][0], s.t['can_fuel_total'][-1]; dt = .2
        while t+dt < end:
            u = t+dt/2; g = lambda k, m=.3: s.at(k, u, m)
            a, b = s.at('can_fuel_total', t, .3), s.at('can_fuel_total', t+dt, .3); r, q, L, p, v = g('rpm'), g('tq_target_nm'), g('tq_loss_raw'), g('pedal_b6'), g('speed_kmh', .6); t += dt
            if None in (a, b, r, q, L, p, v) or r < 400: continue
            df = (b-a) % 65536
            if df > 5000: continue
            tot['t'] += dt; tot['f'] += df; tot['km'] += v*dt/3600
            ind = max(0, q+L); P[0] += ind*r*W_*dt; P[1] += df
            if g('can_idle'):
                if r < 1000 and (g('coolant_c', 60) or 0) > 75:
                    tot['it'] += dt; tot['if_'] += df; tot['ir'] += df*IDLE_NM/(max(ind, 15)+IDLE_NM)
                continue
            if p <= 0 or r >= 2496 or g('can_cut'): continue
            for k, (T, V) in W.items():
                w = V[bisect.bisect_right(T, u)-1]; R = (1-w)*RES(r, ind)
                if R > 3:
                    c = C_[k]; c['t'] += dt; c['f'] += df*R/(ind+R); c['own'] += df; c['nm'].append(R); c['ratio'].append((ind, R, r))
    return tot, C_, P


def idle_rates():
    """Counter per second in warm, stopped, settled idle without A/C, 5 s pieces."""
    o = {}
    for n in SES:
        s = load(n)
        if 'can_fuel_total' not in s.t: continue
        t, end = s.t['can_fuel_total'][0]+5, s.t['can_fuel_total'][-1]-5
        while t < end:
            ok = all(s.at('can_idle', t+.5*i, .5) and s.at('speed_kmh', t+.5*i, .8) == 0 and abs((s.at('rpm', t+.5*i, .3) or 0)-(s.at('idle_target_rpm', t+.5*i, 3) or 780)) < 60 for i in range(-4, 11))
            if ok and (s.at('coolant_c', t, 60) or 0) >= 80:
                a, b = s.at('can_fuel_total', t, .3), s.at('can_fuel_total', t+5, .3)
                ac = s.at('ac_compressor', t, 60)
                if a is not None and b is not None and (b-a) % 65536 < 20000:
                    o.setdefault((n[5:], 'LPG' if s.at('lpg', t, 60) else 'petrol', s.at('idle_target_rpm', t, 5), {None: 'A/C ?', 0: 'A/C off', 1: 'A/C on'}.get(ac, ac)), []).append((((b-a) % 65536)/5, st.mean(s.window('rpm', t, t+5)[1]), st.mean(s.window('tq_actual_nm', t, t+5)[1])+st.mean(s.window('tq_loss_raw', t, t+5)[1]), s.at('coolant_c', t, 60), s.at('throttle_pct', t, 1)))
                t += 5
            else: t += .5
    return o


W_ = W
if __name__ == '__main__':
    for k, L in idle_rates().items():
        print('idle', k, 'n', len(L), 'counter/s %.1f, rpm %.0f, indicated %.1f Nm, coolant %.0f, throttle %.1f' % tuple(st.median(x[i] for x in L) for i in range(5)))
    tot, c, P = run()
    print('drives: %.0f min, %.0f km, counter %d' % (tot['t']/60, tot['km'], tot['f']))
    print('idle (warm): %.1f%% of time, %.1f%% of fuel; factory idle reserve = %.1f%% of idle fuel, %.2f%% of all fuel' % (100*tot['it']/tot['t'], 100*tot['if_']/tot['f'], 100*tot['ir']/tot['if_'], 100*tot['ir']/tot['f']))
    print('counter per second at idle %.2f' % (tot['if_']/tot['it']), ' indicated J per count %.0f' % (P[0]/P[1]))
    for k, x in c.items():
        if not x['t']: continue
        print('%-14s active %.1f%% of time (%.1f s/km), median %.1f Nm, extra fuel at most %.2f%% of all fuel; while active +%.0f%%' % (k, 100*x['t']/tot['t'], x['t']/tot['km'], st.median(x['nm']), 100*x['f']/tot['f'], 100*x['f']/(x['own']-x['f'])))
        ex = []
        for ind, R, r in x['ratio']:
            if ind < 20: continue
            fuel = (ind+R)*12.566/.33/43e6                      # kg per cycle, 33 % indicated efficiency at best spark
            ex.append((R*12.566/(fuel*15.6*1200), R*r*W_/1000))  # K if every missing joule leaves with the exhaust; kW
        for i, l in ((0, 'exhaust warmer by at most, K'), (1, 'heat instead of work, kW')):
            v = sorted(e[i] for e in ex); print('      %s: median %.0f, p90 %.0f' % (l, v[len(v)//2], v[int(.9*len(v))]) if i == 0 else '      %s: median %.1f, p90 %.1f' % (l, v[len(v)//2], v[int(.9*len(v))]))
