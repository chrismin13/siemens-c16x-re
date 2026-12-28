from c import *
from scipy.ndimage import binary_erosion
G=np.array([7.9,13.8,21.0,26.6,33.4])
Q={}
def lon(s):
    """longitudinal accel on s.t from phone (calibrated per session, bias removed slowly)"""
    o=s.o
    if 'phone_z' not in o: return None
    tp=o['phone_x'][0]; P=np.c_[[o['phone_'+a][1] for a in 'xyz']].T
    ok=np.interp(s.t,tp[1:],np.diff(tp))<.06
    ok&=(s.t>tp[0])&(s.t<tp[-1])
    pg=np.c_[[np.interp(s.t,tp,P[:,i]) for i in range(3)]].T
    a=savgol_filter(s.v/3.6,101,2,deriv=1,delta=.01); ps=savgol_filter(pg,101,1,axis=0)
    m=ok&(s.v>5); best=[]
    if m.sum()<3000: return None
    for lag in range(-20,24,2):
        A=np.c_[np.roll(ps,lag,0)[m],np.ones(m.sum())]; q,*_=np.linalg.lstsq(A,a[m],rcond=None); best.append((1-(a[m]-A@q).var()/a[m].var(),lag,q))
    b=max(best,key=lambda b:b[0]); s.r2=b[0]; s.plag=b[1]
    if b[0]<.6: return None
    x=pg@b[2][:3]+b[2][3]; x[~ok]=np.nan
    return x
def gear(s):
    r=s.v/np.maximum(s.rpm,1)*1000; g=np.zeros(len(r),int)
    rs=savgol_filter(np.clip(r,0,60),31,1)
    for i,k in enumerate(G): g[(abs(rs-k)<.08*k)&(s.v>6)&(s.cl==0)]=i+1
    return g
if __name__=='__main__':
    for n in D:
        s=load(n); a=lon(s)
        if a is None: continue
        g=gear(s); w=s.dr*np.pi/30
        a5=savgol_filter(np.nan_to_num(a),9,1); es=savgol_filter(s.est,9,1)
        for gg in (2,3):
            m=binary_erosion(g==gg,iterations=60)&(s.cut==0)&~np.isnan(a)&(s.br==0)&(s.rpm>1100)
            if m.sum()<1500: continue
            best=[]
            for d in range(-4,30,2):
                y=np.roll(es,d)[m]; A=np.c_[a5[m],w[m],np.ones(m.sum()),s.v[m]**2]
                q,*_=np.linalg.lstsq(A,y,rcond=None); r=y-A@q; best.append((r.std(),d*10,q,1-r.var()/y.var()))
            b=min(best,key=lambda b:b[0]); print(n,'gear',gg,m.sum(),'delay',b[1],'sd %.1f R2 %.2f'%(b[0],b[3]),np.round(b[2][:3],2),'plag',s.plag*10)
