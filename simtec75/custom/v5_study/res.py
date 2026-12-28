from cf import *
def blend(s,t,up=328,dn=3277,lo=3,hi=7,back=90):
    T,V=s.window('speed_kmh',t-back,t); w=None
    # start: unknown -> use first extreme
    w=65535 if V and V[0]>hi else 0
    for i in range(1,len(T)):
        n=(T[i]-T[i-1])/.02
        if V[i-1]<lo: w=max(0,w-dn*n)
        elif V[i-1]>hi: w=min(65535,w+up*n)
    return w/65535
def series(s,lo,hi,dn,up):
    T,V=s.t['speed_kmh'],s.v['speed_kmh']; w=65535. if V[0]>hi else 0.; o=[]
    for i in range(len(T)):
        if i:
            n=min(50,(T[i]-T[i-1])/.02)
            if V[i-1]<lo: w=max(0,w-dn*n)
            elif V[i-1]>hi: w=min(65535,w+up*n)
        o.append(w/65535)
    return T,o
if __name__=='__main__':
    # validate
    er=[]
    for n in SES:
        s=load(n)
        for t,v in zip(s.t.get('standstill_blend_pct',[]),s.v.get('standstill_blend_pct',[])): er.append(abs(blend(s,t)*100-v))
    print('E4C4 replay n',len(er),'exact(<1%)',sum(x<1 for x in er)/len(er))
    D={}
    for e in A:
        if e['v0'] is None or e['d']<100 or 'stock' in e['n']: continue
        s=load('2026-'+e['n']); w=blend(s,e['t1']); w2=blend(s,e['t2'])
        a,b=e['t1'],e['t2']; T,Q=s.window('tq_target_nm',a,b); CC=s.window('tq_actual_nm',a,b)[1]
        g=[x-y for x,y in zip(Q,CC)]; h=len(g)//2
        rise=Q[-1]-min(Q)
        th=s.window('throttle_pct',a,b)[1]
        lab='reserve ON (w<.5)' if max(w,w2)<.5 else 'reserve OFF (w>.9)' if min(w,w2)>.9 else 'mid'
        lp='lpg' if e['lpg'] else 'pet'
        D.setdefault(lab,[]).append((st.mean(g[h:]),max(g[h:]),rise,e['d'],e['lo'],st.mean(th),e['p'],st.mean(Q),e['v0'],e['ddt'],e['n'],e['t1'],e['hi']))
    for k,L in D.items(): print(k,len(L),'gap2nd %.1f maxgap %.1f reqrise %.1f drop %.0f lo %.0f thr %.1f ped %.1f req %.1f v0 %.0f ddt %.2f'%tuple(st.median(x[i] for x in L) for i in range(10)),'lo<750 frac %.2f'%(sum(x[4]<750 for x in L)/len(L)))
    # matched on rpm hi & pedal
    on=D.get('reserve ON (w<.5)',[]);off=D.get('reserve OFF (w>.9)',[])
    M=[]
    for o in off:
        c=[x for x in on if abs(x[6]-o[6])<4 and abs(x[12]-o[12])<200]
        if c: M.append((o,st.median(x[3]for x in c),st.median(x[4]for x in c),st.median(x[0]for x in c),st.median(x[1]for x in c),len(c)))
    print('matched',len(M)); 
    for lab,i,j in(('drop',3,1),('lo',4,2),('gap',0,3),('maxgap',1,4)): print(lab,'off',round(st.median(m[0][i] for m in M),1),'on',round(st.median(m[j] for m in M),1),'off worse in',sum((m[0][i]>m[j])!=(lab=='lo') for m in M))
    for o in off: print(o[10],hhmm(o[11]),'v0',o[8],'ped %.0f'%o[6],'%d->%d'%(o[12],o[4]),'gap %.1f max %.1f reqrise %.0f'%o[:3])
