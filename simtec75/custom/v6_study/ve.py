import os,sys; sys.path.insert(0,os.environ['EHU'])
from tools.drivelog.airpath import AirPath
m=AirPath()
BINS=[171,144,107,80,53]
def ve(rpm,cin,cex):
    for k in range(4):
        if cex>=BINS[k+1]: break
    s0,o0=m.ve(rpm,cin,4*k); s1,o1=m.ve(rpm,cin,4*(k+1)); w=(BINS[k]-cex)/(BINS[k]-BINS[k+1])
    return s0+(s1-s0)*w,o0+(o1-o0)*w
def nm(rpm,p,cin,cex):
    s,o=ve(rpm,cin,cex); f=max(0,p*s/2048-o); return m.base_nm(rpm,round(f*0xC000/(4*rpm)))
def pfor(rpm,n,cin,cex):
    s,o=ve(rpm,cin,cex); ch=m.charge(rpm,n); return (ch*rpm*4/0xC000+o)*2048/s
if __name__=='__main__':
    baro=0x2E2B; kpa=lambda p:p*101.3/baro
    print('indicated Nm at fixed manifold pressure; ex cam retard 0,10,24,34,39 deg  (intake adv 5 deg)')
    for rpm in (1250,1500,2000,2500,3000):
        for k in (30,40,50,60):
            print(rpm,k,'kPa',*('%6.1f'%nm(rpm,k/101.3*baro,203,x) for x in (171,144,107,80,67)))
    print('manifold pressure (kPa) needed for torque: cams parked(203,171) | light-load map (203,67) | cold map (150,144) | loaded (93,120)')
    for rpm in (1250,1500,2000,2500):
        for n in (10,22,40,60,80): print(rpm,n,'Nm ind',*('%5.1f'%kpa(pfor(rpm,n,*c)) for c in ((203,171),(203,67),(150,144),(93,120))))
