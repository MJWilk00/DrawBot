#pragma once
// Made by tools/embed_page.py from the control page. Do not edit by hand.
#include <Arduino.h>

const char kPageHtml[] PROGMEM = R"DRAWBOT(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>DrawBot controls</title>
<meta name="claude:search" content="Remote control page for a small robot car that follows a marker line. Children press Go or Stop, pick the marker color, and watch what the color and distance sensors report. An animated robot with a face drives across dotted paper, and the page takes on the color of the chosen marker. It opens with a pretend robot and can connect to a real one over Wi-Fi.">
<meta name="viewport" content="width=device-width,initial-scale=1">
<style>
/* The selected marker (--m) tints the whole page. System fonts only, so the
   page still works when a phone is on the robot's own Wi-Fi with no internet. */
@property --m{syntax:"<color>";inherits:true;initial-value:#f2453d}
:root{--ink:#17141f;--soft:#5d5868;--go:#078058;--stop:#d91c3c;--spring:cubic-bezier(.3,1.7,.5,1)}
*{box-sizing:border-box;min-width:0}
[hidden]{display:none!important}
html,body{height:100%}
body{margin:0;color:var(--ink);color-scheme:light;overflow-x:clip;transition:--m .7s;
 background:color-mix(in oklab,var(--m) 34%,#fff);
 font:17px/1.45 ui-rounded,"SF Pro Rounded","Segoe UI Variable Display","Segoe UI",Nunito,system-ui,sans-serif}
h1,h2,p,dl,dd{margin:0}
h1{font-size:24px;line-height:1.1;font-weight:800;letter-spacing:-.02em}
h2{font-size:19px;line-height:1.2;margin-bottom:10px;font-weight:750}
#stage{position:relative;height:clamp(250px,43vh,420px)}
#scene{display:block;width:100%;height:100%;transition:filter .5s,opacity .5s}
.stale #scene{filter:grayscale(1);opacity:.55}
header{position:absolute;inset:0 0 auto;display:flex;align-items:center;justify-content:space-between;gap:12px;padding:14px 16px}
#link{display:flex;align-items:center;gap:8px;font-size:15px;font-weight:650;background:#ffffffd9;border-radius:99px;padding:6px 14px 6px 11px}
#link::before{content:"";width:10px;height:10px;border-radius:50%;background:#a19bab;flex:none}
#link[data-on=yes]::before{background:var(--go);animation:ping 2s infinite}
@keyframes ping{0%{box-shadow:0 0 0 0 #07805888}70%,100%{box-shadow:0 0 0 10px #07805800}}
#sheet{position:relative;background:#fff;border-radius:32px 32px 0 0;margin-top:-30px;padding:22px 16px 0}
#say{font-size:clamp(25px,6.6vw,34px);line-height:1.12;font-weight:800;letter-spacing:-.02em;text-wrap:balance;min-height:2.3em;display:grid;align-content:center}
#readings{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:14px 0 24px}
#readings>div{border-radius:22px;padding:12px 14px;background:color-mix(in oklab,var(--m) 11%,#fff)}
dt{color:var(--soft);font-size:15px}
dd{font-weight:750;display:flex;gap:9px;align-items:center;min-height:30px}
#swatch{width:26px;height:26px;flex:none;transition:background .3s;animation:blob 5s infinite linear}
@keyframes blob{0%,100%{border-radius:58% 42% 45% 55%/50% 58% 42% 50%}33%{border-radius:42% 58% 55% 45%/58% 42% 58% 42%;rotate:40deg}66%{border-radius:52% 48% 60% 40%/42% 55% 45% 58%;rotate:-30deg}}
#room{height:8px;border-radius:9px;background:color-mix(in oklab,var(--m) 24%,#fff);overflow:hidden;margin-top:6px}
#room i{display:block;height:100%;border-radius:9px;background:var(--m);transform-origin:left;transition:transform .35s}
button,input{font:inherit;color:inherit}
button{cursor:pointer;border:0;border-radius:18px;min-height:52px;padding:8px 16px;font-weight:700;touch-action:manipulation;
 background:color-mix(in oklab,var(--m) 14%,#fff);transition:scale .35s var(--spring),background .25s,color .25s,opacity .25s}
button:active:not(:disabled){scale:.93;transition-duration:.08s}
@media(hover:hover){button:hover:not(:disabled){background:color-mix(in oklab,var(--m) 25%,#fff)}}
button:disabled{opacity:.45;cursor:default}
:focus-visible{outline:4px solid var(--ink);outline-offset:3px}
section{margin-bottom:26px}
#colors{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:10px}
#colors button{padding:0;height:124px;overflow:hidden;position:relative;font-size:16px;border-radius:22px;background:color-mix(in oklab,var(--c) 13%,#fff)}
#colors svg{position:absolute;left:50%;top:26px;width:44px;height:110px;margin-left:-22px;fill:var(--c);transition:translate .5s var(--spring),rotate .5s var(--spring)}
#colors span{position:absolute;inset:auto 6px 7px;border-radius:14px;background:#fff;line-height:30px;transition:background .25s,color .25s}
#colors button[aria-pressed=true]{background:color-mix(in oklab,var(--c) 38%,#fff)}
#colors button[aria-pressed=true] svg{translate:0 -16px;rotate:-9deg}
#colors button[aria-pressed=true] span{background:var(--ink);color:#fff}
.row{display:flex;flex-wrap:wrap;gap:10px;align-items:center}
.row+.row,p+.row{margin-top:10px}
.row button[aria-pressed=true]{background:var(--ink);color:#fff}
#pretend .row{display:grid;grid-template-columns:1fr 1fr}
#pretend button{display:grid;justify-items:center;gap:4px;padding:12px 6px;font-size:16px;line-height:1.2}
#pretend svg{width:38px;height:30px;fill:none;stroke:currentColor;stroke-width:3;stroke-linecap:round;stroke-linejoin:round;transition:translate .4s var(--spring)}
#pretend button:active svg,#pretend [aria-pressed=true] svg{translate:0 -3px}
#go-bar{position:sticky;bottom:0;margin-inline:-16px;padding:16px 16px max(14px,env(safe-area-inset-bottom));background:linear-gradient(#fff0,#fff 16px);z-index:2}
#go{width:100%;min-height:80px;font-size:32px;font-weight:800;border-radius:28px;background:var(--go);color:#fff;display:flex;align-items:center;justify-content:center;gap:16px;position:relative}
#go[data-do=stop]{background:var(--stop)}
#go i{width:30px;height:30px;background:#fff;clip-path:polygon(14% 2%,98% 50%,98% 50%,14% 98%);transition:clip-path .3s,rotate .4s var(--spring)}
#go[data-do=stop] i{clip-path:polygon(6% 6%,94% 6%,94% 94%,6% 94%);rotate:90deg}
#go[data-do=go]:not(:disabled)::after{content:"";position:absolute;inset:0;border-radius:28px;border:4px solid var(--go);animation:halo 2.2s infinite ease-out;pointer-events:none}
@keyframes halo{0%{opacity:.7;transform:none}70%,100%{opacity:0;transform:scale(1.035,1.2)}}
summary{cursor:pointer;min-height:44px;display:flex;align-items:center;font-weight:700;text-decoration:underline;text-underline-offset:4px}
label{display:block;font-weight:700;margin-bottom:6px}
input{min-height:52px;border:2px solid var(--ink);border-radius:18px;background:#fff;padding:8px 14px;width:min(100%,260px)}
#msg{margin-top:10px}
@media(min-width:860px){
 body{display:grid;grid-template-columns:minmax(0,1fr) 440px;overflow:hidden}
 #stage{height:100vh}
 #sheet{height:100vh;margin:0;border-radius:36px 0 0 36px;padding:28px 28px 0;overflow-y:auto}
 #go-bar{margin-inline:-28px;padding-inline:28px}
}
@media(prefers-reduced-motion:reduce){*,::before,::after{animation:none!important;transition:none!important}}
</style>
</head>
<body>
<div id="stage"><canvas id="scene" role="img" aria-label="DrawBot on its line"></canvas>
 <header><h1 id="name">DrawBot</h1><p id="link" role="status">Connecting</p></header></div>
<main id="sheet">
 <p id="say" aria-live="polite">Connecting…</p>
 <dl id="readings">
  <div><dt>I see</dt><dd><span id="swatch"></span><span id="seen">–</span></dd></div>
  <div><dt>In front of me</dt><dd id="dist">–</dd><div id="room"><i></i></div></div>
 </dl>
 <section><h2>Which marker did you use?</h2><div id="colors"></div></section>
 <section id="teach" hidden><h2>Teach me your colors</h2>
  <p id="teach-msg" aria-live="polite">Do this each time you switch me on. Put me on blank paper first, then on your line.</p>
  <div class="row"><button id="learn-paper">This is blank paper</button><button id="learn-line">This is my line</button></div>
 </section>
 <section><h2>Attachments</h2><div id="tools"></div></section>
 <section id="pretend"><h2>Try it on the pretend robot</h2>
  <div class="row">
   <button id="sim-block" aria-pressed="false"><svg viewBox="0 0 38 30" aria-hidden="true"><path d="M8 9l11-6 11 6v13l-11 6-11-6zM8 9l11 6 11-6M19 15v13"/></svg>Put a box in front</button>
   <button id="sim-cross"><svg viewBox="0 0 38 30" aria-hidden="true"><path d="M10 6h16a4 4 0 0 1 4 4v10H6V10a4 4 0 0 1 4-4zM14 12v2M22 12v2"/><circle cx="12" cy="24" r="3"/><circle cx="25" cy="24" r="3"/></svg>Send a robot across</button>
   <button id="sim-lose"><svg viewBox="0 0 38 30" aria-hidden="true"><path d="M3 20c5-12 9-10 12-5M23 15c4 7 8 5 12-5"/></svg>Lose the line</button>
   <button id="sim-tool" aria-pressed="false"><svg viewBox="0 0 38 30" aria-hidden="true"><path d="M5 24 11 7l13 3 3 8M22 18h12l-3 8h-6z"/></svg>Attach the grabber</button>
  </div>
 </section>
 <details id="setup"><summary>Connect a real robot</summary>
  <label for="addr">Robot address</label>
  <div class="row"><input id="addr" placeholder="192.168.4.1" autocomplete="off" autocapitalize="off" spellcheck="false" inputmode="url">
   <button id="connect">Connect</button><button id="use-sim">Use pretend robot</button></div>
  <p id="msg">Your phone must be on the same Wi-Fi as the robot.</p>
 </details>
 <div id="go-bar"><button id="go" data-do="go"><i aria-hidden="true"></i><span id="go-text">Go</span></button></div>
</main>
<script>
{
const $=id=>document.getElementById(id);
const store={get(k){try{return localStorage.getItem(k)}catch{return null}},set(k,v){try{localStorage.setItem(k,v)}catch{}}};

/* ---------- Messages: see ROBOT_MESSAGES.md. Both robots below speak them. ---------- */
const PING_MS=1000, STALE_MS=2000, RETRY_MS=2000;
const DEFAULT_COLORS=[{id:'red',name:'Red',hex:'#f2453d'},{id:'blue',name:'Blue',hex:'#2f6bff'},
                      {id:'green',name:'Green',hex:'#0fa36b'},{id:'black',name:'Black',hex:'#2c2935'}];

/* A robot that lives in the page. Same JSON in and out as the real one. */
class PretendRobot{
  constructor(on){this.on=on;this.running=false;this.target='red';this.gap=null;this.box=false;
    this.crossUntil=0;this.lostUntil=0;this.tool=false;this.watch=0;this.grab=0;this.manual=false;this.done=false;
    this.timer=setInterval(()=>this.tick(),200);setTimeout(()=>{on.open();this.info()},0)}
  emit(m){this.on.message(JSON.stringify(m))}
  info(){this.emit({type:'info',name:'DrawBot',version:1,colors:DEFAULT_COLORS,
    attachments:this.tool?[{id:'grabber',name:'Grabber',actions:[{id:'grab',name:'Scoop and flip'}]}]:[]})}
  send(text){const m=JSON.parse(text);
    if(m.type==='start')this.running=true;
    if(m.type==='stop')this.running=false;
    if(m.type==='set_color')this.target=m.color;
    if(m.type==='attachment'&&this.tool&&!this.grab&&!this.running)this.startGrab(true);
    // Pretend that someone moved the robot to where the lesson needs it.
    if(m.type==='learn'&&!this.running)this.lostUntil=m.what==='paper'?Date.now()+2500:0;
    if(m.type==='hello')this.info();
    if(m.type!=='ping')this.tick(0)}
  startGrab(manual){this.grab=5.2;this.manual=manual;this.done=false}
  tick(dt=.2){const now=Date.now(),lost=now<this.lostUntil,crossing=now<this.crossUntil;
    // The scoop: watch the box, creep up to it, then flip it over the back. Stop freezes it halfway.
    if(this.grab&&(this.running||this.manual)){this.grab=Math.max(0,this.grab-dt);
      if(this.box&&this.gap<=8&&this.grab<4.5)this.box=false;
      if(!this.grab){this.done=true;this.watch=0}}
    let near=crossing?10:this.box?this.gap:null;
    const blocked=near!==null&&near<=12;
    let busy=this.grab>0;
    if(this.running&&this.tool&&this.box&&!crossing&&!busy&&blocked){this.watch+=dt;
      if(this.watch>1.4){busy=true;this.gap=Math.max(6,this.gap-6*dt);near=this.gap;if(this.gap<=6)this.startGrab(false)}}
    if(!this.box||crossing)this.watch=0;
    const state=!this.running?'stopped':busy?'busy':blocked?'blocked':lost?'searching':'following';
    if(state==='following'&&this.box)this.gap=Math.max(12,this.gap-12*dt);
    const j=()=>Math.round(Math.random()*8-4),hex=DEFAULT_COLORS.find(c=>c.id===this.target).hex;
    const rgb=(lost?[240,240,236]:[1,3,5].map(i=>parseInt(hex.slice(i,i+2),16))).map(v=>Math.min(255,Math.max(0,v+j())));
    this.emit({type:'status',state,target:this.target,seen:lost?'none':this.target,rgb,match:lost?0:100,
      distance_cm:near===null?null:Math.round(near),attachments:this.tool&&this.done?{grabber:'grab'}:{}})}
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
const GRAB_CM=8, hasGrabber=()=>!!info?.attachments?.some(a=>a.id==='grabber');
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
  if(good)burst(X,H*.5,40,css(ink));
  lesson=null;
}
const fresh=()=>online&&status&&Date.now()-lastStatus<STALE_MS;

setInterval(()=>{say({type:'ping'});
  if(want==='stop'&&Date.now()-wantAt>400)say({type:'stop'}); // keep asking until the robot confirms
  if(want==='go'&&Date.now()-wantAt>3000)want=null;
  draw()},PING_MS);

/* ---------- Drawing the controls ---------- */
const put=(id,t)=>{const e=$(id);if(e.textContent===t)return;e.textContent=t;
  if(id==='say'&&!calm.matches)e.animate([{opacity:0,transform:'translateY(14px)'},{opacity:1,transform:'none'}],{duration:320,easing:'cubic-bezier(.2,.9,.3,1)'})};
const PEN='<svg viewBox="0 0 44 110" aria-hidden="true"><path d="M17 14 24 2l4 12z"/><path d="M14 14h16l3 16H11z" fill="#fff"/><path d="M14 14h16l3 16H11z" opacity=".35"/><rect x="7" y="29" width="30" height="90" rx="6"/><path d="M28 29h3a6 6 0 0 1 6 6v75h-9z" fill="#0003"/><rect x="12" y="35" width="5" height="70" rx="2.5" fill="#fff8"/></svg>';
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
    :s==='busy'?(!hasGrabber()?'Hold on, I’m using my attachment.':status.distance_cm>GRAB_CM?'Moving in to scoop it up':'Scooping it up and over my back!')
    :s==='blocked'?'Something is in the way. Waiting for it to move.'
    :'The robot needs a grown-up’s help.');
  const seen=ok&&(colorOf(status.seen)?.name||(status.seen==='none'?'No line':'Not sure'));
  put('seen',seen||'–');
  $('swatch').style.background=ok&&Array.isArray(status.rgb)?`rgb(${status.rgb.map(Number).join()})`:'transparent';
  put('dist',!ok?'–':Number.isFinite(status.distance_cm)?`${Math.round(status.distance_cm)} cm away`:'All clear');
  $('room').firstChild.style.transform=`scaleX(${!ok?0:Number.isFinite(status.distance_cm)?Math.min(1,Math.max(.04,status.distance_cm/60)):1})`;
  const act=want==='go'||(ok&&s!=='stopped'&&s!=='lost')?'stop':'go';
  if(shown!==act){shown=act;$('go').dataset.do=act;put('go-text',act==='go'?'Go':'Stop');squash=1}
  $('go').disabled=!ok&&act==='go';
  $('pretend').hidden=isReal;if(!isReal)$('sim-block').setAttribute('aria-pressed',!!robot?.box);
  $('teach').hidden=!Number.isFinite(status?.match);
  $('learn-paper').disabled=$('learn-line').disabled=!ok||!!lesson||!['stopped','lost'].includes(s);
  document.querySelectorAll('#colors button').forEach(b=>{b.disabled=!ok;b.setAttribute('aria-pressed',ok&&b.dataset.id===status.target)});
  document.querySelectorAll('#tools button').forEach(b=>{b.disabled=!ok;b.setAttribute('aria-pressed',ok&&status.attachments?.[b.dataset.tool]===b.dataset.id)});
}
function lists(){
  put('name',String(info?.name||'DrawBot'));
  $('colors').replaceChildren(...colors().map(c=>{const b=document.createElement('button'),n=document.createElement('span');
    b.style.setProperty('--c',safeHex(c.hex));b.dataset.id=c.id;b.innerHTML=PEN;n.textContent=c.name;b.append(n);
    b.onclick=()=>say({type:'set_color',color:c.id});return b}));
  const tools=info?.attachments||[];
  if(!tools.length){const p=document.createElement('p');p.textContent='Nothing attached yet. Buttons for the grabber or another tool will show up here.';$('tools').replaceChildren(p)}
  else $('tools').replaceChildren(...tools.map(t=>{const d=document.createElement('div');d.className='row';
    const n=document.createElement('strong');n.textContent=t.name;d.append(n);
    for(const a of t.actions||[]){const b=document.createElement('button');b.textContent=a.name;b.dataset.tool=t.id;b.dataset.id=a.id;
      b.onclick=()=>{say({type:'attachment',id:t.id,action:a.id});if(t.id==='grabber'&&!arm.on&&status?.state==='stopped')arm.start(true)};d.append(b)}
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
$('sim-tool').onclick=e=>{robot.tool=!robot.tool;robot.grab=0;robot.done=false;toggle(e.currentTarget,robot.tool);robot.info()};

/* Connection */
const cleanAddr=v=>v.trim().replace(/^\w+:\/\//,'').replace(/\/.*$/,'');
$('connect').onclick=()=>{const a=cleanAddr($('addr').value);
  if(!a){$('msg').textContent='Type the robot’s address first.';$('addr').focus();return}
  $('msg').textContent='Your phone must be on the same Wi-Fi as the robot.';use(a)};
$('addr').onkeydown=e=>{if(e.key==='Enter')$('connect').click()};
$('use-sim').onclick=()=>use('');

/* ---------- The picture. Line color, the light under the robot, the distance to
   the thing ahead are live reports. The robot says when its grabber is working,
   not the angle of its arm, so the scoop plays a timed swing. The rest is for show. ---------- */
const cv=$('scene'),g=cv.getContext('2d'),calm=matchMedia('(prefers-reduced-motion:reduce)');
const rgbOf=h=>[1,3,5].map(i=>parseInt(safeHex(h).slice(i,i+2),16));
const css=c=>`rgb(${c.map(Math.round).join()})`,mix=(a,b,t)=>a.map((v,i)=>v+(b[i]-v)*t);
const WHITE=[255,255,255],NIGHT=[23,20,31];
let W=400,H=300,scale=1,travel=0,speed=0,spin=0,tilt=0,sway=0,swayV=0,squash=0,X=120,then=performance.now();
let ink=rgbOf('#f2453d'),bits=[],lastTarget=null,thing={x:0,show:0,bot:false};
function size(){const w=cv.clientWidth,h=cv.clientHeight,d=Math.min(2,devicePixelRatio||1);
  if(!w||!h)return;
  scale=Math.min(h/300,w/350);W=w/scale;H=h/scale;cv.width=w*d;cv.height=h*d;scale*=d}
const ro=new ResizeObserver(size);ro.observe(cv);size();
/* The grabber: one servo turns bent arms on an axle in front of the nose. Turn 0 =
   bucket low in front, 1 = tipped onto the slide. The first part of the turn only
   closes the thumb on the object, and the last part opens it again. */
const AXLE=[76,-84],GRIP=.14,FLIP=[[0,0],[2.2,1],[3.2,1],[5.2,0]];
const arm={on:false,t:0,turn:0,manual:false,cargo:false,sliding:null,
  start(manual){if(calm.matches)return;this.on=true;this.t=0;this.manual=manual;this.cargo=false},
  rest(){this.on=false;this.turn=0;this.cargo=false},
  step(dt){if(!this.on)return;this.t+=dt;
    const i=FLIP.findIndex(k=>k[0]>this.t);if(i<0)return this.rest();
    const [t0,a]=FLIP[i-1],[t1,b]=FLIP[i],p=(this.t-t0)/(t1-t0);this.turn=a+(b-a)*p*p*(3-2*p)},
  angle(){return -Math.max(0,(this.turn-GRIP)/(1-GRIP))*3.054},
  thumb(){return Math.min(1,this.turn/GRIP,(1-this.turn)/.08)}};
const HELD=[57,61],inBucket=()=>{const r=arm.angle(),[x,y]=HELD;return[AXLE[0]+x*Math.cos(r)-y*Math.sin(r),AXLE[1]+x*Math.sin(r)+y*Math.cos(r),r]};
const slideY=x=>-138+(28-x)*.466;
let dropped=[],wasGrabbing=false;
const box=(x,y,w,h,r,fill)=>{r=Math.min(r,w/2,h/2);g.beginPath();g.moveTo(x+r,y);g.arcTo(x+w,y,x+w,y+h,r);g.arcTo(x+w,y+h,x,y+h,r);g.arcTo(x,y+h,x,y,r);g.arcTo(x,y,x+w,y,r);g.closePath();if(fill){g.fillStyle=fill;g.fill()}};
const oval=(x,y,a,b,fill)=>{g.beginPath();g.ellipse(x,y,a,b,0,0,7);g.fillStyle=fill;g.fill()};
const poly=(p,fill)=>{g.beginPath();p.forEach(([x,y],i)=>i?g.lineTo(x,y):g.moveTo(x,y));g.closePath();g.fillStyle=fill;g.fill()};
const wave=x=>13*Math.sin(x/88)+6*Math.sin(x/37+1);
const burst=(x,y,n,c)=>{if(calm.matches)return;for(let i=0;i<n&&bits.length<90;i++){const a=Math.random()*6.3,v=50+Math.random()*130;
  bits.push({x,y,vx:Math.cos(a)*v,vy:Math.sin(a)*v-90,r:2+Math.random()*5,life:1,c})}};

function backdrop(horizon){
  const sky=g.createLinearGradient(0,0,0,horizon);
  sky.addColorStop(0,css(mix(ink,WHITE,.42)));sky.addColorStop(1,css(mix(ink,WHITE,.8)));
  g.fillStyle=sky;g.fillRect(0,0,W,horizon+1);
  oval(W*.8,horizon-H*.27,H*.13,H*.13,css(mix(ink,WHITE,.9)));
  // Giant desk things, far to near: books, pencils, marker pens.
  for(const [depth,pale,step] of [[.1,.62,96],[.24,.44,150]]){
    const off=travel*depth,first=Math.floor(off/step)-1;
    for(let i=first;(i*step-off)<W+step;i++){
      const x=i*step-off,k=((i%5)+5)%5,h=H*(depth<.2?.2:.27)+k*H*.035,c=css(mix(ink,WHITE,pale)),d=css(mix(ink,WHITE,pale-.13));
      if(k%2){box(x,horizon-h,52,h+20,5,c);box(x+52,horizon-h*.8,30,h,5,d);box(x+8,horizon-h+14,36,6,3,d)}
      else{box(x+20,horizon-h,28,h+20,6,c);g.fillStyle=d;g.fillRect(x+40,horizon-h+6,8,h);
        poly([[x+22,horizon-h+2],[x+34,horizon-h-26],[x+46,horizon-h+2]],d)}
    }}
  const paper=g.createLinearGradient(0,horizon,0,H);
  paper.addColorStop(0,css(mix(ink,WHITE,.9)));paper.addColorStop(.5,'#fff');
  g.fillStyle=paper;g.fillRect(0,horizon,W,H-horizon);
}
function dots(horizon,ground){ // dotted paper, sliding past in perspective
  g.fillStyle=css(mix(ink,WHITE,.72));
  for(let r=0;r<7;r++){const y=horizon+6+(H-horizon)*(r/6.2)**1.6,s=(y-horizon+14)/(ground-horizon+14),gapX=44*s,o=(travel*s)%gapX;
    for(let x=-o;x<W+gapX;x+=gapX){g.beginPath();g.ellipse(x,y,2.4*s,1.2*s,0,0,7);g.fill()}}
}
function wheel(x,r){
  oval(x,-r,r,r,'#231f2d');oval(x,-r,r*.62,r*.62,'#efecf6');
  g.save();g.translate(x,-r);g.rotate(spin);g.strokeStyle=css(ink);g.lineWidth=4;g.lineCap='round';
  for(let i=0;i<3;i++){g.rotate(2.094);g.beginPath();g.moveTo(0,0);g.lineTo(0,-r*.42);g.stroke()}
  g.restore();oval(x,-r,3.5,3.5,'#231f2d');
}
function face(mood,t){ // the screen: two eyes and a mouth
  const blink=!calm.matches&&(t%3.7)<.13,look=mood==='searching'?Math.sin(t*4)*9:mood==='following'?4:Math.sin(t*.7)*3;
  const glow='#c9fff0';g.fillStyle=g.strokeStyle=glow;g.lineWidth=4;g.lineCap='round';
  for(const x of [4,30]){const ex=x+look;
    if(mood==='off'){g.beginPath();g.moveTo(x-5,-83);g.lineTo(x+5,-83);g.stroke()}
    else if(blink){g.fillRect(ex-5,-85,10,3)}
    else if(mood==='following'){g.beginPath();g.arc(ex,-80,6.5,3.3,6.1);g.stroke()}
    else if(mood==='blocked')oval(ex,-85,7.5,8.5,glow);
    else if(mood==='busy')box(ex-6,-87,12,6,3,glow);
    else if(mood==='lost'||mood==='error')oval(ex,-82,4.5,5.5,glow);
    else box(ex-5,-92,10,15,5,glow)}
  const mx=17+look;g.beginPath();
  if(mood==='off'){g.moveTo(12,-69);g.lineTo(22,-69)}
  else if(mood==='blocked')g.ellipse(mx,-69,4,4.5,0,0,7);
  else if(mood==='lost'||mood==='error')g.arc(mx,-64,6,3.6,5.8);
  else if(mood==='searching'||mood==='busy'){g.moveTo(mx-5,-69);g.lineTo(mx+5,-69)}
  else g.arc(mx,-74,mood==='following'?8:6,.4,2.74);
  g.stroke();
}
function bot(mood,t,light){
  const accent=css(ink),shade='#d9d4e6';
  // far wheels, then the light the color sensor throws on the paper
  g.save();g.translate(9,-7);wheel(-38,15);wheel(38,15);g.restore();
  if(light){g.globalAlpha=.45+.15*Math.sin(t*5);poly([[-7,-16],[7,-16],[20,1],[-20,1]],light);g.globalAlpha=1}
  if(hasGrabber()){slide();boom()}
  g.save();g.translate(0,Math.abs(speed)>5&&!calm.matches?Math.sin(t*17)*1.1:0);
  if(!hasGrabber()){g.save();g.translate(-18,-108);g.rotate(sway);g.strokeStyle='#3a3547';g.lineWidth=4;g.lineCap='round';g.beginPath();g.moveTo(0,4);g.lineTo(0,-20);g.stroke();
  oval(0,-25,7,7,accent);oval(-2,-27,2.2,2.2,'#fff9');g.restore()}
  box(-36,-113,96,68,24,'#fff');
  g.save();box(-36,-113,96,68,24);g.clip();g.fillStyle=shade;g.fillRect(-36,-113,13,68);g.fillRect(-36,-54,96,10);g.restore();
  box(-17,-104,70,46,16,'#1d1929');face(mood,t);
  box(-64,-51,130,37,17,'#fff');
  g.save();box(-64,-51,130,37,17);g.clip();g.fillStyle=shade;g.fillRect(-64,-24,130,10);g.fillStyle=accent;g.fillRect(-64,-38,130,7);g.restore();
  box(57,-46,15,22,6,'#1d1929');oval(68,-35,4,6,'#c9fff0');
  g.restore();
  wheel(-38,18);wheel(38,18);
}
function toy(x,y,r){g.save();g.translate(x,y);g.rotate(r);box(-17,-17,34,34,7,'#6a4cf0');box(-17,8,34,9,5,'#4d33c4');
  poly([[0,-11],[3,-4],[10,-3],[5,2],[6,8],[0,5],[-6,8],[-5,2],[-10,-3],[-3,-4]],'#ffe27a');g.restore()}
function slide(){ // the chute over the robot's back
  g.strokeStyle='#8b859c';g.lineWidth=7;g.lineCap='round';g.beginPath();g.moveTo(-58,-94);g.lineTo(-50,-46);g.moveTo(-44,-100);g.lineTo(-30,-46);g.stroke();
  if(arm.sliding)toy(arm.sliding.x,slideY(arm.sliding.x)-19,arm.sliding.r);
  poly([[30,-147],[30,-131],[-88,-76],[-88,-92]],'#b9b4c8');poly([[30,-136],[30,-131],[-88,-76],[-88,-81]],'#8b859c');
}
function boom(){
  g.lineJoin=g.lineCap='round';
  g.strokeStyle='#c4481f';g.lineWidth=13;g.beginPath();g.moveTo(56,-30);g.lineTo(62,-62);g.lineTo(...AXLE);g.stroke(); // bracket on the nose
  if(arm.cargo)toy(...inBucket());
  g.save();g.translate(...AXLE);g.rotate(arm.angle());
  poly([[30,24],[46,30],[52,74],[62,80],[30,80]],'#ffc54d');poly([[30,24],[37,26],[37,80],[30,80]],'#dc8a1d');
  g.save();g.translate(36,27);g.rotate(-.75+arm.thumb()*.93); // thumb
  g.strokeStyle='#dc8a1d';g.lineWidth=11;g.beginPath();g.moveTo(0,0);g.lineTo(40,4);g.lineTo(46,20);g.stroke();
  g.strokeStyle='#ffc54d';g.lineWidth=6;g.stroke();g.restore();
  const bend=()=>{g.beginPath();g.moveTo(0,0);g.lineTo(27,16);g.lineTo(38,60);g.stroke()};
  g.strokeStyle='#c4481f';g.lineWidth=14;bend();g.strokeStyle='#ff6f3c';g.lineWidth=9;bend();
  for(const p of [[36,27],[38,60]])oval(...p,4,4,'#17141f');
  g.restore();oval(...AXLE,10,10,'#17141f');oval(...AXLE,5,5,'#efecf6');
}
function crate(){box(0,-58,58,58,4,'#ffb443');poly([[2,-57],[14,-70],[70,-70],[57,-57]],'#ffd58a');poly([[57,-57],[70,-70],[70,-13],[57,-1]],'#dc8a1d');
  g.fillStyle='#fff3d6';g.fillRect(22,-58,13,58);poly([[22,-57],[34,-70],[47,-70],[35,-57]],'#fff8e8')}
function rival(t){g.save();g.translate(32,0);box(-30,-60,60,50,18,'#6a4cf0');box(-22,-52,44,24,10,'#1d1929');
  for(const x of [-9,9])oval(x+Math.sin(t*3)*3,-40,4,5,'#ffe27a');box(-33,-19,15,20,6,'#231f2d');box(18,-19,15,20,6,'#231f2d');g.restore()}

function frame(now){
  const dt=Math.min(.05,(now-then)/1000),t=now/1000;then=now;
  const ok=fresh(),s=ok?status.state:'off',still=calm.matches;
  const target=colorOf(ok&&status.target),ease=k=>1-Math.exp(-k*dt);
  if(target){const c=rgbOf(target.hex);ink=still?c:mix(ink,c,ease(6));
    if(lastTarget!==target.id){document.body.style.setProperty('--m',safeHex(target.hex));
      if(lastTarget)burst(X,H*.66,26,css(c));lastTarget=target.id}}
  const creeping=s==='busy'&&hasGrabber()&&!arm.on&&status.distance_cm>GRAB_CM;
  const want=still?0:s==='following'?105:creeping?32:0,before=speed;
  speed+=(want-speed)*ease(want?3:9);travel+=speed*dt;spin+=speed*dt/18;
  tilt+=(((before-speed)*.012)-tilt)*ease(12);
  swayV+=(-sway*90-swayV*5+(before-speed)*3)*dt;sway=Math.max(-.6,Math.min(.6,sway+swayV*dt));

  g.setTransform(scale,0,0,scale,0,0);
  const horizon=H*.5,ground=H*.7,home=Math.min(W*(hasGrabber()?.37:.31),240);X+=(home-X)*(still?1:ease(5));
  backdrop(horizon);dots(horizon,ground);

  // With no line under the sensor, the drawn line stops behind the robot.
  const gone=ok&&!colorOf(status.seen),end=gone?X-70:W+20;
  g.beginPath();for(let x=-20;x<=end;x+=6)g.lineTo(x,ground+wave(x+travel));
  g.strokeStyle=css(ok&&!gone?mix(rgbOf(colorOf(status.seen).hex),ink,status.seen===status.target?1:0):ink);
  g.lineWidth=13;g.lineCap=g.lineJoin='round';g.stroke();

  const y=ground+wave(X+travel)+9,hunt=s==='searching'&&!still?Math.sin(t*4)*7:0;
  const grabbing=hasGrabber()&&s==='busy'&&!creeping;
  if(grabbing&&!wasGrabbing&&!(arm.on&&arm.t>0))arm.start(false);
  if(ok)wasGrabbing=grabbing||(wasGrabbing&&s==='stopped'); // a stopped swing carries on after the next Go
  if(!hasGrabber()){arm.rest();arm.sliding=null}
  else if(ok&&(arm.manual||s!=='stopped'))arm.step(dt);
  const x0=X+82,cm=ok&&Number.isFinite(status.distance_cm)?status.distance_cm:null,near=cm!==null&&cm<=60;
  if(near){const x=x0+cm*(W-x0-62)/60;
    if(thing.show<.05){thing.x=x;thing.bot=!isReal&&robot.crossUntil>Date.now()}
    // With a grabber, things stop right in front of the open bucket.
    const spot=hasGrabber()?Math.max(x,X+AXLE[0]+HELD[0]-17):x;thing.x+=(spot-thing.x)*ease(9);
    if(arm.on&&arm.t<1.2&&arm.turn>=GRIP&&!arm.cargo&&cm<=GRAB_CM){arm.cargo=true;thing.show=0}}
  const lifted=arm.on&&(arm.cargo||arm.t>.6);
  if(arm.cargo&&arm.t>2.4){arm.cargo=false;arm.sliding={x:inBucket()[0],v:0,r:arm.angle()}}
  if(arm.sliding){const o=arm.sliding;o.v+=170*dt;o.x-=o.v*dt;o.r+=(-3.578-o.r)*ease(12);
    if(o.x<-92){dropped.push({x:X+o.x,y:y+slideY(o.x)-19,vx:-o.v*.6,vy:o.v*.4,r:o.r,hops:0});arm.sliding=null}}
  const seen=near&&!lifted;thing.show=still?+seen:thing.show+(seen-thing.show)*ease(seen?9:7);

  // Echo rings from the distance sensor
  if(ok&&s!=='stopped'&&s!=='lost'&&s!=='error'&&!arm.on&&!still){g.lineWidth=4;g.lineCap='round';
    const reach=near?Math.max(16,thing.x-x0+6):110;
    for(let i=0;i<3;i++){const p=(t*.9+i/3)%1;g.globalAlpha=(1-p)*.8;g.strokeStyle=near?'#d91c3c':css(mix(ink,NIGHT,.25));
      g.beginPath();g.arc(X+66+hunt,y-35,12+p*reach,-.42,.42);g.stroke()}g.globalAlpha=1}

  if(thing.show>.02){const e=thing.show,hop=seen?Math.sin(e*Math.PI)*26:0;
    g.save();g.globalAlpha=Math.min(1,e*1.6);
    g.translate(thing.x,ground+14-hop+(thing.bot?(1-e)*(seen?-30:40):0));
    oval(34,2+hop,44,8,'#17141f22');g.scale(1,.75+.25*e);thing.bot?rival(t):hasGrabber()?toy(17,-17,0):crate();g.restore()}

  dropped=dropped.filter(d=>d.x>-40);
  for(const d of dropped){const floor=ground+4;d.vy+=620*dt;d.y+=d.vy*dt;d.x+=(d.vx-speed)*dt;
    if(d.y>floor){d.y=floor;if(d.vy>60&&d.hops++<2){d.vy*=-.35;d.vx*=.4}else d.vy=d.vx=0;d.r=-Math.PI}
    oval(d.x,floor+16,20,4,'#17141f22');toy(d.x,d.y,d.r)}
  oval(X+4+hunt,y,80,11,'#17141f26');
  g.save();g.translate(X+hunt,y);g.rotate(tilt);
  if(squash>0){squash=Math.max(0,squash-dt*2.6);const q=Math.sin(squash*Math.PI*2)*squash*.13;g.scale(1+q,1-q)}
  const breathe=still?0:Math.sin(t*2.2)*.008;g.scale(1-breathe,1+breathe);
  bot(s,t,ok&&Array.isArray(status.rgb)?css(status.rgb.map(Number)):null);g.restore();

  if(speed>50&&Math.random()<dt*16)bits.push({x:X-58,y:y-3,vx:-50-Math.random()*50,vy:-20-Math.random()*50,r:2+Math.random()*3,life:.8,c:css(ink)});
  bits=bits.filter(b=>(b.life-=dt*1.3)>0);
  for(const b of bits){b.vy+=260*dt;b.x+=b.vx*dt;b.y+=b.vy*dt;g.globalAlpha=Math.min(1,b.life*2);oval(b.x,b.y,b.r,b.r,b.c)}
  g.globalAlpha=1;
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
