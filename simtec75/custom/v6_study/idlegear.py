"""Rolling at idle in gear with the foot off: does idle control hold the revs, and does its memory part (m_idle_i_eng) swing? Real firmware.

    python idlegear.py stock v6 v6+ie=-15.9/-10.9/-7.2/-4.3/-2.9/-1.5/1.5/3.4/4.7/6.4/6.4/6.4       # run it like lab6.py
Slowing down in gear onto the idle speed, on the flat and uphill, then a hill starts under the car. 2nd gear unless named.
"""
from lab6 import *
from tools.simtec_emu.driveloop import GearLoop
from tools.simtec_emu.engineloop import LIVELY
ROADS=((2,0,0),(2,1,0),(2,2,0),(2,0,2),(1,0,0),(1,3,0),(1,0,5),(3,0,1))       # gear, slope in % at the start, slope added after 25 s
def run(a):
    n,f,(g,s0,s1),lively=a; car=Car(cam=f,**(LIVELY if lively else {})); e=GearLoop(calibration=image(n),car=car,line=Line(),settle=2.5); r=per_rad(g); e.switch=False; o=[]
    for _ in range(150): e.follow(1050,1050*W*r*3.6,0,g)
    e.engaged(g,1050,1050*W*r*3.6); e.omega=1050*W; e.kmh=e.omega*r*3.6; e.release(g,250.,0.)
    for k in range(5000):
        e.car=replace(car,road_n=170+1400*9.81*(s0+(s1 if k>=2500 else 0))/100); e.step(0); o.append((e.rpm,e.net_nm,e.c.s['D3B8']/32,e.c.bit('FD40',13)))
    return np.array(o)
def stats(o):
    x=gf(o[:,0],5); a,b=x[:2500],x[2500:]; k=next((i for i in range(2500) if a[i]<790),2499)
    return a[k:].min(),a[1200:].max()-a[1200:].min(),b.min(),b[1200:].max()-b[1200:].min(),np.ptp(gf(o[:,1],10)[3700:]),o[:,3].mean()
if __name__=='__main__':
    N=sys.argv[1:]; J=[(n,f,q,l) for n in N for q in ROADS for f,l in (('LPG',0),('LPG',1),('petrol',1))]
    with Pool(8) as p: R=[stats(o) for o in p.map(run,J,chunksize=1)]
    print('per road (gear, slope %, added %): lowest / swing before 25 s | lowest / swing after; worst of LPG, LPG lively, petrol lively')
    for n in N:
        print(n[-70:])
        for q in ROADS:
            r=np.array([x for j,x in zip(J,R) if j[0]==n and j[2]==q]); print('   ',q,'%4.0f / %3.0f | %4.0f / %3.0f | torque swing %4.1f Nm, in gear %.0f%%'%(r[:,0].min(),r[:,1].max(),r[:,2].min(),r[:,3].max(),r[:,4].max(),100*r[:,5].min()))
