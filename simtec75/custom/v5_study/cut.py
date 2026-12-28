from ramp import *
X=pickle.load(open(S/'tips.pkl','rb')); R=[]
for pr in('stock','v2','v3'):
    for m in X[pr]:
        if not m['cut']: continue
        s=load('2026-'+m['n']); t=m['t']
        # cut duration
        T,V=s.window('can_cut',t-20,t); i=len(V)-1
        while i>0 and V[i]: i-=1
        dur=t-T[i]
        o=[]
        tx=next((u for u,v in zip(*s.window('can_cut',t,t+.5)) if not v),None)
        for k in range(0,45):
            u=t+.01*k; o.append(s.at('tq_actual_nm',u,.3)-s.at('tq_target_nm',u,.3))
        c0=s.at('tq_actual_nm',t,.2); j=max(s.at('tq_actual_nm',t+.01*k+.05,.3)-s.at('tq_actual_nm',t+.01*k,.3) for k in range(40))
        R.append((pr,dur,max(o),j,m['rpm'],m['pmax'],m['n'],t,s.at('lpg',t)))
for pr in('stock','v2','v3'):
  for lo,hi in((0,.6),(.6,1.2),(1.2,1.8),(1.8,20)):
    L=[r for r in R if r[0]==pr and lo<=r[1]<hi]
    if L: print(pr,'cut %.1f-%.1fs'%(lo,hi),'n',len(L),'actual above request, max: med %.1f p75 %.1f | biggest 50ms step med %.1f'%(st.median(x[2] for x in L),sorted(x[2] for x in L)[int(.75*len(L))],st.median(x[3] for x in L)),'rpm %.0f'%st.median(x[4] for x in L))
import math
def corr(a,b): ma,mb=st.mean(a),st.mean(b); return sum((x-ma)*(y-mb) for x,y in zip(a,b))/math.sqrt(sum((x-ma)**2 for x in a)*sum((y-mb)**2 for y in b))
L=[r for r in R if r[0]!='stock']; print('corr overshoot vs min(dur,1.8)',round(corr([min(x[1],1.8) for x in L],[x[2] for x in L]),2),'n',len(L))
for r in sorted(L,key=lambda r:-r[2])[:12]: print(r[6],hhmm(r[7]),'cut %.2fs over %.1f step %.1f rpm %d ped %.0f lpg %s'%(r[1],r[2],r[3],r[4],r[5],r[8]))
