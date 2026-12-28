from hardfit0 import *
r_=G[1]/3.6/(1000*W); M=1654.; Jv=M*r_*r_; H=.002
def simL(T,w0,x,sh0,load):
    J,f,z,lash,dl=x; k=(2*np.pi*f)**2/(1/J+1/Jv); c=2*z*np.sqrt(k/(1/J+1/Jv)); n_=T.shape[1]
    t=np.arange(0,(n_-1)*.01,H); ix=np.clip(t-dl,0,None)/.01; i0=np.minimum(ix.astype(int),n_-2); fr=ix-i0; TT=T[:,i0]*(1-fr)+T[:,i0+1]*fr
    phi=sh0/k+np.where(sh0>=0,lash/2,-lash/2); we=w0.copy(); wv=w0.copy(); A=np.empty((len(T),len(t))); O=np.empty_like(A)
    for j in range(len(t)):
        xx=np.where(phi>lash/2,phi-lash/2,np.where(phi<-lash/2,phi+lash/2,0)); ts=k*xx+c*(we-wv)*(xx!=0); ts=np.where(xx>0,np.maximum(ts,0),np.where(xx<0,np.minimum(ts,0),0))
        we=we+H*(TT[:,j]-ts)/J; wv=wv+H*(ts-load)/Jv; phi=phi+H*(we-wv); A[:,j]=ts/(M*r_); O[:,j]=we
    return A[:,::5],O[:,::5]
def fitload(P,x,T=None):
    T=np.array([p['T'] for p in P]) if T is None else T; ww=np.array([p['w'] for p in P]); w0=np.array([np.polyval(np.polyfit(np.arange(40),p['w'][:40],1),0) for p in P])
    dw=np.array([np.polyfit(np.arange(50)*.01,p['w'][:50],1)[0] for p in P]); sh=T[:,:40].mean(1)-x[0]*dw; L=sh-Jv*dw
    end=slice(PRE+70,PRE+110); 
    for _ in range(3):
        A,O=simL(T,w0,x,sh,L); m=A.shape[1]; e=(O[:,end]-ww[:,end]).mean(1); L=L+e*(Jv+x[0])/((PRE+90)*.01)
    return A,O,(w0,sh,L)
def score(P,x):
    A,O,_=fitload(P,x); d=[]
    for k,p in enumerate(P):
        m=A.shape[1]; sl=slice(PRE,PRE+110); er=((O[k]-p['w'][:m])[sl]/W).std(); ea=np.nan
        if not np.isnan(p['a']).any():
            y=gf(p['a'],1.5)[:m]; q=gf(A[k],1.5); q=q+(y-q)[sl].mean(); ea=((q-y)[sl]**2).mean()**.5
        d.append((er,ea))
    return np.array(d),A,O
if __name__=='__main__':
    P=get(HARD)
    def cost(x):
        if not(.1<x[0]<.35 and 1.5<x[1]<7 and .01<x[2]<.7 and 0<=x[3]<1.5 and 0<=x[4]<.1): return 99
        d,_,_=score(P,x); return (d[:,0]/30).mean()+np.nanmean(d[:,1]/.3)
    R=[minimize(cost,[.2,f0,.12,l0,.02],method='Nelder-Mead',options=dict(maxiter=130)) for f0 in (2.6,3.4) for l0 in (.03,.5)]
    for r in R: print('%.2f'%r.fun,np.round(r.x,3))
    b=min(R,key=lambda r:r.fun).x; pickle.dump((b,P),open('hardfit.pk','wb')); d,A,O=score(P,b)
    for k,p in enumerate(P):
        sl=slice(PRE,PRE+115); print(p['h'],p['l'],'rpm sd %.0f accel rms %.2f'%tuple(d[k]),'| dip model %.2f'%dbl(gf(A[k],2)[sl])[0],'phone %.2f'%dbl(gf(np.nan_to_num(p['a']),2)[sl])[0])
