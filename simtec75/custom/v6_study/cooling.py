"""What do the thermostat and fan functions ask for? Runs the real code 0a9b12 + 0b559c (thermostat) and 0b623a (fan) with fixed inputs until it settles.

    python cooling.py stock v6 v6+td=96          # run it like lab6.py; td = c_thst_target_def, tn = c_thst_target_vnorm, in degC
"""
from lab6 import *
from tools.simtec_emu.driveloop import DriveLoop
R=lambda t:round((t+48)/.75)
KEYS['td']=lambda b,v:wr(b,0x7038D,[R(v[0])]); KEYS['tn']=lambda b,v:wr(b,0x70390,[R(v[0])])
CASES=[  # name, coolant, radiator outlet, rpm, torque Nm, gear, km/h, A/C on, A/C pressure raw, oil
 ('warming up',60,30,2000,40,3,50,0,30,50),('easy driving',96,60,2200,50,4,70,0,30,95),('traffic, fan off',99,85,785,10,0,0,0,40,95),('traffic, hotter',100.5,88,785,10,0,0,0,40,95),
 ('working it hard, radiator cool',97,60,4300,160,2,60,0,40,105),('working it hard, radiator hot',97.5,82,4300,160,2,30,0,40,105),('same, 100.5 C',100.5,86,4300,160,2,30,0,40,105),
 ('106.5 C, above the force-open',106.5,90,785,10,0,0,0,40,95),('112 C',112.5,95,785,10,0,0,0,40,95),
 ('A/C on, pressure 60',96,75,840,15,0,0,1,60,95),('A/C on, pressure 70',96,75,840,15,0,0,1,70,95),('A/C on, pressure 110',96,75,840,15,0,0,1,110,95),('A/C on, pressure 140',96,75,840,15,0,0,1,140,95)]
def run(name):
    e=DriveLoop(calibration=image(name),car=Car(),line=Line(),settle=2.5); c=e.c; ram=bytes(c.b); print('\n'+name)
    for n,ect,rad,rpm,nm,g,v,ac,p,oil in CASES:
        c.load(0,ram); c.bit('FD76',0,1); c.call(0xA9AF2); c.call(0xB5574); c.b[0xE681],c.b[0xE683],c.b[0xE685]=1,1,1; c.b[0xCBC1]=2; first=None
        for k in range(1500):
            c.b[0xCB55]=c.b[0xCB57]=R(ect); c['E46E']=round((ect+48)/.1875); c.b[0xCB5C]=R(rad); c.b[0xCB44]=c.b[0xCB4F]=R(25); c.b[0xCB19]=oil+40
            c.b[0xCADA]=rpm//32; c.s['CFF0']=nm*32; c.b[0xCBC5]=g; c.b[0xCBC6]=v; c.b[0xC741]=ac; c.b[0xC74D]=p; c.s8=None
            c.b[DIFF]=max(-128,min(127,R(ect)-R(rad)))&255
            c.call(0xA9B12); c.call(0xB559C); c.call(0xB623A)
        print('  %-34s coolant %5.1f: aims for %5.1f C, heater %3.0f %%, fan wanted: coolant %d, over target %d, A/C %d -> %d'%(n,ect,c.b[0xC7FA]*.75-48,c['D1C0']/655.36,c.b[0xC80A],c.b[0xC80B],c.b[0xC809],c.b[0xC808]))
if __name__=='__main__':
    import re
    DIFF=int(next(l.split('\t')[1] for f in ('26_temps_losses','18_loads','10_0c9','21_decomp_reading','06_0b2') for l in open(os.environ['EHU']+'/ecu/simtec75/re/symbols/%s.tsv'%f) if '\tv_ect_diff\t' in l),16)
    for n in sys.argv[1:]: run(n)
