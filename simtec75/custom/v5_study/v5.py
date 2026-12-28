from ramp import *
from v5map import bld,prog,stock,ip1
def mk(g):
    def f(rpm,p,l2):
        if p<=0: return 0.
        if p>=100: return 100.
        v=bld._pedal_shape(rpm,p,l2,
          base=ip1([0.0,0.4,2.4,5.1,7.5,10.2,12.5,14.9,20.0,30.2,40.0,50.2,60.4,80.4,100.0],[0.0,1.3,4.7,9.3,14.3,19.8,24.8,29.8,40.5,60.0,75.5,87.0,94.5,99.3,100.0],p),
          lift=ip1(bld.LIFT_X,[0.0,1.4,7.5,11.5,14.0,15.5,16.0,14.5,9.8,5.0,1.0,0.0],p),
          lo=ip1([2500.,4000.,5000.,6000.,6800.],[1.0,.87,.74,.56,.44],rpm),hi=ip1([2500.,4000.,6800.],[1.0,.97,.92],rpm),blend_y=[0,.12,.42,.78,1.0])
        G=ip1([1000.,1200.,1400.,1600.,2000.,2400.,2800.,3200.,4000.],g,rpm)
        w=1. if p<=8 else 0. if p>=25 else .5*(1+math.cos(math.pi*(p-8)/17))
        c=bld.interp2d(l2["rpm"],l2["ped_pct"],l2["z"],rpm,p)
        return min(v*(1-w*(1-G)), c*.88 if c<=20 else 100)
    return f
import math,copy
def newcal(f):
    c=copy.copy(C['v4']); da,rx,py,z=bld.build_pedal_map_for_desc(prog,stock,0x921CC,f); c.rpm,c.ped,c.z=rx,py,z; return c
def table(c):
    zs=[]
    for r in(1200,1400,1600,1800,2000,2400,2800,3200):
        a=TY[round(r/400)*400] if r%400==0 else tuple((TY[r-200][i]+TY[r+200][i])/2 for i in(0,1))
        z=next(p/20 for p in range(1,2000) if net(c,r,p/20*2.55,*a)>0); zs.append('%d: %.1f%%(%.1f)'%(r,z,(net(c,r,(z+4)*2.55,*a))/4))
    return ' '.join(zs)
G5=[1.0,1.02,1.08,1.13,1.0,.93,.92,.91,.80]
if __name__=='__main__':
    for k in('stock','v2','v3','v4'): print(k,table(C[k]))
    for g in(G5,[1.0,1.02,1.08,1.15,1.04,.95,.91,.90,.80]):
        c=newcal(mk(g)); print('v5',g,table(c))
        for r,row in zip(c.rpm,c.z):
            if 700<r<4100: print('  ',r,[round(v/655.35,1) for v in row][:11])
