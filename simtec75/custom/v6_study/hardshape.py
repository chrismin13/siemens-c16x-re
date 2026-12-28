"""What would change the dip in the hard presses (torque-shape what-ifs in the fitted driveline)."""
from hardfit import *
def cap(T,s,zone=None):
    y=T.copy()
    for i in range(1,len(T)):
        v=y[i-1]; r=s if zone is None or not(zone[0]<=v<zone[1]) else zone[2]; y[i]=min(T[i],v+r*.01) if T[i]>v else T[i]
    return y
if __name__=='__main__':
    _,P=pickle.load(open('hardfit.pk','rb')); O=np.load(f'aj_{n}.npy'); s=load(n)
    ok=lambda p:p['h']!='x'
    XS=[np.array([.316,2.99,.117,.98,.062]),np.array([.345,2.92,.12,.81,.062]),np.array([.257,2.88,.093,0.05,.035])]
    zero=[k for k,p in enumerate(P) if p['T'][:PRE].mean()<0]; gas=[k for k in range(len(P)) if k not in zero]
    def noaj(p):
        cut=np.minimum(O[p['i']-PRE:p['i']+POST,0],0); return p['T']-np.minimum(cut,0)
    def smooth(T): return np.maximum.accumulate(T)
    SH={'as recorded':lambda p:p['T'],'no damper cuts (monotonic torque)':lambda p:smooth(p['T']),
        'max 400 Nm/s':lambda p:cap(smooth(p['T']),400),'max 200 Nm/s':lambda p:cap(smooth(p['T']),200),'max 100 Nm/s':lambda p:cap(smooth(p['T']),100),
        'slack at 60 Nm/s (-5..10), then free':lambda p:cap(smooth(p['T']),1e5,(-5,10,60)),'slack at 60 (-5..10), then 200':lambda p:cap(smooth(p['T']),200,(-5,10,60)),'slack at 100 (-5..15), then 300':lambda p:cap(smooth(p['T']),300,(-5,15,100)),
        'start already at +15 Nm':lambda p:np.maximum(p['T'],15)}
    for nm,f in SH.items():
        o=[];tm=[]
        for x in XS:
            _,_,(w0,sh,L)=fitload(P,x); T=np.array([f(p) for p in P]); sh2=sh if 'start' not in nm else sh+(T[:,:40].mean(1)-np.array([p['T'][:40].mean() for p in P])); L2=L
            A,Om=simL(T,w0,x,sh2,L2); D=[dbl(gf(a,2)[PRE:PRE+118]) for a in A]; o.append([d[0] for d in D])
        t50=[np.argmax(f(p)[PRE:]>50)*10-np.argmax(p['T'][PRE:]>50)*10 for p in P]
        o=np.array(o); print('%-40s from zero: %s med %.2f | on gas: %s med %.2f | later at 50 Nm %.0f / %.0f ms | spread by model (zero) %s'%(nm,' '.join('%.1f'%v for v in o[:,zero].mean(0)),np.median(o[:,zero].mean(0)),' '.join('%.1f'%v for v in o[:,gas].mean(0)),np.median(o[:,gas].mean(0)),np.median([t50[k] for k in zero]),np.median([t50[k] for k in gas]),np.round(np.median(o[:,zero],1),2)))
