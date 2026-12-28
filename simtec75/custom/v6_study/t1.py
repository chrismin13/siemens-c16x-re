from c import *
from g2 import lon,gear,G
from scipy.signal import butter,filtfilt
from scipy.ndimage import uniform_filter1d
def tips(s,a,g):
    """pickups: est rises >=20 Nm within .7 s with clutch out"""
    es=savgol_filter(s.est,5,1); N=len(es); ev=[]; i=100
    b,al=butter(2,5/50); A=None if a is None else np.where(np.isnan(a),np.nan,filtfilt(b,al,np.nan_to_num(a)))
    while i<N-220:
        if es[i+50]-es[i]>=20 and es[i+5]-es[i]>=2 and np.nansum(s.cl[i-30:i+110])==0 and s.v[i]>4 and not s.gap[i-40:i+150].any() and g[i-20:i+120].max()>0 and s.pedal[i+20]>=s.pedal[i]:
            # pedal onset: last time pedal was at local min before
            j=i-int(np.argmin(s.pedal[i-60:i+1][::-1])); 
            e=dict(n=s.n,t=s.t[j],i=j,gear=int(np.median(g[i:i+100])),rpm=s.rpm[j],ped0=s.pedal[j],ped1=s.pedal[j:j+100].max(),v=s.v[j],
              est0=es[j-15:j].mean(),cut=np.nanmax(s.cut[j-15:j+5]),lpg=np.nanmean(s.lpg[j:j+5]))
            seg=es[j:j+150]; z=np.where(seg>0)[0]; e['tz']=z[0]*10 if len(z) else np.nan
            e['emax']=seg.max(); e['slope']=max((seg[k+10]-seg[k])/.1 for k in range(0,110))
            p=s.pedal[j:j+100]; e['t80']=np.argmax(p>=.8*p.max())*10; e['ped_z']=p[min(z[0],99)] if len(z) else np.nan
            # est sag while request holds
            r=s.req[j:j+150]; sag=0
            for k in range(3,120):
                q=np.argmin(seg[k:k+30]); d=seg[k]-seg[k+q]
                if d>sag and r[k+q]>=r[k]-1.5: sag=d;e['tsag']=k*10
            e['sag']=sag
            rr=s.rpm[j:j+130]; e['rev']=max(rr[k]-rr[k:k+18].min() for k in range(0,110))
            if A is not None and not np.isnan(A[j-20:j+150]).any():
                x=A[j:j+150]; # first peak then dip then recover
                best=0
                for k in range(8,100):
                    if x[k]>=x[max(0,k-5):k+6].max()-1e-9:
                        for q in range(k+5,min(k+50,140)):
                            if x[q]<=x[q-5:q+6].min()+1e-9:
                                d=min(x[k]-x[q],x[q:q+45].max()-x[q])
                                if d>best: best=d; e['adip_t']=(k*10,q*10)
                e['adip']=best; e['jerk']=max((x[k+8]-x[k])/.08 for k in range(0,110)); e['arise']=x.max()-A[j-15:j].mean()
            ev.append(e); i=j+130 if j+130>i else i+60; continue
        i+=2
    return ev
if __name__=='__main__':
    allv=[]
    for n in D:
        s=load(n); a=lon(s); g=gear(s); e=tips(s,a,g); allv+=e; print(n,len(e),sum('adip' in x for x in e))
    pickle.dump(allv,open('tips.pk','wb'))
