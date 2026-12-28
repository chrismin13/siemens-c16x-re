"""Recorded idle rolls in 2nd (foot off, clutch up) driven again with another calibration. The road is worked out from the recorded torque and revs,
so an error of the ECU's torque figure ends up in it: compare versions, not single numbers.    python road.py
"""
from idlegear import *
def seg(n,h,d):
    s=load(n); t0=time.mktime(time.strptime(time.strftime('%Y-%m-%d ',time.localtime(s.t[0]))+h,'%Y-%m-%d %H:%M:%S')); i=np.searchsorted(s.t,t0); return s,i,d*100
def replay(a):
    name,n,h,d,l=a; s,i,m=seg(n,h,d); r=per_rad(2); w=gf(s.rpm[i-200:i+m],12)*W; T=gf(s.est[i-200:i+m],12)
    M=1400*r*r+.21; F=(T-M*np.gradient(w,.01))/r
    car=Car(cam='LPG',**(LIVELY if l else {})); e=GearLoop(calibration=image(name),car=car,line=Line(),settle=2.5); e.switch=False
    for k in range(200): e.follow(s.rpm[i-200+k],w[k]*r*3.6,0,2)
    e.engaged(2,s.rpm[i],w[200]*r*3.6); e.omega=w[200]*W/W; e.kmh=w[200]*r*3.6; e.release(2,250.,float(F[200]*r)); o=[]
    for k in range(m): e.car=replace(car,road_n=float(np.clip(F[200+k],-1200,2500))); e.step(0); o.append((e.rpm,e.net_nm,e.c.s['D3B8']/32))
    return np.array(o),F[200:],s.rpm[i:i+m],s.est[i:i+m]
if __name__=='__main__':
    for S in (('2026-12-24_0229_v6','02:49:46',60),('2026-12-23_2352_v5','23:59:03',11),('2026-12-24_0229_v6','02:40:48',18)):
        J=[(v,*S,l) for v in ('v6','stock') for l in (0,1)]
        with Pool(4) as p: R=p.map(replay,J)
        o,F,rpm,est=R[0]; g=1400*9.81/100
        print(S,'road force as slope %% every 2 s:'%(),' '.join('%.1f'%((F[k:k+200].mean()-170)/g) for k in range(0,len(F),200)))
        print('  recorded rpm',' '.join('%.0f'%rpm[k:k+200].mean() for k in range(0,len(F),200)))
        for j,(o,*_) in zip(J,R): print('  %-6s %d rpm'%(j[0],j[4]),' '.join('%.0f'%o[k:k+200,0].mean() for k in range(0,len(F),200)),'| I',' '.join('%.0f'%o[k:k+200,2].mean() for k in range(0,len(F),200)))
