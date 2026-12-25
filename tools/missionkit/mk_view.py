"""mk_view.py - one self-contained HTML page (inline CSS / JS / SVG, land as embedded PNG) of a missionkit/1 mission, and a static PNG.

  python -B mk_view.py <mission.json> [--compare other.json] [--out file.html] [--png file.png] [--no-html]

Map: land, border, nav box, units coloured by side and shaped by type, group labels, heading ticks, range circles (gun / radar / air)
toggled per group, paths, bases; hidden / wave units dashed. Side panel: counts per side and type, groups (role, leader, units, stage,
designated / upgradeable), objectives. Bottom: stages as bars with their waves, then the event sequence (triggers, objectives, win / loss).
--compare: before / after side by side (shared pan / zoom) + the mk_diff summary. --png: static map for reports (Pillow).
Default output: tools/missionkit/out/<mission file name>.html (and .png with --png and no path).
"""
import argparse, base64, collections, html, io, json, math, re, sys
from pathlib import Path

import numpy as np

import mklib as M

SIDE_RGB = {'Japanese': (208, 69, 58), 'Allied': (47, 111, 209), 'Neutral': (128, 128, 128)}


# ----------------------------------------------------------------------------------------------- data
def view_box(js, extra=None):
    pts = []
    for u in js.get('units', []):
        if not u.get('removed'): pts.append((u['x'], u['z']))
    for b in js.get('bases', []): pts.append((b['x'], b['z']))
    used = {g.get('path') for g in js.get('groups', [])} | {w.get('path') for s in js.get('stages', []) for w in s.get('waves', [])}
    for p in js.get('paths', []):
        if p['name'] in used: pts += [tuple(q) for q in p['points']]
    pts += extra or []
    if not pts: pts = [(-5000, -5000), (5000, 5000)]
    a = np.array(pts, float)
    x0, z0 = a.min(0); x1, z1 = a.max(0)
    w, h = max(x1 - x0, 2000), max(z1 - z0, 2000)
    cx, cz = (x0 + x1) / 2, (z0 + z1) / 2
    w, h = max(w, h * 0.6), max(h, w * 0.6)
    m = 0.08
    return [cx - w * (0.5 + m), cz - h * (0.5 + m), cx + w * (0.5 + m), cz + h * (0.5 + m)]


def land_rgba(H):
    """height image -> RGBA (land coloured by height, shallow water light, sea transparent)"""
    h, w = H.shape
    out = np.zeros((h, w, 4), np.uint8)
    land = H > 0.5
    t = np.clip(H / 250.0, 0, 1)[..., None]
    lo, hi = np.array([206, 190, 140], float), np.array([108, 140, 84], float)
    col = lo * (1 - np.clip(t * 4, 0, 1)) + hi * np.clip(t * 4, 0, 1)
    col = col * (1 - np.clip(t - 0.4, 0, 1)) + np.array([140, 122, 100], float) * np.clip(t - 0.4, 0, 1)
    out[land, :3] = col[land].astype(np.uint8)
    out[land, 3] = 255
    shallow = (H > -8) & (H <= 0.5)
    out[shallow] = (128, 196, 214, 120)
    return out


def png_uri(rgba):
    from PIL import Image
    b = io.BytesIO()
    Image.fromarray(rgba, 'RGBA').save(b, 'PNG', optimize=True)
    return 'data:image/png;base64,' + base64.b64encode(b.getvalue()).decode()


def land_layers(js, view, world=None):
    """[{uri, x0, z0, x1, z1}]: a coarse image of the whole view + a fine one of the land extent"""
    W = world or M.World.from_map(js.get('map', {}))
    if not W.parts: return []
    out = []
    x0, z0, x1, z1 = view
    w = 900
    h = max(50, min(1400, int(round(w * (z1 - z0) / (x1 - x0)))))
    out.append(dict(uri=png_uri(land_rgba(W.raster(x0, z0, x1, z1, w, h))), x0=x0, z0=z0, x1=x1, z1=z1))
    bb = W.bbox()
    if bb:
        lx0, lz0, lx1, lz1 = bb[0] - 400, bb[1] - 400, bb[2] + 400, bb[3] + 400
        span = max(lx1 - lx0, lz1 - lz0)
        if span / (x1 - x0) < 0.7 or True:
            w = int(min(1600, max(300, span / 15.0)))
            ww = max(50, int(round(w * (lx1 - lx0) / span))); hh = max(50, int(round(w * (lz1 - lz0) / span)))
            out.append(dict(uri=png_uri(land_rgba(W.raster(lx0, lz0, lx1, lz1, ww, hh))), x0=lx0, z0=lz0, x1=lx1, z1=lz1))
    return out


def counts_table(js):
    c = collections.Counter()
    for u in js.get('units', []):
        if u.get('removed'): continue
        t = 'Plane' if u.get('cat') == 'plane' else 'Ground' if u.get('cat') == 'ground' else (u.get('type') or '?')
        c[(u.get('side'), t, bool(u.get('hidden')))] += 1
    return [[s, t, h, n] for (s, t, h), n in sorted(c.items(), key=lambda kv: (str(kv[0][0]), str(kv[0][1]), kv[0][2]))]


