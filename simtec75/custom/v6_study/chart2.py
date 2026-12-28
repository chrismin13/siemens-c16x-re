"""chart2.html: two hard presses of the 2026-12-23 23:52 test drive, one called a one-two and one called great."""
import json,sys
from labelled import *
s=load(n); a=gf(np.nan_to_num(lon(s)),2); S={}
for k,h in (('bad','23:56:17.2'),('good','00:00:41.6')):
    i=np.searchsorted(s.t,T(h)); z=i+int(np.argmax(s.est[i:i+100]-s.est[i]>8)); f=lambda y:[round(float(v),2) for v in y[z-20:z+111:3]]
    S[k]=dict(a=f(a),t=f(s.est))
    print(k,clk(s.t[z]))
D=json.dumps(dict(x=[round(-.2+.03*i,2) for i in range(44)],**S))
open(sys.argv[1],'w').write('''<!doctype html><html><head><meta charset="utf-8"><style>
body{font-family:var(--font-sans);color:var(--foreground);margin:0}h3{font-size:14px;font-weight:600;margin:14px 0 2px}p{font-size:12px;color:var(--muted-foreground);margin:0 0 4px}
svg{width:100%;height:auto;display:block}text{font-size:11px;fill:var(--muted-foreground)}.k{display:flex;gap:18px;flex-wrap:wrap;font-size:12px;margin:0 0 4px}.k i{display:inline-block;width:18px;height:0;border-top:3px solid;vertical-align:middle;margin-right:6px}
#tip{position:fixed;display:none;pointer-events:none;background:var(--popover);color:var(--popover-foreground);border:1px solid var(--border);border-radius:var(--radius);padding:6px 8px;font-size:12px;white-space:pre}</style></head><body>
<div class="k"><span><i style="border-color:var(--chart-1)"></i>From zero gas, 1000 rpm: “Hesitation and then it picks up”</span><span><i style="border-color:var(--chart-2);border-top-style:dashed"></i>Already slightly on the gas, 2250 rpm: “I wouldn’t change anything”</span></div>
<div id="r"></div><div id="tip"></div><script>
const D='''+D+''',W=720,L=38,B=22,X=t=>L+(t+.2)/1.29*(W-L-8);let out='';
for(const [k,ti,u,lo,hi,st,H] of [['a','How hard the car accelerates (m/s²)','measured by the phone',-.4,3,1,230],['t','Engine torque (Nm)','from the ECU',-20,140,40,170]]){
const Y=v=>8+(hi-v)/(hi-lo)*(H-B-8);let g='';for(let v=Math.ceil(lo/st)*st;v<=hi+1e-9;v+=st)g+=`<line x1="${L}" x2="${W-8}" y1="${Y(v)}" y2="${Y(v)}" stroke="var(--border)"/><text x="${L-6}" y="${Y(v)+4}" text-anchor="end">${v}</text>`;
for(const t of [0,.2,.4,.6,.8,1])g+=`<text x="${X(t)}" y="${H-5}" text-anchor="middle">${t} s</text>`;
const P=(q,c,d)=>`<polyline fill="none" stroke="${c}" stroke-width="2" stroke-linejoin="round" ${d} points="${D.x.map((t,i)=>X(t)+','+Y(D[q][k][i])).join(' ')}"/>`;
out+=`<h3>${ti}</h3><p>${u}</p><svg viewBox="0 0 ${W} ${H}">${g}${P('good','var(--chart-2)','stroke-dasharray="6 4"')}${P('bad','var(--chart-1)','')}<line class="c" y1="8" y2="${H-B}" stroke="var(--foreground)" stroke-width="1" visibility="hidden"/></svg>`}
r.innerHTML=out+'<p>Both 2nd gear, pedal pressed fast to 100 % and 77 %. 0 s = engine torque starts to rise.</p>';
r.onmousemove=e=>{const s=e.target.closest('svg');if(!s)return r.onmouseleave();const b=s.getBoundingClientRect(),i=Math.max(0,Math.min(43,Math.round((((e.clientX-b.left)/b.width*W-L)/(W-L-8)*1.29)/.03)));document.querySelectorAll('.c').forEach(c=>{c.setAttribute('x1',X(D.x[i]));c.setAttribute('x2',X(D.x[i]));c.setAttribute('visibility','visible')});tip.style.display='block';tip.style.left=Math.min(e.clientX+12,innerWidth-190)+'px';tip.style.top=e.clientY+12+'px';tip.textContent=`${D.x[i].toFixed(2)} s\\nfrom zero: ${D.bad.a[i].toFixed(1)} m/s², ${D.bad.t[i].toFixed(0)} Nm\\nalready on: ${D.good.a[i].toFixed(1)} m/s², ${D.good.t[i].toFixed(0)} Nm`};
r.onmouseleave=()=>{tip.style.display='none';document.querySelectorAll('.c').forEach(c=>c.setAttribute('visibility','hidden'))};
</script></body></html>''')
