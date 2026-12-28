"""Two-mass driveline with slack, driven by the recorded ECU torque; compared with the phone's measured acceleration."""
from c import *
from g2 import lon,gear,G
from scipy.optimize import minimize
E=pickle.load(open('tau.pk','rb')); W=2*np.pi/60; H=.002; PRE,POST=60,130
def collect():
    C={};A={};out=[]
    for e in E:
        n=e['n']
        if e['gear'] not in (2,3,4) or e['emax']<20: continue
        if n not in C: C[n]=load(n); A[n]=lon(C[n])
        s,a=C[n],A[n]
        if a is None: continue
        i=e['i']; sl=slice(i-PRE,i+POST)
        if i<PRE or i+POST>len(s.t) or np.isnan(a[sl]).any() or (s.cl[sl]==1).any() or (s.br[sl]==1).any() or s.gap[sl].any(): continue
        out.append(dict(e,a=a[sl],T=s.est[sl],w=s.rpm[sl]*W,cutv=np.nan_to_num(s.cut[sl]),req=s.req[sl]))
    return out
def sim(P,gear,J,f,z,lash,delay,M=1400):
    r=G[gear-1]/3.6/(1000*W); Jv=M*r*r; k=(2*np.pi*f)**2/(1/J+1/Jv); c=2*z*np.sqrt(k/(1/J+1/Jv))
    T=np.array([p['T'] for p in P]); T=T.copy(); a0=np.array([p['a'][:40].mean() for p in P]); n=T.shape[1]
    t=np.arange(0,(n-1)*.01,H); idx=np.clip(t-delay,0,None)/.01; i0=idx.astype(int); fr=idx-i0; TT=T[:,i0]*(1-fr)+T[:,np.minimum(i0+1,n-1)]*fr
    # start in balance: shaft torque = T - J*dw, common accel
    w0=np.array([p['w'][0] for p in P]); acc=(T[:,:20].mean(1))/(J+Jv)*0
    load=T[:,:30].mean(1)-0*w0; dw=np.array([np.polyfit(np.arange(30)*.01,p['w'][:30],1)[0] for p in P])
    sh=T[:,:30].mean(1)-J*dw; load=sh-Jv*dw
    phi=sh/k+np.where(sh>=0,lash/2,-lash/2); we=w0.copy(); wv=w0.copy(); out=np.empty((len(P),len(t))); wo=np.empty_like(out)
    for j in range(len(t)):
        x=np.where(phi>lash/2,phi-lash/2,np.where(phi<-lash/2,phi+lash/2,0)); ts=k*x+c*(we-wv)*(x!=0)
        ts=np.where(x>0,np.maximum(ts,0),np.where(x<0,np.minimum(ts,0),0))
        we=we+H*(TT[:,j]-ts)/J; wv=wv+H*(ts-load)/Jv; phi=phi+H*(we-wv); out[:,j]=ts/(M*r); wo[:,j]=we
    q=int(round(.01/H)); return out[:,::q],wo[:,::q]
def comp(P,g,x):
    a,w=sim(P,g,x[0],x[1],x[2],x[3],x[4]); m=np.array([p['a'][:a.shape[1]] for p in P]); 
    from scipy.ndimage import gaussian_filter1d
    a=gaussian_filter1d(a,1.2,axis=1); m=gaussian_filter1d(m,1.2,axis=1)
    b=(m-a)[:,:PRE-5].mean(1,keepdims=True); return a+b,m,w,np.array([p['w'][:a.shape[1]] for p in P])
if __name__=='__main__':
    P=collect(); pickle.dump(P,open('dl.pk','wb')); print('pickups with clean accelerometer data',len(P))
    for g in (2,3,4):
        Q=[p for p in P if p['gear']==g]
        if len(Q)<6: print('gear',g,len(Q)); continue
        def cost(x):
            if not(.1<x[0]<.45 and 1<x[1]<12 and .01<x[2]<.6 and 0<=x[3]<1 and 0<=x[4]<.25): return 9
            a,m,w,wr=comp(Q,g,x); return np.sqrt(np.mean(np.clip(np.abs(a-m)[:,PRE:],0,1.2)**2))+.02*np.sqrt(np.mean((w-wr)[:,PRE:PRE+80]**2))
        best=min((minimize(cost,[.21,f0,.1,l0,.04],method='Nelder-Mead',options=dict(maxiter=250,xatol=1e-3,fatol=1e-4)) for f0 in (2.5,4,6) for l0 in (.05,.3)),key=lambda r:r.fun)
        a,m,w,wr=comp(Q,g,best.x); a0,_,_,_=comp(Q,g,best.x)
        r2=1-((a-m)[:,PRE:]**2).sum()/((m-m.mean(1,keepdims=True))[:,PRE:]**2).sum()
        # quasi-static: accel follows torque directly
        rr=G[g-1]/3.6/(1000*W); st=np.array([p['T'][:a.shape[1]] for p in Q])/(1400*rr); st+= (m-st)[:,:PRE-5].mean(1,keepdims=True); r2s=1-((st-m)[:,PRE:]**2).sum()/((m-m.mean(1,keepdims=True))[:,PRE:]**2).sum()
        def dip(y):
            y=y[:,PRE+5:PRE+110]; mx=np.maximum.accumulate(y,1); return (mx-y).max(1)
        print(f'gear {g} n={len(Q)} J {best.x[0]:.2f} f {best.x[1]:.1f} Hz zeta {best.x[2]:.2f} slack {best.x[3]:.2f} rad delay {best.x[4]*1000:.0f} ms | R2 {r2:.2f} (torque alone, rigid car: {r2s:.2f}) | dip measured med {np.median(dip(m)):.2f} model {np.median(dip(a)):.2f} rigid {np.median(dip(st)):.2f} corr {np.corrcoef(dip(m),dip(a))[0,1]:.2f} vs rigid {np.corrcoef(dip(m),dip(st))[0,1]:.2f}')
        pickle.dump((best.x,Q),open(f'dl{g}.pk','wb'))
