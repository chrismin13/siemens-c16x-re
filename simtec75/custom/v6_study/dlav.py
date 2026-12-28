"""Average driveline response: does recorded torque + a spring reproduce the 1.6/0.2/1.7 pause?"""
from dl import *
from dl import comp
P=[p for p in pickle.load(open('dl.pk','rb')) if p['est0']<-3]
def avg(Q,Y):
    o=[]
    for p,y in zip(Q,Y):
        z=np.where(p['T'][PRE:]>0)[0]
        if not len(z) or z[0]>55 or z[0]+PRE+75>len(y): continue
        o.append(y[z[0]+PRE-25:z[0]+PRE+75])
    return np.array(o)
sl=lambda m:[(m[25+b]-m[25+a])/(b-a)*100 for a,b in ((0,25),(30,45),(50,65))]
for g in (() if __name__!="__main__" else (2,3)):
    Q=[p for p in P if p['gear']==g]
    def cost(x,full=False):
        if not(.1<x[0]<.45 and 1.5<x[1]<9 and .02<x[2]<.6 and 0<=x[3]<1 and -.02<=x[4]<.2): return 9
        a,m,w,wr=comp(Q,g,x); A,M=avg(Q,a).mean(0),avg(Q,m).mean(0); Wm,Wr=avg(Q,w-wr).mean(0),0
        if full: return A,M,avg(Q,w).mean(0)/W,avg(Q,wr).mean(0)/W
        Wm=Wm-Wm[:20].mean(); return np.sqrt(((A-M)**2).mean())+.03*np.sqrt((Wm**2).mean())
    best=min((minimize(cost,[.21,f0,.12,l0,.03],method='Nelder-Mead',options=dict(maxiter=220)) for f0 in (3,4.5) for l0 in (.05,.25)),key=lambda r:r.fun)
    A,M,w,wr=cost(best.x,True); print(f'gear {g} n={len(avg(Q,[p["a"] for p in Q]))} fit J %.2f f %.1f zeta %.2f slack %.2f delay %.3f'%tuple(best.x),'rms %.3f'%best.fun)
    print('  accel slopes measured %.1f %.1f %.1f | model %.1f %.1f %.1f'%(*sl(M),*sl(A)))
    for nm,y in (('meas a',M),('model a',A),('meas rpm',wr),('model rpm',w)): print('  %-9s'%nm,' '.join('%7.2f'%y[25+t] for t in range(-10,75,5)))
    T0=avg(Q,[p['T'] for p in Q]).mean(0); 
    # what-ifs with the mean pickup: (a) same torque without slack, (b) smooth ramp torque with same end
    def mean_run(T,x):
        q=[dict(Q[0],T=np.r_[np.full(35,T[0]),T],w=np.full(35+len(T),160.),a=np.zeros(35+len(T)))]; import dl; a,_=sim(q,g,*x); return a[0][35:]
    x=best.x; t=np.arange(-25,75)
    lin=np.clip(T0[0]+(T0[-1]-T0[0])*np.clip((t+18)/ (75),0,1),None,None)
    slow0=np.where(t<-18,T0[0],np.where(t<-5,T0[0]+(4-T0[0])*(t+18)/13,np.where(t<12,4,4+(T0[-1]-4)*np.clip((t-12)/55,0,1))))
    for nm,T,xx in (('as recorded',T0,x),('no slack',T0,[*x[:3],0,x[4]]),('straight ramp',lin,x),('settle at +4 Nm 0.17 s, then ramp',slow0,x)):
        a=mean_run(T,xx); print('  what-if %-34s slopes %.1f %.1f %.1f  a:'%(nm,*sl(a)),' '.join('%5.2f'%a[25+k] for k in range(-10,75,5) if 25+k<len(a)))