def mission_data(js, view, world=None):
    U = {u['name']: u for u in js.get('units', [])}
    wave_of = {}
    for st in js.get('stages', []):
        for w in st.get('waves', []):
            for n in (w.get('units') or next((g.get('units', []) for g in js.get('groups', []) if g['id'] == w.get('group')), [])): wave_of[n] = st.get('n')
    units = []
    for u in js.get('units', []):
        if u.get('removed'): continue
        r = u.get('ranges') or {}
        units.append(dict(n=u['name'], s=u.get('side'), c=u.get('class'), t=u.get('type'), k=u.get('cat'), x=u['x'], z=u['z'], h=u.get('hdg') or 0,
                          hid=bool(u.get('hidden')), g=u.get('group'), d=bool(u.get('designated')), up=bool(u.get('upgradeable')),
                          gun=r.get('gun') or 0, rad=r.get('radar') or 0, air=r.get('air') or 0, w=wave_of.get(u['name']), L=u.get('length') or 0,
                          ct=u.get('command_target')))
    bases = [dict(n=b['name'], s=b.get('side'), t=b.get('type'), x=b['x'], z=b['z'], cap=bool(b.get('capturable')),
                  gun=(b.get('ranges') or {}).get('gun') or 0, air=(b.get('ranges') or {}).get('air') or 0) for b in js.get('bases', [])]
    used = {g.get('path'): g['id'] for g in js.get('groups', []) if g.get('path')}
    paths = []
    for p in js.get('paths', []):
        if p.get('parent') and p['name'] not in used: continue       # airfield / landscape paths
        paths.append(dict(n=p['name'], p=p['points'], g=used.get(p['name'])))
    groups = []
    for g in js.get('groups', []):
        us = [U[n] for n in g.get('units', []) if n in U and not U[n].get('removed')]
        groups.append(dict(id=g['id'], s=g.get('side'), role=g.get('role'), leader=g.get('leader'), n=len(us), stage=g.get('stage'), spawn=g.get('spawn'),
                           path=g.get('path'), lua=g.get('lua_table'), d=sum(1 for u in us if u.get('designated')),
                           up=sum(1 for u in us if u.get('upgradeable')),
                           types=', '.join('%d %s' % (v, k) for k, v in collections.Counter(u.get('type') for u in us).most_common())))
    mp = js.get('map', {})
    full = mp.get('border_full_width', True)
    return dict(id=js.get('id'), title=js.get('title'), player=js.get('player_party'), kind=js.get('kind'),
                map=dict(bx=(mp.get('border_x') or 0) / (2 if full else 1), bz=(mp.get('border_y') or 0) / (2 if full else 1), nav=mp.get('nav_half')),
                view=view, land=land_layers(js, view, world), units=units, bases=bases, paths=paths, groups=groups,
                objectives=js.get('objectives', []), stages=[dict(n=s.get('n'), title=s.get('title'), start=s.get('start'), end=s.get('end'),
                                                                   objectives=s.get('objectives', []), waves=s.get('waves', [])) for s in js.get('stages', [])],
                timeline=js.get('timeline', []), counts=counts_table(js), notes=js.get('notes', []), strings=js.get('strings') or {},
                unit_select=js.get('unit_select'))


# ----------------------------------------------------------------------------------------------- HTML
CSS = r"""
:root{--bg:#f6f7f9;--fg:#1d2329;--mut:#5b6670;--card:#ffffff;--line:#d9dee3;--sea:#dceaf2;--jp:#d0453a;--al:#2f6fd1;--ne:#808080;
--wave:#e08a00;--ok:#1d8a5a;--bad:#c62828;--chip:#eef1f4;--hl:#f2b600}
@media (prefers-color-scheme:dark){:root{--bg:#121519;--fg:#e4e8ec;--mut:#9aa5af;--card:#1b2026;--line:#2c333b;--sea:#14283a;--jp:#ef6a5f;
--al:#5b93ee;--ne:#9a9a9a;--wave:#f0a030;--ok:#3cc488;--bad:#ef5350;--chip:#252c34;--hl:#ffd54a}}
*{box-sizing:border-box}html,body{margin:0;background:var(--bg);color:var(--fg);font:14px/1.4 system-ui,-apple-system,Segoe UI,Roboto,sans-serif}
header{padding:10px 16px;border-bottom:1px solid var(--line);display:flex;flex-wrap:wrap;gap:6px 16px;align-items:baseline}
header h1{font-size:18px;margin:0}header .meta{color:var(--mut)}
.cols{display:grid;grid-template-columns:repeat(var(--n),minmax(0,1fr));gap:12px;padding:12px 16px}
.mission{min-width:0}.mission h2{font-size:15px;margin:0 0 6px}
.top{display:grid;grid-template-columns:minmax(0,1fr) 340px;gap:12px}
.cols.two .top{grid-template-columns:minmax(0,1fr)}
.card{background:var(--card);border:1px solid var(--line);border-radius:8px;padding:8px 10px;min-width:0}
.mapwrap{position:relative;height:68vh;min-height:320px;background:var(--sea);border-radius:8px;overflow:hidden;border:1px solid var(--line);touch-action:none}
.mapwrap svg{width:100%;height:100%;display:block;cursor:grab}
.tools{display:flex;flex-wrap:wrap;gap:4px 10px;margin:6px 0;font-size:13px;align-items:center}
.tools label{white-space:nowrap}button{background:var(--chip);color:var(--fg);border:1px solid var(--line);border-radius:6px;padding:2px 9px;font:inherit;cursor:pointer}
.panel{max-height:68vh;overflow:auto}
.cols.two .panel{max-height:none}
table{border-collapse:collapse;width:100%;font-size:12.5px}th,td{text-align:left;padding:3px 5px;border-bottom:1px solid var(--line);vertical-align:top}
th{color:var(--mut);font-weight:600;position:sticky;top:0;background:var(--card)}
td.num,th.num{text-align:right;font-variant-numeric:tabular-nums}
.sw{display:inline-block;width:9px;height:9px;border-radius:2px;margin-right:4px;vertical-align:middle}
.Japanese{color:var(--jp)}.Allied{color:var(--al)}.Neutral{color:var(--ne)}
tr.g:hover,tr.g.on{background:var(--chip);cursor:pointer}
.chip{display:inline-block;padding:0 6px;border-radius:9px;background:var(--chip);font-size:11.5px;white-space:nowrap}
.c-spawn,.c-wave{color:var(--wave)}.c-win,.c-objective_done{color:var(--ok)}.c-loss,.c-objective_fail{color:var(--bad)}.c-phase{font-weight:700}
.c-listener{color:#8e5bd8}.c-timer{color:var(--mut)}
#tip{position:fixed;pointer-events:none;background:var(--card);border:1px solid var(--line);border-radius:6px;padding:5px 8px;font-size:12px;
box-shadow:0 2px 8px rgba(0,0,0,.25);display:none;z-index:9;max-width:320px}
.diff{padding:0 16px}.diff pre{white-space:pre-wrap;font-size:12px;background:var(--card);border:1px solid var(--line);border-radius:8px;padding:8px;max-height:50vh;overflow:auto}
details summary{cursor:pointer;color:var(--mut);margin:4px 0}
.tl svg{width:100%;display:block}.legend{font-size:12px;color:var(--mut)}
h3{font-size:13px;margin:10px 0 4px;color:var(--mut);text-transform:uppercase;letter-spacing:.04em}
@media (max-width:900px){.cols{grid-template-columns:minmax(0,1fr)}.top{grid-template-columns:minmax(0,1fr)}.panel{max-height:none}.mapwrap{height:60vh}}
"""

