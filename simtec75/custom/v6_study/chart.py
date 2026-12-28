"""chart.html: the average 2nd-gear pickup out of overrun. Needs win.pk."""
import json,pickle,sys
import numpy as np
from scipy.ndimage import gaussian_filter1d as gf
Q,R=pickle.load(open('win.pk','rb')); T,A=[],[]
for p in Q:
    z=np.where(p['T'][60:]>0)[0]
    if p['gear']!=2 or not len(z) or z[0]>60 or z[0]+135>190: continue
    z=z[0]+60; T.append(p['T'][z-25:z+75]); a=gf(p['a'],2); A.append(a[z-25:z+75]-a[z-25:z-10].mean())
f=lambda X:[round(float(v),3) for v in np.mean(X,0)[::2]]
D=json.dumps(dict(n=len(T),x=[round(-.25+.02*i,2) for i in range(50)],t=f(T),a=f(A)))
open(sys.argv[1],'w').write('''<!doctype html><html><head><meta charset="utf-8"><style>
body{font-family:var(--font-sans);color:var(--foreground);margin:0}h3{font-size:14px;font-weight:600;margin:12px 0 2px}p{font-size:12px;color:var(--muted-foreground);margin:0 0 4px}
svg{width:100%;display:block}text{font-size:11px;fill:var(--muted-foreground)}#tip{position:fixed;display:none;pointer-events:none;background:var(--popover);color:var(--popover-foreground);border:1px solid var(--border);border-radius:var(--radius);padding:6px 8px;font-size:12px}</style></head><body>
<div id="r"></div><div id="tip"></div><script>
const D='''+D+''',W=720,H=190,L=38,B=22,X=t=>L+(t+.25)/1*(W-L-8);let out='';
for(const [k,ti,u,lo,hi,st] of [['a','How hard the car accelerates (m/s²)','measured by the phone, change since before the pickup',-.2,1.4,.4],['t','Engine torque (Nm)','from the ECU',-20,70,20]]){
const Y=v=>8+(hi-v)/(hi-lo)*(H-B-8);let g='';for(let v=Math.ceil(lo/st)*st;v<=hi+1e-9;v+=st)g+=`<line x1="${L}" x2="${W-8}" y1="${Y(v)}" y2="${Y(v)}" stroke="var(--border)"/><text x="${L-6}" y="${Y(v)+4}" text-anchor="end">${+v.toFixed(1)}</text>`;
for(const t of [-.2,0,.2,.4,.6])g+=`<text x="${X(t)}" y="${H-5}" text-anchor="middle">${t} s</text>`;
const y0=8,h=H-B-8;out+=`<h3>${ti}</h3><p>${u}</p><svg viewBox="0 0 ${W} ${H}"><rect x="${X(.3)}" y="${y0}" width="${X(.45)-X(.3)}" height="${h}" fill="var(--muted)"/>${g}${k=='a'?`<text x="${X(.375)}" y="20" text-anchor="middle">hesitation</text>`:''}<polyline fill="none" stroke="var(--chart-1)" stroke-width="2" stroke-linejoin="round" points="${D.x.map((t,i)=>X(t)+','+Y(D[k][i])).join(' ')}"/><line class="c" y1="${y0}" y2="${y0+h}" stroke="var(--foreground)" stroke-width="1" visibility="hidden"/></svg>`}
r.innerHTML=out+`<p>Average of ${D.n} pickups in 2nd gear after lifting off, stock to v5. 0 s = torque turns positive.</p>`;
r.onmousemove=e=>{const s=e.target.closest('svg');if(!s)return r.onmouseleave();const b=s.getBoundingClientRect(),i=Math.max(0,Math.min(49,Math.round(((e.clientX-b.left)/b.width*W-L)/(W-L-8)*50)));document.querySelectorAll('.c').forEach(c=>{c.setAttribute('x1',X(D.x[i]));c.setAttribute('x2',X(D.x[i]));c.setAttribute('visibility','visible')});tip.style.display='block';tip.style.left=Math.min(e.clientX+12,innerWidth-150)+'px';tip.style.top=e.clientY+12+'px';tip.textContent=`${D.x[i].toFixed(2)} s: ${D.a[i].toFixed(2)} m/s², ${D.t[i].toFixed(0)} Nm`};
r.onmouseleave=()=>{tip.style.display='none';document.querySelectorAll('.c').forEach(c=>c.setAttribute('visibility','hidden'))};
</script></body></html>''')
