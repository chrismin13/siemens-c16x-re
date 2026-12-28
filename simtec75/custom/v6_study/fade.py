"""Still foot, rising revs: how much torque each version's pedal map takes away again. Pedal map + torque floor of tools.calsim (no ramps, moving map).

    python fade.py [session]        # run it like lab6.py; the recorded moments below are from 2026-12-24_1715_v7
"""
import os,sys; sys.path.insert(0,os.environ['EHU'])
from pathlib import Path
import numpy as np
from tools.calsim import engine
from tools.drivelog.signals import Signals
VS=('stock','v2','v4','v6','v7'); C={v:engine.load(v) for v in VS}
def req(v,rpm,ped,loss,cap,idle=780):
    c=C[v]; return c.request(rpm,c.pedal_from(C['v7'],ped*2.55),loss*c.support(rpm,idle)/4096,loss,cap)
print('request in Nm, loss 20 Nm\npedal version',*('%6d'%r for r in (900,1100,1300,1500,1700,2000,2300)))
for ped in (10,13,16,20,25,32):
    for v in VS: print('%4d  %-7s'%(ped,v),*('%6.1f'%req(v,r,ped,20,float(np.interp(r,[900,1500,2500],[108,113,122]))) for r in (900,1100,1300,1500,1700,2000,2300)))
s=Signals.load(Path(os.environ['EHU'])/'traces/drives'/(sys.argv[1] if len(sys.argv)>1 else '2026-12-24_1715_v7')/'ecu.log')
W={n:[np.array(q,float) for q in s.window(n,0,9e12)] for n in ('rpm','pedal_pct','tq_target_nm','tq_actual_nm','tq_loss_raw','tq_max_nm','idle_target_rpm')}
t0=W['rpm'][0][0]; day=t0-(t0+7200)%86400
for a,n in (('17:30:39.6',8),('17:23:00.5',10),('17:23:46.0',10)):
    print('\n'+a,'\n  rpm pedal request actual |',*VS); a=day+sum(float(x)*m for x,m in zip(a.split(':'),(3600,60,1)))
    for k in range(n):
        r,p,q,A,L,M,I=[float(np.interp(a+k*.75,*W[x])) for x in W]; print('%5.0f %5.1f %6.1f %6.1f |'%(r,p,q,A),*('%6.1f'%req(v,r,p,L,M,I) for v in VS))
