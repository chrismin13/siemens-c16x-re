from cl import *
def cap(T,s,lo=None):
    y=T.copy()
    for i in range(1,len(T)):
        r=s if lo is None or y[i-1]>lo[1] or y[i-1]<lo[0] else lo[2]
        y[i]=min(T[i],y[i-1]+r*.01) if T[i]>y[i-1] else T[i]
    return y
SH={'as recorded':lambda T:T,'max 100 Nm/s':lambda T:cap(T,100),'max 70 Nm/s':lambda T:cap(T,70),'max 50 Nm/s':lambda T:cap(T,50),
    'slow only through slack (-5..8 Nm at 40)':lambda T:cap(T,1e4,(-5,8,40)),'slack 40, then max 100':lambda T:cap(T,100,(-5,8,40)),'slack 40, then max 70':lambda T:cap(T,70,(-5,8,40))}
if __name__=='__main__':
    P=[p for p in pickle.load(open('dl.pk','rb')) if p['gear'] in (2,3) and p['est0']<-3]; C={}
    for p in P:
        if p['n'] not in C: C[p['n']]=load(p['n'])
        p['loss']=float(C[p['n']].loss[p['i']]+.5)
    X={2:[(.20,2.6,.05,.1),(.20,3.2,.08,.2)],3:[(.20,4.3,.05,.1),(.30,4.0,.05,.2)]}
    with Pool(8) as pool:
        for g in (2,3):
            Qp=[p for p in P if p['gear']==g]
            for o,res in (('stock',0),('no fade, wakes at 25',6)):
                print(f'\ngear {g}, anti-jerk {o}, reserve {res} (mean of two driveline guesses)')
                for nm,f in SH.items():
                    S=[]
                    for x in X[g]:
                        R=pool.map(sim1,[(dict(p,T=f(p['T'])),x,o,res,3) for p in Qp]); a=gf_(avg(Qp,[r[0] for r in R])); s=(np.maximum.accumulate(a[:,25:],1)-a[:,25:]).max(1); w=avg(Qp,[r[1] for r in R])/W
                        t=[next((k for k in range(60,190) if f(p['T'])[k]>20),190)-next((k for k in range(60,190) if p['T'][k]>20),190) for p in Qp]
                        jr=np.abs(np.diff(a[:,20:],axis=1)*100).max(1)
                        S.append((np.median(s),np.percentile(s,80),np.median(jr),np.ptp(w.mean(0)[25:70]),np.median(t)*10,np.percentile(t,90)*10))
                    print('   %-42s sag %.2f worst fifth %.2f | peak jerk %.1f | rpm swing %.0f | later at 20 Nm: %.0f ms (90%% %.0f)'%(nm,*np.mean(S,0)))
