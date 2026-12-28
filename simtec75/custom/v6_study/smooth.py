"""How hard is it to be smooth with the A/C on? The driver first finds the pedal for the same pull, then moves the foot by the same amount.

    python smooth.py v7 v7+ag=160            # A/C off / cool day / warm (raw pressure 0 / 45 / 90)
hold: pedal for that pull. Nm per %: steepness there. wobble: swing of torque and pull with the foot moving +-2 % at 0.5 Hz.
lift: foot off for 1.2 s and back to the same pedal in 0.25 s: largest pull lost and regained on the way back up, largest rise of pull in 0.1 s.
"""
from aircon import *
import aircon
def hold(e,rpm,g,nm):
    v=rpm*W*per_rad(g)*3.6; lo,hi=0.,40.
    for _ in range(9):
        m=(lo+hi)/2
        for k in range(110): e.follow(rpm,v,m,g)
        lo,hi=(m,hi) if e.net_nm<nm else (lo,m)
    return (lo+hi)/2
def run(a):
    n,p,rpm,g,nm=a; r=per_rad(g); name='%s|%d'%(n,p); e=aircon.loop(name,*LINES['loose']); h=hold(e,rpm,g,nm); v=rpm*W*r*3.6; s=[]
    for d in (-1.5,1.5):
        for k in range(150): e.follow(rpm,v,h+d,g)
        s.append(float(e.net_nm))
    def free():
        e=aircon.loop(name,*LINES['loose'])
        for k in range(250): e.follow(rpm,v,h,g)
        e.omega=rpm*W; e.kmh=v; e.release(g,250,float(e.net_nm)); e.car=replace(e.car,road_n=nm/r); return e
    e=free(); O=[]
    for k in range(800): e.step(max(0,h+2*np.sin(2*np.pi*.5*k/100))); O.append((float(e.net_nm),float(e.accel)))
    O=np.array(O)[200:]; w=np.ptp(O[:,0]),np.ptp(O[:,1])
    e=free(); O=[]
    for k in range(500): f=0 if 50<=k<170 else h*min(1,(k-170)/25) if k>=170 else h; e.step(max(0,f)); O.append((float(e.accel),e.state==5))
    O=np.array(O,float); x=gf(O[:,0],1.5); b=x[168:330]; l=x[50:172]
    return h,(s[1]-s[0])/3,*w,dbl(b),max(b[i+10]-b[i] for i in range(len(b)-10)),max(l[i]-l[i+10] for i in range(len(l)-10)),O[:172,1].any()
if __name__=='__main__':
    N=sys.argv[1:]; P=[(r,g,nm) for g in (2,3) for r in (1400,1700,2000) for nm in (0,6,12)]; J=[(n,p,*q) for p in (0,45,90) for n in N for q in P]
    with Pool(8) as p: R=np.array(p.map(run,J,chunksize=1),float).reshape(3,len(N),len(P),-1)
    print('median over 2nd and 3rd gear, 1400/1700/2000 rpm, pull of 0, 6 and 12 Nm (n%d)'%len(P))
    for i,p in enumerate((0,45,90)):
        for j,n in enumerate(N): m=np.median(R[i,j],0); z=R[i,j][[k for k,q in enumerate(P) if q[2]==0]]; print('A/C %2d %-14s hold %4.1f %% | %.1f Nm per %% (at zero torque %.1f) | wobble %.0f Nm, %.2f m/s2 | back on the gas: shake %.2f, worst %.2f, step %.2f | lift step %.2f | fuel cut in %.0f%%'%(p,n,m[0],m[1],np.median(z[:,1]),m[2],m[3],m[4],R[i,j][:,4].max(),m[5],m[6],100*R[i,j][:,7].mean()))
