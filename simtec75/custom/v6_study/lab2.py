import re
src=open('t2.py').read().split("f=lambda")[0]; exec(src)
from lab import swing
A=pickle.load(open('tau.pk','rb')); C={}; Z={}
for lab in L:
    o=[]
    for l in L[lab].split('\n'):
        n,t=l.split(); c=[]
        for e in A:
            if e['n'].endswith(n):
                T=time.mktime(time.strptime(time.strftime('%Y-%m-%d ',time.localtime(e['t']))+t,'%Y-%m-%d %H:%M:%S'))
                if -6.5<e['t']-T<.7: c.append((e['t'],e))
        if not c: continue
        e=c[-1][1]
        if e['n'] not in C: C[e['n']]=load(e['n'])
        s=C[e['n']]; i=e['i']
        if (s.cl[i:i+130]==1).any(): continue
        o.append((swing(s,i),(s.est[i+15:i+100]-s.est[i:i+85]).max()/.15,e['est0'],e['gear']))
    Z[lab]=np.array(o); x=Z[lab]; print(lab,'n',len(x),'rpm swing median %.0f (quartiles %.0f-%.0f) | build %.0f Nm/s | start torque %.0f | from overrun %d'%(np.median(x[:,0]),*np.percentile(x[:,0],[25,75]),np.median(x[:,1]),np.median(x[:,2]),(x[:,2]<-3).sum()))
from scipy.stats import mannwhitneyu
for k,nm in enumerate(('swing','build','start torque')): print(nm,'p=%.3f, chance a bad one ranks above a good one %.2f'%((lambda r:(r.pvalue,r.statistic/len(Z['bad'])/len(Z['good'])))(mannwhitneyu(Z['bad'][:,k],Z['good'][:,k]))))
