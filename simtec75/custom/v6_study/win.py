"""Every clean pickup from overrun through the firmware air loop, 6 s run-in, several what-ifs. Aligned on recorded torque crossing zero."""
import sys; from multiprocessing import Pool
from drv import *
Q=[p for p in pickle.load(open('dl.pk','rb')) if p['gear'] in (2,3) and p['est0']<-3]
S={}
flat=np.full_like(EXW,144.); pre=EXW.copy(); pre[:,0]=pre[:,1]=pre[:,2]
def one(j):
    p=Q[j]; n=p['n']; ver=n.split('_')[2].split('-')[0]
    if n not in S: S.clear(); s=load(n); S[n]=(s,request(s,ver))
    s,q=S[n]; i=p['i']; a,b=max(0,i-600),i+190; out={}
    w0=s.rpm.copy()
    for k,kw,sm in (('stock',{},0),('ex flat 10',dict(exmap=flat),0),('ex pre-placed',dict(exmap=pre),0),('cams frozen',dict(cams=(213,171)),0),('smooth rpm',{},1)):
        s.rpm=savgol_filter(w0,61,1) if sm else w0
        O=drive(s,q,Plant(stop=0,learnt=0),ver=ver,i0=a,i1=b,**kw); out[k]=O[i-60-a:i+130-a,1]-s.loss[i-60:i+130]-.5
        if k=='stock': out['ex']=(171-O[i-60-a:i+130-a,5])*.375
    s.rpm=w0; out.update(req=s.req[i-60:i+130],ramp=q[i-60:i+130],est=s.est[i-60:i+130],rpm=w0[i-60:i+130],ped=s.pedal[i-60:i+130]); return out
if __name__=='__main__':
    order=sorted(range(len(Q)),key=lambda j:Q[j]['n'])
    with Pool(7) as pool: R=pool.map(one,order,chunksize=4)
    pickle.dump(([Q[j] for j in order],R),open('win.pk','wb')); print(len(R))
