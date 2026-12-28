"""V6 workbench: recorded pickups and first-gear starts through any candidate calibration, with the real firmware, a simulated intake and an elastic
driveline (tools/simtec_emu/driveloop.py) in one closed loop. The foot and the clutch are the recorded ones.

    python lab6.py cases                    # cut the cases once (cases6.pk)
    python lab6.py v2 v4 v5 "v4+z2=30,z3=48"      # compare; keys: see KEYS
"""
import copy,hashlib,struct,sys
from c import *
from g2 import gear,G
from scipy.ndimage import gaussian_filter1d as gf
from dataclasses import replace
from multiprocessing import Pool
sys.path.insert(0,os.environ['EHU'])
from tools.calsim.engine import image_path
sys.path.insert(0,os.environ['EHU']+'/ecu/simtec75/custom')
from tools.simtec_emu.driveloop import DriveLoop,Line,per_rad
from tools.simtec_emu.engineloop import Car
W=2*np.pi/60; PRE=200
LINES={'soft':(Car(inertia=.22),Line(3.0,.06,.5)),'loose':(Car(inertia=.30),Line(3.0,.06,.9))}
def wr(b,a,v,f='B'): struct.pack_into('<%d%s'%(len(v),f),b,a-0x70000,*v)
def nm(x): return 0x8000+round(x*32)
def ramp(a): return lambda b,v:wr(b,a,[n for row in (v if len(v)==8 else [v[0]]*8) for n in [int(row)]*8])
RES=(736,960,1216,1504,2016)
def reserve(b,v):                       # flat n Nm below 36 Nm requested from 1216 to 2016 rpm (axis point 10 -> 36 Nm)
    wr(b,0x74806,[36*32],'H'); [wr(b,a+2*p,[nm(v[0])],'H') for a in (0x7DC12,0x7DC22,0x7DC32) for p in (0,1)]
def pfr(b,v):                           # quicker ramps from 2000 rpm up only: zones 1+2 at 30 / 60 % pedal, zone 3 at 30 / 60 % pedal (axes 0/14/30/60 % x 800/2016/3008/4000 rpm)
    for a,(p,q) in ((0x75D30,v[:2]),(0x75D40,v[:2]),(0x75D50,v[2:4])): wr(b,a,[255]*5+[int(v[4]) if len(v)>4 else 255]*3+[255]+[int(p)]*3+[255]+[int(q)]*3)
def g0(b,v):                             # zones 1 / 2 / 3 Normal only while the ECU sees no gear (columns 0-2: clutch pressed, neutral)
    for a,n in zip((0x7784A,0x7794A,0x77A4A),v): [wr(b,a+8*r,[int(n)]*3) for r in range(8)]
def f1(b,v):                             # first pedal step (0.4 % column) of all four pedal maps at 400 / 600 / 800 / 1000 / 1200 rpm, % of the torque range
    for a in (0x7AD00,0x7B300,0x7BB00,0x7C200): [wr(b,a+2*(16*r+1),[round(x*655.35)],'H') for r,x in enumerate(v,1)]
def ir(b,v):                             # idle reserve m_idle_reserve (foot off only) times v
    wr(b,0x7DB62,[round(x*v[0]) for x in struct.unpack_from('<64H',b,0xDB62)],'H')
def ie(b,v):                             # m_idle_i_eng, Nm/s at 500 / 200 / 100 / 50 / 20 / 10 rpm above the target, then 10 / 20 / 50 / 100 / 200 / 500 below
    for i,x in enumerate(v): wr(b,0x7DC92+2*i,[0x8000+round(x*8192/50)],'H')
