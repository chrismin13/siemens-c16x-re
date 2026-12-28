from tip import *
# typical loss and cap vs rpm in overrun/part load light pedal
B={}
for n in SES:
    s=load(n)
    for i in range(0,len(s.t['tq_loss_raw']),25):
        t=s.t['tq_loss_raw'][i]; r=s.at('rpm',t,.1); p=s.at('pedal_b6',t,.1); v=s.at('speed_kmh',t,.5)
        if r and p is not None and p<40 and v and v>12:
            B.setdefault(round(r/400)*400,[]).append((s.v['tq_loss_raw'][i],s.at('tq_max_nm',t,.1)))
TY={r:(st.median(x[0] for x in L)+.5,st.median(x[1] for x in L)) for r,L in B.items() if len(L)>50}
def net(c,rpm,p,L,cap,fk=None):
    mx=(cap+L)*c.maxk/c.capk-L; k=c.raw(8192*rpm/780)/4096; F=L*k; d=c.D(rpm,p); return min(cap,F+d*(mx-F))
if __name__=='__main__':
    print({k:TY[k] for k in sorted(TY)})
    print('pedal % where request crosses zero / Nm per 1% pedal there (avg next 5%) / neutral slope Nm per 1000rpm at 0 crossing')
    for r in (1200,1600,2000,2400,2800):
        L,cap=TY[r]; row=[]
        for k in('stock','v2','v3','v4'):
            c=C[k]; z=next(p/10 for p in range(1,1000) if net(c,r,p/10*2.55,L,cap)>0)
            sl=(net(c,r,(z+5)*2.55,L,cap)-0)/5
            r2=min(r+400,3200) if r<3200 else 2800; r1=r-400 if r>1200 else r
            L1,c1=TY[r1];L2,c2=TY[r2]
            g=(net(c,r2,z*2.55,L2,c2)-net(c,r1,z*2.55,L1,c1))/(r2-r1)*1000
            row.append('%s %.1f%% %.1f %.0f'%(k,z,sl,g))
        print(r,' | '.join(row))
