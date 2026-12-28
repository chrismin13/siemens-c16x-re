"""Labelled pickups of 2026-12-23_2352_v5: measured acceleration, and the shaft push worked out from torque and rpm."""
from c import *
from g2 import lon,gear,G
from ajr import AJ,run
from scipy.ndimage import gaussian_filter1d as gf
W=2*np.pi/60; n='2026-12-23_2352_v5'
EV=[('23:53:34.5','bad0','perfect'),('23:53:51.4','x','more abrupt, hiccup'),('23:54:15.0','x','hiccup, intense'),('23:54:37.5','o','felt all right'),('23:54:58.7','x','perfect one-two'),
('23:55:42.1','?',''),('23:55:53.5','?',''),('23:56:00.2','?','(redo)'),('23:56:17.2','x','hesitation, then picks up'),('23:56:59.4','?',''),('23:57:14.4','?',''),('23:57:31.6','?',''),('23:58:06.2','o','moderate, okay'),('23:58:17.9','?',''),
('23:59:14.7','m','very slight hesitation'),('23:59:28.3','o','perfect'),('23:59:40.4','o','on gas, perfect'),('00:00:03.7','m','tiny bit, almost unnoticeable'),('00:00:41.6','o','great'),('00:01:00.5','m','perfect; hesitation till power is there'),('00:01:22.9','m','not the same as from zero'),('00:01:33.8','o','fine'),('00:01:36.1','o','fine')]
def T(h): 
    a,b=h.split('.'); t=time.mktime(time.strptime('2026-12-23 '+a,'%Y-%m-%d %H:%M:%S'))+float('.'+b); return t+86400*(h<'12')
def push(s,J=.2,sg=2):
    w=gf(s.rpm,sg,order=1)/.01*W; return gf(s.est,sg)-J*w     # net torque that reaches the gearbox
def dbl(y):
    """largest trough between two higher points: min(peak before, peak after) - trough"""
    L=np.maximum.accumulate(y); R=np.maximum.accumulate(y[::-1])[::-1]; d=np.minimum(L,R)-y; k=d.argmax(); return d[k],L[k],y[k],k
if __name__=='__main__':
    print(run(n)); s=load(n); a=lon(s); g=gear(s); O=np.load(f'aj_{n}.npy')
    # J, delay by regression against phone in 2nd
    A=gf(np.nan_to_num(a),2)
    from scipy.ndimage import binary_erosion
    m=binary_erosion((g==2)&~np.isnan(a)&(s.br!=1)&(s.cl!=1),iterations=40)
    r=G[1]/3.6/(1000*W)
    for d in range(-4,16,2):
        w=np.roll(gf(s.rpm,2,order=1)/.01*W,d)[m]; e=np.roll(gf(s.est,2),d)[m]; X=np.c_[e,w,np.ones(m.sum()),s.v[m]**2]; q,*_=np.linalg.lstsq(X,A[m],rcond=None); res=A[m]-X@q
        print('delay',d*10,'mass %.0f J %.3f R2 %.2f rms %.2f'%(1/(q[0]*r),-q[1]/q[0],1-res.var()/A[m].var(),res.std()),m.sum())
    P=push(s)/(1400*r)
    print('%-12s %s %-36s rpm  ped0-1  start build step | phone dip (peak>trough) | shaft dip | rpm fall | damper min max, allowed from, active ms'%('time','l','words'))
    for h,l,w in EV:
        i=np.searchsorted(s.t,T(h)); 
        # onset
        while s.pedal[i+3]<=s.pedal[i]+1 and i<np.searchsorted(s.t,T(h))+60: i+=1
        sl=slice(i,i+130); e=s.est; d1=dbl(A[sl]) if not np.isnan(a[sl]).any() else (np.nan,)*4; gg=int(np.median(g[sl])) ; f=G[1]/max(1,G[max(gg,1)-1]); d2=dbl(P[sl])
        rp=s.rpm[sl]; fall=max(rp[k]-rp[k:k+25].min() for k in range(15,105)); o=O[sl]
        al=np.where(o[:,3]>0)[0]
        print('%-12s %s %-36s %4.0f %3.0f-%3.0f %5.1f %4.0f %4.0f | %5.2f (%.2f>%.2f @%s) | %5.2f @%d | %4.0f | %5.1f %5.1f %s %d'%(clk(s.t[i]),l[0] if l!='bad0' else 'o',w[:36],s.rpm[i],s.pedal[i],s.pedal[sl].max(),e[i-8:i+1].mean(),(e[i+15:i+115]-e[i:i+100]).max()/.15,e[i:i+60].max()-e[i],d1[0],d1[1],d1[2],d1[3],d2[0],d2[3],fall,o[:,0].min(),o[:,0].max(),al[0]*10 if len(al) else '-',(o[:,2]>0).sum()*10))