KEYS={'em':lambda b,v:wr(b,0x7044A,[int(v[0])]),'gf':lambda b,v:wr(b,0x7603E,[int(x) for x in (v if len(v)==12 else v*12)]),'ie':ie,'ir':ir,'sr':lambda b,v:wr(b,0x701AA,[round(128*v[0])]),'f1':f1,'g0':g0,'pfr':pfr,'z1':ramp(0x7784A),'z2':ramp(0x7794A),'z3':ramp(0x77A4A),
  'lo':lambda b,v:wr(b,0x7DF6A,[nm(x) for x in (v if len(v)==8 else v*8)],'H'),'hi':lambda b,v:wr(b,0x7DF7A,[nm(x) for x in (v if len(v)==8 else v*8)],'H'),
  'pf12':lambda b,v:[wr(b,a,[int(x) for x in v for _ in range(4)]) for a in (0x75D30,0x75D40)],'pf3':lambda b,v:wr(b,0x75D50,[int(x) for x in v for _ in range(4)]),
  'filt':lambda b,v:(wr(b,0x7012B,[int(v[0])]),wr(b,0x73A23,[int(v[0])])),'direct':lambda b,v:[wr(b,a,[round(v[0]*8192)],'H') for a in (0x70696,0x73A68)],
  'aj':lambda b,v:(wr(b,0x7E546,[-int(v[0])]*8,'h'),wr(b,0x7E566,[int(v[0])]*8,'h')),
  'ajf':lambda b,v:wr(b,0x7AC1C,[round(32768+16384*x) for x in v],'H'),
  'ajg':lambda b,v:wr(b,0x701AC,[int(v[0])]*3),
  'res':reserve,'kmh':lambda b,v:wr(b,0x7045D,[int(v[1]),int(v[0])]),'fade':lambda b,v:wr(b,0x705A8,[int(v[0]),int(v[1])],'H'),
  'hand':lambda b,v:wr(b,0x70594,[int(v[0])],'H'),'cancel':lambda b,v:wr(b,0x709F0,[int(v[0])],'b')}
def gov2(b,v): gov(b,v[2:],[0,v[0],v[1],1,1,.85,.5,.12,0])      # weights at 2.4 and 5.1 % pedal first
def gov(b,v,W0=[0,.3,.8,1,1,.85,.5,.12,0]):                           # steeper light-pedal request at low rpm: extra % of the torque range at 800 (and below) / 1000 / 1200 rpm, all four pedal maps
    import build as B
    prog=B.STOCK_PROG.read_bytes(); l2=B.sv.extract_l2_pedal_map(bytes(b)); add={0:v[0],400:v[0],600:v[0],800:v[0],1000:v[1],1200:v[2]}
    add.update(zip((1600,2000,2400,2800),v[3:]))
    for d,_ in B.MANUAL_PEDAL_DESCS:
        da,rx,px=B.read_pedal_desc(prog,bytes(b),d); n=len(px)
        for i,r in enumerate(rx):
            if not add.get(r): continue
            z=[x*100/65535 for x in struct.unpack_from('<%dH'%n,b,da-0x70000+2*i*n)]
            for j,q in enumerate(px):
                q=q/2.55; w=np.interp(q,[.4,2.4,5.1,7.5,12.5,14.9,20,30.2,40],W0); c=B.interp2d(l2['rpm'],l2['ped_pct'],l2['z'],max(r,400),q)
                if w: z[j]=max(z[j],min(z[j]+w*add[r],c*.9)) if add[r]>0 else max(z[j-1],z[j]+w*add[r])
            z=np.maximum.accumulate(z); wr(b,da+2*i*n,[int(round(x*655.35)) for x in z],'H')
EXTRA={'gov':gov,'gov2':gov2}
def image(name):
    base,_,ed=name.partition('+'); b=bytearray(image_path(base).read_bytes())
    for e in filter(None,ed.split(',')):
        k,_,v=e.partition('=')
        if k in EXTRA: EXTRA[k](b,[float(x) for x in v.split('/')])
        else: KEYS[k](b,[float(x) for x in v.split('/')])
    return bytes(b)
