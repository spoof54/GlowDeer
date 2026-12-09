// Appli web GlowDeer (une seule page, servie par web.h). Français ou anglais selon la langue du téléphone.
#pragma once
static const char PAGE_WEB[] PROGMEM = R"=====(<!DOCTYPE html>
<html><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#0d1422"><title>GlowDeer</title>
<style>
:root{--bg:#0d1422;--card:#16213a;--line:#24324f;--txt:#eef2fb;--dim:#8d9bb8;--acc:#ff5a3c;--ok:#4fd18b}
*{box-sizing:border-box;-webkit-tap-highlight-color:transparent}
body{margin:0;background:radial-gradient(120% 60% at 50% 0,#1b2a4a 0,var(--bg) 70%) fixed;color:var(--txt);
font:16px/1.4 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;padding:max(16px,env(safe-area-inset-top)) 14px 40px}
.wrap{max-width:460px;margin:auto}
header{display:flex;align-items:center;gap:12px;margin:4px 2px 18px}
header svg{width:46px;height:46px;flex:none}
h1{margin:0;font-size:26px;letter-spacing:.5px}
.sub{color:var(--dim);font-size:13px}
.card{background:var(--card);border:1px solid var(--line);border-radius:18px;padding:16px;margin-bottom:14px}
.row{display:flex;align-items:center;justify-content:space-between;gap:10px}
h2{margin:0;font-size:18px}
details>summary{list-style:none;cursor:pointer;display:flex;justify-content:space-between;align-items:center}
details>summary::-webkit-details-marker{display:none}
details>summary:after{content:"›";font-size:24px;color:var(--dim);transform:rotate(90deg);transition:.2s}
details[open]>summary:after{transform:rotate(-90deg)}
.tog{position:relative;width:52px;height:30px;flex:none}
.tog input{opacity:0;width:0;height:0}
.tog span{position:absolute;inset:0;background:#33405e;border-radius:30px;transition:.2s}
.tog span:before{content:"";position:absolute;width:24px;height:24px;left:3px;top:3px;background:#fff;border-radius:50%;transition:.2s}
.tog input:checked+span{background:var(--ok)}
.tog input:checked+span:before{transform:translateX(22px)}
.eye{width:92px;height:92px;border-radius:50%;margin:14px auto 6px;position:relative;background:#f4efe6;overflow:hidden;
box-shadow:inset 0 6px 14px rgba(0,0,0,.35),0 0 0 4px #c9b3a2}
.iris{position:absolute;width:76px;height:76px;left:14px;top:12px;border-radius:50%;transition:background .3s}
.iris:after{content:"";position:absolute;width:30px;height:30px;left:23px;top:23px;border-radius:50%;background:#070910}
.iris:before{content:"";position:absolute;width:12px;height:8px;left:44px;top:14px;border-radius:50%;background:#fff;opacity:.85;z-index:1}
.sw{display:grid;grid-template-columns:repeat(5,1fr);gap:10px;row-gap:26px;margin:14px 0 4px}
.sw button,.sw label{aspect-ratio:1;border-radius:50%;border:3px solid transparent;cursor:pointer;padding:0;position:relative}
.sw .on{border-color:#fff;box-shadow:0 0 0 2px var(--bg) inset}
.sw small{position:absolute;top:100%;left:50%;transform:translateX(-50%);font-size:11px;color:var(--dim);white-space:nowrap;margin-top:3px}
.rainbow{background:conic-gradient(red,#ff0,lime,cyan,blue,#f0f,red)}
.sw input[type=color]{position:absolute;opacity:0;inset:0;width:100%;height:100%;cursor:pointer}
.lbl{color:var(--dim);font-size:13px;margin:16px 0 6px;display:flex;justify-content:space-between}
input[type=range]{width:100%;accent-color:var(--acc);height:28px}
.btns{display:flex;gap:10px;margin-top:14px}
.btn{flex:1;background:#22304f;color:var(--txt);border:1px solid var(--line);border-radius:12px;padding:12px 8px;font-size:15px;cursor:pointer;text-align:center}
.btn:active{transform:scale(.97);background:#2c3d63}
.btn.main{background:var(--acc);border-color:var(--acc)}
.btn:disabled{opacity:.4}
.chips{display:flex;flex-wrap:wrap;gap:8px;margin-top:8px}
.chip{background:#22304f;border:1px solid var(--line);color:var(--txt);border-radius:20px;padding:8px 14px;font-size:14px;cursor:pointer}
.chip.on{background:var(--acc);border-color:var(--acc)}
.nose{width:40px;height:40px;border-radius:50%;flex:none;transition:.3s}
.off{opacity:.35;pointer-events:none}
.note{font-size:13px;color:var(--dim);margin-top:10px}
.note b{color:var(--txt);font-weight:500}
input[type=text],input[type=password],input[type=number],input[type=time],select{width:100%;background:#0f1930;color:var(--txt);
border:1px solid var(--line);border-radius:10px;padding:10px;font-size:15px}
.f{margin-top:10px}.f label{display:block;font-size:13px;color:var(--dim);margin-bottom:4px}
.two{display:flex;gap:10px}.two>*{flex:1}
.pl{border:1px solid var(--line);border-radius:12px;padding:10px;margin-top:10px}
.days{display:flex;gap:4px;margin-bottom:8px}
.days button{flex:1;padding:7px 0;border-radius:8px;border:1px solid var(--line);background:#22304f;color:var(--dim);font-size:13px}
.days button.on{background:var(--ok);border-color:var(--ok);color:#06210f;font-weight:600}
.del{background:none;border:none;color:#ff8a7a;font-size:13px;padding:6px 0 0;cursor:pointer}
#maj{display:none}
.bar{height:6px;background:#22304f;border-radius:6px;overflow:hidden;margin-top:10px;display:none}
.bar i{display:block;height:100%;width:0;background:var(--ok)}
.err{color:#ff8a7a;font-size:13px;min-height:1em;text-align:center}
.dot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#5a6785;margin-right:6px}.dot.ok{background:var(--ok)}
</style></head><body><div class="wrap">
<header>
<svg viewBox="0 0 64 64"><g fill="none" stroke="#c9a46a" stroke-width="4" stroke-linecap="round">
<path d="M22 26C14 20 12 12 14 4M17 16 8 12M14 8 7 4"/><path d="M42 26c8-6 10-14 8-22M47 16l9-4M50 8l7-4"/></g>
<ellipse cx="32" cy="38" rx="14" ry="17" fill="#8a5a3a"/><circle cx="26" cy="34" r="3" fill="#fff"/><circle cx="38" cy="34" r="3" fill="#fff"/>
<circle id="hdrnose" cx="32" cy="51" r="6" fill="#ff2a10"/></svg>
<div><h1>GlowDeer</h1><div class="sub" id="status">…</div></div>
</header>

<div class="card" id="cEyes">
<div class="row"><h2 data-t="eyes"></h2><label class="tog"><input type="checkbox" id="eyesOn"><span></span></label></div>
<div class="eye"><div class="iris" id="iris"></div></div>
<div class="sw" id="tints"></div>
<div class="lbl"><span data-t="bright"></span><span id="eyesLumV"></span></div>
<input type="range" id="eyesLum" min="8" max="255">
<div class="btns"><button class="btn" id="blink" data-t="blink"></button><button class="btn" id="wink" data-t="wink"></button></div>
</div>

<div class="card" id="cNose">
<div class="row"><div class="row" style="justify-content:flex-start"><div class="nose" id="noseDot"></div><h2 data-t="nose"></h2></div>
<label class="tog"><input type="checkbox" id="noseOn"><span></span></label></div>
<div class="sw" id="noseCols"></div>
<div class="lbl"><span data-t="bright"></span><span id="noseLumV"></span></div>
<input type="range" id="noseLum" min="1" max="255">
<div class="lbl"><span data-t="effect"></span></div>
<div class="chips" id="fx"></div>
</div>

<details class="card"><summary><h2 data-t="anim"></h2></summary>
<div class="lbl"><span data-t="style"></span></div>
<div class="chips" id="styles"></div>
<div id="sliders"></div>
<div class="btns"><button class="btn" id="animReset" data-t="reset"></button></div>
</details>

<details class="card" id="cProg"><summary><h2 data-t="prog"></h2></summary>
<div class="row" style="margin-top:12px"><span data-t="progOn"></span><label class="tog"><input type="checkbox" id="progOn"><span></span></label></div>
<div class="note" id="clock"></div>
<div id="plages"></div>
<div class="btns"><button class="btn" id="plAdd" data-t="add"></button></div>
<div class="f"><label data-t="tz"></label><select id="tz"></select></div>
<div class="btns"><button class="btn main" id="progSave" data-t="save"></button></div>
<div class="note" data-t="progNote"></div>
</details>

<details class="card"><summary><h2 data-t="net"></h2></summary>
<div class="note" id="netState"></div>
<div class="f"><label data-t="ssid"></label><div class="two"><input type="text" id="ssid" list="ssids" autocomplete="off" style="flex:3">
<button class="btn" id="scan" style="flex:1;margin:0" data-t="scan"></button></div><datalist id="ssids"></datalist></div>
<div class="f"><label data-t="pass"></label><input type="password" id="wpass" autocomplete="new-password"></div>
<div class="lbl" style="margin-top:18px"><span>MQTT (Home Assistant)</span></div>
<div class="two"><div class="f" style="flex:3"><label data-t="host"></label><input type="text" id="mhost" placeholder="192.168.1.10"></div>
<div class="f"><label>Port</label><input type="number" id="mport"></div></div>
<div class="two"><div class="f"><label data-t="user"></label><input type="text" id="muser" autocomplete="off"></div>
<div class="f"><label data-t="pass"></label><input type="password" id="mpass" autocomplete="new-password"></div></div>
<div class="row" style="margin-top:12px"><span data-t="batExt"></span><label class="tog"><input type="checkbox" id="batExt"><span></span></label></div>
<p class="note" data-t="batHint"></p>
<div class="btns"><button class="btn" id="netForget" data-t="forget"></button><button class="btn main" id="netSave" data-t="saveRestart"></button></div>
<div class="note" data-t="netNote"></div>
</details>

<details class="card"><summary><h2 data-t="upd"></h2></summary>
<div class="note" id="updState"></div>
<div class="btns"><button class="btn" id="updCheck" data-t="check"></button><button class="btn main" id="updInstall" data-t="install"></button></div>
<div class="btns"><label class="btn"><span data-t="upload"></span><input type="file" id="maj" accept=".bin"></label></div>
<div class="bar" id="bar"><i></i></div>
</details>
<div class="err" id="err"></div>
</div>
<script>
const FR=(navigator.language||'').startsWith('fr');
const T=FR?{eyes:'Yeux',nose:'Nez',bright:'Luminosité',blink:'Cligner',wink:"Clin d'œil",effect:'Effet',custom:'perso',
on:'connecté',off:'hors ligne',batt:'Batterie',anim:'Animation',style:'Style des yeux',reset:'Valeurs par défaut',
vivacite:'Vivacité du regard',amplitude:'Amplitude du regard',clignement:'Clignements',pupille:'Taille de la pupille',
prog:'Programmation horaire',progOn:'Allumer et éteindre aux heures choisies',add:'Ajouter une plage',tz:'Fuseau horaire',
save:'Enregistrer',from:'De',to:'à',del:'Supprimer',clock:'Heure du renne',unknown:'inconnue (ouvre cette page une fois pour la régler)',
progNote:"Le renne s'allume au début de chaque plage et s'éteint à la fin. Entre les deux, tu peux toujours le piloter à la main. Sans WiFi maison, il prend l'heure du téléphone à chaque ouverture de cette page.",
days:['L','M','M','J','V','S','D'],net:'Réseau maison & Home Assistant',ssid:'WiFi de la maison',scan:'Chercher',pass:'Mot de passe',
host:'Serveur MQTT (adresse de Home Assistant)',user:'Utilisateur',forget:'Oublier le WiFi',saveRestart:'Enregistrer et redémarrer',
netNote:"Le WiFi maison donne l'heure exacte, les mises à jour en ligne et Home Assistant (MQTT, découverte automatique). Le point d'accès GlowDeer reste disponible. Mot de passe vide = inchangé.",
kept:'inchangé',netOk:'Connecté à',netNo:'Pas de WiFi maison',netTry:'Connexion à',mqttOk:'MQTT connecté',mqttNo:'MQTT non connecté',
restart:'Le renne redémarre…',upd:'Mise à jour',check:'Vérifier',install:'Installer',upload:'Envoyer un fichier .bin',
ver:'Version installée',board:'carte',latest:'Dernière version',uptodate:'à jour',needNet:'La mise à jour en ligne demande le WiFi maison.',
updating:'Mise à jour en cours, le renne va redémarrer…',done:'Mis à jour, redémarrage…',fail:'Échec : ',hot:'Point d\'accès',always:'toujours allumé',batExt:'Alimenté par une batterie externe USB',batHint:'Jamais de veille profonde et point d\'accès toujours allumé : une batterie externe se coupe si le renne consomme trop peu. Redémarre le renne.',
min:'min sans téléphone puis coupé'}
:{eyes:'Eyes',nose:'Nose',bright:'Brightness',blink:'Blink',wink:'Wink',effect:'Effect',custom:'custom',
on:'connected',off:'offline',batt:'Battery',anim:'Animation',style:'Eye style',reset:'Defaults',
vivacite:'Gaze liveliness',amplitude:'Gaze range',clignement:'Blinking',pupille:'Pupil size',
prog:'Schedule',progOn:'Turn on and off at set times',add:'Add a time slot',tz:'Time zone',
save:'Save',from:'From',to:'to',del:'Remove',clock:'Reindeer time',unknown:'unknown (open this page once to set it)',
progNote:'The reindeer turns on at the start of each slot and off at the end. In between you can still control it by hand. Without home WiFi it takes the phone time each time this page opens.',
days:['M','T','W','T','F','S','S'],net:'Home WiFi & Home Assistant',ssid:'Home WiFi',scan:'Scan',pass:'Password',
host:'MQTT server (Home Assistant address)',user:'User',forget:'Forget WiFi',saveRestart:'Save and restart',
netNote:'Home WiFi gives exact time, online updates and Home Assistant (MQTT auto-discovery). The GlowDeer hotspot stays available. Empty password = unchanged.',
kept:'unchanged',netOk:'Connected to',netNo:'No home WiFi',netTry:'Connecting to',mqttOk:'MQTT connected',mqttNo:'MQTT not connected',
restart:'Restarting…',upd:'Update',check:'Check',install:'Install',upload:'Upload a .bin file',
ver:'Installed version',board:'board',latest:'Latest version',uptodate:'up to date',needNet:'Online update needs home WiFi.',
updating:'Updating, the reindeer will restart…',done:'Updated, restarting…',fail:'Failed: ',hot:'Hotspot',always:'always on',batExt:'Powered by a USB power bank',batHint:'No deep sleep and hotspot always on: a power bank shuts off when the reindeer draws too little. Restarts the reindeer.',
min:'min without a phone, then off'};
const EN={brun:'brown',noisette:'hazel',vert:'green',bleu:'blue',gris:'grey',violet:'violet',rose:'pink',or:'gold',
fixe:'steady',pulsation:'pulse',clignote:'blink',scintille:'flicker','arc-en-ciel':'rainbow',
'dessin animé':'cartoon','créateur':'glossy dark','réaliste':'realistic'};
const nm=s=>FR?s:(EN[s]||s);
const NOSE=[[255,12,0],[255,90,0],[255,190,90],[0,220,40],[0,90,255],[255,0,140],[150,0,255],[255,255,255],[255,170,0]];
const ANIM=[['vivacite',30,200],['amplitude',40,140],['clignement',30,250],['pupille',70,130]];
const TZ=[['Europe (Paris, Bruxelles, Berlin…)','CET-1CEST,M3.5.0,M10.5.0/3'],['UK, Ireland, Portugal','GMT0BST,M3.5.0/1,M10.5.0'],
['Europe East (Athens, Helsinki)','EET-2EEST,M3.5.0/3,M10.5.0/4'],['US / Canada Eastern','EST5EDT,M3.2.0,M11.1.0'],
['US / Canada Central','CST6CDT,M3.2.0,M11.1.0'],['US / Canada Mountain','MST7MDT,M3.2.0,M11.1.0'],['US / Canada Pacific','PST8PDT,M3.2.0,M11.1.0'],
['Australia East (Sydney)','AEST-10AEDT,M10.1.0,M4.1.0/3'],['Réunion','<+04>-4'],['Guadeloupe, Martinique','AST4'],
['Nouvelle-Calédonie','<+11>-11'],['Polynésie (Tahiti)','<-10>10'],['UTC','UTC0']];
const $=id=>document.getElementById(id);
document.querySelectorAll('[data-t]').forEach(e=>e.textContent=T[e.dataset.t]);
let S=null,busy=0,PL=null,plDirty=false;const K={},slide={},tmr={};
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
catch(e){$('status').textContent=T.off}}
let synced=false;
function syncClock(){if(synced)return;synced=true;const now=Math.floor(Date.now()/1000);
if(!S.prog.heure||Math.abs(S.prog.heure-now)>90)post('/heure',{t:now})}
function swatch(box,c,on,click,label){const b=el('button',on?'on':'');b.style.background=hex(c);b.onclick=click;
if(label)b.appendChild(el('small','',label));box.appendChild(b)}
function picker(box,cur,on,cb){const l=el('label','rainbow'+(on?' on':''));
const i=document.createElement('input');i.type='color';i.value=hex(cur);i.onchange=()=>cb(rgb(i.value));l.appendChild(i);
l.appendChild(el('small','',T.custom));box.appendChild(l)}
function draw(){
const y=S.yeux,n=S.nez,yc=[y.color.r,y.color.g,y.color.b],nc=[n.color.r,n.color.g,n.color.b];
let st=T.on;if(S.batterie)st+=` · ${T.batt} ${(S.batterie/1000).toFixed(2)} V`;$('status').textContent=st;
$('eyesOn').checked=y.state=='ON';$('cEyes').querySelectorAll('.sw,input[type=range],.btns,.eye').forEach(e=>e.classList.toggle('off',y.state!='ON'));
const L=c=>c.map(v=>Math.min(255,Math.round(v*1.5+14))),D=c=>c.map(v=>Math.round(v*.25+6));
$('iris').style.background=`radial-gradient(circle at 50% 50%,${hex(L(yc))} 0,${hex(yc)} 45%,${hex(D(yc))} 92%)`;
const tb=$('tints');if(K.t!==(K.t=y.effect+hex(yc))){tb.innerHTML='';
S.teintes.forEach(t=>swatch(tb,t.c,y.effect==t.n,()=>post('/yeux',{effect:t.n}),nm(t.n)));
picker(tb,yc,y.effect=='personnalisée',c=>post('/yeux',{color:{r:c[0],g:c[1],b:c[2]}}))}
if(!slide.eyesLum)$('eyesLum').value=y.brightness;$('eyesLumV').textContent=Math.round(y.brightness/2.55)+' %';
$('noseOn').checked=n.state=='ON';$('cNose').querySelectorAll('.sw,input[type=range],.chips').forEach(e=>e.classList.toggle('off',n.state!='ON'));
$('noseDot').style.background=hex(nc);$('noseDot').style.opacity=n.state=='ON'?.35+.65*n.brightness/255:.15;
$('noseDot').style.boxShadow=n.state=='ON'?`0 0 18px ${hex(nc)}`:'none';$('hdrnose').setAttribute('fill',n.state=='ON'?hex(nc):'#5a3a2a');
const nb=$('noseCols');if(K.n!==(K.n=hex(nc))){nb.innerHTML='';let known=false;
NOSE.forEach(c=>{const on=same(c,nc);known=known||on;swatch(nb,c,on,()=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}))});
picker(nb,nc,!known,c=>post('/nez',{color:{r:c[0],g:c[1],b:c[2]}}))}
if(!slide.noseLum)$('noseLum').value=n.brightness;$('noseLumV').textContent=Math.round(n.brightness/2.55)+' %';
const fx=$('fx');if(K.f!==(K.f=n.effect)){fx.innerHTML='';S.effets.forEach(e=>{const b=el('button','chip'+(n.effect==e?' on':''),nm(e));
b.onclick=()=>post('/nez',{effect:e});fx.appendChild(b)})}
drawAnim();drawProg();drawNet();drawUpd();
}
function drawAnim(){const a=S.anim,sb=$('styles');
if(K.s!==(K.s=a.style)){sb.innerHTML='';S.styles.forEach((s,i)=>{const b=el('button','chip'+(a.style==i?' on':''),nm(s));b.onclick=()=>post('/anim',{style:i});sb.appendChild(b)})}
ANIM.forEach(([k])=>{if(!slide[k])$('a_'+k).value=a[k];$('v_'+k).textContent=a[k]+' %'})}
function buildSliders(){const box=$('sliders');ANIM.forEach(([k,lo,hi])=>{const d=el('div','lbl');d.appendChild(el('span','',T[k]));
const v=el('span');v.id='v_'+k;d.appendChild(v);box.appendChild(d);const r=document.createElement('input');r.type='range';r.min=lo;r.max=hi;r.step=5;r.id='a_'+k;
box.appendChild(r);r.oninput=()=>{slide[k]=1;$('v_'+k).textContent=r.value+' %';clearTimeout(tmr[k]);tmr[k]=setTimeout(()=>post('/anim',{[k]:+r.value}),150)};
r.onchange=()=>{clearTimeout(tmr[k]);post('/anim',{[k]:+r.value}).then(()=>slide[k]=0)}})}
function drawProg(){const p=S.prog;$('progOn').checked=p.actif;
const d=p.heure?new Date(p.heure*1000):null;
$('clock').innerHTML=`${T.clock} : <b>${d?d.toLocaleString(FR?'fr-FR':undefined,{weekday:'short',hour:'2-digit',minute:'2-digit'}):T.unknown}</b>`;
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
let s=r.ssid?(r.connecte?`<span class="dot ok"></span>${T.netOk} <b>${r.ssid}</b> · ${r.ip} · <b>http://glowdeer.local</b>`:`<span class="dot"></span>${T.netTry} <b>${r.ssid}</b>…`)
:`<span class="dot"></span>${T.netNo}`;
if(r.hote)s+=`<br><span class="dot ${r.mqtt?'ok':''}"></span>${r.mqtt?T.mqttOk:T.mqttNo} (${r.hote})`;
s+=`<br>${T.hot} <b>${S.nom}</b> : ${S.pa_min>0?S.pa_min+' '+T.min:T.always}`;$('netState').innerHTML=s;
if(K.r!==(K.r=JSON.stringify([r.ssid,r.hote,r.port,r.util]))){$('ssid').value=r.ssid;$('mhost').value=r.hote;$('mport').value=r.port;$('muser').value=r.util;
$('wpass').placeholder=r.mdp_ok?T.kept:'';$('mpass').placeholder=r.mqmdp_ok?T.kept:''}
$('batExt').checked=!!r.bat_ext}
function drawUpd(){const m=S.maj;let s=`${T.ver} <b>${S.version}</b> (${T.board} ${S.carte})`;
if(m.derniere)s+=`<br>${T.latest} <b>${m.derniere}</b>${m.dispo?'':' · '+T.uptodate}`;
if(m.notes&&m.dispo)s+=`<br>${m.notes.replace(/</g,'&lt;')}`;if(m.erreur)s+=`<br><span style="color:#ff8a7a">${m.erreur}</span>`;
if(!S.reseau.connecte)s+=`<br>${T.needNet}`;if(m.en_cours)s+=`<br>${T.updating}`;
$('updState').innerHTML=s;$('updCheck').disabled=!S.reseau.connecte;$('updInstall').disabled=!m.dispo||m.en_cours}
function range(id,path){const e=$(id);
e.oninput=()=>{slide[id]=1;clearTimeout(tmr[id]);tmr[id]=setTimeout(()=>post(path,{brightness:+e.value}),120)};
e.onchange=()=>{clearTimeout(tmr[id]);post(path,{brightness:+e.value}).then(()=>slide[id]=0)}}
range('eyesLum','/yeux');range('noseLum','/nez');buildSliders();
TZ.forEach(([l,v])=>{const o=el('option','',l);o.value=v;$('tz').appendChild(o)});
$('eyesOn').onchange=e=>post('/yeux',{state:e.target.checked?'ON':'OFF'});
$('noseOn').onchange=e=>post('/nez',{state:e.target.checked?'ON':'OFF'});
$('blink').onclick=()=>post('/cligner');$('wink').onclick=()=>post('/clin');
$('animReset').onclick=()=>post('/anim',{vivacite:100,amplitude:100,clignement:100,pupille:100});
$('progOn').onchange=e=>post('/prog',{actif:e.target.checked});
$('plAdd').onclick=()=>{if(PL.length<4){PL.push({j:127,d:16*60,f:23*60});plDirty=true;renderPL()}};
$('tz').onchange=()=>plDirty=true;
$('progSave').onclick=()=>{plDirty=false;K.p=null;post('/prog',{actif:$('progOn').checked||PL.length>0,tz:$('tz').value,plages:PL})};
$('scan').onclick=async()=>{$('scan').disabled=true;try{const l=await(await fetch('/scan')).json();const d=$('ssids');d.innerHTML='';
l.forEach(s=>{const o=document.createElement('option');o.value=s;d.appendChild(o)});$('ssid').focus()}catch(e){}$('scan').disabled=false};
async function saveNet(o){busy++;try{await fetch('/reseau',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify(o)});err(T.restart);
setTimeout(()=>{busy=0;location.reload()},9000)}catch(e){busy--;err(T.off)}}
$('netSave').onclick=()=>saveNet({ssid:$('ssid').value.trim(),mdp:$('wpass').value,hote:$('mhost').value.trim(),port:+$('mport').value||1883,
util:$('muser').value.trim(),mqmdp:$('mpass').value});
$('netForget').onclick=()=>saveNet({ssid:'',hote:''});
$('batExt').onchange=e=>saveNet({bat_ext:e.target.checked});
$('updCheck').onclick=()=>post('/maj/verifier');
$('updInstall').onclick=async()=>{await post('/maj/installer');err(T.updating);setTimeout(()=>location.reload(),60000)};
$('maj').onchange=e=>{const f=e.target.files[0];if(!f)return;const fd=new FormData();fd.append('f',f,f.name);
const x=new XMLHttpRequest();$('bar').style.display='block';err(T.updating);
x.upload.onprogress=p=>$('bar').firstChild.style.width=(100*p.loaded/p.total)+'%';
x.onload=()=>{if(x.responseText=='OK'){err(T.done);setTimeout(()=>location.reload(),9000)}else err(T.fail+x.responseText)};
x.onerror=()=>err(T.fail+T.off);x.open('POST','/maj');x.send(fd)};
load();setInterval(load,5000);
</script></body></html>)=====";
