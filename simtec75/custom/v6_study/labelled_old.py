"""Older labelled pickups with the shaft-push measure; and damper vs torque estimate in the hard presses."""
from labelled import *
import re
src=open(os.environ['PYTHONPATH']+'/t2.py').read().split("f=lambda")[0]; exec(src)
from scipy.stats import mannwhitneyu
def met(s,i,g):
    r=G[g-1]/3.6/(1000*W); P=push(s)[i-20:i+130]/(1654*r); y=P[20:]; b=P[:15].mean()
    d,pk,tr,k=dbl(y[:115]); rp=s.rpm[i:i+130]
    return dict(dip=d,lost=d/max(pk-b,.15),pk=pk,tr=tr-b,fall=max(rp[k]-rp[k:k+25].min() for k in range(10,105)),build=(s.est[i+15:i+115]-s.est[i:i+100]).max()/.15,start=s.est[i-8:i+1].mean(),rpm=s.rpm[i],gear=g,ped=s.pedal[i:i+130].max())
if __name__=='__main__':
    s=load(n); a=lon(s); A=gf(np.nan_to_num(a),2); O=np.load(f'aj_{n}.npy')
    for t0 in ('23:56:17.2','23:54:58.7'):
        i=np.searchsorted(s.t,T(t0)); print(t0,'t: est, damper, osc, rpm'); print(' '.join('%.2f:%.0f/%.0f/%.0f/%.0f'%(k/100,s.est[i+k],O[i+k,0],O[i+k,1],s.rpm[i+k]) for k in range(20,110,3)))
    R=[]
    for h,l,w in EV:
        i=np.searchsorted(s.t,T(h)); j=i
        while s.pedal[i+3]<=s.pedal[i]+1 and i<j+60: i+=1
        R.append(dict(met(s,i,2),l=l[0] if l!='bad0' else 'o',h=h,w=w,new=1))
        b=A[i-15:i].mean(); 
        if not np.isnan(a[i-20:i+130]).any():
            y=A[i:i+130]; d,pk,tr,k=dbl(y); R[-1]['plost']=d/max(pk-b,.15)
    E=pickle.load(open('tau.pk','rb')); C={}
    for lab in L:
        for x in L[lab].split('\n'):
            nn,t=x.split(); c=[]
            for e in E:
                if e['n'].endswith(nn):
                    TT=time.mktime(time.strptime(time.strftime('%Y-%m-%d ',time.localtime(e['t']))+t,'%Y-%m-%d %H:%M:%S'))
                    if -6.5<e['t']-TT<.7: c.append((e['t'],e))
            if not c: continue
            e=c[-1][1]
            if e['n'] not in C: C[e['n']]=load(e['n'])
            q=C[e['n']]; i=e['i']
            if e['gear']<1 or (q.cl[i:i+130]==1).any(): continue
            R.append(dict(met(q,i,e['gear']),l='x' if lab=='bad' else 'o',h=nn+' '+t,w='',new=0))
    for r in sorted(R,key=lambda r:(-r['new'],r['l'],-r['dip'])): print(r['l'],'%-22s g%d %4.0f ped%3.0f start%5.0f build%4.0f | dip %.2f lost %3.0f%% trough %5.2f fall %3.0f phone lost %s  %s'%(r['h'],r['gear'],r['rpm'],r['ped'],r['start'],r['build'],r['dip'],100*r['lost'],r['tr'],r['fall'],'%.0f%%'%(100*r['plost']) if 'plost' in r else '-',r['w']))
    for nm,sel in (('new',lambda r:r['new']),('old',lambda r:not r['new']),('all',lambda r:1)):
        for k in ('dip','lost','fall','build','start','tr'):
            b=[r[k] for r in R if r['l']=='x' and sel(r)]; o=[r[k] for r in R if r['l']=='o' and sel(r)]
            u=mannwhitneyu(b,o); print(nm,k,'bad n%d %.2f good n%d %.2f  AUC %.2f p %.3f'%(len(b),np.median(b),len(o),np.median(o),u.statistic/len(b)/len(o),u.pvalue))