def ver(n): return n.split('_')[2].split('-')[0]
# ---- cases -----------------------------------------------------------------------------------------------------------------------------------
def pickups():
    E=pickle.load(open('tau.pk','rb')); out=[]; rng=np.random.default_rng(1); C={}
    def add(s,i,g,l=''):
        sl=slice(i-PRE-15,i+165)
        if i-PRE-15<0 or i+165>len(s.t) or s.gap[sl].any() or (s.cl[i-40:i+165]==1).any() or (s.br[i-15:i+165]==1).any(): return False
        r=per_rad(g); out.append(dict(kind='tip',n=s.n,t=s.t[i],label=l,gear=g,rpm=gf(s.rpm[sl],1),v=s.v[sl],ped=s.pedal[sl],est=s.est[sl],req=s.req[sl],start=s.est[i-8:i+1].mean())); return True
    pool={}
    for e in E:
        v=ver(e['n'])
        if v=='stock' or not 1<=e['gear']<=3 or e['emax']<25 or e['rpm']<750: continue
        pool.setdefault((e['gear'],e['est0']<-3,e['rpm']<1700),[]).append(e)
    for k,L in pool.items():
        n0=0
        for j in rng.permutation(len(L)):
            e=L[j]; n=e['n']; C.setdefault(n,None) or C.__setitem__(n,load(n))
            n0+=add(C[n],e['i'],e['gear'])
            if n0>=(6 if k[0]==2 else 3): break
        print(k,len(L),n0)
    from labelled import EV,T,n as N
    s=C.get(N) or load(N)
    for h,l,w in EV:
        i=np.searchsorted(s.t,T(h)); j=i
        while s.pedal[i+3]<=s.pedal[i]+1 and i<j+60: i+=1
        add(s,i,2,{'bad0':'o'}.get(l,l[0])+' '+w[:18])
    return out
def starts():
    out=[]
    for n in D:
        if ver(n)=='stock': continue
        s=load(n); g=gear(s); N=len(s.t); i=300; cl=np.nan_to_num(s.cl,nan=1)>0; c=0
        while i<N-600:
            if cl[i] and s.pedal[i]>1.5 and s.pedal[i-1]<=1.5 and s.v[i]<7 and cl[i-20:i+30].all():
                w=slice(i,i+500); rel=np.where(~cl[w])[0]
                if len(rel) and s.v[i+min(rel[0]+120,480)]>7 and not s.gap[i-30:i+rel[0]+150].any():
                    e=i+rel[0]; q=[k for k in range(i,min(e+200,N-1)) if s.v[k]>3 and abs(s.rpm[k]/max(s.v[k],1)-1000/G[0])<.08*1000/G[0]]
                    q=next((k for k in q if (abs(s.rpm[k:k+15]/np.maximum(s.v[k:k+15],1)-1000/G[0])<.12*1000/G[0]).all()),None)
                    if q and q-i<480:
                        hi=min(q+100,N); sl=slice(i-PRE,hi); out.append(dict(kind='start',n=n,t=s.t[i],gear=1,lock=q-i+PRE,rpm=gf(s.rpm[sl],1),v=gf(s.v[sl],8),ped=s.pedal[sl],est=s.est[sl],hist=s.v[max(0,i-PRE-3000):i-PRE],kmh0=s.v[i],br=np.nan_to_num(s.br[sl]))); c+=1
                    i=e+150; continue
            i+=1
        print(n,'starts',c)
    return out
# ---- runs ------------------------------------------------------------------------------------------------------------------------------------
_KEPT={}
def loop(name,car,line):
    """A warm idling engine. The first call per calibration and driveline settles it, later ones start from a copy of that state."""
    k=(name,car,line)
    if k not in _KEPT:
        _KEPT.clear(); e=DriveLoop(calibration=image(name),car=car,line=line,settle=2.5); _KEPT[k]=e,bytes(e.c.b),shelf(e)
    e,ram,d=_KEPT[k]; e.c.load(0,ram); e.__dict__.update(copy.deepcopy(d)); return e
def shelf(e): return {k:copy.deepcopy(v) for k,v in e.__dict__.items() if k not in ('c','m','maps')}
def tip(c,name,line,F=None):
    car,ln=LINES[line]; g=c['gear']; e=loop(name,car,ln); r=per_rad(g)
    for k in range(PRE): e.follow(c['rpm'][k],c['v'][k],c['ped'][k],g)
    w=c['rpm'][PRE-6:PRE+6].mean(); dw=np.polyfit(np.arange(50)*.01,c['rpm'][PRE-50:PRE],1)[0]*W; sh=e.net_nm-car.inertia*dw
    F0=(sh/r-car.mass*r*dw) if F is None else F; F0=float(np.clip(F0,-1500,3500))
    e.omega=w*W; e.kmh=w*W*r*3.6; e.release(g,250,sh); e.car=replace(car,road_n=F0); O=[]; w2=0
    for k in range(PRE,len(c['ped'])):
        e.step(c['ped'][k]); O.append((e.rpm,e.accel-F0/car.mass,e.net_nm,e.c.s['E5FA']/32,e.c.s['E58A']/32)); w2=max(w2,e.level2()['torque'])
    return np.array(O),F0,w2
