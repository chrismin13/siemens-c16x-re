from launch2 import *
import struct,bisect
from tools.ecudash import cal
P=str(REPO/'ecu/simtec75/custom')+'/'
def ip(xs,ys,x):
    if x<=xs[0]: return ys[0]
    if x>=xs[-1]: return ys[-1]
    i=bisect.bisect_right(xs,x)-1
    return ys[i]+(ys[i+1]-ys[i])*(x-xs[i])/(xs[i+1]-xs[i])
class Cal:
    def __init__(self,k):
        b=self.b=open(P+('stock/SA58300A.dr' if k=='stock' else f'out/SA58300A_custom_{k}.dr'),'rb').read()
        _,self.rpm,self.ped,self.z=cal._load(b,'w2',0x921CC)
        d,x=cal.sm.desc(0x92274,2); self.rx=cal.sm.axis_w(x); self.k=[v-32768 for v in struct.unpack_from('<%dH'%len(self.rx),b,d-0x70000)]
        self.fk=b[0x12b]; self.lo=struct.unpack_from('<H',b,0x696)[0]
        self.capk,self.maxk=struct.unpack_from('<HH',b,0x80a)
    def D(self,rpm,p): return ip(self.rpm,[ip(self.ped,r,p) for r in self.z],rpm)/65536
    def raw(self,ratio): return max(-4096,ip(self.rx,self.k,ratio))
def track(s,c,a,b,fk=None,lo=None):
    """10 ms list of (t, filtered k, selected k)"""
    fk=fk or c.fk; lo=lo or c.lo
    T,R=s.window("rpm",a,b); f=0; out=[]; n=3; sel=0
    for t,r in zip(T,R):
        idle=s.at('can_idle',t,.3); tgt=s.at('idle_target_rpm',t,1) or 780
        ratio=8192*r/tgt; n+=1
        if idle or n%4==0:
            k=c.raw(ratio); d=k-f; f+= (1 if d>0 else -1)*max(1,round(abs(d)*fk/256)) if d else 0
            pl=not idle and not s.at('can_cut',t,.3) and (s.at('pedal_b6',t,.3) or 0)>0
            sel=k if (not pl or ratio<lo or ratio>24576) else f
        out.append((t,f,sel))
    return out
if __name__=='__main__':
    # validate against E4DA reads
    for n in SES:
        s=load(n)
        if 'antistall_k' not in s.t or 'can_idle' not in s.t: continue
        c=Cal(n.split('_')[2][:2]); er=[];er0=[]
        for t,v in zip(s.t['antistall_k'],s.v['antistall_k']):
            if (s.at('pedal_b6',t,.2) or 0)<1 or s.at('can_idle',t,.3) or not 600<(s.at('rpm',t,.2)or 0)<2300: continue
            tr=track(s,c,t-12,t)
            if len(tr)<900: continue
            er.append(abs(tr[-1][2]/4096-v)); er0.append(abs(c.raw(8192*s.at('rpm',t)/(s.at('idle_target_rpm',t,1)or 780))/4096-v))
        if er: print(n,len(er),'filter replay err med %.3f p90 %.3f | raw(no filter) med %.3f p90 %.3f'%(st.median(er),sorted(er)[int(.9*len(er))],st.median(er0),sorted(er0)[int(.9*len(er0))]))
