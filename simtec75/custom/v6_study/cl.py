"""Closed loop: recorded air torque -> real anti-jerk code -> spark (delayed) -> driveline with slack -> rpm back into the ECU code."""
import struct
from scipy.ndimage import gaussian_filter1d
gf_=lambda a:gaussian_filter1d(a,2,axis=1)
from ajr import AJ
from dl import *
from dlav import avg,sl  # noqa
from multiprocessing import Pool
def cal(fac=None,thr=None):
    b=bytearray(engine_stock)
    if fac: struct.pack_into('<8H',b,0xAC1C,*[int(32768+f*16384) for f in fac])
    if thr:
        for a,s in ((0xE546,-1),(0xE566,1)): struct.pack_into('<5h',b,a+4,*[s*thr]*5)
    return bytes(b)
from tools.calsim import engine as _e
engine_stock=_e.load('stock').data
FACS={'off':([0]*8,None),'stock':(None,None),'fade half':([.01,.3,.6,.7,.93,1,1,1],None),'no fade':([.01,1,1,1,1,1,1,1],None),'no fade, wakes at 25':([.01,1,1,1,1,1,1,1],25),'stock fade, wakes at 25':(None,25)}
def sim1(a):
    p,x,opt,res,dly=a; g=p['gear']; J,f,z,lash=x; r=G[g-1]/3.6/(1000*W); Jv=1400*r*r; k=(2*np.pi*f)**2/(1/J+1/Jv); c=2*z*np.sqrt(k/(1/J+1/Jv))
    aj=AJ(cal(*FACS[opt])); T=p['T']; n=len(T); off=p['loss']
    dw=np.polyfit(np.arange(30)*.01,p['w'][:30],1)[0]; T0=T[:30].mean(); sh=T0-J*dw; load=sh-Jv*dw
    phi=sh/k+(lash/2 if sh>=0 else -lash/2); we=wv=p['w'][0]; A=np.empty(n); Wm=np.empty(n); Q=np.zeros(n+20); Tq=np.empty(n)
    for i in range(-60,n):
        j=max(i,0); ind=T[j]+off
        u,_,_,_=aj.step(we/W,max(0,ind),off,max(0,p['req'][j]+off),g,idle=False)
        if i>=0: Q[i+dly]=max(-max(0,ind),min(u,res))
        t=T[j]+(Q[i] if i>=0 else 0)
        if p['cutv'][j]>0: t=T[j]
        for _ in range(5):
            xx=phi-lash/2 if phi>lash/2 else phi+lash/2 if phi<-lash/2 else 0; ts=k*xx+c*(we-wv)*(xx!=0)
            we+=.002*(t-ts)/J; wv+=.002*(ts-load)/Jv; phi+=.002*(we-wv)
        if i>=0: A[i]=ts/(1400*r); Wm[i]=we; Tq[i]=t
    return A,Wm,Tq
if __name__=='__main__':
    P=[p for p in pickle.load(open('dl.pk','rb')) if p['gear'] in (2,3) and p['est0']<-3]; C={}
    for p in P:
        if p['n'] not in C: C[p['n']]=load(p['n'])
        p['loss']=float(C[p['n']].loss[p['i']]+.5)
    X={2:[(.20,2.6,.05,.1),(.20,3.2,.08,.2)],3:[(.20,4.3,.05,.1),(.30,4.0,.05,.2)]}
    with Pool(8) as pool:
        for g in (2,3):
            Qp=[p for p in P if p['gear']==g]
            m=avg(Qp,[p['a'] for p in Qp]).mean(0); wr=avg(Qp,[p['w'] for p in Qp]).mean(0)/W
            print(f'\ngear {g} n={len(Qp)} MEASURED accel slopes %.1f %.1f %.1f | rpm swing after take-up %.0f'%(*sl(m),np.ptp(wr[25:70])))
            for x in X[g]:
                for res,dly in ((0,3),(6,3),(0,5)):
                    print(' driveline J %.2f f %.1f z %.2f slack %.2f'%x,'spark reserve %d Nm, delay %d ms'%(res,dly*10))
                    for o in FACS:
                        if (dly==5 or res==6) and o in ('fade half','stock fade, wakes at 25'): continue
                        R=pool.map(sim1,[(p,x,o,res,dly) for p in Qp]); a=avg(Qp,[r[0] for r in R]); w=avg(Qp,[r[1] for r in R])/W; t=avg(Qp,[r[2] for r in R]); t0=avg(Qp,[p['T'] for p in Qp])
                        aa=gf_(a); s=np.maximum.accumulate(aa[:,25:],1)-aa[:,25:]
                        print('   %-24s slopes %5.1f %5.1f %5.1f | sag per pickup median %.2f worst fifth %.2f m/s2 | rpm swing %.0f | torque given up: mean %.1f, peak %.1f Nm'%(o,*sl(a.mean(0)),np.median(s.max(1)),np.percentile(s.max(1),80),np.ptp(w.mean(0)[25:70]),(t0-t)[:,25:].mean(),np.median((t0-t)[:,25:].max(1))))
