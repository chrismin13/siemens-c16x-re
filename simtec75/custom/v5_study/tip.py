from res import *
def tips(s):
    T,P=s.t['pedal_b6'],s.v['pedal_b6']; out=[]
    z=T[0]
    for i in range(1,len(T)):
        if P[i]==0:
            if P[i-1]!=0: z=T[i]
        elif P[i-1]==0:
            t=T[i]
            if t-z<.3: continue
            v=s.at('speed_kmh',t,.5)
            if not v or v<14: continue
            if any(s.window('can_clutch',t-.3,t+1.0)[1]) or any(s.window('can_brake',t+.1,t+1)[1]): continue
            if 'can_clutch' not in s.t: continue
            p=s.window('pedal_b6',t+.1,t+1)[1]
            if len(p)<80 or min(p)==0 or max(p)<13: continue
            R=s.window('rpm',t-.1,t+1.2); 
            if len(R[0])<100: continue
            q0=s.at('tq_actual_nm',t,.1)
            if q0>-3: continue
            out.append((t,v))
    return out
def grid(s,k,t,a,b,dt=.01):
    n=round((b-a)/dt); return [s.at(k,t+a+dt*i,.2) for i in range(n)]
def met(s,t,own):
    c=grid(s,'tq_actual_nm',t,0,1.2); q=grid(s,'tq_target_nm',t,0,1.2)
    p=grid(s,'pedal_b6',t,0,1.2)
    r1=next((i for i in range(120) if c[i]>c[0]+2),None); z=next((i for i in range(120) if c[i]>0),None)
    if z is None or z>105: return None
    sl=lambda x,n:max((x[i+n]-x[i])/(n*.01) for i in range(0,120-n))
    # slope in the 100 ms after zero crossing vs before
    post=max((c[i+8]-c[i])/.08 for i in range(z,min(110,z+25)))
    pre=(c[z]-c[r1])/max(.01,(z-r1)*.01) if r1 is not None else None
    # residual rpm osc: detrended sd .3..1.2 after t (quadratic detrend)
    R=grid(s,'rpm',t,.3,1.5)
    return dict(d1=r1*10 if r1 is not None else None,z=z*10,s100=sl(c,10),s50=sl(c,5),post=post,pre=pre,rise=max(c)-c[0],end=max(c),pz=p[z]/2.55,pmax=max(p)/2.55,osc=detr(R),rpm=s.at('rpm',t),cut=s.at('can_cut',t-.03,.3),dQ=sl(q,10))
def detr(y):
    if None in y: return None
    n=len(y); xs=[(i-n/2)/n for i in range(n)]
    import itertools
    # quad LSQ via normal eq
    A=[[sum(x**(i+j) for x in xs) for j in range(4)] for i in range(4)]; B=[sum(v*x**i for x,v in zip(xs,y)) for i in range(4)]
    for i in range(4):
        for j in range(i+1,4):
            f=A[j][i]/A[i][i]; A[j]=[a-f*b for a,b in zip(A[j],A[i])]; B[j]-=f*B[i]
    c=[0]*4
    for i in (3,2,1,0): c[i]=(B[i]-sum(A[i][j]*c[j] for j in range(i+1,4)))/A[i][i]
    return (sum((v-sum(c[k]*x**k for k in range(4)))**2 for x,v in zip(xs,y))/n)**.5
if __name__=='__main__':
    X={}
    for n in SES:
        s=load(n); pr=n.split('_')[2][:2]; pr='stock' if pr=='st' else pr
        if 'can_clutch' not in s.t: continue
        for t,v in tips(s):
            m=met(s,t,None)
            if m: m.update(n=n[5:],t=t,v=v,lpg=s.at('lpg',t)); X.setdefault(pr,[]).append(m)
    for lab,f in (('all',lambda m:1),('light rise<45',lambda m:m['rise']<45),('rise 45-90',lambda m:45<=m['rise']<90),('cut',lambda m:m['cut']),('no cut',lambda m:not m['cut']),('rpm>=1900',lambda m:m['rpm']>=1900),('rpm<1900',lambda m:m['rpm']<1900)):
        for pr,L in X.items():
            L=[m for m in L if f(m)]
            if len(L)<4: continue
            print('%-14s %-6s n=%3d'%(lab,pr,len(L)),' '.join('%s=%.0f'%(k,st.median(m[k] for m in L if m[k] is not None)) for k in('d1','z','pre','post','s50','s100','rise','pz','pmax','osc','rpm')))
    import pickle; pickle.dump(X,open(S/'tips.pkl','wb'))
