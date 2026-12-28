from c import *
E=pickle.load(open('tau.pk','rb')); N=['2026-12-23_2113_v5','2026-12-23_2036_v5','2026-12-20_2052_v2','2026-12-23_1814_v4']
R={n:(load(n),{k:np.load(f'alt_{n}_{k}.npy') for k in ('stock','flat10','pre','flat24')}) for n in N}
def shape(y,r,rec=None):
    # y net torque over 0..1.4 s; sags and biggest 0.15 s rise after 0.45 s relative to that in the smoothest monotone build
    m=np.maximum.accumulate(y); sag=(m-y).max(); d=y[15:]-y[:-15]
    return sag,d[45:110].max(),d[30:75].min()
for grp,f in (('overrun',lambda e:e['est0']<-3),('positive',lambda e:e['est0']>5)):
  for sz,a,b in (('light',20,45),('medium',45,75),('strong',75,200)):
    P=[e for e in E if e['n'] in N and f(e) and 1000<=e['rmean']<2500 and a<=e['smax']<b]
    if len(P)<3: print(grp,sz,len(P)); continue
    print(f'\n{grp} {sz} (request max {a}-{b} Nm) n={len(P)}')
    G={}
    for k in ('stock','flat10','flat24','pre'):
        Y=[R[e['n']][1][k][e['i']:e['i']+140,0]-R[e['n']][0].loss[e['i']:e['i']+140] for e in P]; G[k]=np.array(Y)
        z=np.array([shape(y,0) for y in Y])
        print(f'  {k:7s} sag median {np.median(z[:,0]):.1f} worst {z[:,0].max():.1f} | largest 0.15 s rise after .45 s: {np.median(z[:,1]):.1f} | smallest rise .3-.75 s {np.median(z[:,2]):.1f} | mean Nm at .2..1.2:',' '.join('%5.1f'%v for v in G[k].mean(0)[20:130:10]))
    for k in ('flat10','pre'):
        d=G[k]-G['stock']; print(f'    {k}-stock: largest gain per pickup median {np.median(d[:,20:120].max(1)):.1f} max {d[:,20:120].max():.1f} at {np.median(d[:,20:120].argmax(1))/100+.2:.2f} s; largest loss median {np.median(d[:,20:120].min(1)):.1f}')
