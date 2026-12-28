"""The ECU's own anti-jerk code (0d2758 + 0d23ee) over recorded drives."""
import os,sys; sys.path.insert(0,os.environ['EHU'])
from c import *
from g2 import gear
from tools.simtec_emu.cpu import Cpu
from tools.calsim import engine
from multiprocessing import Pool
class AJ:
    def __init__(self,cal=None):
        c=self.c=Cpu(None,cal or engine.load('stock').data); c.b[0xCBBA]=0; c.bit('FD40',13,1); c.bit('FD70',11,1); c.call(0xD23EE); c.bit('FD70',11,0); self.k=0
    def step(self,rpm,ind,loss,want_ind,g,engaged=True,idle=False):
        c=self.c; self.k+=1
        if self.k%10==0 and c['F626']:              # 100 ms scheduler: hold timer, then expiry flag
            c['F626']=c['F626']-1
            if c['F626']==0: c.bit('FD70',15,1)
        c['E15A']=int(rpm); c.b[0xCADA]=int(rpm)>>5; c.b[0xCBC2]=int(g)
        c.s['E506']=int(ind*32); c.s['E646']=int(-loss*32); c.s['E592']=int(want_ind*32)
        c.bit('FD40',13,int(engaged)); c.bit('FD4E',2,int(idle))
        c.call(0xD2758); c.call(0xD23EE)
        return c.s['E5FA']/32, c.s['E5FC'], c.bit('FD70',10), c.bit('FD70',12)
def run(n):
    s=load(n); g=gear(s); a=AJ(); idl=np.nan_to_num(s.idl)>0; cl=np.nan_to_num(s.cl)>0
    O=np.array([a.step(s.rpm[i],s.est[i]+s.loss[i]+.5,s.loss[i]+.5,max(0,s.req[i]+s.loss[i]+.5),g[i],engaged=g[i]>0 and not cl[i],idle=idl[i]) for i in range(len(s.t))],np.float32)
    np.save(f'aj_{n}.npy',O); r=[n]
    if 'antijerk_tq_nm' in s.o:
        ts,v=s.o['antijerk_tq_nm']; k=np.searchsorted(s.t,ts).clip(0,len(s.t)-1); m=(g[k]>0)&~cl[k]
        r.append('reads in gear %d: logged acting %.1f%%, emulated %.1f%%; both zero or same sign %.0f%%'%(m.sum(),100*(np.abs(v[m])>.5).mean(),100*(np.abs(O[k[m],0])>.5).mean(),100*(np.sign(np.round(v[m]))==np.sign(np.round(O[k[m],0]))).mean()))
    for gg in (1,2,3,4):
        m=(g==gg)&~cl&~idl
        if m.sum()>500: r.append('g%d active %.1f%% |osc|>30: %.1f%% >55: %.1f%%'%(gg,100*O[m,2].mean(),100*(abs(O[m,1])>30).mean(),100*(abs(O[m,1])>55).mean()))
    return ' | '.join(r)
if __name__=='__main__':
    with Pool(7) as p: print('\n'.join(p.map(run,D,chunksize=1)))
    from tools.calsim import engine as e; import struct; b=e.load('stock').data; n=b[0x483e]; print('torque axis (Nm indicated)',[x/32 for x in struct.unpack_from('<9H',b,0x483e)])
    Q,R=pickle.load(open('win.pk','rb')); C={}
    for g in (2,3):
        osc=[];act=[];tq=[]
        for p in Q:
            z=np.where(p['T'][60:]>0)[0]
            if p['gear']!=g or not len(z) or z[0]>60: continue
            if p['n'] not in C: C[p['n']]=np.load(f"aj_{p['n']}.npy")
            i=p['i']+z[0]; o=C[p['n']][i-10:i+80]; osc.append(np.abs(o[:,1]).max()); act.append(o[:,2].max()); tq.append(o[:,0].min())
        print('gear',g,'pickups',len(osc),'peak |oscillation| rpm: median %.0f, 80%% %.0f, max %.0f'%(np.median(osc),np.percentile(osc,80),max(osc)),'| anti-jerk woke up in %d'%sum(act),'| strongest cut median %.1f'%np.median(tq))
