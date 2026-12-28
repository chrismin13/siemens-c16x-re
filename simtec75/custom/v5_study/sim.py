from v5 import *
GF=[1.0,1.02,1.08,1.15,.98,.89,.85,.82,.75]
v5c=newcal(mk(GF))
def damp(z1,z2,z3,ped3=None,gap=None,ped2=None,zhi=None):
    m=NS(damping=copy.deepcopy(M['v4'].damping),idle=M['v4'].idle)
    for k,v in(('tipin_z1',z1),('tipin_z2',z2),('tipin_z3',z3)): m.damping[k]['z']=[[v]*8 for _ in range(8)]
    if ped3: m.damping['ped_fac3']['z']=[[x]*4 for x in ped3]
    if ped2: m.damping['ped_fac2']['z']=[[x]*4 for x in ped2]
    if gap: m.damping['gap_fac']['v']=gap
    if zhi: m.damping['z_in_hi']['v']=[int(zhi*32)]*8
    return m
# prepare traces
X=pickle.load(open(S/'tips.pkl','rb'))
def prep():
    P=[]
    for pr in('v2','v3'):
        for m in X[pr]:
            s=load('2026-'+m['n']);t=m['t'];own=C[pr];row=[]
            T,Q=s.window('tq_target_nm',t-1,t+1.4)
            for u,q in zip(T,Q):
                r=s.at('rpm',u,2);p=s.at('pedal_b6',u,2);L=s.at('tq_loss_raw',u,2)+.5;cap=s.at('tq_max_nm',u,2)
                d=own.D(r,p);mx=(cap+L)*own.maxk/own.capk-L
                F=(q-mx*d)/(1-d) if d<.6 and q<cap-.25 else -L
                row.append((u,r,p,L,cap,max(-L-2,min(F,20)),mx,bool(s.at('can_idle',u,.2))))
            g=s.gear_at(t+.5) or 2
            P.append((m,row,g))
    return P
def out(row,c,m):
    rp=None;tr=[];tg=[]
    for u,r,p,L,cap,F,mx,idle in row:
        q=min(cap,F+c.D(r,p)*(mx-F)); 
        if rp is None: rp=Ramp(m,q)
        tr.append((u,rp.step(q,r,p,2,L,cap+2,idle=idle)));tg.append(q)
    return tg,tr,lag(tr,.18,.05)
KM=[7.9,13.8,21,26.6,33.4]
def drive(l,g,lash=.20,zeta=.09,f3=3.6):
    """engine inertia + lash + spring + car, crank-referred. returns vehicle accel list"""
    Je=.17; rr=[k/3.6/(1000*2*math.pi/60) for k in KM]; r=rr[g-1]; Jv=1400*r*r
    k=.17*(2*math.pi*f3)**2*(r/rr[2])**0 ; mu=Je*Jv/(Je+Jv); cc=2*zeta*math.sqrt(k*mu)
    T0=l[0][1]; tw=(T0/k*Jv/(Je+Jv))-(lash/2 if T0<0 else -lash/2); w=0.; a=[]
    base=0.; n=10; dt=.001
    for _,T in l:
        for _ in range(n):
            e=tw-lash/2 if tw>lash/2 else tw+lash/2 if tw<-lash/2 else 0
            Ts=k*e+(cc*w if e else .15*w)
            w+=(T/Je-Ts*(1/Je+1/Jv))*dt; tw+=w*dt
        a.append(Ts/Jv*r)
    return a
def score(P,c,m,sel):
    R=[]
    for mm,row,g in P:
        if not sel(mm): continue
        tg,tr,l=out(row,c,m); i0=next(i for i,x in enumerate(row) if x[0]>=mm['t'])
        y=[v for _,v in l]; z=next((i for i in range(i0,len(y)) if y[i]>0),None)
        zr=next((i for i in range(i0,len(y)) if tg[i]>0),None)
        a=drive(l,g); s50=max(y[i+5]-y[i] for i in range(i0,len(y)-5))/.05
        jerk=max(a[i+6]-a[i] for i in range(i0,len(a)-6))/.06
        # overshoot of accel over quasi static
        r=KM[g-1]/3.6/(1000*2*math.pi/60); qs=[v*r/(.17+1400*r*r) for v in y]
        ov=max(x-q for x,q in zip(a[i0:],qs[i0:]))
        R.append((zr and (zr-i0)*10,z and (z-i0)*10,row[z][2]/2.55 if z else None,s50,jerk,ov,max(y[i0:])))
    md=lambda i:st.median(r[i] for r in R if r[i] is not None)
    return 'n%3d reach0 %3.0f%% req0 %4.0f del0 %4.0f ms ped@0 %4.1f%% slope50 %4.0f jerk %4.1f overshoot %.2f peakNm %3.0f'%(len(R),100*sum(r[1] is not None for r in R)/len(R),md(0),md(1),md(2),md(3),md(4),md(5),md(6))
if __name__=='__main__':
    f=S/'prep.pkl'
    P=pickle.load(open(f,'rb')) if f.exists() else prep(); pickle.dump(P,open(f,'wb'))
    print('v5 zero',table(v5c))
    cfg={'v2':(C['v2'],M['v2']),'v3':(C['v3'],M['v3']),'v4':(C['v4'],M['v4']),
     'v5map+v4ramp':(v5c,M['v4']),'v5map+v2ramp':(v5c,M['v2']),
     'A 5/12/30 prog':(v5c,damp(5,12,30,[255,200,130,90])),
     'B 5/12/45 prog':(v5c,damp(5,12,45,[255,180,100,60])),
     'C 5/10/60 prog':(v5c,damp(5,10,60,[255,170,90,50])),
     'D 4/16/45 prog':(v5c,damp(4,16,45,[255,180,100,60],ped2=[255,220,150,110])),
     'E 4/10/90 prog':(v5c,damp(4,10,90,[255,150,75,40]))}
    for lab,sel in(('ALL',lambda m:1),('light (pedal max<15%)',lambda m:m['pmax']<15),('brisk 15-40%',lambda m:15<=m['pmax']<40),('rpm>=1900',lambda m:m['rpm']>=1900),('firm >=40%',lambda m:m['pmax']>=40)):
        print('##',lab)
        for k,(c,m) in cfg.items(): print('  %-16s'%k,score(P,c,m,sel))
