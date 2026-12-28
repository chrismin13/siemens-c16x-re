from launch import *
def dd(s,a,b):
    T,R=s.window('rpm',a,b); best=(0,0,0); hi=0
    for i in range(len(R)):
        if R[i]>R[hi]: hi=i
        if R[hi]-R[i]>best[0]: best=(R[hi]-R[i],hi,i)
    return best[0],T[best[1]],T[best[2]],R[best[1]],R[best[2]]
A=[]
for n in SES:
    s=load(n)
    if 'can_clutch' not in s.t: continue
    for e in launches(s):
        a,b=e['tp'],e['t']+.4
        if len(s.window('rpm',a,b)[0])<20: continue
        d,t1,t2,r1,r2=dd(s,a,b)
        if t2<=t1: continue
        W=lambda k,x,y:s.window(k,x,y)[1]
        q=W('tq_target_nm',t1,t2);c=W('tq_actual_nm',t1,t2);p=W('pedal_pct',t1,t2)
        e.update(n=n[5:],d=d,t1=t1,t2=t2,hi=r1,lo=r2,q=st.mean(q),c=st.mean(c),p=st.mean(p),pmin=min(p),gapmax=max(x-y for x,y in zip(q,c)),ddt=t2-t1,lpg=s.at('lpg',t2),ac=s.at('ac_compressor',t2,60), pend=s.at('pedal_pct',t2,.2),
          vmin=min(W('speed_kmh',a-1,b)))
        A.append(e)
if __name__=='__main__':
    for prof in ('stock','v2','v3'):
        for lab,f in (('standing v0<=1',lambda v:v<=1),('rolling 2..12',lambda v:2<=v<=12)):
            L=[e for e in A if prof in e['n'] and e['v0'] is not None and f(e['v0'])]
            if not L: continue
            md=lambda k,L=L:round(st.median(e[k] for e in L),1)
            low=[e for e in L if e['lo']<900]
            print(prof,lab,'n',len(L),'drawdown',md('d'),'hi',md('hi'),'lo',md('lo'),'ped',md('p'),'req',md('q'),'act',md('c'),'maxgap',md('gapmax'),'lo<900:',len(low),'<750:',sum(e['lo']<750 for e in L),'<624',sum(e['lo']<624 for e in L))
    print()
    for e in sorted((e for e in A if e['v0'] and 2<=e['v0']<=12),key=lambda e:-e['d'])[:28]:
        print(e['n'],hhmm(e['t1']),'v0',e['v0'],'vmin',e['vmin'],'rpm',e['hi'],'->',e['lo'],f"{e['ddt']*1000:.0f}ms",'ped %.0f pmin %.0f'%(e['p'],e['pmin']),'req %.0f act %.0f gapmax %.0f'%(e['q'],e['c'],e['gapmax']),'lpg',e['lpg'])
