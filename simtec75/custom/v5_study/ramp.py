from zero import *
from types import SimpleNamespace as NS
from tools.simtec_vis import extract_damping_tables
from tools.drivelog.powertrain import Ramp
import copy
def model(c):
    return NS(damping=extract_damping_tables(c.b),idle={u:cal._load(c.b,'b2',a)[1:] for u,a in((True,0x923F8),(False,0x923D4))})
M={k:model(c) for k,c in C.items()}
def replay(s,m,a,b,targets=None):
    T,Q=s.window('tq_target_nm',a,b); out=[]; rp=None
    for i,(t,q) in enumerate(zip(T,Q)):
        if targets: q=targets(t,q)
        r=s.at('rpm',t,2);p=s.at('pedal_b6',t,2);L=s.at('tq_loss_raw',t,2)+.5;mx=s.at('tq_max_nm',t,2)
        if rp is None: rp=Ramp(m,q)
        idle=bool(s.at('can_idle',t,.2)) 
        out.append((t,rp.step(q,r,p,2,L,mx+2,idle=idle)))
    return out
def lag(tr,tau,d,dt=.01):
    n=round(d/dt); o=[];y=tr[0][1]
    for i,(t,x) in enumerate(tr):
        u=tr[max(0,i-n)][1]; y+=(u-y)*dt/tau; o.append((t,y))
    return o
if __name__=='__main__':
    X=pickle.load(open(S/'tips.pkl','rb')); 
    for pr in('v2','v3'):
        er=[];fit={}
        for m in X[pr]:
            s=load('2026-'+m['n']); t=m['t']; tr=replay(s,M[pr],t-1,t+1.2)
            d=dict((round(x,3),y) for x,y in tr)
            for u,v in zip(*s.window('tq_damped_nm',t,t+1.2)):
                j=bisect.bisect_right(tr,(u,1e9)); 
                if 0<j<len(tr): er.append(min(abs(tr[k][1]-v) for k in(j-1,j)))
            for tau in(.02,.05,.08,.11,.14,.18):
                for dd in(0,.02,.04,.06,.08,.1):
                    l=lag(tr,tau,dd); e=[(y-(s.at('tq_actual_nm',x,2)))**2 for x,y in l if x>=t]; fit.setdefault((tau,dd),[]).append((sum(e)/len(e))**.5)
        print(pr,'E58A replay vs reads n',len(er),'med %.2f p90 %.2f Nm'%(st.median(er),sorted(er)[int(.9*len(er))]))
        for k,v in sorted(fit.items(),key=lambda kv:st.median(kv[1]))[:4]: print('  lag',k,'rmse med %.2f'%st.median(v))
