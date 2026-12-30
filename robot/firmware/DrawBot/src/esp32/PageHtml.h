#pragma once
// Made by tools/embed_page.py from the control page. Do not edit by hand.
#include <Arduino.h>

const char kPageHtml[] PROGMEM = R"DRAWBOT(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>DrawBot controls</title>
<meta name="claude:search" content="Remote control page for a small robot car that follows a marker line. Children press Go or Stop, pick the marker color, and watch what the color and distance sensors report. It opens with a pretend robot, drawn from above on white paper over a yellow desk, and can connect to a real robot over Wi-Fi.">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
/* One fixed palette: white paper on a yellow desk. System fonts only, so the
   page still works when a phone is on the robot's own Wi-Fi with no internet. */
:root{--desk:#ffcf33;--ink:#1d1a12;--paper:#fff;--soft:#5c5030;--stop:#c81e1e;--line:#d92b2b}
*{box-sizing:border-box;min-width:0}
[hidden]{display:none!important}
body{margin:0;background:var(--desk);color:var(--ink);color-scheme:light;overflow-x:clip;
 font:17px/1.45 ui-rounded,"SF Pro Rounded","Arial Rounded MT Bold",Nunito,Quicksand,system-ui,sans-serif}
h1,h2,p{margin:0}
h1{font-size:24px;line-height:1.1}
h2{font-size:20px;line-height:1.2;margin-bottom:10px}
header,main,footer{max-width:1000px;margin:auto;padding-inline:16px}
header{display:flex;align-items:center;justify-content:space-between;gap:12px;padding-block:12px}
#link{display:flex;align-items:center;gap:8px;font-size:15px}
#link::before{content:"";width:12px;height:12px;border-radius:50%;border:2px solid var(--ink);background:transparent;flex:none}
#link[data-on=yes]::before{background:var(--ink)}
.paper{background:var(--paper)}
#scene{display:block;width:100%;height:clamp(210px,36vh,340px)}
.stale #scene{opacity:.35}
#say{font-size:clamp(25px,6.4vw,38px);line-height:1.12;font-weight:700;text-wrap:balance;padding-block:18px 4px;min-height:2.9em}
#readings{display:flex;flex-wrap:wrap;gap:4px 28px;margin:0 0 20px}
#readings div{display:flex;gap:8px;align-items:center}
dt{color:var(--soft)}dd{margin:0;font-weight:700;display:flex;gap:8px;align-items:center}
#swatch{width:20px;height:20px;border-radius:50%;border:2px solid var(--ink)}
button,input{font:inherit;color:inherit}
button{cursor:pointer;border:3px solid var(--ink);border-radius:16px;background:var(--paper);min-height:52px;padding:8px 16px;font-weight:700;touch-action:manipulation}
button:disabled{opacity:.45;cursor:default}
:focus-visible{outline:4px solid #1546a0;outline-offset:3px}
.cols{display:grid;gap:26px;padding-bottom:26px}
@media(min-width:720px){.cols{grid-template-columns:1fr 1fr}#say{min-height:1.9em}}
#colors{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:10px}
#colors button{padding:0 0 8px;overflow:hidden;display:grid;gap:6px;justify-items:center;font-size:16px}
#colors i{display:block;width:100%;height:44px;background:var(--c)}
#colors button[aria-pressed=true]{background:var(--ink);color:#fff}
#go-bar{position:sticky;bottom:0;background:var(--desk);padding-block:10px max(12px,env(safe-area-inset-bottom));z-index:2}
#go{width:100%;min-height:84px;font-size:34px;border-radius:24px;background:var(--ink);color:#fff;display:flex;align-items:center;justify-content:center;gap:16px}
#go[data-do=stop]{background:var(--stop);border-color:var(--stop)}
#go svg{width:32px;height:32px;fill:currentColor}
.row{display:flex;flex-wrap:wrap;gap:10px;align-items:center}
.row+.row,p+.row{margin-top:10px}
.row button[aria-pressed=true]{background:var(--ink);color:#fff}
footer{padding-block:8px 30px}
summary{cursor:pointer;min-height:44px;display:flex;align-items:center;font-weight:700;text-decoration:underline;text-underline-offset:4px}
label{display:block;font-weight:700;margin-bottom:6px}
input{min-height:52px;border:3px solid var(--ink);border-radius:16px;background:var(--paper);padding:8px 14px;width:min(100%,260px)}
#msg{margin-top:10px;max-width:60ch}
</style>
</head>
<body>
<header><h1 id="name">DrawBot</h1><p id="link" role="status">Connecting</p></header>
<div class="paper"><svg id="scene" role="img" aria-label="DrawBot seen from above"></svg></div>
<main>
 <p id="say" aria-live="polite">Connecting…</p>
 <dl id="readings">
  <div><dt>Sees</dt><dd><span id="swatch"></span><span id="seen">–</span></dd></div>
  <div><dt>In front</dt><dd id="dist">–</dd></div>
 </dl>
 <div class="cols">
  <section><h2>Which marker did you use?</h2><div id="colors"></div></section>
  <section id="teach" hidden><h2>Teach me your colors</h2>
   <p id="teach-msg" aria-live="polite">Do this each time you switch me on. Put me on blank paper first, then on your line.</p>
   <div class="row"><button id="learn-paper">This is blank paper</button><button id="learn-line">This is my line</button></div>
  </section>
  <section><h2>Attachments</h2><div id="tools"></div></section>
  <section id="pretend"><h2>Try it on the pretend robot</h2>
   <div class="row">
    <button id="sim-block" aria-pressed="false">Put a box in front</button>
    <button id="sim-cross">Send a robot across</button>
    <button id="sim-lose">Lose the line</button>
    <button id="sim-tool" aria-pressed="false">Attach a lifter</button>
   </div>
  </section>
 </div>
</main>
<div id="go-bar"><main><button id="go" data-do="go"></button></main></div>
<footer>
 <details id="setup"><summary>Connect a real robot</summary>
  <label for="addr">Robot address</label>
  <div class="row"><input id="addr" placeholder="192.168.4.1" autocomplete="off" autocapitalize="off" spellcheck="false" inputmode="url">
   <button id="connect">Connect</button><button id="use-sim">Use pretend robot</button></div>
  <p id="msg">Your phone must be on the same Wi-Fi as the robot.</p>
 </details>
</footer>
<script>
{
const $=id=>document.getElementById(id);
const store={get(k){try{return localStorage.getItem(k)}catch{return null}},set(k,v){try{localStorage.setItem(k,v)}catch{}}};

/* ---------- Messages: see ROBOT_MESSAGES.md. Both robots below speak them. ---------- */
const PING_MS=1000, STALE_MS=2000, RETRY_MS=2000;
const DEFAULT_COLORS=[{id:'red',name:'Red',hex:'#d92b2b'},{id:'blue',name:'Blue',hex:'#1f5fd6'},
                      {id:'green',name:'Green',hex:'#168a43'},{id:'black',name:'Black',hex:'#222222'}];

/* A robot that lives in the page. Same JSON in and out as the real one. */
class PretendRobot{
  constructor(on){this.on=on;this.running=false;this.target='red';this.gap=null;this.box=false;
    this.crossUntil=0;this.lostUntil=0;this.tool=false;this.lift='down';this.busyUntil=0;
    this.timer=setInterval(()=>this.tick(),200);setTimeout(()=>{on.open();this.info()},0)}
  emit(m){this.on.message(JSON.stringify(m))}
  info(){this.emit({type:'info',name:'DrawBot',version:1,colors:DEFAULT_COLORS,
    attachments:this.tool?[{id:'lift',name:'Lifter',actions:[{id:'up',name:'Lift up'},{id:'down',name:'Put down'}]}]:[]})}
  send(text){const m=JSON.parse(text);
    if(m.type==='start')this.running=true;
    if(m.type==='stop')this.running=false;
    if(m.type==='set_color')this.target=m.color;
    if(m.type==='attachment'&&this.tool){this.lift=m.action;this.busyUntil=Date.now()+1500}
    // Pretend that someone moved the robot to where the lesson needs it.
    if(m.type==='learn'&&!this.running)this.lostUntil=m.what==='paper'?Date.now()+2500:0;
    if(m.type==='hello')this.info();
    if(m.type!=='ping')this.tick(0)}
  tick(dt=.2){const now=Date.now(),lost=now<this.lostUntil,crossing=now<this.crossUntil;
    const near=crossing?10:this.box?this.gap:null,blocked=near!==null&&near<=12;
    const state=!this.running?'stopped':blocked?'blocked':now<this.busyUntil?'busy':lost?'searching':'following';
    if(state==='following'&&this.box)this.gap=Math.max(12,this.gap-12*dt);
    const j=()=>Math.round(Math.random()*8-4),hex=DEFAULT_COLORS.find(c=>c.id===this.target).hex;
    const rgb=(lost?[240,240,236]:[1,3,5].map(i=>parseInt(hex.slice(i,i+2),16))).map(v=>Math.min(255,Math.max(0,v+j())));
    this.emit({type:'status',state,target:this.target,seen:lost?'none':this.target,rgb,match:lost?0:100,
      distance_cm:near===null?null:Math.round(near),attachments:this.tool?{lift:this.lift}:{}})}
  close(){clearInterval(this.timer)}
}

/* The real robot: JSON text over a WebSocket at ws://<address>/ws */
class RealRobot{
  constructor(on,addr){this.on=on;this.addr=addr;this.open()}
  open(){let ws;
    try{ws=new WebSocket(`ws://${this.addr}/ws`)}
    catch(e){this.on.refused(e.name==='SyntaxError'?'That address does not look right. Try something like 192.168.4.1.'
      :'This web preview is not allowed to reach a robot. Open the downloaded page file instead.');return}
    this.ws=ws;
    ws.onopen=()=>this.on.open();
    ws.onmessage=e=>this.on.message(e.data);
    ws.onclose=()=>{if(this.done)return;this.on.lost();this.retry=setTimeout(()=>this.open(),RETRY_MS)}}
  send(text){if(this.ws?.readyState===1)this.ws.send(text)}
  close(){this.done=true;clearTimeout(this.retry);this.ws?.close()}
}

/* ---------- What the page knows. Only the robot's own reports change `status`. ---------- */
let robot,session=0,isReal=false,online=false,lastStatus=0,status=null,info=null,want=null,wantAt=0,lesson=null;
const TEACH='Do this each time you switch me on. Put me on blank paper first, then on your line.';
const say=m=>robot?.send(JSON.stringify(m));
const colors=()=>info?.colors?.length?info.colors:DEFAULT_COLORS;
const colorOf=id=>colors().find(c=>c.id===id);
const safeHex=h=>/^#[0-9a-f]{6}$/i.test(h)?h:'#888888';

function use(addr){
  robot?.close();const me=++session,mine=f=>(...a)=>{if(me===session)f(...a)};
  isReal=!!addr;online=false;status=info=want=lesson=null;$('teach-msg').textContent=TEACH;lastStatus=0;
  const on={
    open:mine(()=>{online=true;say({type:'hello'});draw()}),
    lost:mine(()=>{online=false;want=null;draw()}),
    refused:mine(t=>{$('msg').textContent=t;$('setup').open=true;draw()}),
    message:mine(receive)};
  robot=isReal?new RealRobot(on,addr):new PretendRobot(on);
  store.set('drawbot-robot',addr||'');
  for(const b of ['sim-block','sim-tool'])$(b).setAttribute('aria-pressed','false');
  draw();
}
function receive(text){let m;try{m=JSON.parse(text)}catch{return}
  if(m?.type==='info'){info={...m,colors:Array.isArray(m.colors)?m.colors:[],attachments:Array.isArray(m.attachments)?m.attachments:[]};lists()}
  if(m?.type==='status'){status=m;lastStatus=Date.now();
    if(want&&(want==='stop')===(m.state==='stopped'))want=null;
    checkLesson();draw()}
}
/* The robot does not answer a lesson, so judge it by what the sensor reports next. */
function checkLesson(){
  if(!lesson||Date.now()-lesson.at<700)return;
  const good=lesson.what==='paper'?status.seen==='none':status.seen===status.target&&status.match>=80;
  $('teach-msg').textContent=!good?(lesson.what==='paper'?'That didn’t look like blank paper. Move me and try again.':'I can’t see your line. Put my middle right on it and try again.')
    :lesson.what==='paper'?'That’s blank paper! Now put me on your line.':'That’s your line! I’m ready to go.';
  lesson=null;
}
const fresh=()=>online&&status&&Date.now()-lastStatus<STALE_MS;

setInterval(()=>{say({type:'ping'});
  if(want==='stop'&&Date.now()-wantAt>400)say({type:'stop'}); // keep asking until the robot confirms
  if(want==='go'&&Date.now()-wantAt>3000)want=null;
  draw()},PING_MS);

/* ---------- Drawing the controls ---------- */
const put=(id,t)=>{const e=$(id);if(e.textContent!==t)e.textContent=t};
const GO='<svg viewBox="0 0 32 32" aria-hidden="true"><path d="M7 3v26l22-13z"/></svg>Go',
      STOP='<svg viewBox="0 0 32 32" aria-hidden="true"><rect x="4" y="4" width="24" height="24" rx="3"/></svg>Stop';
let shown='';
function draw(){
  const ok=fresh(),s=ok?status.state:'',c=(colorOf(ok&&status.target)?.name||'marker').toLowerCase();
  document.body.classList.toggle('stale',!ok);
  $('link').dataset.on=ok?'yes':'no';
  put('link',ok?(isReal?'Robot connected':'Pretend robot'):online||!lastStatus?'Connecting':'Not connected');
  put('say',!ok?(lastStatus?'I can’t hear the robot. If it’s still moving, pick it up.':'Looking for the robot…')
    :want==='stop'?'Stopping…'
    :s==='stopped'?`Ready! Put me on a ${c} line and press Go.`
    :s==='following'?`Following the ${c} line`
    :s==='searching'?`Where did the ${c} line go? Looking…`
    :s==='lost'?`I can’t find the ${c} line. Put me back on it and press Go.`
    :s==='busy'?'Hold on, I’m using my attachment.'
    :s==='blocked'?'Something is in the way. Waiting for it to move.'
    :'The robot needs a grown-up’s help.');
  const seen=ok&&(colorOf(status.seen)?.name||(status.seen==='none'?'No line':'Not sure'));
  put('seen',seen||'–');
  $('swatch').style.background=ok&&Array.isArray(status.rgb)?`rgb(${status.rgb.map(Number).join()})`:'transparent';
  put('dist',!ok?'–':Number.isFinite(status.distance_cm)?`${Math.round(status.distance_cm)} cm away`:'All clear');
  const act=want==='go'||(ok&&s!=='stopped'&&s!=='lost')?'stop':'go';
  if(shown!==act){shown=act;$('go').dataset.do=act;$('go').innerHTML=act==='go'?GO:STOP}
  $('go').disabled=!ok&&act==='go';
  $('pretend').hidden=isReal;
  $('teach').hidden=!Number.isFinite(status?.match);
  $('learn-paper').disabled=$('learn-line').disabled=!ok||!!lesson||!['stopped','lost'].includes(s);
  document.querySelectorAll('#colors button').forEach(b=>{b.disabled=!ok;b.setAttribute('aria-pressed',ok&&b.dataset.id===status.target)});
  document.querySelectorAll('#tools button').forEach(b=>{b.disabled=!ok;b.setAttribute('aria-pressed',ok&&status.attachments?.[b.dataset.tool]===b.dataset.id)});
}
function lists(){
  put('name',String(info?.name||'DrawBot'));
  $('colors').replaceChildren(...colors().map(c=>{const b=document.createElement('button'),i=document.createElement('i');
    i.style.setProperty('--c',safeHex(c.hex));b.dataset.id=c.id;b.append(i,String(c.name));
    b.onclick=()=>say({type:'set_color',color:c.id});return b}));
  const tools=info?.attachments||[];
  if(!tools.length){const p=document.createElement('p');p.textContent='Nothing attached yet. Buttons for a lifter or other tool will show up here.';$('tools').replaceChildren(p)}
  else $('tools').replaceChildren(...tools.map(t=>{const d=document.createElement('div');d.className='row';
    const n=document.createElement('strong');n.textContent=t.name;d.append(n);
    for(const a of t.actions||[]){const b=document.createElement('button');b.textContent=a.name;b.dataset.tool=t.id;b.dataset.id=a.id;
      b.onclick=()=>say({type:'attachment',id:t.id,action:a.id});d.append(b)}
    return d}));
  draw();
}
$('go').onclick=()=>{want=$('go').dataset.do;wantAt=Date.now();say({type:want==='go'?'start':'stop'});draw()};

for(const what of ['paper','line'])$('learn-'+what).onclick=()=>{lesson={what,at:Date.now()};$('teach-msg').textContent='Looking…';say({type:'learn',what});draw()};

/* Pretend-robot buttons */
const toggle=(b,v)=>b.setAttribute('aria-pressed',v);
$('sim-block').onclick=e=>{robot.box=!robot.box;robot.gap=45;toggle(e.currentTarget,robot.box)};
$('sim-cross').onclick=()=>{robot.crossUntil=Date.now()+3000};
$('sim-lose').onclick=()=>{robot.lostUntil=Date.now()+3000};
$('sim-tool').onclick=e=>{robot.tool=!robot.tool;toggle(e.currentTarget,robot.tool);robot.info()};

/* Connection */
const cleanAddr=v=>v.trim().replace(/^\w+:\/\//,'').replace(/\/.*$/,'');
$('connect').onclick=()=>{const a=cleanAddr($('addr').value);
  if(!a){$('msg').textContent='Type the robot’s address first.';$('addr').focus();return}
  $('msg').textContent='Your phone must be on the same Wi-Fi as the robot.';use(a)};
$('addr').onkeydown=e=>{if(e.key==='Enter')$('connect').click()};
$('use-sim').onclick=()=>use('');

/* ---------- The picture. Line color, sensor window and box distance are live
   readings; the wiggles in the line are only for show. ---------- */
const svg=$('scene'),H=260,FRONT=62,VIEW_CM=60;
svg.innerHTML=`<path id="ink" fill="none" stroke-width="15" stroke-linecap="round" stroke-linejoin="round"/>
<g id="ahead"><path id="beam" stroke="#1d1a12" stroke-width="3" stroke-dasharray="3 9" stroke-linecap="round"/>
 <g id="box"><rect x="5" y="-29" width="58" height="68" rx="6" fill="#0002"/><rect y="-34" width="58" height="68" rx="6" fill="#c98a4b"/><path d="M0-34h14v68H0z" fill="#a96d33"/><path d="M14-7h44V7H14z" fill="#ecd2a4"/></g></g>
<g id="bot"><rect x="-54" y="-41" width="116" height="94" rx="22" fill="#0002"/>
 <g fill="#26231b"><rect x="-46" y="-56" width="36" height="20" rx="6"/><rect x="16" y="-56" width="36" height="20" rx="6"/><rect x="-46" y="36" width="36" height="20" rx="6"/><rect x="16" y="36" width="36" height="20" rx="6"/></g>
 <g id="lifter" fill="#26231b"><rect x="54" y="-30" width="34" height="8" rx="3"/><rect x="54" y="22" width="34" height="8" rx="3"/></g>
 <rect x="-58" y="-44" width="116" height="88" rx="22" fill="#1fa6a0"/><path d="M-58 14v8a22 22 0 0 0 22 22h72a22 22 0 0 0 22-22v-8z" fill="#17837e"/>
 <rect x="-46" y="-32" width="34" height="64" rx="8" fill="#0d5a57"/><path d="M-39-20h20M-39-8h20M-39 4h20M-39 16h20" stroke="#1fa6a0" stroke-width="4" stroke-linecap="round"/>
 <rect x="46" y="-26" width="18" height="52" rx="7" fill="#26231b"/><circle cx="57" cy="-12" r="6" fill="#fff"/><circle cx="57" cy="12" r="6" fill="#fff"/>
 <circle cx="18" r="17" fill="#fff"/><circle id="window" cx="18" r="12"/></g>`;
const calm=matchMedia('(prefers-reduced-motion:reduce)');
let W=400,travel=0,gap=VIEW_CM,then=performance.now(),turn=0;
const ro=new ResizeObserver(()=>{W=Math.max(320,H*svg.clientWidth/svg.clientHeight);svg.setAttribute('viewBox',`0 0 ${W} ${H}`)});ro.observe(svg);
const wave=x=>H/2+24*Math.sin(x/95)+10*Math.sin(x/41+1);
function frame(now){
  const dt=Math.min(.1,(now-then)/1000);then=now;
  const ok=fresh(),s=ok?status.state:'';
  if(s==='following'&&!calm.matches)travel+=80*dt;
  const X=Math.min(W*.3,170),y=wave(X+travel);
  const slope=Math.atan((wave(X+travel+6)-wave(X+travel-6))/12)*180/Math.PI;
  turn+=((s==='searching'&&!calm.matches?Math.sin(now/260)*16:0)-turn)*.15;
  $('bot').setAttribute('transform',`translate(${X} ${y}) rotate(${slope*.7+turn})`);
  // With no line under the sensor, the drawn line stops behind the robot.
  const lost=ok&&!colorOf(status.seen),end=lost?X-75:W+20;let d='';
  for(let x=-20;x<=end;x+=8)d+=(d?'L':'M')+x+' '+wave(x+travel).toFixed(1);
  $('ink').setAttribute('d',d||'M0 0');
  $('ink').setAttribute('stroke',safeHex(colorOf(ok&&(lost?status.target:status.seen))?.hex));
  $('window').setAttribute('fill',ok&&Array.isArray(status.rgb)?`rgb(${status.rgb.map(Number).join()})`:'#bbb');
  const cm=ok&&Number.isFinite(status.distance_cm)?status.distance_cm:null,near=cm!==null&&cm<=VIEW_CM;
  $('ahead').style.display=near?'':'none';
  if(near){gap+=(cm-gap)*.2;const x0=X+FRONT+8,x1=x0+gap*(W-x0-70)/VIEW_CM;
    $('beam').setAttribute('d',`M${x0} ${y}H${Math.max(x0,x1-8)}`);$('box').setAttribute('transform',`translate(${x1} ${y})`)}
  else gap=VIEW_CM;
  $('lifter').style.display=info?.attachments?.some(a=>a.id==='lift')?'':'none';
  requestAnimationFrame(frame);
}

/* Start: ?robot=192.168.4.1 in the link wins, then the last choice made here,
   then the robot that served this page, then the pretend one. */
const host=location.protocol==='http:'&&!/^(localhost|127\.)/.test(location.hostname)?location.host:'';
const first=cleanAddr(new URLSearchParams(location.search).get('robot')??store.get('drawbot-robot')??host);
$('addr').value=first||host;
lists();use(first);requestAnimationFrame(frame);
}
</script>
</body>
</html>
)DRAWBOT";
