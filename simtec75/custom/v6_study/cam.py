from c import *
R=pickle.load(open('tau.pk','rb')); C={}
from collections import defaultdict
for grp,f in (('from overrun',lambda e:e['est0']<-3),('from positive',lambda e:e['est0']>5)):
  for lo,hi in ((900,1500),(1500,2100),(2100,3200)):
    A=defaultdict(list);B=defaultdict(list);Q=defaultdict(list);TR=defaultdict(list)
    ne=0
    for e in R:
        if not f(e) or not lo<=e['rpm']<hi or e['emax']<35: continue
        n=e['n']
        if n not in C: C[n]=load(n)
        s=C[n]
        if 'cam_ex_deg' not in s.o: continue
        ne+=1
        for k,X in (('cam_ex_deg',A),('cam_in_deg',B),('spark_trans_ret_deg',TR)):
            if k not in s.o: continue
            ts,v=s.o[k]
            for j in range(*np.searchsorted(ts,[s.t[e['i']]-.5,s.t[e['i']]+1.5])): X[int(np.floor((ts[j]-s.t[e['i']])/.2))].append(v[j])
        for b in range(-2,8): Q[b].append(s.est[e['i']+b*20+10])
    print(grp,lo,hi,'pickups',ne)
    for b in range(-2,8):
        z=lambda X:'%5.1f (%4.1f-%4.1f) n%2d'%(np.median(X[b]),*np.percentile(X[b],[20,80]),len(X[b])) if len(X[b])>2 else ' -'
        print('  %+.1f s est %5.1f ex retard %s | in advance %s | transient spark retard %s'%(b*.2+.1,np.mean(Q[b]),z(A),z(B),z(TR)))
