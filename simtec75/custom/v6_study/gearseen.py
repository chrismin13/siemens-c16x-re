"""When does the ECU see "no gear" (gear-0 columns of the ramps), and what would quick ramps there do? Real gear detection in the loop (GearLoop).

    python gearseen.py flags       # detection against the recorded flag
    python gearseen.py presses     # presses in gear and with the clutch pressed: ECU without a gear, request behind the foot
    python gearseen.py tips        # one-two (sag) in presses from below zero torque
    python gearseen.py starts v6 v6+em=8      # any mode: other versions after it
Needs the caches of load.py and `lab6.py cases`. Candidates: g0=z1/z2/z3 passes in the gear-0 columns, cg=1 clutch switch forces gear 0 (0x7048C).
"""
from lab6 import *
from tools.simtec_emu.driveloop import GearLoop
KEYS['cg']=lambda b,v:wr(b,0x7048C,[int(v[0])])
Q='g0=10/14/12'; V=['v4','v6','v6+'+Q,'v6+cg=1,'+Q]; _K={}
def gl(name,car,line):
    k=(name,car,line)
    if k not in _K: _K.clear(); e=GearLoop(calibration=image(name),car=car,line=line,settle=2.5); _K[k]=e,bytes(e.c.b),shelf(e)
    e,ram,d=_K[k]; e.c.load(0,ram); e.__dict__.update(copy.deepcopy(d)); return e
def ratio(s): return s.v/np.maximum(s.rpm,1)*1000
def cut(s,i,g,a=300,b=80): sl=slice(i-a,i+b); return dict(n=s.n,t=s.t[i],rpm=gf(s.rpm[sl],1),v=s.v[sl],ped=s.pedal[sl],cl=(np.nan_to_num(s.cl)==1)[sl],g=np.maximum(g[sl],1))
def chunk(a):
    n,i0,i1=a; s=load(n); g=gear(s); e=gl(ver(n),Car(),Line()); cl=np.nan_to_num(s.cl)==1; E=[]
    for k in range(i0,i1): e.switch=bool(cl[k]); e.follow(s.rpm[k],s.v[k],s.pedal[k],int(max(g[k],1)),down=bool(cl[k])); E.append(e.c.bit('FD40',13))
    return n,i0,np.array(E)
def flags():
    N=('2026-12-23_2352_v5','2026-12-19_1842_v2','2026-12-21_0151_v3','2026-12-19_1725_v2'); J=[(n,max(0,i-500),min(m,i+6000)) for n in N for m in [min(len(load(n).t),120000)] for i in range(0,m,6000)]
    with Pool(8) as p: R=p.map(chunk,J,chunksize=1)
    for n in N:
        s=load(n); X=np.full(len(s.t),-1)
        for m,i0,E in R:
            if m==n: a=500 if i0 else 0; X[i0+a:i0+len(E)]=E[a:]
        t,en=s.o['engaged']; cl=s.o['clutch'][1]; i=np.clip(np.searchsorted(s.t,t),0,len(X)-1); w=(X[i]>=0)&(abs(s.t[i]-t)<.05)
        for l,m in (('all',w),('clutch pressed, rolling',w&(cl==1)&(s.v[i]>=2)),('same, on the gas',w&(cl==1)&(s.v[i]>=2)&(s.pedal[i]>1.5))): print(n,l,'n%d agree %.0f%%, "in gear": recorded %.0f%% simulated %.0f%%'%(m.sum(),100*(X[i][m]==en[m]).mean(),100*en[m].mean(),100*X[i][m].mean()))
        r=ratio(s); c=np.nan_to_num(s.cl)==1; k=np.zeros((2,2),int); i=400
        while i<len(X)-100:
            if X[i]>=0 and s.pedal[i]>1.5 and s.pedal[i-1]<=1.5 and s.v[i]>6 and s.pedal[i:i+60].max()>8 and s.est[i-5:i].mean()<0 and abs(r[i-5:i+45]/G[:,None]-1).max(1).min()<.08: k[int(c[i-20:i+40].any())]+=(1,int(X[i]==0)); i+=60
            i+=1
        print('   presses from below zero in gear, no gear seen at the press: foot off the clutch %d of %d, clutch switch still pressed %d of %d'%(k[0,1],k[0,0],k[1,1],k[1,0]))
def fol(a):
    c,name=a; e=gl(name,Car(inertia=.2),Line()); O=[]
    if not c['cl'][0]: e.engaged(int(c['g'][0]),c['rpm'][0],c['v'][0])
    for k in range(380): e.switch=bool(c['cl'][k]); e.follow(c['rpm'][k],c['v'][k],c['ped'][k],int(c['g'][k]),down=bool(c['cl'][k])); O.append((e.c.s['E4E6']/32,e.c.s['E58A']/32,e.c.b[0xCBC5]))
    O=np.array(O)[299:]; return (O[:55,0]-O[:55,1]).mean(),(O[1:41,2]==0).mean()
