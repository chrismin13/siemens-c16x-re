import os,sys,numpy as np; sys.path.insert(0,os.environ['EHU'])
from tools.simtec_emu.airloop import AirLoop
from tools.drivelog.airpath import AirPath
M=AirPath()
ex=lambda deg:round(171-deg*104/39)   # 171=0, 67=39 deg
inn=lambda deg:round(216-deg*2.67)
def run(rpmf,want,cam,least,T=1.6):
    """want(t): base torque asked; cam(t)->(in deg adv, ex deg ret)"""
    c0=cam(-1); a=AirLoop(rpmf(0),least,model=M,cams=(inn(c0[0]),ex(c0[1])))
    o=[]
    for k in range(round(T*100)):
        t=k*.01; ci,ce=cam(t); a.c.b[0xD534],a.c.b[0xD668]=inn(ci),ex(ce)
        a.step(rpmf(t),max(least,want(t))); o.append((t,a.true_nm,a.ecu_nm,a.plate_pct,a.p*101.3/0x2E2B))
    return np.array(o)
ramp=lambda t,a,b,x,y: x+(y-x)*min(1,max(0,(t-a)/(b-a)))
S={'stock swing':lambda t:(ramp(t,.7,1.2,5,25),ramp(t,.5,.7,0,35)),
   'ex early (0.1-0.3)':lambda t:(5,ramp(t,.1,.3,0,35)),
   'held 35':lambda t:(5,35),'held 10':lambda t:(5,10),'parked':lambda t:(5,0)}
if __name__=='__main__':
  for r0,acc in ((1300,300),(1800,400)):
    for top in (35,50,70):
      for tr in (.15,.6):
        want=lambda t:ramp(t,0,tr,19,top)
        print(f'\nrpm {r0} +{acc}/s, wanted base 19->{top} Nm in {tr}s (true Nm at t)')
        for n,cam in S.items():
            o=run(lambda t:r0+acc*t,want,cam,19)
            y=o[:,1]; i=lambda t:int(t*100)
            t90=next((k for k in range(len(y)) if y[k]>=19+.9*(top-19)),None)
            dip=(np.maximum.accumulate(y[:120])-y[:120]).max()
            print(f'  {n:20s}',' '.join('%5.1f'%y[i(t)] for t in (.1,.2,.3,.4,.5,.6,.7,.8,.9,1.0,1.2,1.5)),f'| t90 {t90} dip {dip:.1f} | plate',' '.join('%4.1f'%o[i(t),3] for t in (.0,.2,.5,.8,1.2)),'| kPa %.0f %.0f %.0f'%tuple(o[i(t),4] for t in (0,.5,1.2)))
