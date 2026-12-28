"""The lightest touch of the pedal: where the revs settle, a very slow press, a sudden load, and the clutch let in with it (petrol and LPG).

    python light.py stock v6 v6+f1=14/11/5.5/1.5/.5        # run it like lab6.py
"""
import sys,os
from lab6 import *
sys.path.insert(0,os.environ['EHU']+'/ecu/simtec75/program')
from tools.simtec_emu.engineloop import EngineLoop,LIVELY
import simulate_idle as si
def run(a):
    n,f=a; mk=lambda:EngineLoop(calibration=image(n),car=Car(cam=f,**LIVELY)); o={}
    o['settle']=[]
    for p in (.4,.8,1.2,1.6,2.4,4):
        e=mk(); r=si.run(e,2000,p); o['settle'].append(np.mean(r[1200:]))
    e=mk(); si.run(e,300,0); R=[]; Q=[]
    for k in range(500): e.step(min(5,k*.01)); R.append(e.rpm); Q.append(e.c.s['E58A']/32)      # 0 to 5 % in 5 s
    R=gf(np.array(R),3); Q=np.array(Q); o['slow']=(max(Q[10:]-Q[:-10]),max(R[20:]-R[:-20])*5,R[:150].min(),R[130],R[250])
    o['load']=[min(si.load_step(mk(),p,12)) for p in (0,.4,.8,1.2,2.4)]
    o['creep']=[min(si.creep(mk(),p,1,q)) for p,q in ((0,15),(.4,15),(.8,15),(1.2,15),(2,15),(4,25),(8,40))]
    return o
if __name__=='__main__':
    N=sys.argv[1:]; J=[(n,f) for n in N for f in ('petrol','LPG')]
    with Pool(8) as p: R=p.map(run,J,chunksize=1)
    i=lambda x:' '.join('%4.0f'%v for v in x)
    print('settle at .4 .8 1.2 1.6 2.4 4 | slow press 0-5%/5s: max Nm/0.1s, max rpm/s, lowest, rpm at 1.3%, at 2.5% | 12 Nm load at 0 .4 .8 1.2 2.4: lowest | 1st gear: 0/.4/.8/1.2/2%@15Nm 4@25 8@40: lowest')
    for (n,f),o in zip(J,R): print('%-30s %-6s'%(n,f),i(o['settle']),'| %.1f'%o['slow'][0],i(o['slow'][1:]),'|',i(o['load']),'|',i(o['creep']))