def tipfit(c,line):
    F=None
    for _ in range(3):
        O,F0,_=tip(c,ver(c['n']),line,F); rec=c['rpm'][PRE:]; g=c['gear']; r=per_rad(g)
        F=float(np.clip(F0+(O[60:,0]-rec[60:]).mean()*W*1400*r/1.05,-1500,3500))
    O,_,_=tip(c,ver(c['n']),line,F); return F,(O[:,0]-c['rpm'][PRE:])[15:135].std()
def dbl(y):
    L=np.maximum.accumulate(y); R=np.maximum.accumulate(y[::-1])[::-1]; d=np.minimum(L,R)-y; k=d.argmax(); return d[k]
def tipm(O):
    a=gf(O[:,1],1.5); b=a[:12].mean(); return dict(dip=dbl(a[12:150]),jerk=max((a[k+5]-a[k])/.05 for k in range(10,140)),t=next((k*10-150 for k in range(10,165) if a[k]-b>.4),1650),push=(a[15:115]-b).mean(),end=(a[130:160]-b).mean(),up=O[15:,2].max())
def moving(name,hist):
    """E4C4 (0 = standing: reserve, 65535 = moving: none) after the recorded speeds before a case. The loop settles standing still, so without this every rolling start gets the full reserve."""
    b=image(name); hi,lo=b[0x45D],b[0x45E]; f=struct.unpack_from('<2H',b,0x5A8); w=0 if hist[0]<lo else 65535
    for v in hist[::2]: w=max(0,w-f[0]) if v<lo else min(65535,w+f[1]) if v>hi else w
    return w
def clutch(c,line='soft'):
    """clutch torque and road load that reproduce the recorded start with the calibration that was on the car"""
    car,ln=LINES[line]; e=loop(ver(c['n']),car,ln); T=[]
    e.c['E4C4']=moving(ver(c['n']),c['hist'])
    for k in range(len(c['ped'])): e.follow(c['rpm'][k],c['v'][k],c['ped'][k],1,down=k<c['lock']); T.append(e.net_nm)
    q=np.maximum(0,gf(np.array(T),2)-car.inertia*gf(c['rpm'],2.5,order=1)/.01*W); q[:PRE-20]=0; return q,np.array(T)
def start(c,name,line='soft'):
    car,ln=LINES[line]; e=loop(name,car,ln); r=per_rad(1); q=c['q']; e.c['E4C4']=moving(name,c['hist'])
    for k in range(PRE-20): e.follow(c['rpm'][k],c['v'][k],c['ped'][k],1,down=True)
    e.release(1,0.0,0.0); e.car=replace(car,road_n=c['F']); e.omega=c['rpm'][PRE-20]*W; O=[]
    for k in range(PRE-20,len(c['ped'])):
        e.brake_n=0.; e.clutch_nm=250. if k>c['lock'] else float(q[k]); e.locked=e.locked and k>c['lock']-1 or e.locked
        e.step(c['ped'][k]); O.append((e.rpm,e.kmh,e.net_nm,e.c.s['E58A']/32,e.accel,e.level2()['torque']))
    return np.array(O)
def steady(a):
    name,line,g,r0,ped=a; car,ln=LINES[line]; e=loop(name,car,ln); r=per_rad(g); w=r0*W
    for _ in range(250): e.follow(r0,w*r*3.6,ped,g)
    n=np.mean([(e.follow(r0,w*r*3.6,ped,g),e.net_nm)[1] for _ in range(20)]); e.omega=w; e.kmh=w*r*3.6; e.release(g,250,n); e.car=replace(car,road_n=n/r); A=[]
    for k in range(600): e.step(ped+(3 if 50<=k<90 else 0)); A.append((e.accel,e.rpm))
    A=np.array(A); a=A[:,0]; hp=lambda x:np.std(x-gf(x,40)); return hp(a[100:200]),hp(a[450:600]),np.ptp(A[450:600,1])
