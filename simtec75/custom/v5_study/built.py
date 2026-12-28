"""Final check on the built v5 image: everything (maps, ramps, reserve limits and fades) is read from the .dr file, not from the study."""
import struct
from fin import *
import cf, roll, styles, jumpy
b5=cf.Cal('v5'); img=b5.b; m5=model(b5)
u8=lambda a:img[a-0x70000]; u16=lambda a:struct.unpack_from('<H',img,a-0x70000)[0]
roll.SET['v5']=(u8(0x7045E),u8(0x7045D),u16(0x705A8)/65535,u16(0x705AA)/65535); dn=u16(0x70594)
if __name__=='__main__':
    print('from image: reserve',roll.SET['v5'],'hand-over',dn,'passes',[m5.damping[k]['z'][0][0] for k in('tipin_z1','tipin_z2','tipin_z3')])
    cf_.clear(); cf_.update({'v2':(C['v2'],M['v2']),'v3':(C['v3'],M['v3']),'v4':(C['v4'],M['v4']),'v5 image':(b5,m5)})
    tab(.18,3.6); tab(.12,3.0); tab(.22,4.2)
    J=[(mm,r,g,jumpy.cutlen(load('2026-'+mm['n']),mm['t'])) for mm,r,g in P]; J=[x for x in J if x[3] is not None]
    for k,(c,m) in cf_.items():
        R=[jumpy.run(r,mm,g,c,m,dn if 'v5' in k else 360,d) for mm,r,g,d in J]
        print('out of cut (%d)'%len(J),k,'first 50 ms %.1f Nm, jerk %.1f, p90 %.1f'%(st.median(x['step50'] for x in R),st.median(x['jerk'] for x in R),sorted(x['jerk'] for x in R)[80]))
    for s,k in styles.ST.items():
        for n,c,m in(('v4 slowed from traffic',C['v4'],'v4'),('v5 image',b5,'v5')):
            print('rolling, %-24s %-22s'%(s,n),[round(min(z[1] for z in roll.drive(v,m,arrived='rolling',c=c,**k))) for v in(0,2,3,4,6,8,10,12)])