JS = r"""
const D=JSON.parse(document.getElementById('mkdata').textContent);
const OPT={gun:true,radar:false,air:false,paths:true,allpaths:false,labels:true,hidden:true,forts:true,ticks:true,grp:{},hl:null};
const STATE={cx:0,cz:0,k:1,init:false};
const css=n=>getComputedStyle(document.documentElement).getPropertyValue(n).trim();
const sideVar=s=>s==='Japanese'?'--jp':s==='Allied'?'--al':'--ne';
const esc=s=>String(s==null?'':s).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const SH={BattleShip:'M0,-9L3,-4L3,7L0,9L-3,7L-3,-4Z',Cruiser:'M0,-7L2.5,-3L2.5,5L0,7L-2.5,5L-2.5,-3Z',Destroyer:'M0,-5.5L1.8,-2L1.8,4L0,5.5L-1.8,4L-1.8,-2Z',
MotherShip:'M-3.2,-9.5L3.2,-9.5L3.2,9.5L-3.2,9.5Z',Submarine:'M0,-5L1.3,-1L1.3,4L0,5L-1.3,4L-1.3,-1Z',TorpedoBoat:'M0,-4.5L2.2,3.5L-2.2,3.5Z',
Cargo:'M-2.6,-6L2.6,-6L2.6,6L-2.6,6Z',LandingShip:'M-2.4,-4L2.4,-4L2.4,4.5L-2.4,4.5Z',
plane:'M0,-6L1,-1.5L6.5,0.8L6.5,2L1,1.2L0.7,4L2.6,5.6L-2.6,5.6L-0.7,4L-1,1.2L-6.5,2L-6.5,0.8L-1,-1.5Z'};
const TOP={BattleShip:9,Cruiser:7,Destroyer:5.5,MotherShip:9.5,Submarine:5,TorpedoBoat:4.5,Cargo:6,LandingShip:4,plane:6};
function shapeOf(u){if(u.k==='plane')return 'plane';if(u.k==='ground')return null;return SH[u.t]?u.t:'Destroyer'}
class MapView{
 constructor(el,m){this.el=el;this.m=m;el.innerHTML='';this.svg=document.createElementNS('http://www.w3.org/2000/svg','svg');el.appendChild(this.svg);
  this.bind();views.push(this)}
 size(){const r=this.el.getBoundingClientRect();this.W=Math.max(50,r.width);this.H=Math.max(50,r.height)}
 fit(){this.size();const[x0,z0,x1,z1]=this.m.view;STATE.cx=(x0+x1)/2;STATE.cz=(z0+z1)/2;STATE.k=Math.min(this.W/(x1-x0),this.H/(z1-z0));STATE.init=true}
 X(x){return (x-STATE.cx)*STATE.k+this.W/2} Y(z){return -(z-STATE.cz)*STATE.k+this.H/2}
 bind(){let drag=null;const s=this.svg;
  s.addEventListener('pointerdown',e=>{drag={x:e.clientX,y:e.clientY,cx:STATE.cx,cz:STATE.cz};s.setPointerCapture(e.pointerId)});
  s.addEventListener('pointermove',e=>{if(drag){STATE.cx=drag.cx-(e.clientX-drag.x)/STATE.k;STATE.cz=drag.cz+(e.clientY-drag.y)/STATE.k;redraw()}else tip(e,this)});
  s.addEventListener('pointerup',e=>{drag=null});s.addEventListener('pointerleave',e=>{document.getElementById('tip').style.display='none'});
  s.addEventListener('wheel',e=>{e.preventDefault();const r=s.getBoundingClientRect();const mx=e.clientX-r.left,my=e.clientY-r.top;
   const wx=(mx-this.W/2)/STATE.k+STATE.cx,wz=-(my-this.H/2)/STATE.k+STATE.cz;const f=Math.exp(-e.deltaY*0.0015);STATE.k*=f;
   STATE.cx=wx-(mx-this.W/2)/STATE.k;STATE.cz=wz+(my-this.H/2)/STATE.k;redraw()},{passive:false});
  s.addEventListener('click',e=>{const t=e.target.closest('[data-g]');if(t){OPT.hl=OPT.hl===t.dataset.g?null:t.dataset.g;redraw();marktables()}});}
 draw(){this.size();const m=this.m,k=STATE.k,o=[];const X=v=>this.X(v).toFixed(1),Y=v=>this.Y(v).toFixed(1);
  for(const L of m.land){o.push(`<image href="${L.uri}" x="${X(L.x0)}" y="${Y(L.z1)}" width="${((L.x1-L.x0)*k).toFixed(1)}" height="${((L.z1-L.z0)*k).toFixed(1)}" preserveAspectRatio="none" style="image-rendering:auto"/>`)}
  const fg=css('--fg'),mut=css('--mut');
  if(m.map.bx)o.push(`<rect x="${X(-m.map.bx)}" y="${Y(m.map.bz)}" width="${(2*m.map.bx*k).toFixed(1)}" height="${(2*m.map.bz*k).toFixed(1)}" fill="none" stroke="${fg}" stroke-width="1.5" stroke-dasharray="8 5" opacity=".7"/>`);
  if(m.map.nav)o.push(`<rect x="${X(-m.map.nav)}" y="${Y(m.map.nav)}" width="${(2*m.map.nav*k).toFixed(1)}" height="${(2*m.map.nav*k).toFixed(1)}" fill="none" stroke="${mut}" stroke-width="1" stroke-dasharray="2 4" opacity=".8"/>`);
  const on=u=>OPT.grp[u.g]!==false&&(OPT.hidden||!u.hid);
  for(const [key,cls,op] of [['gun','gun',.13],['rad','radar',0],['air','air',0]]){const opt=key==='gun'?OPT.gun:key==='rad'?OPT.radar:OPT.air;if(!opt)continue;
   for(const side of ['Japanese','Allied','Neutral']){const col=css(sideVar(side));const cs=[];
    for(const u of m.units){if(u.s!==side||!on(u)||!(u[key]>0))continue;cs.push(`<circle cx="${X(u.x)}" cy="${Y(u.z)}" r="${(u[key]*k).toFixed(1)}"/>`)}
    if(key==='gun')for(const b of m.bases){if(b.s!==side||!(b.gun>0)||!OPT.forts)continue;cs.push(`<circle cx="${X(b.x)}" cy="${Y(b.z)}" r="${(b.gun*k).toFixed(1)}"/>`)}
    if(key==='air')for(const b of m.bases){if(b.s!==side||!(b.air>0))continue;cs.push(`<circle cx="${X(b.x)}" cy="${Y(b.z)}" r="${(b.air*k).toFixed(1)}"/>`)}
    if(!cs.length)continue;
    if(key==='gun')o.push(`<g fill="${col}" opacity="${op}">${cs.join('')}</g>`);
    else o.push(`<g fill="none" stroke="${col}" stroke-width="1" stroke-dasharray="${key==='rad'?'6 4':'2 3'}" opacity=".6">${cs.join('')}</g>`)}}
  if(OPT.paths)for(const p of m.paths){if(!p.g&&!OPT.allpaths)continue;const g=m.groups.find(x=>x.id===p.g);const col=g?css(sideVar(g.s)):mut;
   o.push(`<polyline points="${p.p.map(q=>X(q[0])+','+Y(q[1])).join(' ')}" fill="none" stroke="${col}" stroke-width="${g?1.6:.8}" stroke-dasharray="${g?'5 3':'2 3'}" opacity="${g?.85:.5}"><title>path ${esc(p.n)}${g?' ('+esc(g.id)+')':''}</title></polyline>`)}
  for(const b of m.bases){if(b.t==='LandFort'&&!OPT.forts)continue;const col=css(sideVar(b.s)),x=X(b.x),y=Y(b.z);let sh;
   if(b.t==='CommandBuilding')sh=`<rect x="${x-6}" y="${y-6}" width="12" height="12" fill="${col}" stroke="${fg}" stroke-width="${b.cap?2:1}"/>`;
   else if(b.t==='AirField')sh=`<path d="M${x},${y-7}L${+x+7},${+y+5}L${x-7},${+y+5}Z" fill="${col}" stroke="${fg}"/>`;
   else if(b.t==='Shipyard')sh=`<path d="M${x},${y-7}L${+x+7},${y}L${x},${+y+7}L${x-7},${y}Z" fill="${col}" stroke="${fg}"/>`;
   else sh=`<circle cx="${x}" cy="${y}" r="2.5" fill="${col}" opacity=".8"/>`;
   o.push(`<g data-b="${esc(b.n)}">${sh}</g>`);if(b.t!=='LandFort'&&OPT.labels)o.push(`<text x="${+x+9}" y="${+y+4}" font-size="10.5" fill="${fg}" opacity=".85">${esc(b.n)}</text>`)}
  const hl=OPT.hl;
  for(const u of m.units){if(!on(u))continue;const col=css(sideVar(u.s)),x=X(u.x),y=Y(u.z),sh=shapeOf(u);const dim=hl&&u.g!==hl?' opacity=".25"':'';
   const dash=(u.hid||u.w)?' stroke-dasharray="2 1.5"':'';const fill=(u.hid||u.w)?'none':col;const stroke=u.up?css('--hl'):(u.hid||u.w)?col:fg;
   const sc=u.k==='plane'?1:Math.max(.8,Math.min(1.6,STATE.k*1.0>0.25?1.25:1));
   if(!sh){o.push(`<circle data-u="${esc(u.n)}" cx="${x}" cy="${y}" r="3" fill="${fill}" stroke="${stroke}"${dash}${dim}/>`);continue}
   let t=`<g data-u="${esc(u.n)}" data-g="${esc(u.g||'')}" transform="translate(${x},${y}) rotate(${u.h}) scale(${sc})"${dim}><path d="${SH[sh]}" fill="${fill}" stroke="${stroke}" stroke-width="${u.up?1.6:.8}"${dash} vector-effect="non-scaling-stroke"/>`;
   if(OPT.ticks)t+=`<line x1="0" y1="${-TOP[sh]-1}" x2="0" y2="${-TOP[sh]-9}" stroke="${col}" stroke-width="1.4" vector-effect="non-scaling-stroke"/>`;
   o.push(t+'</g>')}
  if(OPT.labels)for(const g of m.groups){const u=m.units.find(v=>v.n===g.leader);if(!u||!on(u))continue;const col=css(sideVar(g.s));
   o.push(`<text data-g="${esc(g.id)}" x="${this.X(u.x)+12}" y="${this.Y(u.z)-10}" font-size="11.5" font-weight="600" fill="${col}" paint-order="stroke" stroke="${css('--bg')}" stroke-width="3" style="cursor:pointer">${esc(g.id)} (${g.n})${g.spawn==='wave'?' wave':''}</text>`)}
  // scale bar
  const want=this.W/5/k;const p10=Math.pow(10,Math.floor(Math.log10(want)));const nice=[1,2,5,10].map(v=>v*p10).filter(v=>v<=want).pop()||p10;
  const bw=nice*k;o.push(`<g transform="translate(12,${this.H-14})"><rect x="-4" y="-16" width="${bw+70}" height="24" rx="4" fill="${css('--card')}" opacity=".8"/><line x1="0" y1="0" x2="${bw}" y2="0" stroke="${fg}" stroke-width="3"/><text x="${bw+6}" y="4" font-size="11" fill="${fg}">${nice>=1000?nice/1000+' km':nice+' m'}</text></g>`);
  this.svg.setAttribute('viewBox',`0 0 ${this.W} ${this.H}`);this.svg.innerHTML=o.join('')}
}
const views=[];
function redraw(){for(const v of views)v.draw()}
function tip(e,v){const t=document.getElementById('tip');const a=e.target.closest('[data-u],[data-b]');if(!a){t.style.display='none';return}
 let h='';if(a.dataset.u){const u=v.m.units.find(x=>x.n===a.dataset.u);if(!u)return;
  h=`<b class="${u.s}">${esc(u.n)}</b> ${esc(u.c)} <span class="chip">${esc(u.t)}</span><br>group <b>${esc(u.g)}</b> · ${u.s} · hdg ${u.h}°<br>(${u.x}, ${u.z})${u.hid?' · <i>hidden at start</i>':''}${u.w?' · wave of stage '+u.w:''}<br>`+
  `gun ${(u.gun/1000).toFixed(1)} km · radar ${(u.rad/1000).toFixed(1)} km${u.air?' · air '+(u.air/1000).toFixed(0)+' km':''}<br>${u.d?'designated':''}${u.up?'upgradeable':''}${u.ct?' · target '+esc(u.ct):''}`}
 else{const b=v.m.bases.find(x=>x.n===a.dataset.b);if(!b)return;h=`<b class="${b.s}">${esc(b.n)}</b> <span class="chip">${esc(b.t)}</span><br>${b.s}${b.cap?' · capturable':''}<br>(${b.x}, ${b.z})${b.gun?' · gun '+(b.gun/1000).toFixed(1)+' km':''}`}
 t.innerHTML=h;t.style.display='block';t.style.left=Math.min(window.innerWidth-330,e.clientX+14)+'px';t.style.top=(e.clientY+14)+'px'}
function marktables(){document.querySelectorAll('tr.g').forEach(r=>r.classList.toggle('on',r.dataset.g===OPT.hl))}
function tbl(head,rows,cls){return `<table><tr>${head.map((h,i)=>`<th class="${(cls||[])[i]||''}">${h}</th>`).join('')}</tr>${rows.join('')}</table>`}
function panel(m){const o=[];
 const types=[...new Set(m.counts.map(c=>c[1]))];const sides=[...new Set(m.counts.map(c=>c[0]))];
 const get=(s,t,h)=>{const c=m.counts.find(c=>c[0]===s&&c[1]===t&&c[2]===h);return c?c[3]:0};
 o.push('<h3>Units per side (start + hidden)</h3>'+tbl(['type',...sides.map(s=>`<span class="${s}">${s}</span>`)],types.map(t=>`<tr><td>${t}</td>${sides.map(s=>{const a=get(s,t,false),b=get(s,t,true);return `<td class="num">${a||b?a+(b?' + '+b+'h':''):''}</td>`}).join('')}</tr>`),['', ...sides.map(()=>'num')]));
 o.push('<h3>Groups</h3><div class="legend">click a row to highlight · box = range circles on</div>'+tbl(['','group','role','leader','units','stage','des/upg'],m.groups.map(g=>`<tr class="g" data-g="${esc(g.id)}"><td><input type="checkbox" data-rg="${esc(g.id)}" ${OPT.grp[g.id]!==false?'checked':''}></td><td><span class="sw" style="background:var(${sideVar(g.s)})"></span><b>${esc(g.id)}</b>${g.spawn==='wave'?' <span class="chip c-wave">wave</span>':''}<div class="legend">${esc(g.types)}${g.path?' · path '+esc(g.path):''}</div></td><td>${esc(g.role)}</td><td>${esc(g.leader)}</td><td class="num">${g.n}</td><td>${g.stage==null?'':g.stage}</td><td>${g.d||g.up?g.d+' / '+g.up:''}</td></tr>`)));
 o.push('<h3>Objectives</h3>'+tbl(['obj','kind','text','targets','stage'],m.objectives.map(ob=>`<tr><td>${esc(ob.level)}/${ob.n}</td><td><span class="chip">${esc(ob.kind)}</span></td><td>${esc(ob.text_key&&m.strings[ob.text_key]?m.strings[ob.text_key].en:(ob.text||ob.text_key||''))}</td><td class="num" title="${esc((ob.targets||[]).join(', '))}">${(ob.targets||[]).length}</td><td>${ob.stage==null?'':ob.stage}</td></tr>`)));
 if(m.unit_select){const us=m.unit_select;o.push(`<h3>Unit select (${esc(us.side)})</h3>`+tbl(['class','type','count','row'],us.rows.map(r=>`<tr><td>${esc(r.class||r.class_id)}</td><td>${esc(r.type)}</td><td class="num">${r.count}</td><td>${r.kind==='changeable'?'<span class="chip" style="color:var(--hl)">upgradeable</span>':'designated'}</td></tr>`)))}
 if(m.notes&&m.notes.length)o.push('<h3>Notes</h3><ul>'+m.notes.map(n=>`<li>${esc(n)}</li>`).join('')+'</ul>');
 return o.join('')}
function timeline(m){const st=m.stages.length?m.stages:[{n:1,title:'Mission',waves:[],objectives:[]}];const W=1000,lane=26,top=8;const sw=W/st.length;const o=[];
 const txt=s=>{const t=m.strings[s];return t?t.en:s};
 st.forEach((s,i)=>{const x=i*sw;o.push(`<rect x="${x+2}" y="${top}" width="${sw-4}" height="${lane}" rx="5" fill="var(--chip)" stroke="var(--line)"/><text x="${x+10}" y="${top+17}" font-size="13" font-weight="600" fill="var(--fg)">Stage ${s.n}: ${esc(txt(s.title||''))}</text>`);
  const start=s.start||{};o.push(`<text x="${x+10}" y="${top+lane+15}" font-size="11" fill="var(--mut)">start ${esc(start.t!=null?'t='+start.t+'s':start.after!=null?'after stage '+start.after:(start.when||''))}`.slice(0,400)+`</text>`);
  (s.waves||[]).forEach((w,j)=>{const y=top+lane+32+j*18;o.push(`<path d="M${x+12},${y-5}l5,5l-5,5l-5,-5z" fill="var(--wave)"/><text x="${x+22}" y="${y+4}" font-size="11.5" fill="var(--fg)">wave ${esc(w.group)} (${esc(w.side)}) ${esc(w.at&&w.at.t!=null?'t='+w.at.t+'s':(w.at&&(w.at.when||w.at.after)||''))}${w.repeat?' every '+w.repeat+'s':''}`.slice(0,300)+`</text>`)});
  (s.objectives||[]).forEach((r,j)=>{const y=top+lane+32+((s.waves||[]).length+j)*18;o.push(`<circle cx="${x+12}" cy="${y}" r="4" fill="var(--ok)"/><text x="${x+22}" y="${y+4}" font-size="11.5" fill="var(--fg)">${esc(r)}</text>`)})});
 const nmax=Math.max(1,...st.map(s=>(s.waves||[]).length+(s.objectives||[]).length));const H=top+lane+40+nmax*18;
 let h=`<svg viewBox="0 0 ${W} ${H}" preserveAspectRatio="xMinYMin meet" style="height:auto">${o.join('')}</svg>`;
 const ev=m.timeline||[];if(ev.length){const byst={};for(const e of ev){const k=e.stage==null?'-':e.stage;(byst[k]=byst[k]||[]).push(e)}
  h+=`<details ${ev.length<60?'open':''}><summary>${ev.length} script events (t known only for unconditional chains from luaInit)</summary>`+tbl(['stage','t','type','event','trigger','src'],ev.map(e=>`<tr><td>${e.stage==null?'':e.stage}</td><td class="num">${e.t==null?'':e.t}</td><td><span class="chip c-${e.type}">${esc(e.type)}</span></td><td>${esc(e.event)}</td><td class="legend">${esc(e.trigger)}</td><td>${esc(e.src)}</td></tr>`),['','num'])+'</details>'}
 return h}
function build(){const root=document.getElementById('cols');root.style.setProperty('--n',D.missions.length);if(D.missions.length>1)root.classList.add('two');
 D.missions.forEach((m,i)=>{const d=document.createElement('section');d.className='mission';
  d.innerHTML=`<h2>${D.missions.length>1?(i?'After: ':'Before: '):''}${esc(m.title)} <span class="legend">${esc(m.id)} · player ${esc(m.player)} · ${esc(m.kind)}</span></h2>
  <div class="top"><div><div class="mapwrap"></div></div><div class="card panel">${panel(m)}</div></div><div class="card tl" style="margin-top:12px"><h3>Sequence</h3>${timeline(m)}</div>`;
  root.appendChild(d);new MapView(d.querySelector('.mapwrap'),m)});
 document.querySelectorAll('[data-rg]').forEach(c=>c.addEventListener('change',e=>{OPT.grp[c.dataset.rg]=c.checked;document.querySelectorAll(`[data-rg="${c.dataset.rg}"]`).forEach(x=>x.checked=c.checked);redraw()}));
 document.querySelectorAll('tr.g').forEach(r=>r.addEventListener('click',e=>{if(e.target.tagName==='INPUT')return;OPT.hl=OPT.hl===r.dataset.g?null:r.dataset.g;marktables();redraw()}));
 document.querySelectorAll('[data-opt]').forEach(c=>{c.checked=!!OPT[c.dataset.opt];c.addEventListener('change',()=>{OPT[c.dataset.opt]=c.checked;redraw()})});
 document.getElementById('fit').onclick=()=>{views[0].fit();redraw()};document.getElementById('zin').onclick=()=>{STATE.k*=1.4;redraw()};document.getElementById('zout').onclick=()=>{STATE.k/=1.4;redraw()};
 document.getElementById('gall').onclick=()=>{const all=Object.values(OPT.grp).some(v=>v===false);document.querySelectorAll('[data-rg]').forEach(c=>{c.checked=all;OPT.grp[c.dataset.rg]=all});redraw()};
 views[0].fit();redraw();window.addEventListener('resize',redraw);
 window.matchMedia('(prefers-color-scheme: dark)').addEventListener('change',redraw)}
build();
"""

