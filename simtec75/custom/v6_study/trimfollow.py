"""Held revs in neutral: does the engine's torque follow the ECU's own fuel correction? Unexplained torque = inertia x rpm change - ECU net torque.

    python trimfollow.py 2026-12-24_1636_v7 16:37:00-16:37:24 16:43:20-16:44:04 ...       # run it like lab6.py
Prints size of the unexplained torque, its correlation with the short-term trim (read about once a second) at the best delay, and Nm per % of fuel.
"""
import os,sys,time; sys.path.insert(0,os.environ['EHU'])
from pathlib import Path
import numpy as np
from scipy.ndimage import gaussian_filter1d as gf
from tools.drivelog.signals import Signals
s=Signals.load(Path(os.environ['EHU'])/'traces/drives'/sys.argv[1]/'ecu.log'); q=lambda n:[np.array(x,float) for x in s.window(n,0,9e12)]
r0=q('rpm'); a0=q('tq_actual_nm'); f0=q('stft_mem_pct'); l0=q('lpg'); day=r0[0][0]-(r0[0][0]+7200)%86400       # EET
E=lambda h:day+sum(int(x)*m for x,m in zip(h.split(':'),(3600,60,1)))
for w in sys.argv[2:]:
    a,b=map(E,w.split('-')); t=np.arange(a,b,.02); r=gf(np.interp(t,*r0),3); u=gf(.2*np.gradient(r,.02)*2*np.pi/60-gf(np.interp(t,*a0),3),10)
    k=(f0[0]>a+1)&(f0[0]<b-1); x=f0[1][k]; R=[(np.corrcoef(x,np.interp(f0[0][k]+d,t,u))[0,1],d,np.polyfit(x,np.interp(f0[0][k]+d,t,u),1)[0]) for d in np.arange(-.5,.51,.1)]; c=max(R,key=lambda z:abs(z[0]))
    print(w,'LPG   ' if np.interp(t,*l0).mean()>.5 else 'petrol','%4.0f rpm | unexplained %.2f Nm sd | trim sd %.1f %% (n%d) | correlation %+.2f, torque %+.1f s after the trim, %.2f Nm per %%'%(r.mean(),(u-gf(u,150)).std(),x.std(),k.sum(),*c))
