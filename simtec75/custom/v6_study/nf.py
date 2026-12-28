from dl import *
from scipy.ndimage import gaussian_filter1d as gf
P=pickle.load(open('dl.pk','rb')); C={};A={}
rng=np.random.default_rng(0)
def dip(y): m=np.maximum.accumulate(y,-1); return (m-y).max(-1)
for sg in (1.2,3,5,8):
    B=defaultdict(list) if 0 else {2:[],3:[],4:[]}; Pd={2:[],3:[],4:[]}
    for n in {p['n'] for p in P}:
        if n not in C: C[n]=load(n); A[n]=lon(C[n]); C[n].g=gear(C[n])
        s,a=C[n],A[n]; a=gf(np.nan_to_num(a),sg); tr=savgol_filter(s.v/3.6,151,2,deriv=1,delta=.01)
        for i in range(200,len(a)-200,60):
            sl=slice(i,i+105)
            if s.g[i] in B and np.ptp(s.est[i-40:i+105])<8 and not np.isnan(A[n][sl]).any() and (s.cl[sl]!=1).all() and (s.br[sl]!=1).all() and s.v[i]>10: B[s.g[i]].append(dip(a[sl]))
    for p in P: Pd[p['gear']].append(dip(gf(p['a'],sg)[PRE+5:PRE+110]))
    print('smoothing %d ms'%(sg*10),*('gear %d: steady driving %.2f (n%d) pickups %.2f |'%(g,np.median(B[g]) if B[g] else 0,len(B[g]),np.median(Pd[g])) for g in (2,3,4)))
# aligned average
for g in (2,3):
  for l,f in (('from overrun',lambda p:p['est0']<-3),('from light 0..12',lambda p:0<=p['est0']<=12),('from >12',lambda p:p['est0']>12)):
    Q=[p for p in P if p['gear']==g and f(p)]
    if len(Q)<6: print(g,l,len(Q)); continue
    al=[]; tq=[]; rq=[]; wr=[]
    for p in Q:
        if p['est0']<-3: z=np.where((p['T'][PRE:]>0))[0]
        else: z=np.where(p['T'][PRE:]>p['est0']+5)[0]
        if not len(z) or z[0]>60: continue
        z=z[0]+PRE; 
        if z+100>len(p['a']): continue
        al.append(p['a'][z-30:z+100]); tq.append(p['T'][z-30:z+100]); rq.append(p['req'][z-30:z+100]); wr.append(p['w'][z-30:z+100])
    al,tq,rq=map(np.array,(al,tq,rq)); m=gf(al,2,axis=1); m-=m[:,:20].mean(1,keepdims=True); se=m.std(0)/len(m)**.5
    rr=G[g-1]/3.6/(1000*W); q=(tq-tq[:,:20].mean(1,keepdims=True)).mean(0)/(1400*rr+.21/rr)
    print(f'\ngear {g} {l} n={len(m)}; t from torque turning up (s), 0.05 steps'); T=range(-20,100,5)
    print('   t     ',' '.join('%5.2f'%(t/100) for t in T)); print('   torque',' '.join('%5.1f'%tq.mean(0)[t+30] for t in T)); print('   expect',' '.join('%5.2f'%q[t+30] for t in T))
    print('   accel ',' '.join('%5.2f'%m.mean(0)[t+30] for t in T)); print('   +-    ',' '.join('%5.2f'%se[t+30] for t in T))
