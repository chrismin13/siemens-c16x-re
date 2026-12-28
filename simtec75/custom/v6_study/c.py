import pickle,glob,numpy as np,time,os
os.environ['TZ']='Europe/Athens'; time.tzset()
from scipy.signal import savgol_filter
D=sorted(os.path.basename(p)[:-3] for p in glob.glob('pk/*.pk'))
def clk(t): return time.strftime('%H:%M:%S',time.localtime(t))+f'{t%1:.2f}'[1:]
def fixt(t,ret=False):
    """undo USB batching: 100 Hz frames. A delivery gap is a real loss only when the arrival floor steps up."""
    from scipy.ndimage import minimum_filter1d,uniform_filter1d
    n=len(t); d=t-np.arange(n)*0.01; out=t.copy(); br=[0]
    for i in np.where(np.diff(t)>0.04)[0]+1:
        if t[i]-t[i-1]>1 or d[i:i+80].min()-d[max(br[-1],i-80):i].min()>.025: br.append(i)
    br.append(n); loss=np.zeros(n,bool)
    for a,b in zip(br[:-1],br[1:]):
        k=np.arange(b-a)*0.01; m=b-a
        if a>0: loss[a]=(t[a]-t[a-1])>.05
        if m<3: continue
        out[a:b]=k+uniform_filter1d(minimum_filter1d(d[a:b]+a*.01,min(100,m),mode='nearest'),min(100,m),mode='nearest')
    out=np.maximum.accumulate(out)
    return (out,loss) if ret else out
class S: pass
def load(n):
    o=pickle.load(open(f'pk/{n}.pk','rb')); s=S(); s.n=n; s.o=o
    t,s.gap=fixt(o['rpm'][0],True); s.t=t
    for k in ['rpm','pedal_pct','throttle_pct']: setattr(s,k.split('_')[0],o[k][1])
    t2=o['tq_actual_nm'][0]
    def ff(name,maxage=.4,src=None):
        ts,v=o.get(name,(np.array([0.]),np.array([np.nan])))
        i=np.searchsorted(ts,t,side='right')-1; r=np.where(i>=0,v[np.clip(i,0,None)],np.nan)
        r=np.where(t-ts[np.clip(i,0,None)]>maxage,np.nan,r); return r
    s.ff=ff
    # 0x120 frames pair with 0x110 by arrival order
    t12=fixt(t2)
    def ip(k): return np.interp(t,t12,o[k][1])
    s.est=ip('tq_actual_nm'); s.req=ip('tq_target_nm'); s.mx=ip('tq_max_nm'); s.loss=ip('tq_loss_raw')
    s.cl=ff('can_clutch',.25); s.br=ff('can_brake',.25); s.cut=ff('can_cut',.25); s.idl=ff('can_idle',.25)
    ts,v=o['speed_kmh']; s.v=np.interp(t,ts,v)
    s.lpg=ff('lpg',3)
    # smooth accel rpm/s, 70ms quadratic
    s.dr=savgol_filter(s.rpm,9,2,deriv=1,delta=.01)
    return s
