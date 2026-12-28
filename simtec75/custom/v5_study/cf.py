from floor import *
V4=Cal('v4')
cands={'v2 k32':('v2',32,6554),'v3 k8':('v3',8,6554),'v4 k14':('v4',14,6554),'v4+raw<0.95':('v4',14,7782),'v4+raw<1.05':('v4',14,8602),'v4+raw<1.2':('v4',14,9830),'v4+raw<1.4':('v4',14,11469),'v4 k32 raw<.95':('v4',32,7782),'v4 raw all':('v4',255,6554)}
C={k:Cal(k) for k in('stock','v2','v3','v4')}
def run(s,own,e):
    a,b=e['t1'],e['t2']; pre=a-10
    base=track(s,own,pre,b); T=[x[0] for x in base]; res={}
    I=[]
    for t,f,sel in base:
        if t<a: continue
        r=s.at('rpm',t,.1);p=s.at('pedal_b6',t,.1);q=s.at('tq_target_nm',t,.1);cap=s.at('tq_max_nm',t,.1);L=s.at('tq_loss_raw',t,.1)
        if None in(r,p,q,cap,L): continue
        d=own.D(r,p); mx=(cap+L)*own.maxk/own.capk-L
        if d>.6 or q>=cap-.25: return None
        F=(q-mx*d)/(1-d); I.append((t,r,p,mx,L,F-L*sel/4096,q))
    for name,(cc,fk,lo) in cands.items():
        c=C[cc]; tr={x[0]:x[2] for x in track(s,c,pre,b,fk,lo)}
        o=[]
        for t,r,p,mx,L,i,q in I:
            d=c.D(r,p); F=L*tr[t]/4096+max(-3,min(32,i)); o.append((t,F+d*(mx-F),F))
        h=[x for x in o if x[0]>=(a+b)/2]
        if not h: return None
        res[name]=(st.mean(x[1] for x in o),st.mean(x[1] for x in h),h[-1][1],min(x[2] for x in h))
    res['rec']=(st.mean(x[6] for x in I),0,0,0)
    return res
if __name__=='__main__':
    G={'standing':[], 'rolling':[]}
    for e in A:
        if 'stock' in e['n'] or e['v0'] is None or e['d']<100: continue
        s=load('2026-'+e['n']); own=C[e['n'].split('_')[2][:2]]
        r=run(s,own,e)
        if r: G['standing' if e['v0']<=1 else 'rolling' if 2<=e['v0']<=12 else 'x' ].append(r) if e['v0']<=1 or 2<=e['v0']<=12 else 0
    for g,L in G.items():
        print(g,len(L)); 
        for k in ['rec',*cands]: print('  %-16s'%k,'mean req over drop %.1f | second half %.1f | at rpm minimum %.1f | lowest floor %.1f'%tuple(st.median(x[k][i] for x in L) for i in range(4)))
