"""Foot still in neutral on LPG, with the torque ripple recorded on the car: how far do the revs wander? Real firmware (EngineLoop).

    python mixture.py stock v4 v6 v7 v7+f1=14/11/7/1/0       # run it like lab6.py
The ripple is what the recording needs beyond the ECU's own torque estimate (inertia 0.2 kg m2): about 1 Nm, 0.3 to 0.6 Hz, in step with the LPG
fuel trim. Taken from traces/drives/2026-12-24_1532_v7, holds at 0.4 / 4.3 / 7.1 % pedal. Recorded there: 24 / 24 / 17 rpm (standard deviation, 0.15 to 2 Hz).
"""
from lab6 import *
from pathlib import Path
from tools.drivelog.signals import Signals
from tools.simtec_emu.engineloop import EngineLoop,LIVELY
from scipy.signal import butter,sosfiltfilt
B=lambda x,fs=100:sosfiltfilt(butter(2,[.15,2],'band',fs=fs,output='sos'),x)
SEG=((.4,'15:36:44','15:37:21'),(4.3,'15:37:33','15:38:00'),(7.1,'15:38:32','15:39:02'))
def ripple():
    s=Signals.load(Path(os.environ['EHU'])/'traces/drives/2026-12-24_1532_v7/ecu.log'); D={}
    for p,a,z in SEG:
        T=lambda h:1798119147+sum(int(x)*k for x,k in zip(h.split(':'),(3600,60,1)))-(15*3600+32*60+27); g=np.arange(T(a),T(z),.01)
        f=lambda n:np.interp(g,*s.window(n,g[0]-2,g[-1]+2)); r=B(f('rpm')); D[p]=.2*np.gradient(r,.01)*W-B(f('tq_actual_nm'))
    return D
def run(a):
    n,p,car,d=a; e=EngineLoop(calibration=image(n),car=Car(cam='LPG',**(LIVELY if car else {})))
    for _ in range(1000): e.step(p)
    o=[]
    for x in (d if d is not None else np.zeros(2500)): e.extra_nm=-x; e.step(p); o.append(e.rpm)
    o=np.array(o); return o.mean(),B(o)[100:-100].std(),np.ptp(o)
if __name__=='__main__':
    N=sys.argv[1:]; D=ripple(); J=[(n,p,c,d) for n in N for p in D for c in (0,1) for d in (D[p],None)]
    with Pool(8) as P: R=dict(zip([(j[0],j[1],j[2],j[3] is None) for j in J],P.map(run,J,chunksize=1)))
    print('rpm it holds, wander (standard deviation), range; tame engine | lively engine; in brackets range without the ripple')
    for n in N: print(n[-40:].ljust(40),'  '.join('%g%%: '%p+' | '.join('%d %.0f %.0f (%.0f)'%(*R[n,p,c,False],R[n,p,c,True][2]) for c in (0,1)) for p in D))
