"""Should the tip-in ramps (m_tipin_z1/z2/z3_man) change with rpm or gear? The same press from engine braking at every rpm and gear, and the recorded pickups.

    python shape.py            # run it like lab6.py; the shapes are in C (passes at 800 / 992 / 1216 / 1504 / 2016 / 2400 / 3008 / 4000 rpm)
Keys for one gear column: z2c / z3c = passes in no gear / 1st / 2nd / 3rd / 4th / 5th, all rpm.
"""
from lab6 import *
def col(a): return lambda b,v:[wr(b,a+8*r,[int(v[0])]*3+[int(x) for x in v[1:]]) for r in range(8)]
KEYS.update(z2c=col(0x7794A),z3c=col(0x77A4A))
C={'v6 (flat but for 800 rpm)':'v6',
   'z3 quicker with rpm':'v6+z3=30/60/60/60/50/40/30/24',
   'z2+z3 quicker with rpm':'v6+z2=30/30/30/30/25/20/15/12,z3=30/60/60/60/50/40/30/24',
   'z3 slower with rpm':'v6+z3=30/40/45/50/60/70/80/90',
   'z3 smooth from 800':'v6+z3=30/40/50/60/60/60/60/60',
   'z3 gentler 1000-1500':'v6+z3=30/60/80/80/60/60/60/60',
   'z1 quicker low':'v6+z1=5/5/5/6/8/9/9/9',
   'z1 slower':'v6+z1=15',
   'by gear: 1st slow, 5th quick':'v6+z2c=30/30/30/24/18/14,z3c=60/80/60/45/35/30',
   'by gear: 1st quick':'v6+z2c=30/18/30/30/30/30,z3c=60/30/60/60/60/60'}
RPM=(900,1100,1350,1650,2000,2500,3200); PED=(12,25,50)
def press(a):
    n,g,r0,p,l=a; m=365; ped=np.zeros(m); ped[PRE:]=np.minimum(p,(np.arange(m-PRE)+1)*p/15)
    c=dict(gear=g,rpm=np.full(m,float(r0)),v=np.full(m,r0*W*per_rad(g)*3.6),ped=ped); O,_,l2=tip(c,n,l); t=tipm(O); q=O[:,2]; e=q[120:150].mean(); s=q[:3].mean(); k=np.argmax(q>s+.5*(e-s))
    return t['dip'],k*10,q[30:60].mean(),t['jerk'],l2
if __name__=='__main__':
    J=[(n,g,r,p,l) for n in C.values() for g in (1,2,3,4) for r in RPM for p in PED for l in LINES if not (g==4 and r<1100)]
    T=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='tip' and c['F']['soft'][1]<60]
    B=[(100,200,780),(100,300,1500),(100,300,2200)]
    with Pool(8) as p: R=np.array(p.map(press,J,chunksize=4)); Q=p.map(one,[(c,n,l) for n in C.values() for c in T for l in LINES],chunksize=8); Z=p.map(blip,[(n,*b) for n in C.values() for b in B],chunksize=1)
    Q=np.array([(q['dip'],q['t']) for q in Q]).reshape(len(C),len(T),2,2).mean(2); lo=np.array([c['start']<0 for c in T]); Z=np.array(Z).reshape(len(C),-1)
    print('recorded pickups from below zero: sag median / worst fifth, ms until it pulls | same presses: sag by rpm, ms to half the pull by rpm (spread), by gear | blip 0.2 s idle, 0.3 s 1500, 2200'); print(' '*31,'rpm',RPM)
    for i,(k,n) in enumerate(C.items()):
        m=[j[0]==n for j in J]; r=R[m]; j=[x for x in J if x[0]==n]; f=lambda c,key,vals:[np.mean([y[c] for x,y in zip(j,r) if x[key]==v]) for v in vals]
        d=Q[i][lo]; half=f(1,2,RPM); print('%-30s %.2f / %.2f, %3.0f | sag'%(k,np.median(d[:,0]),np.percentile(d[:,0],80),np.median(d[:,1])),' '.join('%.2f'%x for x in f(0,2,RPM)),'| half',' '.join('%3.0f'%x for x in half),'(%.0f)'%np.ptp(half),'| gears sag',' '.join('%.2f'%x for x in f(0,1,(1,2,3,4))),'half',' '.join('%3.0f'%x for x in f(1,1,(1,2,3,4))),'| blip',' '.join('%+.0f'%x for x in Z[i]),'| L2 %d'%r[:,4].max())
