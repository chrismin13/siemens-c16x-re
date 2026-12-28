"""Driveline with slack fitted to the hard presses of the test drive (rpm 100 Hz + phone), then torque-shape what-ifs."""
from labelled_old import *
from dl import sim,PRE,POST
from scipy.optimize import minimize
def get(keys):
    s=load(n); a=lon(s); out=[]
    for h,l,w in EV:
        if h not in keys: continue
        i=np.searchsorted(s.t,T(h)); j=i
        while s.pedal[i+3]<=s.pedal[i]+1 and i<j+60: i+=1
        sl=slice(i-PRE,i+POST); out.append(dict(h=h,l=l,w=s.rpm[sl]*W,T=s.est[sl],a=a[sl],req=s.req[sl],i=i,ped=s.pedal[sl]))
    return out
HARD=['23:56:00.2','23:56:17.2','00:00:03.7','00:00:41.6','00:01:00.5','00:01:22.9','00:01:36.1','23:54:58.7','23:54:15.0','23:53:51.4']
if __name__=='__main__':
    P=get(HARD); print([ (p['h'],bool(np.isnan(p['a']).any())) for p in P])
    # carrier: vehicle speed trend is not modelled beyond load const
    def cost(x,full=False):
        if not(.08<x[0]<.4 and 1.5<x[1]<7 and .01<x[2]<.7 and 0<=x[3]<1.2 and 0<=x[4]<.12): return 99
        a,w=sim(P,2,*x,M=1654); m=a.shape[1]; e=0; det=[]
        for k,p in enumerate(P):
            rr=(w[k]-p['w'][:m])/W; rr=rr[PRE-10:PRE+110]; er=(rr**2).mean()**.5; ea=np.nan
            if not np.isnan(p['a']).any():
                y=gf(p['a'],1.5)[:m]; q=gf(a[k],1.5); q=q+(y-q)[:PRE-5].mean(); ea=(((q-y)[PRE:PRE+110])**2).mean()**.5
            e+=er/40+(0 if np.isnan(ea) else ea/.4); det.append((er,ea))
        return (e,det,a,w) if full else e
    best=None
    for J in (.15,.2):
      for f0 in (2.5,3.3,4.2):
        for l0 in (0.05,.3,.6):
            r=minimize(cost,[J,f0,.1,l0,.01],method='Nelder-Mead',options=dict(maxiter=300)); 
            if best is None or r.fun<best.fun: best=r
            print(J,f0,l0,'%.2f'%r.fun,np.round(r.x,3))
    e,det,a,w=cost(best.x,True); pickle.dump((best.x,P),open('hardfit0.pk','wb'))
    for p,d in zip(P,det): print(p['h'],p['l'],'rpm rms %.0f accel rms %.2f'%d)
    for k in (1,8):
        p=P[k]; print(p['h']); print('t   ',' '.join('%5.2f'%(t/100) for t in range(20,110,5)))
        for nm,y in (('rpm',p['w']/W),('mod',w[k]/W),('acc',gf(np.nan_to_num(p['a']),1.5)),('mod',a[k])): print(nm,' '.join('%5.*f'%(0 if nm in('rpm',) or y.max()>50 else 2,y[PRE+t]) for t in range(20,110,5)))