def steadies(names):
    J=[(n,l,g,r,p) for n in names for l in LINES for g in (1,2,3) for r in (900,1050,1250,1500) for p in (5,9,14)]
    with Pool(8) as p: R=np.array(p.map(steady,J,chunksize=1)).reshape(len(names),-1,3)
    print('steady light pedal after a 0.4 s nudge: surge m/s2 rms in the 2nd second med/worst | after 5 s med/worst | rpm range after 5 s worst')
    for n,x in zip(names,R): i=x[:,1].argmax(); print('%-46s %.3f/%.2f | %.3f/%.2f | %.0f'%(n[-46:],np.median(x[:,0]),x[:,0].max(),np.median(x[:,1]),x[:,1].max(),x[:,2].max()),J[i][1:])
def swing(a):
    from tools.simtec_emu.engineloop import EngineLoop,LIVELY,HARSH
    n,p,kmh,h,f=a; e=EngineLoop(calibration=image(n),car=Car(cam=f,**(HARSH if h else LIVELY))); t=[]
    for i in range(2200): e.kmh=kmh; e.step(p); t.append(e.rpm)
    return np.ptp(t[1200:]),np.mean(t[1200:])
def swings(names):
    P=(2,2.7,3.4,4.2,5,6); J=[(n,p,k,h,f) for n in names for k,h in ((40,0),(40,1),(0,1)) for f in ('petrol','LPG') for p in P]
    with Pool(8) as p: R=np.array(p.map(swing,J,chunksize=1)).reshape(len(names),3,2,len(P),2).max(2)
    print('revs swing with the pedal still, worst of petrol/LPG, at',P,'%: rolling 40 km/h | rolling, harsh engine | parked, harsh')
    for n,r in zip(names,R): print('%-40s'%n[-40:],' | '.join(' '.join('%4.0f'%x for x in q[:,0]) for q in r))
def touch(a):
    name,ped=a; e=loop(name,Car(),Line()); 
    for _ in range(100): e.step(0)
    R=[(e.step(ped),e.rpm)[1] for _ in range(500)]; return max(R[:150]),R[-1]
