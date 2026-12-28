"""Slowing down in gear on a light, steady foot, through the speeds where the air reserve comes in: does the car bump? Real firmware (GearLoop).

    python slowing.py stock v6 v7 v7+hand=1311        # run it like lab6.py; hand = spark hand-over 0x70594
The brake is on, foot at 2 to 12 %, from 20 km/h down to 6 (1st from 15). Bump: largest rise of the engine's torque and of the pull within 0.5 s.
Then the same foot while pulling away again through 13 km/h, where the reserve goes.
"""
from lab6 import *
from tools.simtec_emu.driveloop import GearLoop
def run(a):
    n,line,g,p,sp=a; car,ln=LINES[line]; r=per_rad(g); w=lambda v:v/3.6/r/W; e=GearLoop(calibration=image(n),car=car,line=ln,settle=2.5); e.switch=False
    if sp: e.sport=True
    v0=15 if g==1 else 20; v1=6 if g==1 else 8
    for k in range(400): v=8+(v0-8)*min(1,k/300); e.follow(w(v),v,max(p,6) if k<300 else p,g)
    e.engaged(g,w(v0),v0); o=[]; v=v0
    for k in range(600):                                                       # 1 m/s2 slower, then level at the low speed
        v=max(v1,v-.036) if k>100 else v; e.follow(w(v),v,p,g); o.append((v,e.net_nm,e.c.s['E58A']/32,e.c['E4C4']))
    o=np.array(o); t=gf(o[:,1],3); q=gf(o[:,2],3); x=t-q; f=lambda y:max(y[150:]-y[100:-50])
    return f(t),f(q),f(x),o[-1,3]
if __name__=='__main__':
    N=sys.argv[1:]; J=[(n,'soft',g,p,0) for n in N for g in (1,2) for p in (2,4,6,8,12)]
    with Pool(8) as p: R=p.map(run,J,chunksize=2)
    print('largest rise within 0.5 s, Nm: real torque (of which not asked for by the pedal map)')
    for n in N: print('%-20s'%n[-20:],' | '.join('%s: '%('1st' if g==1 else '2nd')+' '.join('%g%% %.1f (%.1f)'%(j[3],r[0],r[2]) for j,r in zip(J,R) if j[0]==n and j[2]==g) for g in (1,2)))
