"""The two tip-ins the owner called jumpy on v3 (and every recorded tip-in out of a fuel cut) through v3, v4 and v5, with the spark hand-over E5A4."""
from fin import *
v5n=newcal(bld.eval_pedal_demand_v5)
cf2={'v3':(C['v3'],M['v3'],360),'v4':(C['v4'],M['v4'],360),'v5 4/10/24':(v5n,damp(4,10,24),1311),'v5 9/10/24':(v5n,damp(9,10,24),1311),'v5 7/10/24':(v5n,damp(7,10,24),1311),'v5 9/14/24':(v5n,damp(9,14,24),1311),'v5 old hand-over':(v5n,damp(4,10,24),360)}
def cutlen(s,t):
    T,V=s.window('can_cut',t-20,t); i=len(V)-1
    if i<0 or not V[i]: return None
    while i>0 and V[i]: i-=1
    return t-T[i]
def spark(tr,row,t0,dur,dn,air0):
    """shaft torque: air = lagged request (never below the closed-throttle torque air0), spark path = 0d1ed4 blend of air and damped request"""
    b=max(0.,1-dur*100*dn/65535); l=lag(tr,.18,.05); o=[]
    for (u,q),(_,a) in zip(tr,l):
        if u<t0: o.append((u,q)); continue
        b=min(1.,b+.01); a=max(a,air0); o.append((u,min(a,q+(a-q)*b) if a>q else a))
    return o
def run(row,mm,g,c,m,dn,dur,air0=-8.):
    tg,tr,_=out(row,c,m); y=[v for _,v in spark(tr,row,mm['t'],dur,dn,air0)]
    i0=next(i for i,x in enumerate(row) if x[0]>=mm['t']); a=drive([(0,v) for v in y],g)
    return dict(step50=max(y[i+5]-y[i] for i in range(i0-1,len(y)-5)),step200=max(y[i+20]-y[i] for i in range(i0-1,len(y)-20)),jerk=max(a[i+6]-a[i] for i in range(i0-1,len(a)-6))/.06,t0=next(((i-i0)*10 for i in range(i0,len(y)) if y[i]>0),None))
if __name__=='__main__':
    J=[]
    for mm,row,g in P:
        s=load('2026-'+mm['n']); d=cutlen(s,mm['t'])
        if d is not None: J.append((mm,row,g,d))
    def show(lab,J):
        print('##',lab,'n',len(J))
        for k,(c,m,dn) in cf2.items():
            R=[run(r,mm,g,c,m,dn,d) for mm,r,g,d in J]; md=lambda q,f=st.median:f(x[q] for x in R if x[q] is not None)
            print('  %-17s first 50ms-step %4.1f  200 ms %4.1f Nm  jerk %4.1f (p90 %4.1f)  pulls %s ms'%(k,md('step50'),md('step200'),md('jerk'),sorted(x['jerk'] for x in R)[int(.9*(len(R)-1))],md('t0') if any(x['t0'] is not None for x in R) else '-'))
    show('all out of fuel cut',J); show('cut under 1 s',[x for x in J if x[3]<1]); show('light <15% pedal',[x for x in J if x[0]['pmax']<15])
    show('v3 drives only',[x for x in J if '_v3' in x[0]['n']])
    cf_.clear(); cf_.update({k:v[:2] for k,v in cf2.items() if 'hand' not in k}); tab(.18,3.6); tab(.12,3.0)
    for want in('18:11:5','18:12:0','18:27:5','18:28:0'):   # UTC, the owner's comments are at 20:11:59 and 20:28:00 EET
        for x in J:
            if x[0]['n'].endswith('1954_v3') and hhmm(x[0]['t']).startswith(want): show('%s cut %.1f s, %d rpm, max pedal %.0f%%'%(hhmm(x[0]['t']),x[3],x[0]['rpm'],x[0]['pmax']),[x])