PAGE = """<!doctype html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>__TITLE__</title><style>__CSS__</style></head><body>
<header><h1>__H1__</h1><span class="meta">__META__</span></header>
<div class="tools" style="padding:0 16px">
<button id="fit">fit</button><button id="zin">+</button><button id="zout">&minus;</button>
<label><input type="checkbox" data-opt="gun"> gun</label><label><input type="checkbox" data-opt="radar"> radar</label>
<label><input type="checkbox" data-opt="air"> air</label><label><input type="checkbox" data-opt="paths"> group paths</label>
<label><input type="checkbox" data-opt="allpaths"> all paths</label><label><input type="checkbox" data-opt="labels"> labels</label>
<label><input type="checkbox" data-opt="hidden"> hidden / wave units</label><label><input type="checkbox" data-opt="forts"> forts</label>
<label><input type="checkbox" data-opt="ticks"> heading ticks</label><button id="gall">ranges: all / none</button>
<span class="legend">shapes: long hull BB, mid CA/CL, small DD, flat box CV, triangle PT, box cargo / landing, plane; dashed = hidden at start or wave;
gold outline = upgradeable; squares HQ / command building (thick = capturable), triangles airfields, diamonds shipyards, dots forts;
white dashes = border, grey dots = nav grid</span></div>
__DIFF__
<div id="cols" class="cols"></div><div id="tip"></div>
<script type="application/json" id="mkdata">__DATA__</script>
<script>__JS__</script></body></html>
"""


