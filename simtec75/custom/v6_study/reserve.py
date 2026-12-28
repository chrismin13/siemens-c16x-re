"""What the two air reserves do, with candidates from lab6.py: idle with the foot off (m_idle_reserve) and setting off (m_tq_standstill_addon).

    python reserve.py v6 v6+ir=0 v6+sr=0 v6+ir=0,sr=0      # run it like lab6.py; ir / sr = idle / setting-off reserve times n
"""
import sys,os
from lab6 import *
sys.path.insert(0,os.environ['EHU']+'/ecu/simtec75/program')
from tools.simtec_emu.engineloop import EngineLoop,LIVELY
import simulate_idle as si
WAIT=(0,20,40,80,150)                    # 10 ms between pressing the pedal and the clutch starting to bite
GAS=(8,12,16,20)
def bite(e,p,wait,nm=45,up=30):
    """From idle: press to p %, then let the clutch in to nm within up*10 ms. Lowest rpm from the bite on."""
    si.run(e,200,0); r=si.run(e,wait,p); e.gear=1
    return min(x for i in range(150) for x in ((setattr(e,'clutch_nm',nm*min(1,(i+1)/up)),si.run(e,1,p))[1]))
def job(a):
    n,f=a; mk=lambda:EngineLoop(calibration=image(n),car=Car(cam=f,**LIVELY))
    o=dict(off=[min(si.load_step(mk(),0,x)) for x in (6,12,18)],crawl=[min(si.creep(mk(),0,1,q)) for q in (10,15,20)],bite=[[bite(mk(),p,w) for w in WAIT] for p in GAS])
    e=mk(); r=si.run(e,1500,0)[500:]; o['idle']=np.std(r); o['mg']=e.c.s['D6DE']/47.18592 if 'D6DE' in getattr(e.c,'names',{'D6DE':1}) else 0
    o['swing']=[]
    for p in (3,4.3,5.5,7.5):
        e=mk(); r=si.run(e,2500,p)[1500:]; o['swing'].append(np.ptp(r))
    return o
if __name__=='__main__':
    N=sys.argv[1:]; J=[(n,f) for n in N for f in ('petrol','LPG')]
    with Pool(8) as p: R=p.map(job,J,chunksize=1)
    for (n,f),o in zip(J,R):
        print('%-16s %-6s foot off, load 6/12/18 Nm: lowest'%(n,f),*('%.0f'%x for x in o['off']),'| foot off, clutch in to 10/15/20 Nm:',*('%.0f'%x for x in o['crawl']),'| idle ±%.1f rpm, %.0f mg'%(o['idle'],o['mg']),'| still foot 3/4.3/5.5/7.5 %: swing',*('%.0f'%x for x in o['swing']))
    print('\nlowest rpm when the clutch bites 0 / 0.2 / 0.4 / 0.8 / 1.5 s after the press')
    for (n,f),o in zip(J,R): print('%-16s %-6s'%(n,f),' | '.join('%d%%: '%p+' '.join('%.0f'%x for x in b) for p,b in zip(GAS,o['bite'])))