def blip(a):
    """clutch pressed: revs gained by a short press from idle or from held revs"""
    n,ped,ms,r0=a; e=loop(n,Car(inertia=.2),Line())
    for _ in range(300): e.step(0)
    p0=0
    for _ in range(600 if r0>900 else 0):
        p0=max(0,min(12,p0+(r0-e.rpm)*2e-4)); e.step(p0+max(0,(r0-e.rpm)*.004))
        if e.rpm>=r0: break
    s=e.rpm; return max((e.step(ped if k<ms//10 else 0),e.rpm)[1] for k in range(150))-s
def blips(names):
    B=[(p,m,r) for p,m in ((100,200),(100,300),(100,500),(40,300)) for r in (780,1500,2200)]
    with Pool(8) as p: R=np.array(p.map(blip,[(n,*b) for n in names for b in B],chunksize=1)).reshape(len(names),-1)
    for n,r in zip(names,R): print('%-34s'%n[-34:],' '.join('%d%%/%dms from %d: +%.0f |'%(*b,x) for b,x in zip(B,r)))
def prep(x):
    i,c=x
    try:
        if c['kind']=='tip': c['F'],c['err']={},{}; [c['F'].__setitem__(l,tipfit(c,l)) for l in LINES]
        else:
            c['q'],c['T']=clutch(c); r=per_rad(1); a=(c['v'][-1]-c['v'][PRE-20])/3.6; dt=(len(c['q'])-PRE+20)*.01
            sh=np.where(np.arange(len(c['q']))<c['lock'],c['q'],c['T'])[PRE-20:].mean()/r; c['F']=float(np.clip(sh-1400*a/dt,-1500,3500)); O=start(c,ver(c['n'])); c['sim']=O[:,0]; c['reserve']=moving(ver(c['n']),c['hist'])<33000
    except Exception as ex: return i,None,repr(ex)
    return i,c,''
SRC=b''.join(open(os.path.join(os.environ['EHU'],f),'rb').read() for f in ('tools/simtec_emu/c166.c','tools/simtec_emu/cpu.py','tools/simtec_emu/airloop.py','tools/simtec_emu/engineloop.py','tools/simtec_emu/driveloop.py',
    *('tools/simtec_emu/'+f for f in ('c166_ops.h','machine.h','translate.py','plant.c','native.py')),
    'tools/drivelog/powertrain.py','tools/drivelog/v2_model.py','tools/calsim/hold.py','ecu/simtec75/custom/v6_study/lab6.py'))
def lowest(r):
    """lowest rpm after the revs first rose by 100, and the largest fall from a peak before it"""
    f=np.maximum.accumulate(r)-r; k=next((i for i in range(len(r)) if r[i]-r[:i+1].min()>100),0); return r[k:].min(),f.max()
def one(x):
    """Finished runs are kept by calibration bytes, case and simulator source, so a version already compared costs nothing again."""
    c,name,line=x; d='runs6'; os.makedirs(d,exist_ok=True)
    f=d+'/'+hashlib.sha256(image(name)+pickle.dumps((c['n'],c['t'],line))+repr(LINES[line]).encode()+SRC).hexdigest()[:24]
    if os.path.exists(f): return pickle.load(open(f,'rb'))
    r=_one(x); pickle.dump(r,open(f,'wb')); return r
def _one(x):
    c,name,line=x
    if c['kind']=='tip': O,_,l2=tip(c,name,line,c['F'][line][0]); return dict(tipm(O),l2=l2)
    O=start(c,name,line); r=O[20:c['lock']-PRE+30,0]; return dict(peak=r.max(),low=lowest(r)[0],fall=lowest(r)[1],l2=O[:,5].max(),v1=O[-1,1])
def table(names,C,lines=('soft','loose')):
    J=[(c,n,l) for n in names for c in C for l in (lines if c['kind']=='tip' else ('soft',))]
    with Pool(8) as p: R=p.map(one,J,chunksize=8)
    out={}
    for (c,n,l),r in zip(J,R): out.setdefault(n,{}).setdefault(id(c),[]).append(r)
    med=np.median; print('%-46s %s'%('','pickups from below 0 Nm (n%d): dip med/worst fifth, jerk, ms to 0.4 m/s2, push 1 s | from above 0 (n%d) | labelled hard, zero: dip | starts (n%d): lowest med / worst fifth / <700, peak | L2'%(sum(c['kind']=='tip' and c['start']<0 for c in C),sum(c['kind']=='tip' and c['start']>=0 for c in C),sum(c['kind']=='start' for c in C))))
    for n in names:
        g=lambda f,k:np.array([med([r[k] for r in out[n][id(c)]]) if k!='l2' else max(r[k] for r in out[n][id(c)]) for c in C if f(c)])
        A=lambda c:c['kind']=='tip' and c['start']<0; B=lambda c:c['kind']=='tip' and c['start']>=0; S=lambda c:c['kind']=='start'; X=lambda c:c['kind']=='tip' and c.get('label','')[:1]=='x'
        s=''
        for f in (A,B):
            d=g(f,'dip'); s+=' %.2f/%.2f %4.1f %3.0f %.2f |'%(med(d),np.percentile(d,80),med(g(f,'jerk')),med(g(f,'t')),med(g(f,'push')))
        if any(map(X,C)): s+=' '+' '.join('%.1f'%v for v in g(X,'dip'))+' |'
        if any(map(S,C)):
            ll=g(lambda c:S(c) and np.median(c['ped'][PRE:c['lock']])<12,'low'); s+=' light %.0f/%.0f (n%d)'%(med(ll),np.percentile(ll,20),len(ll)); lo=g(S,'low'); s+=' %.0f/%.0f/%d %.0f |'%(med(lo),np.percentile(lo,20),(lo<700).sum(),med(g(S,'peak')))
        print('%-46s'%n[-46:],s,'%d'%g(lambda c:1,'l2').max())
    return out
def starts_vs(N):
    """every recorded start: which get worse than with the first version named"""
    S=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='start']
    with Pool(8) as p: R=p.map(one,[(c,n,'soft') for n in N for c in S],chunksize=8)
    L=np.array([r['low'] for r in R]).reshape(len(N),-1); ped=np.array([np.median(c['ped'][PRE:c['lock']]) for c in S]); d=L-L[0]
    for j,n in enumerate(N): print('%-34s'%n[-34:],'worse/better by 60 rpm than %s: %d/%d'%(N[0],(d[j]<-60).sum(),(d[j]>60).sum()),'| below 650 rpm: %d'%(L[j]<650).sum(),'| median change by pedal',' '.join('%d-%d%%: %+.0f (n%d)'%(a,b,np.median(d[j][m]),m.sum()) for a,b in ((0,8),(8,12),(12,20),(20,100)) for m in [(ped>=a)&(ped<b)]))
    for k in np.argsort(d[1])[:10]: c=S[k]; print(c['n'][11:],clk(c['t']),'pedal %.0f%%'%ped[k],' '.join('%s %.0f'%(n[-12:],L[j][k]) for j,n in enumerate(N)),'recorded %.0f'%c['rpm'][PRE+20:].min(),'bite %d ms after the press'%((c['lock']-PRE)*10))
if __name__=='__main__':
    if sys.argv[1]=='dump': open(sys.argv[3],'wb').write(__import__('tools.simtec_cks',fromlist=['x']).fix_bytes(image(sys.argv[2])))
    elif sys.argv[1]=='cases':
        C=pickups()+starts(); print('cases',len(C))
        with Pool(8) as p: R=p.map(prep,list(enumerate(C)),chunksize=1)
        C=[]
        for i,c,e in R:
            if c is None: print('dropped',i,e); continue
            C.append(c)
        pickle.dump(C,open('cases6.pk','wb'))
        S=[c for c in C if c['kind']=='start']; er=[np.sqrt(((c['sim']-c['rpm'][PRE-20:])**2).mean()) for c in S]; print('starts',len(S),'replay rms rpm med %.0f 80%% %.0f'%(np.median(er),np.percentile(er,80)))
        for c in C:
            if c['kind']=='tip': print(c['n'],clk(c['t']),c['gear'],'%.0f'%c['start'],c['label'],{k:('%.0f N'%v[0],'%.0f rpm'%v[1]) for k,v in c['F'].items()})
    else:
        C=pickle.load(open('cases6.pk','rb')); C=[c for c in C if c['kind']=='start' or c['F']['soft'][1]<60]; a=sys.argv[1:]; full='full' in a; a=[x for x in a if x!='full']
        if not full:
            S=[c for c in C if c['kind']=='start']; v=[c for c in S if ver(c['n'])=='v5']; o=[c for c in S if ver(c['n'])!='v5']; T=[c for c in C if c['kind']=='tip']
            T=[c for c in T if c['label']]+[c for c in T if not c['label']][::3]; C=T+v+[o[k] for k in np.random.default_rng(3).permutation(len(o))[:28]]
        if 'starts' in a: starts_vs([x for x in a if x!='starts'])
        elif 'tips' in a: a.remove('tips'); table(a,[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='tip' and c['F']['soft'][1]<75])
        elif 'steady' in a: steadies([x for x in a if x!='steady'])
        elif 'swing' in a: swings([x for x in a if x!='swing'])
        elif 'blip' in a: blips([x for x in a if x!='blip'])
        elif 'touch' in a:
            a=[x for x in a if x!='touch']
            with Pool(8) as p: R=p.map(touch,[(n,q) for n in a for q in (2,3,4,5,6,8)],chunksize=1)
            print('from idle, clutch down, peak in 1.5 s -> after 5 s at pedal 2 3 4 5 6 8 %')
            for i,n in enumerate(a): print('%-46s'%n[-46:],'  '.join('%.0f>%.0f'%r for r in R[6*i:6*i+6]))
        else: table(a,C,lines=('soft','loose') if full else ('soft',))
