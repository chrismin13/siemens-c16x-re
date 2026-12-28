"""Rpm swing (ECU data only) against what the owner said, and per calibration."""
from c import *
E=pickle.load(open('tau.pk','rb')); C={}
from collections import defaultdict
V=defaultdict(list)
def swing(s,i):
    r=s.rpm[i+10:i+130]; k=np.arange(len(r)); r=r-np.polyval(np.polyfit(k,r,3),k); return r.max()-r.min()
for e in E:
    n=e['n']
    if n not in C: C[n]=load(n)
    s=C[n]; i=e['i']
    if e['gear'] not in (2,3) or i+130>len(s.t) or (s.cl[i:i+130]==1).any(): continue
    e['sw']=swing(s,i); sl=(s.est[i:i+100][15:]-s.est[i:i+100][:-15]).max()/.15; e['slope']=sl
    V[('overrun' if e['est0']<-3 else 'positive' if e['est0']>5 else 'near zero'),n.split('_')[2].split('-')[0]].append((e['sw'],sl,e['smax']))
for k in sorted(V): x=np.array(V[k]); print(k,'n',len(x),'rpm swing median %.0f, 80%% %.0f | steepest torque build %.0f Nm/s'%(np.median(x[:,0]),np.percentile(x[:,0],80),np.median(x[:,1])))
A=[e for e in E if 'sw' in e]
for l,f in (('overrun',lambda e:e['est0']<-3),('near zero',lambda e:-3<=e['est0']<=5),('positive',lambda e:e['est0']>5)):
    B=[e for e in A if f(e)]; sw,sl=np.array([e['sw'] for e in B]),np.array([e['slope'] for e in B])
    print(l,'swing vs steepest build: r=%.2f'%np.corrcoef(sw,sl)[0,1],*('build %d-%d: swing %.0f (n%d)'%(a,b,np.median(sw[(sl>=a)&(sl<b)]),((sl>=a)&(sl<b)).sum()) for a,b in ((0,70),(70,120),(120,200),(200,900)) if ((sl>=a)&(sl<b)).sum()>2))
pickle.dump(A,open('lab.pk','wb'))
