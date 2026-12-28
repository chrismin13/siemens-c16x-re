"""What the A/C compressor does to the pedal, presses, starts, lift-offs and coasting. Real firmware, compressor switched in its RAM.

    python aircon.py v7 v7+ag=160 v7+ag=128        # run it like lab6.py; needs cases6.pk
ag = weight of the A/C + fan + alternator load in the pedal range (0x701AF, stock 255); am = factor on the A/C part of the least running torque (0x7E1EC).
A/C pressure is raw 0xC74D: 0 = off, 45 = the cool day of 2026-12-24 (estimated), 90 = warm, 150 = top of the torque map.
"""
import lab6
from lab6 import *
KEYS['ag']=lambda b,v:wr(b,0x701AF,[int(v[0])])
KEYS['am']=lambda b,v:wr(b,0x7E1EC,[round(x*v[0]) for x in struct.unpack_from('<72H',b,0xE1EC)],'H')
def ac(e,p):
    c=e.c; on=p>0; c.bit('FD2A',5,on); c.bit('FD9A',0,on); c.b[0xC741]=int(on); c.b[0xC74D]=p if on else 24
_K={}
def loop(name,car,line):
    n,_,p=name.partition('|'); p=int(p or 0); k=(name,car,line)
    if k not in _K:
        _K.clear(); e=DriveLoop(calibration=image(n),car=car,line=line,settle=2.5)
        for _ in range(500): ac(e,p); e.step(0)
        _K[k]=e,bytes(e.c.b),shelf(e)
    e,ram,d=_K[k]; e.c.load(0,ram); e.__dict__.update(copy.deepcopy(d)); return e
_moving=lab6.moving; lab6.loop=loop; lab6.moving=lambda n,h:_moving(n.partition('|')[0],h)
PED=(0,3,5,7,9,11,14,18,25)
def pedal(a):
    e=loop('%s|%d'%a,*LINES['soft']); c=e.c; out=[]; gap=0
    for r in (1500,2000,2500):
        q=[]
        for ped in PED:
            for k in range(300 if ped==0 else 150): e.follow(r,r/1000*14.1,ped,2); gap=max(gap,abs(c.s['E646']-c.s['E648'])/32)
            q.append(float(e.net_nm))
        out.append((np.interp(0,q,PED),q[5]))
    return out,gap,max(e.level2().values())
def coast(a):
    """foot off in 2nd from 2100 rpm: ms until the fuel is cut, torque in the cut, kick when it returns"""
    e=loop('%s|%d'%a,*LINES['soft']); w=2100*W; v=w*per_rad(2)*3.6; T=[]
    for k in range(250): e.follow(2100,v,16,2)
    e.omega=w; e.kmh=v; e.release(2,250,float(e.net_nm)); e.car=replace(e.car,road_n=120.)
    for k in range(1700):
        e.step(16-16*min(1,k/25)); T.append((float(e.net_nm),float(e.accel),e.state==5))
        if e.rpm<1020: break
    T=np.array(T,float); cut=np.where(T[:,2]>0)[0]
    return (cut[0]*10,T[cut[-1]-4,0],dbl(gf(T[:,1],1.5)[cut[-1]-4:cut[-1]+121])) if len(cut) else None
def case(x):
    c,n=x
    if c['kind']=='tip': return tipm(lab6.tip(c,n,'soft',c['F']['soft'][0])[0])
    return dict(low=lowest(lab6.start(c,n,'soft')[20:c['lock']-PRE+30,0])[0])
if __name__=='__main__':
    N=sys.argv[1:]; J=[(n,p) for p in (0,45,90,150) for n in N]; C=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='start' or c['F']['soft'][1]<60]
    with Pool(8) as p:
        A=p.map(pedal,J,chunksize=1); B=p.map(coast,J,chunksize=1)
        for j,(o,gap,l2),q in zip(J,A,B):
            R=p.map(case,[(c,'%s|%d'%j) for c in C],chunksize=8); g=lambda f,k,w=50:np.percentile([r[k] for c,r in zip(C,R) if f(c)],w); lo=lambda c:c['kind']=='tip' and c['start']<0; S=lambda c:c['kind']=='start'
            print('A/C %3d %-16s zero-torque pedal at 1500/2000/2500: %s %%, Nm at 11%%: %s | loss gap %.0f of 30 Nm, L2 %d | coast: %s | presses from below 0: dip %.2f/%.2f, %.0f ms | starts lowest %.0f/%.0f'%(j[1],j[0],'/'.join('%.1f'%z for z,_ in o),'/'.join('%.0f'%z for _,z in o),gap,l2,
                'cut after %.0f ms, %.0f Nm, kick %.2f'%q if q else 'NO FUEL CUT',g(lo,'dip'),g(lo,'dip',80),g(lo,'t'),g(S,'low'),g(S,'low',20)),flush=True)
