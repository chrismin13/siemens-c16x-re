import sys,statistics as st
from load import *
from datetime import datetime
def hhmm(t): return datetime.fromtimestamp(t).strftime('%H:%M:%S')
# first-gear engagement: clutch switch 1->0 with pedal>0 within +-, speed <=14, settling into gear1 (ratio) or v<15
def launches(s):
    T,V=s.t['can_clutch'],s.v['can_clutch']; out=[]
    for i in range(1,len(T)):
        if V[i-1]==1 and V[i]==0 and T[i]-T[i-1]<.4:
            t=T[i]; 
            # last press start
            j=i-1
            while j>0 and V[j]==1: j-=1
            t0=T[j+1]
            v1=s.at('speed_kmh',t,.5); r1=s.at('rpm',t,.5)
            if v1 is None or r1 is None or not r1: continue
            # gear 1 afterwards
            g=[]
            for k in range(3,20):
                u=t+.1*k
                vv,rr=s.at('speed_kmh',u,.5),s.at('rpm',u,.5)
                if vv and rr and vv>=5: g.append(1000*vv/rr)
            if not g or not 6.5<st.median(g)<9.3: continue
            # pedal use window: from first pedal>0 before release
            w=s.window('pedal_pct',t-4,t+.3); 
            if not w[0] or max(w[1])<1: continue
            # start of slip: last time pedal turned >0
            k=len(w[0])-1
            while k>0 and w[1][k]>0: k-=1
            tp=max(w[0][k],t0)
            v0=s.at('speed_kmh',tp,.5)
            out.append(dict(t=t,tp=tp,v0=v0,rel=r1))
    return out
if __name__=='__main__':
    allr=[]
    for n in SES:
        s=load(n)
        if 'can_clutch' not in s.t: continue
        for e in launches(s):
            a,b=e['tp'],e['t']+.4
            r=s.window('rpm',a,b); p=s.window('pedal_pct',a,b); q=s.window('tq_target_nm',a,b); c=s.window('tq_actual_nm',a,b)
            if len(r[1])<20: continue
            ipk=max(range(len(r[1])),key=lambda i:r[1][i]); 
            after=r[1][ipk:]; m=min(after); im=ipk+after.index(m); tm=r[0][im]
            e.update(ses=n[-9:]if 0 else n[5:],pk=r[1][ipk],mn=m,drop=r[1][ipk]-m,ped=max(p[1]),pm=s.at('pedal_pct',tm,.2),qm=s.at('tq_target_nm',tm,.2),cm=s.at('tq_actual_nm',tm,.2),
              gap=sum(x for x in [ (s.at('tq_target_nm',tm-.01*k,.2)or 0)-(s.at('tq_actual_nm',tm-.01*k,.2)or 0) for k in range(30)])/30, dur=e['t']-e['tp'], tgt=s.at('idle_target_rpm',tm,.5), lpg=s.at('lpg',tm))
            allr.append(e)
    for prof in ('stock','v2','v3'):
        for lab,f in (('v0<=1',lambda v:v<=1),('2-3',lambda v:1<v<3),('3-7',lambda v:3<=v<=7),('>7',lambda v:v>7)):
            L=[e for e in allr if prof in e['ses'] and e['v0'] is not None and f(e['v0'])]
            if L:
                md=lambda k:round(st.median(e[k] for e in L if e[k] is not None),1)
                print(prof,lab,len(L),'ped',md('ped'),'peak',md('pk'),'min',md('mn'),'drop',md('drop'),'req@min',md('qm'),'act@min',md('cm'),'gap300ms',md('gap'),'dur',md('dur'),'min<700:',sum(e['mn']<700 for e in L),'drop>300',sum(e['drop']>300 for e in L))
    import json; json.dump(allr,open(S/'launch.json','w'))
