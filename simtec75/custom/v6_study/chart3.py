"""chart3.html: the worst hard press and the first-gear start of the 2026-12-23 23:52 drive, simulated on v5 and v6. Needs chart6.json (l6chart.py)."""
import json,sys
C=json.load(open('chart6.json')); r=lambda y,n,d:[round(v,d) for v in y[:n:3]]
D=json.dumps(dict(tip=dict(x=[round(.03*i,2) for i in range(44)],v5=r(C['tip']['v5'],130,2),v6=r(C['tip']['v6'],130,2)),
  start=dict(x=[round(.03*i-.2,2) for i in range(len(C['start']['v5'][::3]))],v5=r(C['start']['v5'],9999,0),v6=r(C['start']['v6'],9999,0))))
open(sys.argv[1],'w').write('''<!doctype html><html><head><meta charset="utf-8"><style>
body{font-family:var(--font-sans);color:var(--foreground);margin:0}h3{font-size:14px;font-weight:600;margin:14px 0 2px}p{font-size:12px;color:var(--muted-foreground);margin:0 0 4px}
svg{width:100%;height:auto;display:block}text{font-size:11px;fill:var(--muted-foreground)}.k{display:flex;gap:18px;font-size:12px;margin:0 0 4px}.k i{display:inline-block;width:18px;height:0;border-top:3px solid;vertical-align:middle;margin-right:6px}
#tip{position:fixed;display:none;pointer-events:none;background:var(--popover);color:var(--popover-foreground);border:1px solid var(--border);border-radius:var(--radius);padding:6px 8px;font-size:12px;white-space:pre}</style></head><body>
<div class="k"><span><i style="border-color:var(--chart-2);border-top-style:dashed"></i>V5, on the car now</span><span><i style="border-color:var(--chart-1)"></i>V6</span></div><div id="r"></div><div id="tip"></div><script>
const D='''+D+''',W=720,L=42,B=22;let out='';const S=[['tip','Hard press from zero gas, 2nd gear, 1000 rpm: acceleration (m/s²)','The one you called “hesitation and then it picks up”. Same foot, simulated.',-.5,3,1,.2,v=>v.toFixed(1)+' m/s²'],['start','Setting off in 1st at 9 % pedal: engine speed (rpm)','Same foot and same clutch, simulated. The recorded start on V5 fell to 690 rpm.',600,1800,200,.5,v=>v.toFixed(0)+' rpm']],H=220;
for(const [k,ti,u,lo,hi,st,tx] of S){const d=D[k],a=d.x[0],z=d.x.at(-1),X=t=>L+(t-a)/(z-a)*(W-L-8),Y=v=>8+(hi-v)/(hi-lo)*(H-B-8);let g='';
for(let v=Math.ceil(lo/st)*st;v<=hi+1e-9;v+=st)g+=`<line x1="${L}" x2="${W-8}" y1="${Y(v)}" y2="${Y(v)}" stroke="var(--border)"/><text x="${L-6}" y="${Y(v)+4}" text-anchor="end">${v}</text>`;
for(let t=0;t<=z+1e-9;t+=tx)g+=`<text x="${X(t)}" y="${H-5}" text-anchor="middle">${+t.toFixed(1)} s</text>`;
const P=(q,c,e)=>`<polyline fill="none" stroke="${c}" stroke-width="2" stroke-linejoin="round" ${e} points="${d[q].map((v,i)=>X(d.x[i])+','+Y(v)).join(' ')}"/>`;
out+=`<h3>${ti}</h3><p>${u}</p><svg data-k="${k}" viewBox="0 0 ${W} ${H}">${g}${P('v5','var(--chart-2)','stroke-dasharray="6 4"')}${P('v6','var(--chart-1)','')}<line class="c" y1="8" y2="${H-B}" stroke="var(--foreground)" visibility="hidden"/></svg>`}
r.innerHTML=out;r.onmousemove=e=>{const s=e.target.closest('svg');if(!s)return r.onmouseleave();r.onmouseleave();const d=D[s.dataset.k],f=S.find(q=>q[0]==s.dataset.k)[7],b=s.getBoundingClientRect(),n=d.v5.length-1,i=Math.max(0,Math.min(n,Math.round(((e.clientX-b.left)/b.width*W-L)/(W-L-8)*n))),c=s.querySelector('.c'),x=L+i/n*(W-L-8);
c.setAttribute('x1',x);c.setAttribute('x2',x);c.setAttribute('visibility','visible');tip.style.display='block';tip.style.left=Math.min(e.clientX+12,innerWidth-150)+'px';tip.style.top=e.clientY+12+'px';tip.textContent=`${d.x[i].toFixed(2)} s\\nV5: ${f(d.v5[i])}\\nV6: ${f(d.v6[i])}`};
r.onmouseleave=()=>{tip.style.display='none';document.querySelectorAll('.c').forEach(c=>c.setAttribute('visibility','hidden'))};
</script></body></html>''')
