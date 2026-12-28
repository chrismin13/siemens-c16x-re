from c import *
from g2 import gear
E=pickle.load(open('tips.pk','rb')); C={}
def fit(s,i,L=130,d=3):
    r=s.req[i-d:i+L-d]; y=s.est[i:i+L]; best=(9e9,)
    # only until request peaks/falls >4 Nm
    k=np.where(np.maximum.accumulate(r)-r>4)[0]; m=min(L,(k[0] if len(k) else L)); 
    if m<40: return None
    for tau in np.arange(.02,.8,.01):
        x=y[0]; e=0; a=1-np.exp(-.01/tau)
        for j in range(m):
            x+=a*(r[j]-x); e+=(x-y[j])**2
        e=(e/m)**.5
        if e<best[0]: best=(e,tau,m)
    return best
rows=[]
for e in E:
    if e['emax']<20 or not e['gear']: continue
    n=e['n']; 
    if n not in C: C[n]=load(n)
    s=C[n]; f=fit(s,e['i'])
    if not f: continue
    o=s.o
    def rd(k,w=(-.6,.1),mx=1.0):
        if k not in o: return np.nan
        ts,v=o[k]; j=np.searchsorted(ts,s.t[e['i']]+w[1])-1
        return v[j] if j>=0 and ts[j]>s.t[e['i']]+w[0]-mx else np.nan
    ts,v=o['coolant_c'] if 'coolant_c' in o else ([0],[np.nan]); j=np.searchsorted(ts,s.t[e['i']])-1
    i=e['i']
    rows.append(dict(e,tau=f[1],rm=f[0],m=f[2],cool=v[j],camex=rd('cam_ex_deg'),camin=rd('cam_in_deg'),rmean=s.rpm[i:i+60].mean(),smax=s.req[i:i+f[2]].max()))
pickle.dump(rows,open('tau.pk','wb'))
R=rows; g=lambda k:np.array([r[k] for r in R],float)
tau,rpm,est0,cool,cx=g('tau'),g('rmean'),g('est0'),g('cool'),g('camex'); rot=tau*rpm/60
ov=est0<-3; po=est0>5
print('n',len(R),'median rms',np.median(g('rm')))
def q(m,l): 
    if m.sum()>3: print('%-34s n %3d tau %.0f ms (%.0f-%.0f) revs %.1f (%.1f-%.1f)'%(l,m.sum(),*np.percentile(tau[m]*1000,[50,25,75]),*np.percentile(rot[m],[50,25,75])))
for a,b in ((800,1300),(1300,1800),(1800,2400),(2400,4500)):
    q(ov&(rpm>=a)&(rpm<b),f'overrun {a}-{b}'); q(po&(rpm>=a)&(rpm<b),f'positive {a}-{b}')
for a,b in ((0,55),(55,79),(79,120)): q(ov&(cool>=a)&(cool<b),f'overrun coolant {a}-{b}'); q(po&(cool>=a)&(cool<b),f'positive coolant {a}-{b}')
q(ov&(g('cut')==1),'overrun after cut'); q(ov&(g('cut')==0),'overrun without cut')
for v in ('stock','v2','v3','v4','v5'): 
    vm=np.array([r['n'].endswith(v) or (v=='v2' and 'v2' in r['n']) for r in R]); q(ov&vm,'overrun '+v)
for a,b in ((-5,8),(8,25),(25,45)): q(ov&(cx>=a)&(cx<b),f'overrun, ex cam retard {a}-{b}'); q(po&(cx>=a)&(cx<b),f'positive, ex cam {a}-{b}')
