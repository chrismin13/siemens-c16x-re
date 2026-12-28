from lab6 import *
import json
C=pickle.load(open('cases6.pk','rb')); S=[c for c in C if c['kind']=='start' and '2352' in c['n']]; out={}
for c in S:
    print(clk(c['t']),'ped at bite %.0f'%np.median(c['ped'][PRE:c['lock']]),'rec min %.0f'%c['rpm'][PRE+20:].min(),{v:round(one((c,v,'soft'))['low']) for v in ('stock','v4','v5','v6')})
    if clk(c['t'])[:8] in('23:53:00','23:53:01') or len(S)==1: st=c
c=next(c for c in S if '23:52:5'<=clk(c['t'])[:7]<='23:53:0') if 'st' not in globals() else st
out['start']=dict(rec=c['rpm'][PRE-20:].tolist(),ped=c['ped'][PRE-20:].tolist(),t=clk(c['t']),**{v:start(c,v)[:,0].tolist() for v in ('v4','v5','v6')})
T=next(c for c in C if c['kind']=='tip' and clk(c['t']).startswith('23:56:17'))
out['tip']=dict(ped=T['ped'][PRE:].tolist(),**{v:gf(tip(T,v,'loose',T['F']['loose'][0])[0][:,1],1.5).tolist() for v in ('v4','v5','v6')})
json.dump(out,open('chart6.json','w'))
v5=[c for c in C if c['kind']=='start' and ver(c['n'])=='v5']; print('v5-recorded starts',len(v5),{v:[round(one((c,v,'soft'))['low']) for c in v5] for v in ('stock','v4','v5','v6')}, [round(float(np.median(c['ped'][PRE:c['lock']]))) for c in v5],[round(c['rpm'][PRE+20:].min()) for c in v5])