def presses():
    for kind in ('in gear','clutch pressed'):
        P=[]
        for n in D:
            if ver(n)=='stock': continue
            s=load(n); cl=np.nan_to_num(s.cl)==1; r=ratio(s); g=gear(s); i=400
            while i<len(s.t)-100:
                if s.pedal[i]>1.5 and s.pedal[i-1]<=1.5 and s.v[i]>4 and not s.gap[i-300:i+80].any():
                    hi=s.pedal[i:i+60].max(); sync=abs(r[i-5:i+45]/G[:,None]-1).max(1).min()<.08 and s.v[i]>6
                    if (sync and hi>8 and s.est[i-5:i].mean()<0) if kind=='in gear' else (cl[i:i+15].all() and not sync and hi>20): P.append(cut(s,i,g)); i+=60
                i+=1
        sw=np.array([c['cl'][300:340].any() for c in P])
        with Pool(8) as p: R=np.array(p.map(fol,[(c,n) for n in V for c in P],chunksize=8)).reshape(len(V),-1,2)
        print(kind,'n%d, clutch switch pressed in %d'%(len(P),sw.sum()))
        for n,r in zip(V,R): print('  %-26s'%n,' | '.join('%s: request behind the foot %.1f Nm, no gear seen %.0f%% of the first 0.4 s'%(l,np.median(r[m,0]),100*r[m,1].mean()) for l,m in (('foot off the clutch',~sw),('switch pressed',sw)) if m.any()))
def tipr(a):
    c,name,sw,line=a; car,ln=LINES[line]; g=c['gear']; e=gl(name,car,ln); e.switch=sw; e.engaged(g,c['rpm'][0],c['v'][0]); r=per_rad(g)
    for k in range(PRE): e.follow(c['rpm'][k],c['v'][k],c['ped'][k],g)
    w=c['rpm'][PRE-6:PRE+6].mean(); dw=np.polyfit(np.arange(50)*.01,c['rpm'][PRE-50:PRE],1)[0]*W; sh=e.net_nm-car.inertia*dw; F0=float(np.clip(c['F'][line][0],-1500,3500))
    e.omega=w*W; e.kmh=w*W*r*3.6; e.release(g,250,sh); e.car=replace(car,road_n=F0); O=[]; z=[]
    for k in range(PRE,len(c['ped'])): e.step(c['ped'][k]); O.append((e.rpm,e.accel-F0/car.mass,e.net_nm,0,0)); z.append(e.c.b[0xCBC5]==0)
    m=tipm(np.array(O)); return m['dip'],m['t'],np.mean(z[15:75])
def tips():
    T=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='tip' and c['start']<0]; x=np.array([c.get('label','')[:1]=='x' for c in T]); U=[(n,False) for n in V[:3]]+[(V[2],True),(V[3],True)]
    with Pool(8) as p: R=np.array(p.map(tipr,[(c,n,s,l) for n,s in U for c in T for l in LINES],chunksize=4)).reshape(len(U),-1,2,3).mean(2)
    for (n,s),r in zip(U,R): print('%-26s %-22s sag med %.2f worst fifth %.2f, pulls after %.0f ms, no gear seen %.0f%% | labelled hard'%(n,'foot on clutch pedal' if s else 'foot off clutch pedal',np.median(r[:,0]),np.percentile(r[:,0],80),np.median(r[:,1]),100*r[:,2].mean()),r[x,0].round(2))
def startr(a):
    c,name,sw=a; e=gl(name,*LINES['soft']); q=c['q']; e.c['E4C4']=moving(name,c['hist']); O=[]
    for k in range(PRE-20): e.switch=sw[k]; e.follow(c['rpm'][k],c['v'][k],c['ped'][k],1,down=True)
    e.release(1,0.,0.); e.car=replace(e.car,road_n=c['F']); e.omega=c['rpm'][PRE-20]*W; L=c['lock']
    for k in range(PRE-20,len(c['ped'])):
        e.clutch_nm=250. if k>L else float(q[k]); e.locked=e.locked and k>L-1 or e.locked; e.switch=sw[k]; e.step(c['ped'][k]); O.append((e.rpm,e.c.b[0xCBC5]>0))
    O=np.array(O); z=O[20:,1]>0; k=next((i for i in range(len(z)-10) if z[i:i+10].all()),None); return lowest(O[20:L-PRE+30,0])[0],np.nan if k is None else (k+PRE-L)*10
def starts_():
    S=[c for c in pickle.load(open('cases6.pk','rb')) if c['kind']=='start']; ses={}; J=[]
    for c in S: s=ses.get(c['n']) or ses.setdefault(c['n'],load(c['n'])); i=np.searchsorted(s.t,c['t']); J.append([bool(x) for x in (np.nan_to_num(s.cl[i-PRE:i-PRE+len(c['ped'])],nan=1)>0)])
    with Pool(8) as p: R=np.array(p.map(startr,[(c,n,w) for n in V for c,w in zip(S,J)],chunksize=8)).reshape(len(V),-1,2)
    for n,r in zip(V,R): print('%-26s lowest rpm med %.0f, below 700: %d of %d | ECU sees 1st gear, ms after the clutch has closed, 10/50/90%%:'%(n,np.median(r[:,0]),(r[:,0]<700).sum(),len(S)),np.nanpercentile(r[:,1],[10,50,90]),'never %d'%np.isnan(r[:,1]).sum())
if __name__=='__main__':
    if sys.argv[2:]: V[:]=sys.argv[2:]
    {'flags':flags,'presses':presses,'tips':tips,'starts':starts_}[sys.argv[1]]()
