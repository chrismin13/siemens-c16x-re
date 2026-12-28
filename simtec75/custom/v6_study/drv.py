"""Whole recorded drives through the firmware's throttle + air model: request, rpm, losses recorded; everything else computed."""
import os,sys,time as T; sys.path.insert(0,os.environ['EHU'])
from c import *
from g2 import gear
from types import SimpleNamespace as NS
from tools.simtec_emu.airloop import AirLoop,Plant
from tools.simtec_emu.replay import LEAST,IDLE
from tools.drivelog.airpath import AirPath
from tools.calsim import engine
M=AirPath()
RP=[512,800,992,1248,1504,1792,2016,2304,2496,3008,3808,4192,4800,6016]
def words(a,n,b): return list(np.frombuffer(b[a-0x70000:a-0x70000+2*n],'<u2'))
CAL=engine.load('stock').data
RP=words(0x7466C+2,14,CAL); LD=words(0x7468E+2,12,CAL)
tab=lambda a:np.frombuffer(CAL[a-0x70000:a-0x70000+168],'u1').reshape(14,12).astype(float)
INW,EXW=tab(0x756CD),tab(0x7560D)
def bil(Z,r,l):
    i=int(np.clip(np.searchsorted(RP,r)-1,0,12)); j=int(np.clip(np.searchsorted(LD,l)-1,0,10))
    u=np.clip((r-RP[i])/(RP[i+1]-RP[i]),0,1); w=np.clip((l-LD[j])/(LD[j+1]-LD[j]),0,1)
    return (Z[i,j]*(1-u)+Z[i+1,j]*u)*(1-w)+(Z[i,j+1]*(1-u)+Z[i+1,j+1]*u)*w
def request(s,ver):
    """net smoothed request, 100 Hz"""
    cal=engine.load(ver); g=gear(s); r=engine.Ramp(cal.ramps,s.req[0]); pb=s.pedal*2.55
    idl=np.nan_to_num(s.idl)>0; q=np.empty(len(s.t))
    for i in range(len(q)): q[i]=r.step(s.req[i],s.rpm[i],pb[i],int(g[i]),s.loss[i]+.5,s.mx[i]+2,idle=bool(idl[i]))
    return q
def want(s,q):
    idl=np.nan_to_num(s.idl)>0
    lo=np.where(idl,np.interp(s.rpm,*IDLE),np.interp(s.rpm,*LEAST)); return np.maximum(lo,q+s.loss+.5)
def drive(s,q,plant,cams='map',ver='stock',i0=0,i1=None,learnt=None,inmap=INW,exmap=EXW,tauc=.10,init=0):
    i1=i1 or len(s.t); w=want(s,q); idl=np.nan_to_num(s.idl)>0
    a=AirLoop(max(600,s.rpm[i0]),w[i0],model=M,plant=plant,calibration=engine.load(ver).data,settle=2,cams=(213,171))
    if learnt is not None: a.c.s['D752']=learnt
    ti=te=xi=xe=None; O=np.empty((i1-i0,8),np.float32)
    for k,i in enumerate(range(i0,i1)):
        r=float(max(500,s.rpm[i]))
        if cams=='map':
            l=a.c['E50A']; A,B=(160,144) if idl[i] else (bil(inmap,r,l),bil(exmap,r,l))
            if ti is None: ti,te=A,B; xi,xe=A,B
            si,se=np.interp(r,[1000,1500,2000,4000],[2.4,3.8,4.2,5.8]),np.interp(r,[1000,1500,2000,4000],[1.9,3.0,3.4,4.6])
            ti+=np.clip(A-ti,-si,si); te+=np.clip(B-te,-se,se); xi+=(ti-xi)*.01/tauc; xe+=(te-xe)*.01/tauc
            ce=171 if xe>163 else xe
            a.c.b[0xD534],a.c.b[0xD668]=round(xi),round(ce)
        elif cams: a.c.b[0xD534],a.c.b[0xD668]=cams
        a.step(r,float(w[i]),idle=bool(idl[i]))
        O[k]=a.true_nm,a.ecu_nm,a.plate_pct,a.p*101.3/0x2E2B,a.c.b[0xD534],a.c.b[0xD668],a.c.s['D6FA']/32768,a.c.s['D752']
    return O
if __name__=='__main__':
    n,stop=sys.argv[1],float(sys.argv[2]); ver=n.split('_')[2].split('-')[0]
    t0=T.time(); s=load(n); q=request(s,ver); O=drive(s,q,Plant(stop=stop,learnt=0),ver=ver)
    np.save(f'drv_{n}_{int(stop)}.npy',O); np.save(f'drvq_{n}.npy',q)
    ok=(s.cut!=1)&(np.nan_to_num(s.idl)==0)&(s.v>5)&(s.cl!=1)&~np.isnan(s.cut); ok[:3000]=False
    e=O[:,1]-s.loss-.5-s.est; pl=O[:,2]-s.throttle; m=ok&(s.pedal>2)
    print(n,'stop',stop,'%.0fs'%(T.time()-t0),'ecu-est mean %.1f rms %.1f | plate mean %.2f rms %.2f'%(e[m].mean(),(e[m]**2).mean()**.5,pl[m].mean(),(pl[m]**2).mean()**.5),'D752 end',O[-1,7],'PI med %.2f'%np.median(O[m,6]))
    for nm,j,z in (('cam_ex_deg',5,lambda x:(171-x)*.375),('cam_in_deg',4,lambda x:(216-x)*.375)):
        if nm in s.o:
            ts,v=s.o[nm]; k=np.searchsorted(s.t,ts).clip(0,len(s.t)-1); u=ok[k]; d=z(O[k,j])-v
            print('   ',nm,'n',u.sum(),'sim-real median %.1f rms %.1f'%(np.median(d[u]),(d[u]**2).mean()**.5))
