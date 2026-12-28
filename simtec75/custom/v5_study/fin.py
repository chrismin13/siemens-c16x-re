from sim import *
P=pickle.load(open(S/'prep.pkl','rb'))
def res(row,mm,g,c,m,tau=.18,f3=3.6):
    tg,tr,_=out(row,c,m); l=lag(tr,tau,.05); y=[v for _,v in l]; i0=next(i for i,x in enumerate(row) if x[0]>=mm['t'])
    z=next((i for i in range(i0,len(y)) if y[i]>0),None); a=drive(l,g,f3=f3)
    pk=max(y[i0:]); t90=next(i for i in range(i0,len(y)) if y[i]-y[i0]>=.9*(pk-y[i0]))
    return dict(z=(z-i0)*10 if z else None,ped=row[z][2]/2.55 if z else None,jerk=max(a[i+6]-a[i] for i in range(i0,len(a)-6))/.06,s50=max(y[i+5]-y[i] for i in range(i0,len(y)-5))/.05,pk=pk,t90=(t90-i0)*10)
cf_={'v2':(C['v2'],M['v2']),'v3':(C['v3'],M['v3']),'v4':(C['v4'],M['v4']),
 'v5 map only':(v5c,M['v4']),
 'v5 4/10/16':(v5c,damp(4,10,16)),'v5 4/10/24':(v5c,damp(4,10,24)),'v5 4/10/30':(v5c,damp(4,10,30)),
 'v5 pedal-factor':(v5c,damp(4,10,90,[255,150,75,40]))}
sels=(('light <15%',lambda m:m['pmax']<15),('brisk 15-40%',lambda m:15<=m['pmax']<40),('firm >=40%',lambda m:m['pmax']>=40),('>=1900rpm all',lambda m:m['rpm']>=1900))
def tab(tau,f3,keys=None):
    print('--- intake lag',tau,'driveline Hz',f3)
    for lab,sel in sels:
        print(lab)
        for k,(c,m) in cf_.items():
            if keys and k not in keys: continue
            R=[res(r,mm,g,c,m,tau,f3) for mm,r,g in P if sel(mm)]
            md=lambda q:st.median(x[q] for x in R if x[q] is not None)
            print('  %-14s'%k,'reach %3.0f%% t0 %4.0f ped %4.1f jerk %4.1f slope %4.0f pk %4.0f t90 %4.0f'%(100*sum(x['z'] is not None for x in R)/len(R),*map(md,('z','ped','jerk','s50','pk','t90'))))
if __name__=='__main__':
    tab(.18,3.6)
    tab(.12,3.0,('v2','v4','v5 map only','v5 4/10/24'))
    tab(.22,4.2,('v2','v4','v5 map only','v5 4/10/24'))
