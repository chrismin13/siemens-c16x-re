"""Sizes Sport for v5: where drive begins, neutral slope, L2 margin and tip-ins, with the Sport maps and ramps of each version."""
from fin import *
SPORT_MOV=next(a for a,n in bld.MANUAL_PEDAL_DESCS if n=='m_pedal_man_sport_moving')
l2=bld.sv.extract_l2_pedal_map(stock)
def sportcal(f):
    c=copy.copy(C['v4']); da,rx,py,z=bld.build_pedal_map_for_desc(prog,stock,SPORT_MOV,f); c.rpm,c.ped,c.z=rx,py,z; return c
def shape(g):
    return lambda r,p,l: 0. if p<=0 else 100. if p>=100 else bld._v5_light_pedal(bld._v4_sport_shape(r,p,l),r,p,l,g)
def slope(c,r,p):
    a=lambda q:tuple(TY[q//400*400][i]+(TY[min(4000,q//400*400+400)][i]-TY[q//400*400][i])*(q%400)/400 for i in(0,1))
    return (net(c,r+200,p*2.55,*a(r+200))-net(c,r-200,p*2.55,*a(r-200)))/.4
def row(c):
    o=[]
    for r in(1200,1400,1600,1800,2000,2200,2400,2800,3200):
        q=r//400*400; L=[TY[q][i]+(TY[min(4000,q+400)][i]-TY[q][i])*(r%400)/400 for i in(0,1)]
        z=next(p/20 for p in range(1,2000) if net(c,r,p/20*2.55,*L)>0)
        o.append('%d: %.1f%% %+.1f'%(r,z,slope(c,r,z)))
    return ' | '.join(o)
def margin(c):
    w=(-1e9,)
    for r in range(600,6800,50):
        for p in range(1,240):
            lim=bld.interp2d(l2['rpm'],l2['ped_pct'],l2['z'],r,p/2.55)
            if lim<99.9: w=max(w,(round(c.D(r,p)*100-lim,2),r,round(p/2.55,1)))
    return w
N=[1.0,1.02,1.08,1.15,.98,.89,.85,.82,.75]
cand={'v5 Normal factor':N}
if __name__=='__main__':
    cals={'v2 sport':sportcal(bld.eval_pedal_demand_v2_sport),'v3 sport':sportcal(bld.eval_pedal_demand_v3_sport),'v4 sport':sportcal(bld.eval_pedal_demand_v4_sport)}
    for k,g in cand.items(): cals[k]=sportcal(shape(g))
    cals['(v5 Normal)']=newcal(bld.eval_pedal_demand_v5)
    for k,c in cals.items(): print('%-18s'%k,row(c)); print(' '*18,'L2 margin',margin(c))
    s2,s3,s4,s5=(cals[k] for k in('v2 sport','v3 sport','v4 sport','v5 Normal factor'))
    cf_.clear(); cf_.update({'v2 S 3/6/6':(s2,damp(3,6,6)),'v4 S 6/10/8':(s4,damp(6,10,8)),'v5 S 6/10/8':(s5,damp(6,10,8)),
      'v5 S 3/7/12':(s5,damp(3,7,12)),'v5 S 3/8/16':(s5,damp(3,8,16)),'v5 S 3/8/20':(s5,damp(3,8,20)),'v5 S 6/8/20':(s5,damp(6,8,20)),
      'v5 N 9/10/24':(cals['(v5 Normal)'],damp(9,10,24)),'v4 N 9/14/12':(C['v4'],M['v4'])})
    tab(.18,3.6); tab(.12,3.0)
