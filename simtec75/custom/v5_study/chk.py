from sim import *
l2=bld.sv.extract_l2_pedal_map(stock)
for k,c in(('v3',C['v3']),('v4',C['v4']),('v5',v5c)):
    w=-1e9;wr=None
    for r in range(600,6800,50):
        for p in range(1,240):
            d=c.D(r,p)*100; lim=bld.interp2d(l2['rpm'],l2['ped_pct'],l2['z'],r,p/2.55)
            if lim<99.9 and d-lim>w: w=d-lim;wr=(r,round(p/2.55,1),round(d,1),round(lim,1))
    # smoothness: biggest ratio of adjacent pedal slopes 5..60%
    print(k,'worst margin to L2 ceiling %.2f points at'%w,wr)
def slope(c,r,p): # local neutral slope Nm/krpm +-200
    a=lambda q:tuple(TY[q//400*400][i]+(TY[min(4000,q//400*400+400)][i]-TY[q//400*400][i])*(q%400)/400 for i in(0,1))
    return (net(c,r+200,p*2.55,*a(r+200))-net(c,r-200,p*2.55,*a(r-200)))/.4
print('neutral hold: slope at the pedal that balances, Nm per 1000 rpm (negative = self-steadying)')
for r in(1400,1600,1800,2000,2200,2400,2800,3200):
    o=[]
    for k,c in(('v3',C['v3']),('v4',C['v4']),('v5',v5c)):
        q=r//400*400; L=[TY[q][i]+(TY[min(4000,q+400)][i]-TY[q][i])*(r%400)/400 for i in(0,1)]
        z=next(p/20 for p in range(1,2000) if net(c,r,p/20*2.55,*L)>0); o.append('%s %.1f%% %.1f'%(k,z,slope(c,r,z)))
    print(r,o)
for r,row in zip(v5c.rpm,v5c.z):
    if 700<r<4500: print(r,[round(v/655.35,1) for v in row][:12])
