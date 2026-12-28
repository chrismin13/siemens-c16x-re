import pickle,numpy as np
from scipy.ndimage import gaussian_filter1d as gf
Q,R=pickle.load(open('win.pk','rb'))
rng=np.random.default_rng(1)
for g in ((2,),(3,),(2,3)):
    X={}; 
    for p,r in zip(Q,R):
        if p['gear'] not in g: continue
        z=np.where(p['T'][60:]>0)[0]
        if not len(z) or z[0]>60 or z[0]+60+75>190: continue
        z=z[0]+60; r=dict(r,accel=gf(p['a'],3))
        for k,v in r.items(): X.setdefault(k,[]).append(v[z-25:z+75])
    X={k:np.array(v) for k,v in X.items()}; n=len(X['est'])
    print(f'\ngears {g} n={n}; slope per second in windows after torque crosses zero   [90% range by resampling pickups]')
    for k,Y in X.items():
        f=lambda I,a,b:(Y[I][:,25+b].mean()-Y[I][:,25+a].mean())/(b-a)*100
        W=((0,25),(30,45),(50,65)); c=[f(slice(None),*w) for w in W]; bs=[[f(rng.integers(0,n,n),*w) for _ in range(400)] for w in W]
        print('  %-14s'%k,' | '.join('%+.2f..%+.2f s: %7.1f [%6.1f %6.1f]'%(w[0]/100,w[1]/100,v,*np.percentile(x,[5,95])) for w,v,x in zip(W,c,bs)),' levels',' '.join('%5.1f'%Y[:,25+t].mean() for t in range(0,75,10)))
