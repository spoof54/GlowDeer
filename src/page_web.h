// Appli web (une seule page, servie par web.h). Français ou anglais selon la langue du téléphone.
// Même appli pour toutes les créatures : le nom et la créature (renne, lapin…) se choisissent dans Réglages.
#pragma once
static const char PAGE_WEB[] PROGMEM = R"=====(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0c1020"><title>…</title>
<link rel="icon" href="/icone.svg" type="image/svg+xml"><link rel="apple-touch-icon" href="/icone.png">
<meta name="apple-mobile-web-app-title" content="GlowEyes"><meta name="application-name" content="GlowEyes">
<style>
:root{--bg:#0c1020;--bg2:#1c1840;--card:rgba(255,255,255,.055);--line:rgba(255,255,255,.1);--txt:#f3f1fa;--dim:#9a98b8;
--acc:#ff4d3d;--acc2:#ffc65c;--ok:#4fd18b}
body.lapin{--bg:#0f1a1c;--bg2:#1d3036;--acc:#ff7eb6;--acc2:#a8f0c6}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;color:var(--txt);font:16px/1.45 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;min-height:100vh;
background:radial-gradient(1.5px 1.5px at 12% 18%,#fff8 50%,#0000),radial-gradient(1px 1px at 72% 8%,#fff6 50%,#0000),
radial-gradient(1.5px 1.5px at 86% 30%,#fff5 50%,#0000),radial-gradient(1px 1px at 30% 40%,#fff4 50%,#0000),
radial-gradient(1px 1px at 55% 22%,#fff5 50%,#0000),radial-gradient(130% 70% at 50% 0,var(--bg2) 0,var(--bg) 75%) fixed;
padding:max(14px,env(safe-area-inset-top)) 14px 34px}
.wrap{max-width:440px;margin:auto}
header{text-align:center;margin:0 0 14px}
#logo{width:132px;height:132px;cursor:pointer;filter:drop-shadow(0 8px 24px rgba(0,0,0,.45))}
#logo .lid{transform-box:fill-box;transform-origin:center;transform:scaleY(0);animation:bl 5s infinite}
#logo.blink .lid{animation:bl2 .35s}
@keyframes bl{0%,94%,100%{transform:scaleY(0)}97%{transform:scaleY(1)}}
@keyframes bl2{0%,100%{transform:scaleY(0)}45%{transform:scaleY(1)}}
h1{margin:2px 0 0;font-size:28px;letter-spacing:.3px}
.sub{color:var(--dim);font-size:13px}
.dot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#6a6886;margin-right:6px;vertical-align:1px}.dot.ok{background:var(--ok)}
.card{background:var(--card);border:1px solid var(--line);border-radius:22px;padding:16px;margin-bottom:12px;backdrop-filter:blur(6px)}
.row{display:flex;align-items:center;justify-content:space-between;gap:10px}
h2{margin:0;font-size:19px;display:flex;align-items:center;gap:10px}
h2 i{font-style:normal;font-size:22px}
details>summary{list-style:none;cursor:pointer;display:flex;justify-content:space-between;align-items:center}
details>summary::-webkit-details-marker{display:none}
details>summary:after{content:"›";font-size:24px;color:var(--dim);transform:rotate(90deg);transition:.2s}
details[open]>summary:after{transform:rotate(-90deg)}
.tog{position:relative;width:54px;height:32px;flex:none}
.tog input{opacity:0;width:0;height:0}
.tog span{position:absolute;inset:0;background:#3a3858;border-radius:32px;transition:.2s}
.tog span:before{content:"";position:absolute;width:26px;height:26px;left:3px;top:3px;background:#fff;border-radius:50%;transition:.2s}
.tog input:checked+span{background:var(--ok)}
.tog input:checked+span:before{transform:translateX(22px)}
.lbl{color:var(--dim);font-size:13px;margin:16px 0 8px;display:flex;justify-content:space-between}
.lbl b{color:var(--txt);font-weight:500}
.sw{display:grid;grid-template-columns:repeat(9,1fr);gap:7px}
.sw button,.sw label{width:100%;aspect-ratio:1;border-radius:50%;border:2px solid rgba(255,255,255,.18);cursor:pointer;padding:0;position:relative;transition:.15s}
.sw .on{border:3px solid #fff;transform:scale(1.12);box-shadow:0 0 14px rgba(255,255,255,.35)}
.rainbow{background:conic-gradient(red,#ff0,lime,cyan,blue,#f0f,red)}
.sw input[type=color]{position:absolute;opacity:0;inset:0;width:100%;height:100%;cursor:pointer}
.seg{display:flex;background:rgba(0,0,0,.25);border-radius:14px;padding:4px;gap:4px}
.seg button{flex:1;border:0;background:none;color:var(--dim);border-radius:10px;padding:9px 4px;font-size:15px;cursor:pointer}
.seg button.on{background:var(--acc);color:#fff;font-weight:600}
.chips{display:flex;flex-wrap:wrap;gap:8px}
.chip{background:rgba(255,255,255,.07);border:1px solid var(--line);color:var(--txt);border-radius:20px;padding:8px 14px;font-size:14px;cursor:pointer}
.chip.on{background:var(--acc);border-color:var(--acc)}
input[type=range]{width:100%;accent-color:var(--acc);height:28px;margin:0}
.btns{display:flex;gap:10px;margin-top:16px}
.btn{flex:1;background:rgba(255,255,255,.08);color:var(--txt);border:1px solid var(--line);border-radius:14px;padding:12px 8px;font-size:15px;cursor:pointer;text-align:center}
.btn:active{transform:scale(.97)}
.btn.main{background:var(--acc);border-color:var(--acc);color:#fff;font-weight:600}
.btn:disabled{opacity:.4}
.off{opacity:.35;pointer-events:none}
.note{font-size:13px;color:var(--dim);margin-top:10px}
.note b{color:var(--txt);font-weight:500}
input[type=text],input[type=password],input[type=number],input[type=time],select{width:100%;background:rgba(0,0,0,.3);color:var(--txt);
border:1px solid var(--line);border-radius:12px;padding:10px;font-size:15px}
.f{margin-top:10px}.f label{display:block;font-size:13px;color:var(--dim);margin-bottom:4px}
.two{display:flex;gap:10px}.two>*{flex:1}
.pl{border:1px solid var(--line);border-radius:14px;padding:10px;margin-top:10px}
.days{display:flex;gap:4px;margin-bottom:8px}
.days button{flex:1;padding:7px 0;border-radius:8px;border:1px solid var(--line);background:rgba(255,255,255,.06);color:var(--dim);font-size:13px}
.days button.on{background:var(--ok);border-color:var(--ok);color:#06210f;font-weight:600}
.del{background:none;border:none;color:#ff8a7a;font-size:13px;padding:6px 0 0;cursor:pointer}
.sec{border-top:1px solid var(--line);margin-top:16px;padding-top:4px}
.sec h3{font-size:15px;margin:10px 0 0}
.link{background:none;border:0;color:var(--dim);text-decoration:underline;font-size:13px;padding:8px 0 0;cursor:pointer}
#maj{display:none}
.bar{height:6px;background:rgba(255,255,255,.1);border-radius:6px;overflow:hidden;margin-top:10px;display:none}
.bar i{display:block;height:100%;width:0;background:var(--ok)}
.err{color:#ff8a7a;font-size:13px;min-height:1em;text-align:center}
footer{text-align:center;color:var(--dim);font-size:12px;margin-top:8px;opacity:.7}
</style></head><body><div class="wrap">
<header>
<svg id="logo" viewBox="0 0 120 120"></svg>
<h1 id="name"></h1><div class="sub" id="status">…</div>
</header>

<div class="card" id="cEyes">
<div class="row"><h2><i>👀</i><span data-t="eyes"></span></h2><label class="tog"><input type="checkbox" id="eyesOn"><span></span></label></div>
<div class="lbl"><span data-t="color"></span><b id="tintName"></b></div>
<div class="sw" id="tints"></div>
<div class="lbl"><span data-t="styleL"></span></div>
<div class="seg" id="styles"></div>
<div class="lbl"><span data-t="mood"></span></div>
<div class="seg" id="moods"></div>
<div class="lbl"><span data-t="bright"></span><b id="eyesLumV"></b></div>
<input type="range" id="eyesLum" min="8" max="255">
<div class="btns"><button class="btn" id="blink" data-t="blink"></button><button class="btn" id="wink" data-t="wink"></button></div>
</div>

<div class="card" id="cNose">
<div class="row"><h2><i id="noseIco">🔴</i><span data-t="nose"></span></h2><label class="tog"><input type="checkbox" id="noseOn"><span></span></label></div>
<div class="lbl"><span data-t="color"></span></div>
<div class="sw" id="noseCols"></div>
<div class="lbl"><span data-t="effect"></span></div>
<div class="chips" id="fx"></div>
<div class="lbl"><span data-t="bright"></span><b id="noseLumV"></b></div>
<input type="range" id="noseLum" min="1" max="255">
</div>

<details class="card" id="cProg"><summary><h2><i>⏰</i><span data-t="prog"></span></h2></summary>
<div class="row" style="margin-top:14px"><span data-t="progOn"></span><label class="tog"><input type="checkbox" id="progOn"><span></span></label></div>
<div id="plages"></div>
<div class="btns"><button class="btn" id="plAdd" data-t="add"></button><button class="btn main" id="progSave" data-t="save"></button></div>
<div class="note" id="clock"></div>
</details>

<details class="card"><summary><h2><i>⚙️</i><span data-t="settings"></span></h2></summary>
<h3 data-t="who"></h3>
<div class="two"><div class="f"><label data-t="crea"></label><select id="crea"></select></div>
<div class="f"><label data-t="nomL"></label><input type="text" id="nomIn" maxlength="24" autocomplete="off"></div></div>
<div class="btns"><button class="btn main" id="whoSave" data-t="saveRestart"></button></div>
<div class="sec"><h3 data-t="wifi"></h3>
<div class="note" id="netState"></div>
<div class="f"><label data-t="ssid"></label><div class="two"><input type="text" id="ssid" list="ssids" autocomplete="off" style="flex:3">
<button class="btn" id="scan" style="flex:1;margin:0" data-t="scan"></button></div><datalist id="ssids"></datalist></div>
<div class="f"><label data-t="pass"></label><input type="password" id="wpass" autocomplete="new-password"></div>
<div class="btns"><button class="btn" id="netForget" data-t="forget"></button><button class="btn main" id="netSave" data-t="saveRestart"></button></div>
<div class="note" id="netNote"></div></div>

<div class="sec"><h3 data-t="upd"></h3>
<div class="note" id="updState"></div>
<div class="btns"><button class="btn main" id="updBtn"></button></div>
<label class="link"><span data-t="upload"></span><input type="file" id="maj" accept=".bin"></label>
<div class="bar" id="bar"><i></i></div></div>

<div class="sec"><div class="row" style="margin-top:10px"><h3 style="margin:0" data-t="batExt"></h3><label class="tog"><input type="checkbox" id="batExt"><span></span></label></div>
<div class="note" id="batHint"></div></div>

<div class="sec"><h3 data-t="tz"></h3><div class="f"><select id="tz"></select></div></div>

<details class="sec"><summary><h3 style="margin:10px 0">Home Assistant</h3></summary>
<div class="two"><div class="f" style="flex:3"><label data-t="host"></label><input type="text" id="mhost" placeholder="192.168.1.10"></div>
<div class="f"><label>Port</label><input type="number" id="mport"></div></div>
<div class="two"><div class="f"><label data-t="user"></label><input type="text" id="muser" autocomplete="off"></div>
<div class="f"><label data-t="pass"></label><input type="password" id="mpass" autocomplete="new-password"></div></div>
<div class="btns"><button class="btn main" id="mqSave" data-t="saveRestart"></button></div>
<div class="note" data-t="haNote"></div>
</details>
</details>
<div class="err" id="err"></div>
<footer id="foot"></footer>
</div>
<script>
const FR=(navigator.language||'').startsWith('fr');
const T=FR?{eyes:'Yeux',nose:'Nez',color:'Couleur',bright:'Luminosité',blink:'Cligner',wink:"Clin d'œil",effect:'Effet',custom:'perso',
mood:'Caractère',styleL:'Style',stl:{'réaliste':'Réaliste',manga:'Manga',chibi:'Chibi'},who:'Créature et nom',crea:'Créature',nomL:'Nom (et WiFi)',wifi:'WiFi de la maison',
crs:{renne:'Renne',lapin:'Lapin'},on:'Connecté',off:'Hors ligne',batt:'Batterie',
prog:'Horaires',progOn:'Allumer et éteindre tout seul',add:'Ajouter',tz:'Fuseau horaire',
save:'Enregistrer',from:'De',to:'à',del:'Supprimer',clock:'Heure : ',unknown:'inconnue',
days:['L','M','M','J','V','S','D'],settings:'Réglages',ssid:'WiFi de la maison',scan:'Chercher',pass:'Mot de passe',
host:'Adresse de Home Assistant (MQTT)',user:'Utilisateur',forget:'Oublier',saveRestart:'Enregistrer',
netNote:"Avec le WiFi de la maison : heure exacte, mises à jour et Home Assistant. Le WiFi {n} reste disponible.",
haNote:'Les commandes apparaissent toutes seules dans Home Assistant (intégration MQTT).',
kept:'inchangé',netOk:'Connecté à',netNo:'Pas de WiFi maison',netTry:'Connexion à',mqttOk:'Home Assistant connecté',mqttNo:'Home Assistant non connecté',
restart:'{C} redémarre…',upd:'Mise à jour',check:'Rechercher une mise à jour',install:'Installer la version ',upload:'Installer un fichier .bin',
ver:'Version',uptodate:'À jour',needNet:'Il faut le WiFi de la maison.',
updating:'Mise à jour en cours, {c} va redémarrer…',done:'Mis à jour, redémarrage…',fail:'Échec : ',
batExt:'Sur batterie externe',batHint:'Garde {c} toujours éveillé, sinon la batterie se coupe toute seule.',
moods:{calme:'Calme',normal:'Normal',vif:'Vif'},
cr:{renne:['le renne','Le renne'],lapin:['le lapin','Le lapin']}}
:{eyes:'Eyes',nose:'Nose',color:'Colour',bright:'Brightness',blink:'Blink',wink:'Wink',effect:'Effect',custom:'custom',
mood:'Mood',styleL:'Style',stl:{'réaliste':'Realistic',manga:'Manga',chibi:'Chibi'},who:'Creature and name',crea:'Creature',nomL:'Name (and WiFi)',wifi:'Home WiFi',
crs:{renne:'Reindeer',lapin:'Bunny'},on:'Connected',off:'Offline',batt:'Battery',
prog:'Schedule',progOn:'Turn on and off by itself',add:'Add',tz:'Time zone',
save:'Save',from:'From',to:'to',del:'Remove',clock:'Time: ',unknown:'unknown',
days:['M','T','W','T','F','S','S'],settings:'Settings',ssid:'Home WiFi',scan:'Scan',pass:'Password',
host:'Home Assistant address (MQTT)',user:'User',forget:'Forget',saveRestart:'Save',
netNote:'With home WiFi: exact time, updates and Home Assistant. The {n} WiFi stays available.',
haNote:'Controls show up in Home Assistant by themselves (MQTT integration).',
kept:'unchanged',netOk:'Connected to',netNo:'No home WiFi',netTry:'Connecting to',mqttOk:'Home Assistant connected',mqttNo:'Home Assistant not connected',
restart:'{C} is restarting…',upd:'Update',check:'Check for updates',install:'Install version ',upload:'Install a .bin file',
ver:'Version',uptodate:'Up to date',needNet:'Needs home WiFi.',
updating:'Updating, {c} will restart…',done:'Updated, restarting…',fail:'Failed: ',
batExt:'On a power bank',batHint:'Keeps {c} awake, otherwise the power bank switches itself off.',
moods:{calme:'Calm',normal:'Normal',vif:'Lively'},
cr:{renne:['the reindeer','The reindeer'],lapin:['the bunny','The bunny']}};
const EN={brun:'brown',noisette:'hazel',vert:'green',bleu:'blue',gris:'grey',violet:'violet',rose:'pink',or:'gold',personnalisée:'custom',
fixe:'steady',pulsation:'pulse',clignote:'blink',scintille:'flicker','arc-en-ciel':'rainbow'};
const nm=s=>FR?s:(EN[s]||s);
const NOSE=[[255,12,0],[255,90,0],[255,190,90],[0,220,40],[0,90,255],[255,0,140],[150,0,255]];
const TZ=[['Europe (Paris, Bruxelles, Berlin…)','CET-1CEST,M3.5.0,M10.5.0/3'],['UK, Ireland, Portugal','GMT0BST,M3.5.0/1,M10.5.0'],
['Europe East (Athens, Helsinki)','EET-2EEST,M3.5.0/3,M10.5.0/4'],['US / Canada Eastern','EST5EDT,M3.2.0,M11.1.0'],
['US / Canada Central','CST6CDT,M3.2.0,M11.1.0'],['US / Canada Mountain','MST7MDT,M3.2.0,M11.1.0'],['US / Canada Pacific','PST8PDT,M3.2.0,M11.1.0'],
['Australia East (Sydney)','AEST-10AEDT,M10.1.0,M4.1.0/3'],['Réunion','<+04>-4'],['Guadeloupe, Martinique','AST4'],
['Nouvelle-Calédonie','<+11>-11'],['Polynésie (Tahiti)','<-10>10'],['UTC','UTC0']];
const $=id=>document.getElementById(id);
let S=null,busy=0,PL=null,plDirty=false,CR=['',''];const K={},slide={},tmr={};
const CRX=FR?['la créature','La créature']:['the creature','The creature'];
const tx=s=>s.replace('{c}',CR[0]).replace('{C}',CR[1]).replace('{n}',S?S.nom:'');
document.querySelectorAll('[data-t]').forEach(e=>e.textContent=T[e.dataset.t]);
const hex=c=>'#'+c.map(v=>v.toString(16).padStart(2,'0')).join('');
const rgb=h=>[1,3,5].map(i=>parseInt(h.substr(i,2),16));
const same=(a,b)=>a&&b&&a.every((v,i)=>Math.abs(v-b[i])<3);
const hm=m=>String(m/60|0).padStart(2,'0')+':'+String(m%60).padStart(2,'0');
const mn=s=>{const[h,m]=s.split(':');return(+h)*60+(+m)};
function err(m){$('err').textContent=m||''}
function el(tag,cls,txt){const e=document.createElement(tag);if(cls)e.className=cls;if(txt!=null)e.textContent=txt;return e}
async function post(p,o){busy++;try{const r=await fetch(p,{method:'POST',headers:{'Content-Type':'application/json'},body:o?JSON.stringify(o):''});
if(r.status==200&&(r.headers.get('Content-Type')||'').includes('json')){S=await r.json();draw()}err()}catch(e){err(T.off)}busy--}
async function load(){if(busy)return;try{const r=await fetch('/etat',{cache:'no-store'});S=await r.json();draw();err();syncClock()}
catch(e){$('status').innerHTML=`<span class="dot"></span>${T.off}`}}
let synced=false;
function syncClock(){if(synced)return;synced=true;const now=Math.floor(Date.now()/1000);
if(!S.prog.heure||Math.abs(S.prog.heure-now)>90)post('/heure',{t:now})}
// logo : la créature, avec la couleur des yeux et du nez en direct ; un toucher la fait cligner
function eye(x){return`<circle cx="${x}" cy="62" r="11" fill="#fbf6ee"/><circle cx="${x+2}" cy="63" r="7.5" fill="url(#ir)"/>
<circle cx="${x+2}" cy="63" r="3.6" fill="#0a0a12"/><circle cx="${x+4.5}" cy="59.5" r="2.2" fill="#fff"/>
<ellipse class="lid" cx="${x}" cy="62" rx="12" ry="12" fill="var(--skin)"/>`}
function logo(cr){const L=cr=='lapin',g=$('logo');g.style.setProperty('--skin',L?'#f1ebe4':'#9a6440');
g.innerHTML=`<defs><radialGradient id="ir"><stop offset="0" id="ir0"/><stop offset=".55" id="ir1"/><stop offset="1" id="ir2"/></radialGradient>
<radialGradient id="glow"><stop offset="0" id="gl0" stop-opacity=".9"/><stop offset="1" id="gl1" stop-opacity="0"/></radialGradient></defs>`+
(L?`<g fill="#f1ebe4"><ellipse cx="44" cy="26" rx="10" ry="26" transform="rotate(-12 44 26)"/><ellipse cx="76" cy="26" rx="10" ry="26" transform="rotate(12 76 26)"/></g>
<g fill="#f7b6cd"><ellipse cx="44" cy="28" rx="5" ry="18" transform="rotate(-12 44 28)"/><ellipse cx="76" cy="28" rx="5" ry="18" transform="rotate(12 76 28)"/></g>
<ellipse cx="60" cy="72" rx="40" ry="36" fill="#f1ebe4"/><ellipse cx="60" cy="92" rx="20" ry="13" fill="#fff"/>
<circle cx="60" cy="86" r="16" fill="url(#glow)"/><path d="M54 84h12l-6 6z" fill="var(--nose)"/>
<g stroke="#c9bfb4" stroke-width="1.5" stroke-linecap="round"><path d="M40 90H24M40 95l-14 4M80 90h16M80 95l14 4"/></g>`
:`<g fill="none" stroke="#e9c27a" stroke-width="5" stroke-linecap="round" stroke-linejoin="round">
<path d="M42 40C30 30 26 18 30 4M33 24 18 18M30 12 20 4"/><path d="M78 40c12-10 16-22 12-36M87 24l15-6M90 12l10-8"/></g>
<ellipse cx="26" cy="52" rx="13" ry="7" fill="#7d4e30" transform="rotate(-25 26 52)"/><ellipse cx="94" cy="52" rx="13" ry="7" fill="#7d4e30" transform="rotate(25 94 52)"/>
<path d="M60 34c22 0 34 16 32 38-2 22-14 40-32 40S30 94 28 72C26 50 38 34 60 34z" fill="#9a6440"/>
<ellipse cx="60" cy="96" rx="20" ry="15" fill="#c9966b"/>
<circle cx="60" cy="96" r="22" fill="url(#glow)"/><circle cx="60" cy="96" r="9" fill="var(--nose)"/><circle cx="57" cy="93" r="2.5" fill="#fff" opacity=".6"/>`)
+eye(43)+eye(77);g.onclick=()=>{g.classList.remove('blink');void g.offsetWidth;g.classList.add('blink');post('/cligner')}}
function drawLogo(yc,nc,non){const L=c=>c.map(v=>Math.min(255,Math.round(v*1.6+20))),D=c=>c.map(v=>Math.round(v*.3+4));
$('ir0').setAttribute('stop-color',hex(L(yc)));$('ir1').setAttribute('stop-color',hex(yc));$('ir2').setAttribute('stop-color',hex(D(yc)));
const n=non?hex(nc):'#5a3a2a';$('logo').style.setProperty('--nose',n);
['gl0','gl1'].forEach(i=>$(i).setAttribute('stop-color',non?hex(nc):'#000'))}
function swatch(box,c,on,click,t){const b=el('button',on?'on':'');b.style.background=hex(c);b.onclick=click;if(t)b.title=t;box.appendChild(b)}
function picker(box,cur,on,cb){const l=el('label','rainbow'+(on?' on':''));l.title=T.custom;
const i=document.createElement('input');i.type='color';i.value=hex(cur);i.onchange=()=>cb(rgb(i.value));l.appendChild(i);box.appendChild(l)}
function draw(){
if(!K.cr){K.cr=1;const c=S.creature||'renne';document.body.className=c;CR=T.cr[c]||CRX;const cs=$('crea');(S.creatures||[c]).forEach((k,i)=>{const o=el('option','',T.crs[k]||k);o.value=i;o.selected=k==c;cs.appendChild(o)});
$('nomIn').value=S.nom;logo(c);
$('name').textContent=S.nom;document.title=S.nom;$('noseIco').textContent=c=='lapin'?'🌸':'🔴';
$('netNote').textContent=tx(T.netNote);$('batHint').textContent=tx(T.batHint)}
const y=S.yeux,n=S.nez,yc=[y.color.r,y.color.g,y.color.b],nc=[n.color.r,n.color.g,n.color.b];
let st=`<span class="dot ok"></span>${T.on}`;if(S.batterie)st+=` · ${T.batt} ${(S.batterie/1000).toFixed(2)} V`;$('status').innerHTML=st;
drawLogo(yc,nc,n.state=='ON');
$('eyesOn').checked=y.state=='ON';$('cEyes').querySelectorAll('.sw,.seg,.btns,.lbl,input[type=range]').forEach(e=>e.classList.toggle('off',y.state!='ON'));
$('tintName').textContent=nm(y.effect);
const tb=$('tints');if(K.t!==(K.t=y.effect+hex(yc))){tb.innerHTML='';
S.teintes.forEach(t=>swatch(tb,t.c,y.effect==t.n,()=>post('/yeux',{effect:t.n}),nm(t.n)));
picker(tb,yc,y.effect=='personnalisée',c=>post('/yeux',{color:{r:c[0],g:c[1],b:c[2]}}))}
const sb=$('styles');if(K.s!==(K.s=S.anim.style)){sb.innerHTML='';
(S.styles||[]).forEach((n,i)=>{const b=el('button',S.anim.style==i?'on':'',T.stl[n]||n);b.onclick=()=>post('/anim',{style:i});sb.appendChild(b)})}
const mb=$('moods'),a=S.anim;if(K.m!==(K.m=a.caractere_nom)){mb.innerHTML='';
['calme','normal','vif'].forEach((m,i)=>{const b=el('button',a.caractere==i?'on':'',T.moods[m]);b.onclick=()=>post('/anim',{caractere:i});mb.appendChild(b)})}
$('noseOn').checked=n.state=='ON';$('cNose').querySelectorAll('.sw,input[type=range],.chips,.lbl').forEach(e=>e.classList.toggle('off',n.state!='ON'));
const nb=$('noseCols');if(K.n!==(K.n=hex(nc))){nb.innerHTML='';let known=false;
NOSE.forEach(c=>{const on=same(c,nc);known=known||on;swatch(nb,c,on,()=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}))});
picker(nb,nc,!known,c=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}))}
if(!slide.noseLum)$('noseLum').value=n.brightness;$('noseLumV').textContent=Math.round(n.brightness/2.55)+' %';
if(!slide.eyesLum)$('eyesLum').value=y.brightness;$('eyesLumV').textContent=Math.round(y.brightness/2.55)+' %';
const fx=$('fx');if(K.f!==(K.f=n.effect)){fx.innerHTML='';S.effets.forEach(e=>{const b=el('button','chip'+(n.effect==e?' on':''),nm(e));
b.onclick=()=>post('/nez',{effect:e});fx.appendChild(b)})}
drawProg();drawNet();drawUpd();$('foot').textContent=`GlowEyes ${S.version} · ${S.carte}`}
function drawProg(){const p=S.prog;$('progOn').checked=p.actif;
const d=p.heure?new Date(p.heure*1000):null;
$('clock').textContent=T.clock+(d?d.toLocaleString(FR?'fr-FR':undefined,{weekday:'short',hour:'2-digit',minute:'2-digit'}):T.unknown);
if(!plDirty&&K.p!==(K.p=JSON.stringify(p.plages)+p.tz)){PL=p.plages.map(o=>({...o}));renderPL();$('tz').value=p.tz;
if(![...$('tz').options].some(o=>o.value==p.tz)){const o=el('option','',p.tz);o.value=p.tz;$('tz').appendChild(o);$('tz').value=p.tz}}}
function renderPL(){const box=$('plages');box.innerHTML='';PL.forEach((p,i)=>{const w=el('div','pl'),dy=el('div','days');
T.days.forEach((l,k)=>{const b=el('button',p.j>>k&1?'on':'',l);b.onclick=()=>{p.j^=1<<k;plDirty=true;b.classList.toggle('on')};dy.appendChild(b)});
w.appendChild(dy);const r=el('div','two');
[['d',T.from],['f',T.to]].forEach(([k,l])=>{const f=el('div','f');f.style.marginTop=0;f.appendChild(el('label','',l));
const t=document.createElement('input');t.type='time';t.value=hm(p[k]);t.onchange=()=>{p[k]=mn(t.value);plDirty=true};f.appendChild(t);r.appendChild(f)});
w.appendChild(r);const x=el('button','del',T.del);x.onclick=()=>{PL.splice(i,1);plDirty=true;renderPL()};w.appendChild(x);box.appendChild(w)});
$('plAdd').disabled=PL.length>=4}
function drawNet(){const r=S.reseau;
let s=r.ssid?(r.connecte?`<span class="dot ok"></span>${T.netOk} <b>${r.ssid}</b> · ${r.ip}<br><b>http://${S.hote_local}.local</b>`:`<span class="dot"></span>${T.netTry} <b>${r.ssid}</b>…`)
:`<span class="dot"></span>${T.netNo}`;
if(r.hote)s+=`<br><span class="dot ${r.mqtt?'ok':''}"></span>${r.mqtt?T.mqttOk:T.mqttNo}`;$('netState').innerHTML=s;
if(K.r!==(K.r=JSON.stringify([r.ssid,r.hote,r.port,r.util]))){$('ssid').value=r.ssid;$('mhost').value=r.hote;$('mport').value=r.port;$('muser').value=r.util;
$('wpass').placeholder=r.mdp_ok?T.kept:'';$('mpass').placeholder=r.mqmdp_ok?T.kept:''}
$('batExt').checked=!!r.bat_ext}
function drawUpd(){const m=S.maj,b=$('updBtn');let s=`${T.ver} <b>${S.version}</b>`;
if(m.derniere&&!m.dispo)s+=` · ${T.uptodate}`;
if(m.dispo&&m.notes)s+=`<br>${m.notes.replace(/</g,'&lt;')}`;if(m.erreur)s+=`<br><span style="color:#ff8a7a">${m.erreur}</span>`;
if(!S.reseau.connecte)s+=`<br>${T.needNet}`;if(m.en_cours)s+=`<br>${tx(T.updating)}`;$('updState').innerHTML=s;
b.textContent=m.dispo?T.install+m.derniere:T.check;b.classList.toggle('main',!!m.dispo);b.disabled=!S.reseau.connecte||m.en_cours}
function range(id,path){const e=$(id);
e.oninput=()=>{slide[id]=1;$(id+'V').textContent=Math.round(e.value/2.55)+' %';clearTimeout(tmr[id]);tmr[id]=setTimeout(()=>post(path,{brightness:+e.value}),120)};
e.onchange=()=>{clearTimeout(tmr[id]);post(path,{brightness:+e.value}).then(()=>slide[id]=0)}}
range('eyesLum','/yeux');range('noseLum','/nez');
TZ.forEach(([l,v])=>{const o=el('option','',l);o.value=v;$('tz').appendChild(o)});
$('eyesOn').onchange=e=>post('/yeux',{state:e.target.checked?'ON':'OFF'});
$('noseOn').onchange=e=>post('/nez',{state:e.target.checked?'ON':'OFF'});
$('blink').onclick=()=>post('/cligner');$('wink').onclick=()=>post('/clin');
$('progOn').onchange=e=>post('/prog',{actif:e.target.checked});
$('plAdd').onclick=()=>{if(PL.length<4){PL.push({j:127,d:16*60,f:23*60});plDirty=true;renderPL()}};
$('progSave').onclick=()=>{plDirty=false;K.p=null;post('/prog',{actif:$('progOn').checked||PL.length>0,tz:$('tz').value,plages:PL})};
$('tz').onchange=()=>post('/prog',{tz:$('tz').value});
$('scan').onclick=async()=>{$('scan').disabled=true;try{const l=await(await fetch('/scan')).json();const d=$('ssids');d.innerHTML='';
l.forEach(s=>{const o=document.createElement('option');o.value=s;d.appendChild(o)});$('ssid').focus()}catch(e){}$('scan').disabled=false};
async function saveNet(o){busy++;try{await fetch('/reseau',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});err(tx(T.restart));
setTimeout(()=>{busy=0;location.reload()},9000)}catch(e){busy--;err(T.off)}}
$('netSave').onclick=()=>saveNet({ssid:$('ssid').value.trim(),mdp:$('wpass').value});
$('mqSave').onclick=()=>saveNet({hote:$('mhost').value.trim(),port:+$('mport').value||1883,util:$('muser').value.trim(),mqmdp:$('mpass').value});
$('whoSave').onclick=()=>{const n=$('nomIn').value.trim();if(n)saveNet({nom:n,creature:+$('crea').value})};
$('netForget').onclick=()=>saveNet({ssid:''});
$('batExt').onchange=e=>saveNet({bat_ext:e.target.checked});
$('updBtn').onclick=async()=>{if(!S.maj.dispo){post('/maj/verifier');return}
await post('/maj/installer');err(tx(T.updating));setTimeout(()=>location.reload(),60000)};
$('maj').onchange=e=>{const f=e.target.files[0];if(!f)return;const fd=new FormData();fd.append('f',f,f.name);
const x=new XMLHttpRequest();$('bar').style.display='block';err(tx(T.updating));
x.upload.onprogress=p=>$('bar').firstChild.style.width=(100*p.loaded/p.total)+'%';
x.onload=()=>{if(x.responseText=='OK'){err(T.done);setTimeout(()=>location.reload(),9000)}else err(T.fail+x.responseText)};
x.onerror=()=>err(T.fail+T.off);x.open('POST','/maj');x.send(fd)};
load();setInterval(load,5000);
</script></body></html>)=====";
