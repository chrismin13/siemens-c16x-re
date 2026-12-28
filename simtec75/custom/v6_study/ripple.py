"""Does the ECU feed or damp a ripple in the revs? Forces a small sine on the engine speed with the foot still and measures the torque that answers it (real firmware, GearLoop).

    python ripple.py v2 v4 v6 v7 v7+gf=...         # run it like lab6.py
Printed: Nm per 100 rpm in step with the revs. Minus = damps (pushes back), plus = feeds the ripple. 0 = does nothing.
The shake in 2nd gear under load is 3.2 Hz at any speed, 2 Hz in 1st, about 4 Hz in 3rd; the slow wandering of the revs in neutral is 0.3 to 0.5 Hz.
"""
from lab6 import *
from tools.simtec_emu.driveloop import GearLoop
def run(a):
    n,g,p,R,f,A=a; car,ln=LINES['soft']; e=GearLoop(calibration=image(n),car=car,line=ln,settle=2.5); e.switch=False
    k=per_rad(g) if g else 0; v=lambda r:r*W*k*3.6 if g else 0.
    t=np.arange(int(100*(5+max(4,round(4*f)/f))))*.01; o=[]
    for i in range(300): r=800+(R-800)*min(1,i/200); e.follow(r,v(r),p,g)
    if g: e.engaged(g,R,v(R))
    for x in t: r=R+A*np.sin(2*np.pi*f*x); e.follow(r,v(R),p,g); o.append((e.net_nm,e.c.s['E4EA']/32))
    o=np.array(o)[500:]; t=t[500:]; z=np.exp(-2j*np.pi*f*t); s=2*(z@(o-o.mean(0)))/len(t)*1j/A*100
    return s[0],s[1]
if __name__=='__main__':
    N=sys.argv[1:]; C=[(2,14,1300,3.2,15),(2,17,1450,3.2,15),(2,17,1550,3.2,15),(2,23,1700,3.2,15),(2,30,2100,3.2,15),(1,12,1500,1.8,15),(3,15,1500,4,15),(3,15,1900,4,15),(0,.4,1000,.4,40),(0,4.3,1350,.4,40),(0,7.1,1490,.4,40),(0,4.3,1350,.8,40),(0,.4,1000,.8,40)]
    with Pool(8) as P: R=P.map(run,[(n,)+c for c in C for n in N],chunksize=1)
    print('gear pedal rpm Hz'.ljust(24),' | '.join(n[-22:].rjust(22) for n in N),'  real torque (request); in step with the revs')
    for i,c in enumerate(C): print(('%s %4.1f%% %d %.1f'%(c[0] or 'N',*c[1:4])).ljust(24),' | '.join(('%+.2f (%+.2f)'%(x[0].real,x[1].real)).rjust(22) for x in R[i*len(N):(i+1)*len(N)]))
