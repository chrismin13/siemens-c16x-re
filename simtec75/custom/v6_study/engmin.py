"""What does c_engaged_min_kmh (`0x7044A`, below it the ECU always assumes "no gear") change? Key em=km/h, real gear detection (GearLoop).

    python engmin.py v6 v6+em=6 v6+em=8          # run it like lab6.py
Lines per version:
  starts     the 164 recorded starts: push (mean m/s2 over the first second after the clutch has closed) and request behind the foot
  creep      1st gear, foot off: slowing onto v km/h (or rolling at idle, 5.6 km/h), then a 0.2 s press to 10/20/30 %: sag (one-two) and time to pull
  neutral    standing, clutch released, foot off then a 2.7 % foot: swing of the revs
"""
from gearseen import *
import gearseen
def start(a):
    c,name,sw=a; e=gl(name,*LINES['soft']); q=c['q']; e.c['E4C4']=moving(name,c['hist']); O=[]
    for k in range(PRE-20): e.switch=sw[k]; e.follow(c['rpm'][k],c['v'][k],c['ped'][k],1,down=True)
    e.release(1,0.,0.); e.car=replace(e.car,road_n=c['F']); e.omega=c['rpm'][PRE-20]*W; L=c['lock']
    for k in range(PRE-20,len(c['ped'])):
        e.clutch_nm=250. if k>L else float(q[k]); e.locked=e.locked and k>L-1 or e.locked; e.switch=sw[k]; e.step(c['ped'][k]); O.append((e.accel,(e.c.s['E4E6']-e.c.s['E58A'])/32,e.c.b[0xCBC5]==0,e.kmh))
    O=np.array(O)[L-PRE+20:][:100]; return O[:,0].mean(),O[:,1].mean(),O[:,2].mean(),np.ptp(gf(O[:,0],1.5)[20:]) if len(O)>40 else np.nan
def creep(a):
    n,line,v,p=a; car,ln=LINES[line]; e=gl(n,car,ln); r=per_rad(1); w=lambda v:v/3.6/r/W; e.switch=False
    if v:                                      # slowing down at 1.2 m/s2, foot off
        x=[v+1.2*3.6*.01*k for k in range(250,0,-1)]
        for k in range(400): u=7+(x[0]-7)*min(1,k/300); e.follow(w(u),u,8 if k<330 else 0,1)       # drive up to it: a jump of the revs latches the fuel cut
        e.engaged(1,w(x[0]),x[0])
        for u in x: e.follow(w(u),u,0,1)
        dw=-1.2/r; sh=e.net_nm-car.inertia*dw; F=float(np.clip(sh/r-car.mass*r*dw,-1500,3500)); e.omega=w(v)*W; e.kmh=v; e.release(1,250.,sh); e.car=replace(car,road_n=F)
    else:
        F=170.
        for _ in range(150): e.follow(1000,1000*W*r*3.6,0,1)
        e.engaged(1,1000,1000*W*r*3.6); e.omega=1000*W; e.kmh=e.omega*r*3.6; e.release(1,250.,0.); e.car=replace(car,road_n=F)
        for _ in range(700): e.step(0)
    O=[]
    for k in range(200): e.step(p*min(1,max(0,k-14)/20)); O.append((e.rpm,e.accel-F/car.mass,e.net_nm,0,0,e.c.b[0xCBC5]==0,e.kmh))
    assert not e.c.b[0xC92F],a
    O=np.array(O); m=tipm(O); return m['dip'],m['t'],m['jerk'],O[15:75,5].mean(),O[0,6],O[115,6]-O[15,6]
def neutral(n):
    e=gl(n,Car(),Line()); e.switch=False; o=[]; e.free=True; e.gear=0
    for k in range(3000): e.kmh=0; e.step(0 if k<1000 else 2.7); o.append((e.rpm,e.c.bit('FD40',13)))
    o=np.array(o); return np.ptp(o[500:1000,0]),np.ptp(o[2000:,0]),o[:,1].mean()
if __name__=='__main__':
    N=sys.argv[1:]; S=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='start']; ses={}; J=[]
    for c in S: s=ses.get(c['n']) or ses.setdefault(c['n'],load(c['n'])); i=np.searchsorted(s.t,c['t']); J.append([bool(x) for x in (np.nan_to_num(s.cl[i-PRE:i-PRE+len(c['ped'])],nan=1)>0)])
    G1=[(l,v,p) for l in LINES for v in (0,4,6,8,10,14,18) for p in (10,20,30)]
    with Pool(8) as p:
        A=np.array(p.map(start,[(c,n,w) for n in N for c,w in zip(S,J)],chunksize=8)).reshape(len(N),-1,4); C=np.array(p.map(creep,[(n,)+g for n in N for g in G1],chunksize=4)).reshape(len(N),2,7,3,6).mean(1); Z=p.map(neutral,N)
    for i,n in enumerate(N):
        d=A[i,:,0]-A[0,:,0]; print('\n'+n[-60:]); print('  starts: push first second med %.2f m/s2 (against the first version: med %+.2f, 10..90%% %+.2f..%+.2f), behind the foot %.1f Nm, no gear %.0f%%, push varies %.2f'%(np.nanmedian(A[i,:,0]),np.nanmedian(d),*np.nanpercentile(d,[10,90]),np.nanmedian(A[i,:,1]),100*np.nanmean(A[i,:,2]),np.nanmedian(A[i,:,3])))
        for q,v in enumerate((0,4,6,8,10,14,18)): print('  creep %-9s'%('at idle' if not v else '%d km/h'%v),' | '.join('%d%%: sag %.2f pull %4.0f ms jerk %4.1f no gear %3.0f%% gain %.1f km/h'%(p,*(C[i,q,j,:3]),100*C[i,q,j,3],C[i,q,j,5]) for j,p in enumerate((10,20,30))))
        print('  neutral: idle swing %.0f, 2.7%% foot swing %.0f, "in gear" %.0f%%'%(Z[i][0],Z[i][1],100*Z[i][2]))
