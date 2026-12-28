from sim import *
import cf
from res import series
opts={'v4 3/7':(3,7,3277,328),'v5 11/13 .4s/4s':(11,13,3277,328),'v5 11/13 1s/1s':(11,13,1311,1311),'v5 13/15 1s/1s':(13,15,1311,1311)}
ev=[e for e in A if e['v0'] is not None and 2<=e['v0']<=12 and e['d']>=100]
for k,o in opts.items():
    cov=[];act=tot=0;moving=0
    for n in SES:
        s=load(n)
        if 'can_clutch' not in s.t: continue
        T,W=series(s,*o)
        for e in ev:
            if e['n']==n[5:]: cov.append(W[bisect.bisect_right(T,e['t1'])-1])
        for i in range(0,len(T),5):
            t=T[i]; r=s.at('rpm',t,.3); p=s.at('pedal_b6',t,.3) or 0; v=s.v['speed_kmh'][i]
            if v is None or not r: continue
            tot+=1
            if p>0 and not s.at('can_idle',t,.3) and W[i]<.9 and r<2400: act+=1; moving+= v>=3
    print(k,'rolling pull-aways n',len(cov),'reserve mostly available (w<.3): %d'%sum(x<.3 for x in cov),'| time with reserve: %.1f%% of drive, of which moving>=3km/h %.1f%%'%(100*act/tot,100*moving/tot))
# v5 map request in the rolling drops
cf.C['v5']=v5c; cf.cands={'v2':('v2',32,6554),'v4':('v4',14,6554),'v5map':('v5',14,6554),'v5map k20 raw<.9':('v5',20,7373),'v5map k24 raw<.95':('v5',24,7782)}
G={'standing':[],'rolling':[]}
for e in A:
    if 'stock' in e['n'] or e['v0'] is None or e['d']<100: continue
    g='standing' if e['v0']<=1 else 'rolling' if 2<=e['v0']<=12 else None
    if not g: continue
    r=cf.run(load('2026-'+e['n']),C[e['n'].split('_')[2][:2]],e)
    if r: G[g].append(r)
for g,L in G.items():
    for k in cf.cands: print(g,len(L),k,'mean %.1f second half %.1f at min %.1f'%tuple(st.median(x[k][i] for x in L) for i in range(3)))
