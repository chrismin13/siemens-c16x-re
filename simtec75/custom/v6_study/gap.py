"""m_tip_gap_factor: how fast the last few Nm towards the request are closed, when pressing (right half) and lifting off (left half). What if it were flat?

    python gap.py            # run it like lab6.py
"""
from lab6 import *
C={'v6':'v6','flat 1.0':'v6+gf=255','flat 0.63':'v6+gf=160','flat 0.31':'v6+gf=80','pressing side 1.0':'v6+gf=255/255/224/160/112/80/255/255/255/255/255/255','lifting side 1.0':'v6+gf=255/255/255/255/255/255/80/112/160/224/255/255','stock curve':'v6+gf=156/87/87/47/27/26/15/15/34/64/128/255'}
def lift(a):
    """steady at p %, then the foot comes off within 0.1 s: hardest change of the pull, swing back after it, ms until 90 % of the torque is gone"""
    n,g,r0,p,l=a; car,ln=LINES[l]; e=loop(n,car,ln); r=per_rad(g); w=r0*W
    for _ in range(250): e.follow(r0,w*r*3.6,p,g)
    q=e.net_nm; e.omega=w; e.kmh=w*r*3.6; e.release(g,250,q); e.car=replace(car,road_n=q/r); O=[]
    for k in range(200): e.step(p*max(0,1-(k-20)/10) if k>=20 else p); O.append((e.accel,e.net_nm,e.c.s['E58A']/32))
    O=np.array(O); x=gf(O[:,0],1.5); t=O[:,2]; end=t[100:120].mean(); return max((x[k]-x[k+5])/.05 for k in range(20,100)),dbl(-x[20:150]),next((k*10-200 for k in range(20,200) if t[k]-end<.1*(t[19]-end)),1800)
def light(a):
    """a small extra press while already pulling: ms until 90 % of the extra torque is requested"""
    n,g,r0,p,dp=a; e=loop(n,Car(),Line()); w=r0*W; r=per_rad(g); T=[]
    for k in range(250): e.follow(r0,w*r*3.6,p,g)
    for k in range(150): e.follow(r0,w*r*3.6,p+dp,g); T.append((e.c.s['E58A']/32,e.c.s['E4E6']/32))
    T=np.array(T); s=T[0,0]; f=T[-1,1]; return next((k*10 for k in range(150) if T[k,0]-s>.9*(f-s)),1500),f-s
if __name__=='__main__':
    N=list(C.values()); T=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='tip' and c['F']['soft'][1]<60]; lo=np.array([c['start']<0 for c in T])
    L=[(n,g,r,p,l) for n in N for g in (1,2,3) for r in (1200,1700,2400) for p in (8,15,25) for l in LINES]; M=[(n,2,r,p,d) for n in N for r in (1200,1700,2400) for p in (8,13) for d in (1.2,2.4,5)]
    with Pool(8) as p: Q=p.map(one,[(c,n,l) for n in N for c in T for l in LINES],chunksize=8); X=np.array(p.map(lift,L,chunksize=4)).reshape(len(N),-1,3); Y=np.array(p.map(light,M,chunksize=2)).reshape(len(N),3,2,3,2)
    Q=np.array([(q['dip'],q['jerk'],q['t']) for q in Q]).reshape(len(N),len(T),2,3).mean(2)
    print('pickups from below zero: sag med / worst fifth, jerk, ms until pull | already on the gas: sag, jerk | lift-off: hardest change, swing back med / worst, ms | extra press +1.2 / 2.4 / 5 %: ms to 90 %')
    for i,k in enumerate(C):
        a,b=Q[i][lo],Q[i][~lo]; x=X[i]; print('%-18s %.2f / %.2f, %.1f, %3.0f | %.2f / %.2f, %.1f | %.1f, %.2f / %.2f, %3.0f |'%(k,np.median(a[:,0]),np.percentile(a[:,0],80),np.median(a[:,1]),np.median(a[:,2]),np.median(b[:,0]),np.percentile(b[:,0],80),np.median(b[:,1]),np.median(x[:,0]),np.median(x[:,1]),x[:,1].max(),np.median(x[:,2])),' '.join('%.0f'%v for v in Y[i][...,0].mean((0,1))))