def page(missions, diff_text=None):
    m0 = missions[0]
    title = (m0['title'] or m0['id']) + (' (compare)' if len(missions) > 1 else '')
    meta = ' · '.join('%s, player %s, %s, %d units, %d groups, %d stages' % (m['id'], m['player'], m['kind'], len(m['units']), len(m['groups']), len(m['stages']))
                      for m in missions)
    dtxt = ''
    if diff_text:
        first = diff_text.split('\n')[1] if '\n' in diff_text else ''
        dtxt = '<div class="diff"><details><summary>Diff: %s</summary><pre>%s</pre></details></div>' % (html.escape(first), html.escape(diff_text))
    data = json.dumps(dict(missions=missions), ensure_ascii=False, separators=(',', ':')).replace('</', '<\\/')
    return (PAGE.replace('__TITLE__', html.escape(title[:80])).replace('__CSS__', CSS).replace('__H1__', html.escape(title)).replace('__META__', html.escape(meta))
            .replace('__DIFF__', dtxt).replace('__JS__', JS).replace('__DATA__', data))


# ----------------------------------------------------------------------------------------------- PNG
def png(js, out, view=None, world=None, px=1600, title=None):
    """static map picture (Pillow): land, border, nav box, gun circles, group paths, bases, units with heading ticks, group labels"""
    from PIL import Image, ImageDraw, ImageFont
    view = view or view_box(js)
    W = world or M.World.from_map(js.get('map', {}))
    x0, z0, x1, z1 = view
    w = px
    h = int(round(px * (z1 - z0) / (x1 - x0)))
    if h > px * 1.4: h = int(px * 1.4); w = int(round(h * (x1 - x0) / (z1 - z0)))
    k = w / (x1 - x0)
    X = lambda x: (x - x0) * k
    Y = lambda z: (z1 - z) * k
    img = Image.new('RGBA', (w, h), (214, 232, 242, 255))
    if W.parts:
        land = Image.fromarray(land_rgba(W.raster(x0, z0, x1, z1, w, h)), 'RGBA')
        img.alpha_composite(land)
    ov = Image.new('RGBA', (w, h), (0, 0, 0, 0))
    d = ImageDraw.Draw(ov)
    try:
        font = ImageFont.truetype('DejaVuSans.ttf', 13); fontb = ImageFont.truetype('DejaVuSans-Bold.ttf', 14)
    except OSError:
        try: font = ImageFont.truetype('arial.ttf', 13); fontb = ImageFont.truetype('arialbd.ttf', 14)
        except OSError: font = fontb = ImageFont.load_default()
    units = [u for u in js.get('units', []) if not u.get('removed')]
    for u in units:                                        # gun circles (translucent)
        g = (u.get('ranges') or {}).get('gun') or 0
        if g > 0 and not u.get('hidden'):
            c = SIDE_RGB.get(u.get('side'), SIDE_RGB['Neutral'])
            r = g * k
            d.ellipse([X(u['x']) - r, Y(u['z']) - r, X(u['x']) + r, Y(u['z']) + r], fill=c + (14,))
    img.alpha_composite(ov)
    ov = Image.new('RGBA', (w, h), (0, 0, 0, 0)); d = ImageDraw.Draw(ov)
    mp = js.get('map', {})
    full = mp.get('border_full_width', True)
    bx = (mp.get('border_x') or 0) / (2 if full else 1); bz = (mp.get('border_y') or 0) / (2 if full else 1)

    def dashed_rect(a, b, c_, e, col, dash=10):
        for (p, q) in (((a, b), (c_, b)), ((c_, b), (c_, e)), ((c_, e), (a, e)), ((a, e), (a, b))):
            L = math.hypot(q[0] - p[0], q[1] - p[1]); n = max(1, int(L / dash))
            for i in range(0, n, 2):
                t0, t1 = i / n, min(1, (i + 1) / n)
                d.line([(p[0] + (q[0] - p[0]) * t0, p[1] + (q[1] - p[1]) * t0), (p[0] + (q[0] - p[0]) * t1, p[1] + (q[1] - p[1]) * t1)], fill=col, width=2)
    if bx: dashed_rect(X(-bx), Y(bz), X(bx), Y(-bz), (255, 255, 255, 230))
    if mp.get('nav_half'): n = mp['nav_half']; dashed_rect(X(-n), Y(n), X(n), Y(-n), (110, 110, 110, 200), 5)
    used = {g.get('path'): g for g in js.get('groups', []) if g.get('path')}
    for p in js.get('paths', []):
        if p['name'] not in used: continue
        c = SIDE_RGB.get(used[p['name']].get('side'), SIDE_RGB['Neutral'])
        pts = [(X(a), Y(b)) for a, b in p['points']]
        if len(pts) > 1: d.line(pts + ([pts[0]] if len(pts) > 2 else []), fill=c + (200,), width=2)
    taken = []
    def label(x, y, t, f, col, halo=False):                                       # the first free place downwards: labels never cover each other
        bw, bh = d.textbbox((0, 0), t, font=f)[2:]
        if x + bw > w - 4: x -= bw + 24
        for i in range(24):
            if not any(x < r[2] and x + bw > r[0] and y < r[3] and y + bh > r[1] for r in taken): break
            y += 5
        taken.append((x, y, x + bw, y + bh))
        if halo:
            for dx, dy in ((-1, 0), (1, 0), (0, -1), (0, 1)): d.text((x + dx, y + dy), t, fill=(255, 255, 255, 230), font=f)
        d.text((x, y), t, fill=col, font=f)
    for b in js.get('bases', []):
        c = SIDE_RGB.get(b.get('side'), SIDE_RGB['Neutral']) + (255,)
        x, y = X(b['x']), Y(b['z'])
        if b.get('type') == 'CommandBuilding': d.rectangle([x - 7, y - 7, x + 7, y + 7], fill=c, outline=(20, 20, 20, 255), width=3 if b.get('capturable') else 1)
        elif b.get('type') == 'AirField': d.polygon([(x, y - 8), (x + 8, y + 6), (x - 8, y + 6)], fill=c, outline=(20, 20, 20, 255))
        elif b.get('type') == 'Shipyard': d.polygon([(x, y - 8), (x + 8, y), (x, y + 8), (x - 8, y)], fill=c, outline=(20, 20, 20, 255))
        else: d.ellipse([x - 2.5, y - 2.5, x + 2.5, y + 2.5], fill=c)
        if b.get('type') != 'LandFort': label(x + 10, y - 7, b['name'], font, (20, 20, 20, 255))
    size = {'BattleShip': 9, 'MotherShip': 9, 'Cruiser': 7, 'Destroyer': 5.5, 'Submarine': 5, 'TorpedoBoat': 4.5, 'Cargo': 6, 'LandingShip': 4.5}
    wid = {'BattleShip': 3, 'MotherShip': 3.4, 'Cruiser': 2.5, 'Destroyer': 1.9, 'Submarine': 1.4, 'TorpedoBoat': 2.2, 'Cargo': 2.6, 'LandingShip': 2.4}
    for u in units:
        c = SIDE_RGB.get(u.get('side'), SIDE_RGB['Neutral'])
        x, y = X(u['x']), Y(u['z'])
        a = math.radians(u.get('hdg') or 0)
        fx, fy = math.sin(a), -math.cos(a)                # forward on screen
        rx, ry = -fy, fx
        if u.get('cat') == 'plane':
            L, B = 6, 6
            poly = [(x + fx * L, y + fy * L), (x - fx * 4 + rx * B, y - fy * 4 + ry * B), (x - fx * 2, y - fy * 2), (x - fx * 4 - rx * B, y - fy * 4 - ry * B)]
        else:
            L = size.get(u.get('type'), 5.5) * 1.15; B = wid.get(u.get('type'), 2) * 1.15
            poly = [(x + fx * L, y + fy * L), (x + fx * L * .45 + rx * B, y + fy * L * .45 + ry * B), (x - fx * L + rx * B, y - fy * L + ry * B),
                    (x - fx * L - rx * B, y - fy * L - ry * B), (x + fx * L * .45 - rx * B, y + fy * L * .45 - ry * B)]
        hid = u.get('hidden')
        d.polygon(poly, fill=None if hid else c + (255,), outline=c + (255,) if hid else (25, 25, 25, 255))
        d.line([(x + fx * (L + 1), y + fy * (L + 1)), (x + fx * (L + 9), y + fy * (L + 9))], fill=c + (255,), width=2)
    for g in js.get('groups', []):
        u = next((u for u in units if u['name'] == g.get('leader')), None)
        if not u: continue
        c = SIDE_RGB.get(g.get('side'), SIDE_RGB['Neutral'])
        t = '%s (%d)%s' % (g['id'], len(g.get('units', [])), ' wave' if g.get('spawn') == 'wave' else '')
        x, y = X(u['x']) + 12, Y(u['z']) - 22
        label(x, y, t, fontb, c + (255,), True)
    # scale bar + title
    want = w / 6 / k
    p10 = 10 ** math.floor(math.log10(want)); nice = max(v * p10 for v in (1, 2, 5) if v * p10 <= want)
    d.rectangle([8, h - 34, 8 + nice * k + 90, h - 8], fill=(255, 255, 255, 200))
    d.line([(16, h - 20), (16 + nice * k, h - 20)], fill=(20, 20, 20, 255), width=4)
    d.text((24 + nice * k, h - 29), '%g km' % (nice / 1000) if nice >= 1000 else '%d m' % nice, fill=(20, 20, 20, 255), font=font)
    t = title or '%s - %s (player %s, %s)' % (js.get('id'), js.get('title'), js.get('player_party'), js.get('kind'))
    d.rectangle([0, 0, w, 24], fill=(255, 255, 255, 200)); d.text((8, 4), t, fill=(20, 20, 20, 255), font=fontb)
    img.alpha_composite(ov)
    Path(out).parent.mkdir(parents=True, exist_ok=True)
    img.convert('RGB').save(out, optimize=True)
    return out


