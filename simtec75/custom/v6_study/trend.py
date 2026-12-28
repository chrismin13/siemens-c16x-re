import pickle,numpy as np
from scipy.stats import mannwhitneyu,spearmanr
A=[e for e in pickle.load(open('lab.pk','rb')) if e['est0']>5]; ver=lambda e:e['n'].split('_')[2].split('-')[0]
O={'stock':0,'v2':1,'v3':2,'v4':3,'v5':4}
for g in (2,3): print('gear',g,{v:(len(x),round(float(np.median(x)))) for v in O for x in [[e['sw'] for e in A if ver(e)==v and e['gear']==g]] if x})
sw=np.array([e['sw'] for e in A]); X=np.c_[[ [1,O[ver(e)],e['slope'],e['gear'],e['rmean'],e['smax']] for e in A]].astype(float)
q,*_=np.linalg.lstsq(X,sw,rcond=None); r=sw-X@q; cov=np.linalg.inv(X.T@X)*r.var()*len(r)/(len(r)-6)
print('per version step, corrected for build rate, gear, rpm, size: %+.1f +- %.1f rpm (n=%d)'%(q[1],cov[1,1]**.5,len(r)))
