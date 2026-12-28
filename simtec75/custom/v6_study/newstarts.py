"""The first-gear starts of one drive through several versions, each with the recorded foot and clutch, next to what the car did.

    python load.py 2026-12-24_1532_v7 && python newstarts.py 2026-12-24_1532_v7 stock v2 v4 v6 v7
"""
import lab6
from lab6 import *
if __name__=='__main__':
    n,V=sys.argv[1],sys.argv[2:]; lab6.D=[n]; C=starts()
    with Pool(8) as p: C=[c for _,c,_ in p.map(prep,list(enumerate(C)),chunksize=1) if c and c['lock']>PRE+20]; R=p.map(one,[(c,v,'soft') for c in C for v in V],chunksize=2)
    L=np.array([r['low'] for r in R]).reshape(len(C),-1); K=np.array([r['peak'] for r in R]).reshape(len(C),-1)
    print('time      km/h pedal med/max  recorded lowest | simulated',V)
    rec=np.array([lowest(c['rpm'][PRE:c['lock']+30])[0] for c in C])
    for c,l,q in zip(C,L,rec): print(clk(c['t']),'%4.0f  %5.0f/%3.0f %8.0f        |'%(c['kmh0'],np.median(c['ped'][PRE:c['lock']]),c['ped'][PRE:c['lock']].max(),q),' '.join('%5.0f'%x for x in l))
    m=np.array([c['kmh0']>1.5 for c in C])
    for k,w in (('standing',~m),('rolling',m)): print(k,w.sum(),'recorded median %.0f, below 700: %d |'%(np.median(rec[w]),(rec[w]<700).sum()),' '.join('%s %.0f/%d'%(v,np.median(L[w,j]),(L[w,j]<700).sum()) for j,v in enumerate(V)))