# ----------------------------------------------------------------------------------------------- main
def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mission')
    ap.add_argument('--compare', metavar='NEW', help='the first file is the mission before, this one after; PNGs: <name>.before.png and <name>.after.png')
    ap.add_argument('--out')
    ap.add_argument('--png', nargs='?', const='', help='also write a PNG (default path: next to the HTML)')
    ap.add_argument('--no-html', action='store_true')
    a = ap.parse_args(argv)
    p = Path(a.mission)
    js = json.load(open(p, encoding='utf-8'))
    other = json.load(open(a.compare, encoding='utf-8')) if a.compare else None
    stem = p.name[:-5] if p.name.endswith('.json') else p.stem
    out = Path(a.out) if a.out else M.HERE / 'out' / (stem + ('.compare' if other else '') + '.html')
    world = M.World.from_map(js.get('map', {}))
    extra = []
    if other:
        v2 = view_box(other); extra = [(v2[0], v2[1]), (v2[2], v2[3])]
    view = view_box(js, extra)
    if not a.no_html:
        ms = [mission_data(js, view, world)]
        dt = None
        if other:
            ow = M.World.from_map(other.get('map', {}))
            ms.append(mission_data(other, view, ow))
            import mk_diff
            dt = mk_diff.render(mk_diff.diff(js, other))
        out.parent.mkdir(parents=True, exist_ok=True)
        open(out, 'w', encoding='utf-8', newline='\n').write(page(ms, dt))
        print('html: %s (%d KB)' % (out, out.stat().st_size // 1024))
    if a.png is not None:
        pp = Path(a.png) if a.png else out.with_suffix('.png')
        if other: pp0, pp = pp, pp.with_name(pp.stem + '.before.png')
        png(js, pp, view, world)
        print('png: %s' % pp)
        if other:
            q = pp0.with_name(pp0.stem + '.after.png')
            png(other, q, view, M.World.from_map(other.get('map', {})))
            print('png: %s' % q)
    return 0


if __name__ == '__main__':
    sys.exit(main())
