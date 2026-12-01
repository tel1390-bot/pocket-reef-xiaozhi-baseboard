#pragma once
const char WEB_PAGE[] PROGMEM = R"REEFPAGE(<!doctype html>
<html lang="zh-CN">
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#c0c0c0">
<title>随身鱼缸</title>
<style>
:root{color-scheme:light;--face:#c0c0c0;--light:#fff;--shadow:#808080;--dark:#404040;--blue:#000080;--text:#111}
*{box-sizing:border-box}body{margin:0;background:#7f8585;color:var(--text);font:12px/1.5 Tahoma,"MS Sans Serif",Arial,"PingFang SC",sans-serif}main{max-width:460px;margin:20px auto;padding:3px;background:var(--face);border:2px solid;border-color:#fff #404040 #404040 #fff;box-shadow:1px 1px 0 #000}header{height:29px;display:flex;align-items:center;justify-content:space-between;padding:3px 5px;background:var(--blue);color:white}.title{display:flex;gap:6px;align-items:center}.title svg{width:20px;height:18px;fill:none;stroke:currentColor;stroke-width:1.7;stroke-linecap:square}.title h1{font:bold 13px/1 Tahoma,Arial,"PingFang SC",sans-serif;margin:0}.status{font:10px/1.3 Tahoma,Arial,sans-serif;white-space:nowrap;color:#fff}.status:before{content:"■";font-size:7px;margin-right:4px;color:#b8ffb8}.status.off:before{color:#c0c0c0}p{margin:0}.client{padding:9px}.menuline{display:flex;justify-content:space-between;font-size:11px;padding:3px 1px 8px;border-bottom:1px solid #808080;box-shadow:0 1px 0 #fff;margin-bottom:9px}.menuline span:last-child{color:#444}.aquarium{padding:2px;background:#000;border:2px solid;border-color:#404040 #fff #fff #404040}.frame{display:none}canvas{display:block;width:100%;height:auto;aspect-ratio:1;background:#000;image-rendering:pixelated}.tank-top{display:flex;justify-content:space-between;font:11px/1.4 Tahoma,Arial,sans-serif;padding:1px 0 6px}#tankLabel{color:#333}.tank-note{font-size:11px;text-align:center;padding:6px 0 10px}.ownership{display:grid;grid-template-columns:1fr 26px 1fr;align-items:center;margin-bottom:11px}.ownership>div{display:flex;align-items:center;justify-content:center;gap:12px;padding:6px;background:#dfdfdf;border:1px solid;border-color:#808080 #fff #fff #808080}.ownership .label{font-size:11px}.number{font:bold 15px/1 "Courier New",monospace;font-variant-numeric:tabular-nums}.bridge{width:23px;height:12px;fill:none;stroke:#333;stroke-width:1;justify-self:center}.edge{display:flex;gap:8px;align-items:center;justify-content:space-between}.edge-copy{font-size:11px;line-height:1.5;max-width:70%;color:#222}button{font:12px Tahoma,"MS Sans Serif",Arial,"PingFang SC",sans-serif;cursor:pointer;touch-action:manipulation;color:#000}button:focus-visible,summary:focus-visible{outline:1px dotted #000;outline-offset:-4px}button:disabled{color:#808080;text-shadow:1px 1px white;cursor:default}.quiet,.link{padding:5px 10px;background:var(--face);border:2px solid;border-color:#fff #404040 #404040 #fff;min-height:29px;white-space:nowrap;box-shadow:1px 1px 0 #000}.quiet:active,.link:active{border-color:#404040 #fff #fff #404040;box-shadow:none;transform:translate(1px,1px)}.feedback{min-height:24px;margin:10px 0 8px;padding:3px 6px;background:#dfdfdf;border:1px solid;border-color:#808080 #fff #fff #808080;font-size:11px;color:#333}.feedback:empty:before{content:"就绪"}details{border:1px solid #808080;padding:0;margin-top:8px;box-shadow:inset 1px 1px 0 #fff}summary{cursor:pointer;list-style:none;font-size:11px;padding:6px 8px;display:flex;align-items:center;justify-content:space-between}summary::-webkit-details-marker{display:none}summary:after{content:"+";width:15px;height:15px;font:14px/13px "Courier New",monospace;text-align:center;border:1px solid;border-color:#fff #404040 #404040 #fff}details[open]>summary:after{content:"−"}.detail-body{padding:3px 8px 9px;font-size:11px;line-height:1.8}.detail-actions{display:flex;gap:8px;margin:10px 0}.fish-list{padding:0 8px}.fish-card{display:grid;grid-template-columns:82px 1fr auto;gap:6px;align-items:center;border-top:1px solid #a0a0a0;padding:7px 0}.ascii{font:13px "Courier New",monospace!important;white-space:pre;color:#222!important}.fish-name{font-size:11px}.fish-location{font-size:10px;color:#444}.instructions{font-size:11px;line-height:1.8}.instructions .link{margin-top:7px}footer{margin-top:10px;padding:3px 7px;font-size:10px;color:#333;border:1px solid;border-color:#808080 #fff #fff #808080;display:flex;justify-content:space-between}@media(max-width:480px){body{background:var(--face)}main{margin:0;min-height:100dvh;max-width:none;box-shadow:none}.client{padding:8px}header{height:31px}.menuline{padding-bottom:7px}}@media(prefers-reduced-motion:reduce){*{scroll-behavior:auto}}
</style>
<main>
<header><div class="title"><svg viewBox="0 0 44 30" aria-hidden="true"><path d="M5 15c6-9 17-9 25-1l8-5-1 13-8-6C20 24 11 22 5 15Z"/><path d="M6 16c6-7 16-8 22-2M16 9l4-5 5 5M18 21l4 4"/><circle cx="11" cy="13" r=".8"/></svg><h1>随身鱼缸</h1></div><span class="status off" id="connection">连接中</span></header>
<div class="client"><div class="menuline"><span>口袋水族箱 V31</span><span>本地连接</span></div>
<section aria-label="鱼缸动画"><div class="tank-top"><span id="tankLabel">手机这一边</span><span id="tankCount">—</span></div><div class="aquarium"><svg class="frame" viewBox="0 0 400 400" preserveAspectRatio="none" aria-hidden="true"><path d="M3 5Q190 1 397 4L396 397Q207 400 4 396Z"/><path d="M1 9L5 399 399 395 397 1 7 3"/></svg><canvas id="ocean" role="img" tabindex="0" aria-label="鱼缸，点伙伴转身，点空白投食"></canvas></div><p class="tank-note" id="tankNote">点伙伴转身 · 点空白投食</p></section>
<section class="ownership" aria-label="伙伴的位置"><div><span class="label">桌面</span><span class="number" id="deskCount">—</span></div><svg class="bridge" viewBox="0 0 40 14" aria-hidden="true"><path d="m5 4-3 3 3 3M2 7q17-2 35 0m-3-3 3 3-3 3"/></svg><div><span class="label">手机</span><span class="number" id="phoneCount">—</span></div></section>
<section class="edge"><p class="edge-copy" id="proximityLabel">正在确认距离…</p><button class="quiet" id="autoToggle">自动跨屏</button></section>
<p class="feedback" id="feedback" role="status" aria-live="polite">正在连接鱼缸…</p>
<p class="feedback" id="ambientStatus" role="status" aria-live="polite">天气：等待获取…</p>
<details><summary>伙伴们</summary><div class="fish-list" id="fishList"></div></details>
<details><summary>天气与 WiFi</summary><div class="detail-body"><p>网页读不到手机天气 App 的数据。让鱼缸连上家里 WiFi 后，它会自己校时、按 IP 定位并获取天气，不再依赖手机网络。</p><div class="detail-actions"><input id="homeSsid" placeholder="WiFi 名称" style="flex:1;min-width:0;font:12px Tahoma,Arial;padding:4px;border:1px solid #808080"><input id="homePass" type="password" placeholder="WiFi 密码" style="flex:1;min-width:0;font:12px Tahoma,Arial;padding:4px;border:1px solid #808080"></div><div class="detail-actions"><button class="quiet" id="homeWifiSave">保存并连接</button></div><p id="homeWifiNote">状态：读取中…</p></div></details>
<details><summary>靠近与连接</summary><div class="detail-body"><p>手机放在桌面屏幕右侧，靠近时开放相接的边缘。只有走到边缘的伙伴才会过去。</p><p>远近由信号估计，不是精确的触碰检测。可以在希望触发的位置记录一次。</p><div class="detail-actions"><button class="link" id="calibrateNear">记住这个距离</button><button class="link" id="resetNear">恢复自动判断</button></div><div class="instructions">连接 PocketReef 热点后使用。断开时，当前页面里的伙伴会留在手机；关掉或刷新页面需要重新连接。<br><button class="link" id="retry">重新连接</button></div></div></details>
<footer><span>点选伙伴转身 · 点水中投食</span><span>240 × 240</span></footer>
</div>
</main>
<script>
// Classic Adafruit_GFX 5x7 glyph subset, identical to the device font.
const REEF_GLYPHS={" ":[0,0,0,0,0],".":[0,0,96,96,0],"-":[8,8,8,8,8],"_":[64,64,64,64,64],"(":[0,28,34,65,0],")":[0,65,34,28,0],"~":[2,1,2,4,2],"Y":[3,4,120,4,3],"o":[56,68,68,68,56],"<":[0,8,20,34,65],">":[0,65,34,20,8]};

class SnapshotOrder {
 constructor(){this.boot=null;this.last=-1;this.retired=new Set();}
 accept(snapshot){const boot=snapshot.boot??'legacy',seq=snapshot.seq??snapshot.serverMs??0;
  if(this.retired.has(boot))return {accepted:false,reset:false};
  const reset=this.boot!==boot;if(reset){if(this.boot!==null)this.retired.add(this.boot);this.boot=boot;this.last=-1;}
  if(seq<this.last)return {accepted:false,reset:false};this.last=seq;return {accepted:true,reset};
 }
}
// The two canvases clip complementary parts of this single body coordinate.
class SeamView {
  constructor(){this.state=null;this.offset=0;this.initialized=false;this.freezeProgress=null;}
  apply(value,serverMs,localNow){
    if(Number.isFinite(serverMs)){const offset=serverMs/1000-localNow;this.offset=this.initialized?this.offset*.8+offset*.2:offset;this.initialized=true;}
    this.state=value?.fish?value:null;this.freezeProgress=null;
  }
  active(){return this.state&&['offer','running','rollback'].includes(this.state.phase);}
  origin(){return -(this.state?.lead||0)/(this.state?.width||1);}
  progress(localNow){const s=this.state;if(!s)return 0;if(this.freezeProgress!==null)return this.freezeProgress;if(s.phase==='done')return 1;
    const elapsed=(localNow+this.offset)*1000-s.started,origin=this.origin();
    if(s.phase==='running')return Math.max(origin,Math.min(1,origin+elapsed/s.duration*(1-origin)));
    if(s.phase==='offer'&&s.lead>0)return Math.max(origin,Math.min(-8/s.width,origin+elapsed/s.duration*(1-origin)));
    if(s.phase==='rollback'){const t=Math.max(0,Math.min(1,elapsed/(s.rollbackDuration||500))),e=t*t*(3-2*t);return s.rollbackFrom+(origin-s.rollbackFrom)*e;}
    return origin;
  }
  pose(localNow,phone=true){const s=this.state,u=this.progress(localNow),w=s.width;
    const left=s.toPhone?(phone?-w+u*w:240-w+u*w):(phone?-u*w:240-u*w);
    return {x:left+(s.fish==='crab'?1:!phone&&s.fish==='octopus'?18:0),y:s.height,dir:s.phase==='rollback'?(s.toPhone?-1:1):s.toPhone?1:-1,vx:0,vy:0,seamControlled:true,entering:false,crossed:false};
  }
}
SeamView.SnapshotOrder=SnapshotOrder;
if(typeof module!=='undefined')module.exports=SeamView;

class NearApproach {
  constructor(){this.threshold=null;this.disarm();this.filtered=null;}
  disarm(){this.near=false;this.far=null;this.nearSince=null;this.leaveSince=null;this.samples=[];this.lastValid=0;this.reason='learning';this.closeLevel=-55;}
  update(raw,now){
    if(!Number.isFinite(raw)||raw>10||raw< -110){this.reason='no-signal';return this.near;}
    this.lastValid=now;this.samples.push(raw);if(this.samples.length>5)this.samples.shift();
    const sorted=this.samples.slice().sort((a,b)=>a-b),median=sorted[Math.floor(sorted.length/2)];
    this.filtered=this.filtered===null?median:this.filtered*.65+median*.35;
    this.far=this.far===null?this.filtered:Math.min(this.far,this.filtered);
    // Saturated close-range RSSI (including zero) must not set an unrealistically
    // strict exit threshold. Hand/orientation changes can vary many dB nearby.
    const enter=this.threshold===null?Math.min(-45,this.far+8):Math.min(-45,this.threshold);
    const leave=this.closeLevel;
    if(this.near){
      if(this.filtered<leave){if(this.leaveSince===null)this.leaveSince=now;if(now-this.leaveSince>=1000){this.near=false;this.nearSince=null;this.leaveSince=null;this.reason='far';}}
      else{this.leaveSince=null;this.reason='near';}
    }else if(this.filtered>=enter){
      if(this.nearSince===null)this.nearSince=now;
      if(now-this.nearSince>=1400){this.near=true;this.closeLevel=Math.min(-55,Math.min(-45,this.filtered)-8);this.leaveSince=null;this.reason='near';}
    }else{this.nearSince=null;this.reason='far';}
    return this.near;
  }
  fresh(now){return this.lastValid>0&&now-this.lastValid<ReefLink.FRESH_MS;}
}
// A missed heartbeat is not evidence that the phone moved away. Bound the
// grace period to the device lease; valid weak RSSI still closes independently.
class ReefLink {
  static FRESH_MS=6000;
  static REQUEST_MS=1800;
  constructor(){this.lastGood=null;this.failures=0;}
  received(now){this.lastGood=now;this.failures=0;}
  failed(){this.failures++;}
  live(now){return this.lastGood!==null&&now-this.lastGood<ReefLink.FRESH_MS;}
  status(now){return !this.live(now)?'offline':this.failures||now-this.lastGood>1200?'retrying':'connected';}
}
if(typeof module!=='undefined')module.exports=NearApproach;
if(typeof module!=='undefined')module.exports.ReefLink=ReefLink;

// Same 240x240 motion model as updateSwimmers/updateBottom on the ST7789.
class MobileWander {
  constructor(random=Math.random){this.random=random;this.positions={};this.food=[];this.feeding=null;this.eaten={};this.consumed=[];this.effects=[];this.foodId=0;this.seamEnabled=false;this.renderOffset=0;}
  pick(a,b){return a+Math.floor(this.random()*(b-a))}
  hit(list,x,y,h){return [...list].reverse().find(f=>{const p=this.positions[f.id];if(!p||p.crossed||p.seamControlled||p.seamWaiting)return false;const b=this.bounds(f,p,h);return x>=b.left-4&&x<=b.right+4&&y>=b.top-4&&y<=b.bottom+4;});}
  turn(id,t){const p=this.positions[id];if(!p||p.crossed||p.seamControlled||p.seamWaiting)return false;p.dir=-p.dir;p.edgeExit=false;p.entering=false;p.next=t+6;p.turnUntil=t+1.5;return true;}
  mouth(f,p,t,h){
    t+=this.renderOffset||0;
    if(f.id==='large'||f.id==='small'){const size=f.id==='large'?2:1,phase=f.id==='large'?.1:4.8;return{x:p.x+(p.dir>0?this.span(f)-2*size:0),y:p.y*h+Math.sin(t*.7+phase)*5+Math.sin(t*1.4+phase*1.3)*1.5+Math.sin(t*4+phase)*.4+3*size};}
    return{x:p.x+(f.id==='crab'?17:18),y:p.y*h+(f.id==='crab'?4:5)};
  }
  pickup(f,p,t,h){const mouth=this.mouth(f,p,t,h);if(f.id==='crab'||f.id==='octopus')return{x:p.x+(p.dir>0?34:2),y:mouth.y};return mouth;}
  feed(x,y,list,t,w,h){
    x=Math.max(14,Math.min(w-14,x));y=Math.max(16,Math.min(h-35,y));
    this.feeding={x,y,until:t+45};this.eaten={};
    for(let i=0;i<12;i++)this.food.push({id:++this.foodId,x:x+(this.random()-.5)*18,y:y+(this.random()-.5)*16,vx:(this.random()-.5)*22,sink:4+this.random()*7,phase:this.random()*6.28,age:0});
    this.food=this.food.slice(-48);
    for(const f of list){const p=this.positions[f.id];if(p&&!p.crossed){p.target=null;p.next=0;}}
  }
  particles(list,dt,t,w,h){
    const alive=[];
    for(const q of this.food){q.age+=dt;
      if(q.swallow){const f=list.find(f=>f.id===q.swallow),p=f&&this.positions[f.id];
        if(!p||p.crossed){q.swallow=null;q.claim=null;}
        else{const mouth=this.mouth(f,p,t,h),blend=1-Math.exp(-dt*22);q.x+=(mouth.x-q.x)*blend;q.y+=(mouth.y-q.y)*blend;
          if(t>=q.goneAt){this.eaten[f.id]=(this.eaten[f.id]||0)+1;this.consumed.push({id:q.id,by:f.id,t});p.biteUntil=t+.17;p.chewing=false;p.cooldown=t+.65+this.random()*.4;p.target=null;this.effects.push({x:mouth.x,y:mouth.y,t,dir:p.dir});continue;}}
      }
      if(!q.swallow){q.vx*=Math.exp(-dt*.75);q.x+= (q.vx+Math.sin(t*.65+q.phase)*2.5)*dt;q.y=Math.min(h-15,q.y+q.sink*dt);q.x=Math.max(8,Math.min(w-8,q.x));}
      if(q.age<45)alive.push(q);
    }
    this.food=alive;this.effects=this.effects.filter(e=>t-e.t<.45);
    if(!this.food.length)this.feeding=null;
  }
  targets(list,t,w,h){
    for(const q of this.food)q.claim=q.swallow||null;
    const eligible=list.filter(f=>{const p=this.positions[f.id];return p&&!p.crossed&&!p.seamControlled&&!p.seamWaiting&&!p.entering&&!p.edgeExit&&t>=(p.detourUntil||0);});
    const unfed=list.filter(f=>!this.eaten[f.id]&&!this.positions[f.id]?.crossed).length;this.waitingFor=unfed;
    for(const f of eligible.sort((a,b)=>(this.eaten[a.id]||0)-(this.eaten[b.id]||0))){const p=this.positions[f.id];
      if(t<(p.cooldown||0))continue;
      if(this.eaten[f.id]&&this.food.filter(q=>!q.swallow&&!q.claim).length<=unfed)continue;
      let q=this.food.find(q=>q.id===p.target&&!q.swallow&&!q.claim);
      if(q&&t-(p.targetAt||0)>6)q=null;
      if(!q){const free=this.food.filter(q=>!q.swallow&&!q.claim);if(this.eaten[f.id]&&free.length<=unfed)continue;const mouth=this.mouth(f,p,t,h);free.sort((a,b)=>Math.hypot(a.x-mouth.x,a.y-mouth.y)-Math.hypot(b.x-mouth.x,b.y-mouth.y));q=free[0];if(q){p.target=q.id;p.targetAt=t;p.targetDir=q.x<this.span(f)+12?-1:q.x>w-this.span(f)-12?1:q.x>p.x+this.span(f)/2?1:-1;}}
      if(q){q.claim=f.id;p.feedGoal=q;}else p.target=null;
    }
  }
  span(f){return f.id==='large'?84:f.id==='small'?42:f.id==='octopus'?36:38}
  enter(f,w,h){this.positions[f.id]={x:-this.span(f)-6,y:f.id==='crab'?220/240:Math.max(.1,Math.min(.8,f.entryY||.5)),dir:1,entering:true,vx:f.id==='crab'?20:17,vy:0,next:0,crossed:false};}
  cancel(id){const p=this.positions[id];if(!p)return;p.crossed=false;p.seamWaiting=false;p.seamPreparing=false;p.seamControlled=false;p.edgeExit=false;p.entering=true;p.dir=1;p.next=0;}
  bounds(f,p,h,x=p.x,y=p.y){return {left:x+(f.id==='crab'?-1:0),right:x+this.span(f)-(f.id==='crab'?1:0),top:f.id==='crab'?y*h:y*h+(f.id==='octopus'?-17:-10),bottom:f.id==='crab'?y*h+15:y*h+(f.id==='large'?27:f.id==='small'?19:17)};}
  room(f,p,x,y,list,w,h){const a=this.bounds(f,p,h,x,y);if(a.right<0||a.left>=w)return true;const reserve=this.seamReservation;if(reserve&&reserve.id!==f.id&&a.left<reserve.right+6&&a.right+6>reserve.left&&a.top<reserve.bottom+6&&a.bottom+6>reserve.top)return false;for(const other of list){if(other.id===f.id)continue;const q=this.positions[other.id];if(!q||q.crossed)continue;const b=this.bounds(other,q,h);if(b.right<0||b.left>=w)continue;if(a.left<b.right+6&&a.right+6>b.left&&a.top<b.bottom+6&&a.bottom+6>b.top)return false;}return true;}
  step(list,dt,t,w,h,open,pendingId=null){
    const current=new Set(list.map(f=>f.id));for(const id of Object.keys(this.positions))if(!current.has(id))delete this.positions[id];
    for(const f of list)if(!this.positions[f.id])this.enter(f,w,h);
    const desired={};
    this.particles(list,dt,t,w,h);
    const feeding=!!this.feeding&&this.food.length>0;
    for(const p of Object.values(this.positions)){p.feedGoal=null;p.feedDx=null;p.chewing=false;}
    // Departure wins over feeding, including on the frame an animal touches the edge.
    for(const f of list){const p=this.positions[f.id];if(!open)p.edgeExit=false;else if(!p.entering&&p.dir<0&&this.bounds(f,p,h,p.x-p.vx*dt).left<=0)p.edgeExit=true;}
    if(feeding)this.targets(list,t,w,h);
    for(const f of list){const p=this.positions[f.id];if(p.seamControlled||p.seamWaiting)continue;
      if(p.crossed){if(!open&&pendingId!==f.id)this.cancel(f.id);continue;}
      // Once a resident reaches the shared edge heading out, finish that exit.
      // Feeding and a scheduled random turn cannot pull a half-departed body back.
      if(!open)p.edgeExit=false;
      else if(!p.entering&&p.dir<0&&this.bounds(f,p,h,p.x-p.vx*dt).left<=0)p.edgeExit=true;
      const crab=f.id==='crab',oct=f.id==='octopus',speed=crab?20:f.id==='large'?17:f.id==='small'?15:13;
      if(!p.next||t>=p.next){
        // Pick a cruising heading only once per long leg. Never chase an X target
        // or reverse because avoidance temporarily blocked horizontal movement.
        if(!p.edgeExit&&!feeding&&!p.entering&&(p.next&&p.x>8&&p.x+this.span(f)<w-8)&&this.pick(0,3)===0)p.dir=-p.dir;
        p.vx=crab?this.pick(18,29):speed*(.85+this.pick(0,31)/100);
        let y=this.pick(oct?28:24,oct?203:183);if(f.id==='large')y=y*.4+145*.6;if(f.id==='small')y=y*.4+70*.6;
        p.ty=y/h;p.next=t+(crab?this.pick(3500,8000):this.pick(4500,10000))/1000;
      }
      desired[f.id]=crab?Math.max(-20,Math.min(20,(220-p.y*h)*.8)):Math.max(-8,Math.min(8,(p.ty-p.y)*h*.35));
      p.dining=false;
      const q=p.feedGoal;
      if(q&&!p.entering&&!p.edgeExit){
        if(t>=(p.turnUntil||0))p.dir=p.targetDir;
        const mouth=this.pickup(f,p,t,h),dx=q.x+Math.sin(q.phase)*.5-mouth.x,dy=q.y-mouth.y;
        p.feedDx=Math.max(-35,Math.min(35,dx*1.55));desired[f.id]=Math.max(-25,Math.min(25,dy*1.4));p.next=t+2;
        if(Math.hypot(dx,dy)<8&&t>=(p.cooldown||0)&&!q.swallow){q.swallow=f.id;q.goneAt=t+.14;p.chewing=true;p.biteUntil=t+.14;p.cooldown=t+.5;p.feedDx*=.25;}
      }
      if(feeding&&!p.feedGoal&&!p.edgeExit&&this.eaten[f.id]&&this.waitingFor&&this.food.length<=this.waitingFor+1){const fx=this.food.reduce((sum,q)=>sum+q.x,0)/this.food.length;p.feedDx=(p.x+this.span(f)/2>fx?1:-1)*22;desired[f.id]=crab?Math.max(-15,Math.min(15,(220-p.y*h)*.8)):-18;}
      if(feeding&&!p.edgeExit&&t<(p.detourUntil||0)){p.feedDx=p.detourDir*16;desired[f.id]=-22;p.dir=p.detourDir;}

    }
    for(let i=0;i<list.length;i++)for(let j=i+1;j<list.length;j++){
      const f=list[i],g=list[j],p=this.positions[f.id],q=this.positions[g.id];if(p.seamControlled||q.seamControlled||p.seamWaiting||q.seamWaiting)continue;
      if((!feeding&&(f.id==='crab'||g.id==='crab'))||p.crossed||q.crossed)continue;
      const a=this.bounds(f,p,h),b=this.bounds(g,q,h),delta=q.y*h+(g.id==='octopus'?0:8.5)-p.y*h-(f.id==='octopus'?0:8.5);
      const separation=feeding?(a.bottom-a.top+b.bottom-b.top)/2+8:57;
      if(a.left<b.right+52&&a.right+52>b.left&&Math.abs(delta)<separation){const push=(separation-Math.abs(delta))*.6,sign=delta>=0?1:-1;desired[f.id]-=sign*push;desired[g.id]+=sign*push;}
    }
    const events=[];
    // The hardware updates its bottom creature first.
    for(const f of [...list].sort((a,b)=>(b.id==='crab')-(a.id==='crab'))){const p=this.positions[f.id];if(p.seamControlled)continue;if(p.seamWaiting){if(open)events.push(f.id);else this.cancel(f.id);continue;}if(p.crossed){if(open)events.push(f.id);continue;}
      const crab=f.id==='crab';p.vy+=((Math.max(feeding?-25:-20,Math.min(feeding?25:20,desired[f.id]||0)))-p.vy)*(1-Math.exp(-dt*2));
      const normalMax=crab?220:f.id==='octopus'?202:182,limit=feeding?(crab?220:f.id==='large'?208:216):Math.max(normalMax,p.y*h);
      const y=Math.max(f.id==='octopus'?28:24,Math.min(limit,p.y*h+p.vy*dt))/h;
      let blocked=false;if(this.room(f,p,p.x,y,list,w,h))p.y=y;else{blocked=Math.abs(y-p.y)>.0001;p.vy=0;}
      if(p.edgeExit){p.dir=-1;p.dining=false;}
      const velocity=p.feedDx!==null&&!p.edgeExit?p.feedDx:p.dir*p.vx;
      let x=p.x+velocity*dt;
      if(this.seamEnabled&&!feeding&&!p.entering&&open&&p.dir<0&&this.bounds(f,p,h,x).left<=48){p.seamPreparing=true;events.push(f.id);}
      if(this.seamEnabled&&!p.entering&&open&&p.dir<0&&this.bounds(f,p,h,x).left<=1){p.x=f.id==='crab'?1:0;p.seamWaiting=true;p.edgeExit=true;events.push(f.id);continue;}
      if(!p.entering&&open&&p.dir<0&&this.bounds(f,p,h,x).right<=0){p.x=x;p.crossed=true;events.push(f.id);continue;}
      // Tank walls: a body that reaches the outer edge turns around instead of
      // leaving and re-entering from the opposite side. The phone's right edge
      // is always a wall; its left edge is a wall only while the shared seam is
      // closed, otherwise the seam logic above carries the body across.
      if(p.dir>0){const b=this.bounds(f,p,h,x);if(b.right>w){x-=b.right-w;p.dir=-1;p.next=t+4.5;p.turnUntil=t+1.5;}}
      if(p.dir<0&&!open){const b=this.bounds(f,p,h,x);if(b.left<0){x-=b.left;p.dir=1;p.next=t+4.5;p.turnUntil=t+1.5;}}
      if(this.room(f,p,x,p.y,list,w,h))p.x=x;else if(Math.abs(x-p.x)>.01)blocked=true;
      if(feeding&&p.feedGoal&&!p.edgeExit){p.blockFor=blocked?(p.blockFor||0)+dt:Math.max(0,(p.blockFor||0)-dt*.5);if(p.blockFor>.7&&t>=(p.detourUntil||0)){p.detourUntil=t+1.6;p.detourDir=p.x+this.span(f)/2>this.feeding.x?1:-1;p.target=null;p.blockFor=0;}}
      if(p.entering&&p.x>=12){p.entering=false;}
    }
    return events;
  }
}
if(typeof module!=='undefined')module.exports=MobileWander;

(()=>{
const $=id=>document.getElementById(id),store={get(k){try{return localStorage.getItem(k)}catch{return null}},set(k,v){try{localStorage.setItem(k,v)}catch{}},remove(k){try{localStorage.removeItem(k)}catch{}}};
let client=store.get('reef-client');if(!client){client='p-'+Math.random().toString(36).slice(2)+Date.now().toString(36);store.set('reef-client',client)}
let state=null;try{state=JSON.parse(store.get('reef-state')||'null')}catch{}if(state&&!state.creatures)state=null;
let online=false,refreshing=false,busy=false,autoEnabled=store.get('reef-auto')!=='off',portalAck=false,portalEpoch=0,portalAckAt=0,lastCrossState=false,authoritative=false;
const near=new NearApproach(),link=new ReefLink(),motion=new MobileWander(),seamView=new SeamView(),snapshots=new SnapshotOrder(),positions=motion.positions,names={large:'大鱼',small:'小鱼',octopus:'小乌贼',crab:'小螃蟹'};
const canvas=$('ocean'),ctx=canvas.getContext('2d');let width=240,height=240,previous=0;
const savedThreshold=store.get('reef-near-threshold');if(savedThreshold!==null&&Number.isFinite(Number(savedThreshold)))near.threshold=Number(savedThreshold);
motion.seamEnabled=true;let seamSending=false,seamRetry=0,lastPoll=0;
const reduced=matchMedia('(prefers-reduced-motion: reduce)').matches,spriteScale=1;
const animals=()=>state?.creatures||[],span=f=>motion.span(f);
function pending(){try{return JSON.parse(store.get('reef-seam-pending')||'null')}catch{return null}}
function canCross(){return link.live(Date.now())&&autoEnabled&&near.near&&near.fresh(Date.now())&&portalAck&&Date.now()-portalAckAt<ReefLink.FRESH_MS&&!document.hidden}
function say(s){$('feedback').textContent=s}
async function api(path,options={}){const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),ReefLink.REQUEST_MS);try{const clockStart=performance.now()/1000;const response=await fetch(path,{...options,cache:'no-store',signal:controller.signal});const result=await response.json();result._clockLocal=(clockStart+performance.now()/1000)/2;if(!response.ok)throw Object.assign(new Error(result.error||'未确认操作'),{status:response.status,state:result});return result}finally{clearTimeout(timer)}}
function apply(next,sample=true){
 const verdict=snapshots.accept(next);if(!verdict.accepted)return;
 if(verdict.reset){authoritative=false;seamView.initialized=false;portalEpoch=0;portalAck=false;}
 if(next.portalEpoch>=portalEpoch){portalEpoch=next.portalEpoch;portalAck=next.portalOpen===true;portalAckAt=Date.now();}
 if(sample)near.update(next.rssi,Date.now());
 if(authoritative&&state&&next.revision<state.revision)return;
 authoritative=true;
 const before=animals();state=next;seamView.apply(next.seam,next.serverMs,next._clockLocal??performance.now()/1000);motion.renderOffset=seamView.offset;
 for(const f of animals())if(f.owner==='phone'&&before.find(old=>old.id===f.id)?.owner!=='phone'){motion.enter(f,width,height);Object.assign(positions[f.id],{x:f.id==='crab'?1:0,y:f.entryY||.5});}
 store.set('reef-state',JSON.stringify(next));link.received(Date.now());online=true;if(['正在连接鱼缸…','连接稍有延迟，正在重试…','连接中断，跨屏已停止；已经过去的伙伴留在那边。'].includes($('feedback').textContent))say('');render();
}
function render(){const a=animals(),desk=a.filter(f=>f.owner==='tank').length,phone=a.filter(f=>f.owner==='phone').length;
 $('deskCount').textContent=state?desk:'—';$('phoneCount').textContent=state?phone:'—';$('tankCount').textContent=state?`${phone} 位伙伴${seamView.active()&&seamView.state.toPhone?(seamView.progress(performance.now()/1000)<0?' · 1位正靠近':' · 1位正在进来'):''}`:'';
 $('tankLabel').textContent='手机这一边';$('connection').textContent=link.status(Date.now())==='retrying'?'连接重试中':online?'鱼缸已连接':state?'离线陪伴':'尚未连接';$('connection').className='status'+(online?'':' off');
 $('tankNote').textContent='点伙伴转身 · 点空白投食';$('autoToggle').textContent=autoEnabled?'暂停跨屏':'开启跨屏';
 const crossing=seamView.active()?seamView.state:null;
 $('proximityLabel').textContent=!online?'连接已断开，穿越暂停，重连后确认':crossing?(crossing.phase==='rollback'?'正在退回原来的鱼缸':seamView.progress(performance.now()/1000)<0?'正在靠近接缝…':'正在穿过接缝…'):!autoEnabled?'通道暂停，伙伴留在各自鱼缸':near.filtered===null?'正在读取远近信号…':canCross()?'通道已打开：谁碰到边缘，谁就跨过去':near.near?'连接确认中，跨屏暂缓':'通道已关闭：远近信号尚未稳定';
 $('fishList').replaceChildren(...a.map(f=>{const card=document.createElement('div');card.className='fish-card';const icon=document.createElement('div');icon.className='ascii';icon.style.color=f.color;icon.style.fontSize=f.scale===2?'20px':'14px';icon.textContent=f.id==='crab'?'Y(oo)Y':f.id==='octopus'?'(~~~)':'><(((o>';const name=document.createElement('div');name.className='fish-name';name.textContent=names[f.id];const where=document.createElement('div');where.className='fish-location';where.textContent=seamView.active()&&seamView.state.fish===f.id?(seamView.state.toPhone?'正在去手机':'正在回桌面'):f.owner==='tank'?'在桌面鱼缸':f.owner==='phone'?'在手机鱼缸':'在另一部手机';card.append(icon,name,where);return card}));
}
function clearPending(){store.remove('reef-seam-pending')}
function reconcile(){const request=pending();if(!request)return;const f=animals().find(f=>f.id===request.fish),s=seamView.state;
 if(!f||f.owner!=='phone'||(s&&s.op===request.op)){clearPending();return;}
 if(!canCross()||Number(request.epoch)!==portalEpoch){clearPending();if(positions[request.fish]){motion.cancel(request.fish);positions[request.fish].x=request.fish==='crab'?1:0;}}
}
async function refresh(){if(refreshing)return;refreshing=true;try{
 // One request both renews the lease and samples RSSI; no sequential state GET.
 const desired=autoEnabled&&near.near&&near.fresh(Date.now())&&!document.hidden;
 const response=await api('/api/portal',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({client,near:desired?'1':'0'})});
 apply(response);reconcile();handleSeam();
 }catch{link.failed();online=link.live(Date.now());if(!online){portalAck=false;reconcile();say('连接中断，跨屏已停止；已经过去的伙伴留在那边。')}else say('连接稍有延迟，正在重试…');render();}
 finally{refreshing=false;}}
async function sendSeam(request){
 if(seamSending||Date.now()<seamRetry)return;seamSending=true;
 try{const response=await api('/api/seam',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({...request,client})});apply(response,false);clearPending();}
 catch(e){if(e.state?.creatures)apply(e.state,false);seamRetry=Date.now()+500;if(e.status===423||e.status===409){clearPending();const p=positions[request.fish];if(p&&!p.seamControlled){p.dir=1;p.seamPreparing=false;p.seamWaiting=false;p.edgeExit=false;p.next=performance.now()/1000+3;}}if(e.status===412||e.status===400){clearPending();const p=positions[request.fish];if(p){motion.cancel(request.fish);p.x=request.fish==='crab'?1:0;}}}
 finally{seamSending=false;}
}
function returnAtEdge(id){
 if(!canCross()||seamSending||Date.now()<seamRetry)return;const f=animals().find(f=>f.id===id),p=positions[id];if(!f||f.owner!=='phone'||!(p?.seamPreparing||p?.seamWaiting))return;
 let request=pending();if(!request||request.fish!==id)request={fish:id,action:'begin',edge:'left',left:motion.bounds(f,p,height).left/width,height:p.y,speed:p.vx,epoch:portalEpoch,op:'seam-'+Date.now().toString(36)+'-'+Math.random().toString(36).slice(2)};
 request={...request,left:motion.bounds(f,p,height).left/width,height:p.y,speed:p.vx};
 const source={...motion.bounds(f,p,height),left:0};const blocked=animals().filter(other=>other.owner==='phone'&&other.id!==id).some(other=>{const q=positions[other.id];if(!q)return false;const b=motion.bounds(other,q,height);return source.left<b.right+6&&source.right+6>b.left&&source.top<b.bottom+6&&source.bottom+6>b.top;});if(blocked){p.dir=1;p.seamPreparing=false;p.seamWaiting=false;p.edgeExit=false;p.next=performance.now()/1000+3;return;}
 store.set('reef-seam-pending',JSON.stringify(request));sendSeam(request);
}
function handleSeam(){const s=seamView.state;if(!s||s.phase!=='offer'||!s.toPhone||!canCross()||seamSending)return;
 const f=animals().find(f=>f.id===s.fish);if(!f)return;const pose={...seamView.pose(performance.now()/1000),x:f.id==='crab'?1:0};
 const residents=animals().filter(f=>f.owner==='phone');if(motion.room(f,pose,pose.x,pose.y,residents,width,height))sendSeam({action:'accept',fish:s.fish,op:s.op,epoch:s.epoch});
}
function seamFrame(t,list){const s=seamView.state;motion.seamReservation=null;
 // Freeze uncertain crossings until authoritative rollback/completion arrives.
 // Never invent an ownership rollback after a lost completion response.
 if(seamView.active()&&!canCross()&&s.phase!=='rollback'&&seamView.freezeProgress===null)seamView.freezeProgress=seamView.progress(t);
 const active=seamView.active();
 for(const f of animals()){const p=positions[f.id];if(!p?.seamControlled)continue;
   if(!active||s.fish!==f.id){p.seamControlled=false;p.seamWaiting=false;p.seamPreparing=false;p.crossed=false;p.edgeExit=false;p.next=0;
     if(f.owner==='phone'){p.x=(s?.phase==='cancelled'?s.lead||0:0)+(f.id==='crab'?1:0);p.y=s?.height||p.y;p.dir=1;p.entering=true;p.vx=f.id==='crab'?20:17;p.vy=0;}
   }
 }
 if(!active)return list;
 const f=animals().find(f=>f.id===s.fish);if(!f)return list;
 if(s.phase==='rollback'&&seamView.progress(t)<=seamView.origin()+.00001){s.phase='cancelled';return seamFrame(t,list);}
 if(!s.toPhone||s.phase!=='offer'||seamSending){const pose={...seamView.pose(t),x:f.id==='crab'?1:0},box=motion.bounds(f,pose,height);if(!s.toPhone)box.right+=s.lead||0;motion.seamReservation={id:f.id,...box};}
 Object.assign(positions[f.id]||(positions[f.id]={}),seamView.pose(t),{seamWaiting:false,seamOperation:s.op});
 if(s.toPhone&&f.owner==='tank')return [...list,{...f,preview:true}];
 return list;
}
function closePortal(){portalAck=false;near.disarm();near.filtered=null;const body=new URLSearchParams({client,near:'0'});fetch('/api/portal',{method:'POST',body,keepalive:true}).catch(()=>{});render();}
$('retry').onclick=refresh;$('calibrateNear').onclick=()=>{if(near.filtered===null)return;const value=Math.round(near.filtered)-2;closePortal();near.threshold=value;store.set('reef-near-threshold',String(value));say('已记录这个摆放位置。拿开后通道关闭，再靠近时自动开启。');refresh()};$('resetNear').onclick=()=>{closePortal();near.threshold=null;store.remove('reef-near-threshold');say('已恢复相对信号判断，请移远后再靠近。');refresh()};$('autoToggle').onclick=()=>{autoEnabled=!autoEnabled;store.set('reef-auto',autoEnabled?'on':'off');closePortal();refresh()};
function resize(){const dpr=devicePixelRatio||1;canvas.width=Math.round(canvas.clientWidth*dpr);canvas.height=Math.round(canvas.clientHeight*dpr);ctx.setTransform(canvas.width/240,0,0,canvas.height/240,0,0);ctx.imageSmoothingEnabled=false;}new ResizeObserver(resize).observe(canvas);resize();
function restoreResidents(){let saved={};try{saved=JSON.parse(store.get('reef-positions-v24')||'{}')}catch{}const list=animals().filter(f=>f.owner==='phone'),firstDirection=Math.random()<.5?-1:1;let residentIndex=0;
 for(const f of list){let p=saved[f.id];if(p&&Number.isFinite(p.x)&&Number.isFinite(p.y)&&!p.crossed){positions[f.id]={x:Math.max(12,Math.min(width-span(f)-12,p.x*width)),y:p.y,dir:p.dir===-1?-1:1,vx:Number.isFinite(p.vx)?Math.abs(p.vx):17,vy:Number.isFinite(p.vy)?p.vy:0,entering:false,next:0,crossed:false};continue;}
  for(let trial=0;trial<50;trial++){const y=f.id==='crab'?220/240:f.id==='large'?.6:f.id==='small'?.3:.75,x=12+Math.random()*(width-span(f)-24),dir=(residentIndex%2? -firstDirection:firstDirection),candidate={x,y,dir,entering:false,vx:17,vy:0,next:0,crossed:false};if(motion.room(f,candidate,x,y,list,width,height)||trial===49){positions[f.id]=candidate;residentIndex++;break}}
 }}
function savePositions(){const saved={};for(const [id,p] of Object.entries(positions))saved[id]={x:p.x/width,y:p.y,dir:p.dir,vx:p.vx,vy:p.vy};store.set('reef-positions-v24',JSON.stringify(saved))}
function screenInk(color){const n=parseInt(color.slice(1),16),r=(n>>16)&255,g=(n>>8)&255,b=n&255;return `rgb(${Math.round((r>>3)*255/31)},${Math.round((g>>2)*255/63)},${Math.round((b>>3)*255/31)})`}
function pixel(x,y,color){ctx.fillStyle=screenInk(color);ctx.fillRect(Math.trunc(x),Math.trunc(y),1,1)}
function line(x0,y0,x1,y1,color){x0=Math.trunc(x0);y0=Math.trunc(y0);x1=Math.trunc(x1);y1=Math.trunc(y1);let dx=Math.abs(x1-x0),sx=x0<x1?1:-1,dy=-Math.abs(y1-y0),sy=y0<y1?1:-1,error=dx+dy;while(true){pixel(x0,y0,color);if(x0===x1&&y0===y1)break;let e=2*error;if(e>=dy){error+=dy;x0+=sx}if(e<=dx){error+=dx;y0+=sy}}}
function glyph(ch,x,y,size,color){const columns=REEF_GLYPHS[ch]||REEF_GLYPHS[' '];ctx.fillStyle=screenInk(color);for(let c=0;c<5;c++)for(let row=0;row<8;row++)if(columns[c]&(1<<row))ctx.fillRect(Math.trunc(x)+c*size,Math.trunc(y)+row*size,size,size)}
function textPixels(text,x,y,size,color){for(let c=0;c<text.length;c++)glyph(text[c],x+c*6*size,y,size,color)}
function drawCreature(f,p,t){
 const x=p.x,phase=f.id==='large'?.1:4.8;
 let base=p.y*height;
 if(f.id==='large'||f.id==='small'){
  base+=Math.sin(t*.7+phase)*5+Math.sin(t*1.4+phase*1.3)*1.5;
  const scale=f.id==='large'?2:1,body=p.dir>0?'><(((o>':'<o)))><';
  for(let c=0;c<7;c++){const from=p.dir>0?6-c:c,wave=Math.sin(t*4-from*.8+phase)*(.4+from*.32);const ch=t<(p.biteUntil||0)&&c===(p.dir>0?6:0)?(p.dir>0?')':'('):body[c];glyph(ch,x+c*6*scale,base+wave,scale,body[c]==='o'?'#e2d98b':from>=5?'#c3ded6':f.color)}
  const finX=Math.trunc(x)+7*6*scale/2,finY=Math.trunc(base+Math.sin(t*4-3*.8+phase)*1.36)+7*scale;
  line(finX,finY,finX+(Math.sin(t*5+phase)>0?2:-2),finY+2,'#c3ded6');
 }else if(f.id==='crab'){
  const cx=Math.trunc(x),cy=Math.trunc(base),claws=Math.sin(t*4.5)>0?'Y(oo)Y':'>(oo)<';textPixels(claws,cx,cy,1,'#ffffff');
  for(let leg=0;leg<3;leg++){const step=Math.sin(t*6+leg*2)>0?1:-1,root=cx+9+leg*6;line(root,cy+8,root-3+step,cy+12,'#ffffff');line(root+2,cy+8,root+4+step,cy+13,'#ffffff')}
 }else{
  const cx=Math.trunc(x+18),cy=Math.trunc(base+Math.sin(t*1.1)*2);textPixels(' ___ ',cx-15,cy-12,1,'#90cbd4');textPixels('(~~~)',cx-15,cy-4,1,'#90cbd4');
  for(let arm=0;arm<4;arm++){const root=cx-9+arm*6;let px=root,py=cy+4;for(let seg=1;seg<=4;seg++){const ax=root+Math.trunc(Math.sin(t*2.2-seg*.7+arm)*seg*.45),ay=cy+4+seg*2;line(px,py,ax,ay,'#c4ddda');px=ax;py=ay}}
 }
 const bx=f.id==='large'||f.id==='small'?(p.dir>0?x+span(f)-2*(f.id==='large'?2:1):x):f.id==='crab'?x+17:x+34;
 if(bx>0&&bx<width&&!motion.feeding){ctx.beginPath();ctx.arc(bx,base-((t*15)%48),2,0,Math.PI*2);ctx.strokeStyle='#a3c4cb';ctx.stroke()}
}
function drawPlants(t){
 const roots=[15,32,62,164,199,220];
 for(let i=0;i<6;i++){const height=46+(i*17)%44;let px=roots[i],py=228;for(let h=3;h<=height;h+=3){const sway=Math.sin(h*.24+t*1.1+i)*(.7+h*.035),x=roots[i]+Math.trunc(sway),y=228-h;line(px,py,x,y,i%3?'#2d5e4c':'#274c48');if(h%12===0)line(x,y,x+((h/12)%2?3:-3),y-4,'#2d5e4c');px=x;py=y;}}
 for(let i=0;i<36;i++)pixel((i*37+11)%240,229+(i*7)%10,i%3?'#212021':'#424142');
}
function draw(ms){const t=ms/1000,sceneT=t+seamView.offset,dt=Math.min((ms-previous)/1000||0,.1);previous=ms;ctx.fillStyle='#000000';ctx.fillRect(0,0,width,height);drawPlants(sceneT);ctx.lineWidth=1;for(let i=0;i<3;i++){ctx.beginPath();ctx.arc((i*59+31)%width,height-((t*(8+i%3*3)+i*37)%(height-35)),1+i%2,0,Math.PI*2);ctx.strokeStyle='#456575';ctx.stroke()}const gate=canCross();if(gate!==lastCrossState){lastCrossState=gate;render();}
 const list=seamFrame(t,animals().filter(f=>f.owner==='phone')),task=pending();
 const events=motion.step(list,dt,t,width,height,canCross(),task?.fish);
 for(const f of list){const p=positions[f.id];if(p&&!p.crossed)drawCreature(f,{...p,biteUntil:p.biteUntil?p.biteUntil+seamView.offset:0},sceneT)}
 for(const food of motion.food){ctx.globalAlpha=Math.max(0,Math.min(1,(45-food.age)/3));pixel(food.x,food.y,'#e2d98b');if(!food.swallow)pixel(food.x+1,food.y+1,'#e2d98b');}ctx.globalAlpha=1;
 for(const effect of motion.effects){const age=(t-effect.t)/.45,d=3+age*5;line(effect.x-effect.dir*d,effect.y-2,effect.x-effect.dir*(d+2),effect.y-3,'#52605c');}
 if(events.length)returnAtEdge(events[0]);
 requestAnimationFrame(draw)}
let press=null;
canvas.style.touchAction='manipulation';
canvas.addEventListener('pointerdown',e=>{press={x:e.clientX,y:e.clientY};});
canvas.addEventListener('pointerup',e=>{if(!press||Math.hypot(e.clientX-press.x,e.clientY-press.y)>10){press=null;return;}press=null;const box=canvas.getBoundingClientRect(),x=(e.clientX-box.left)*240/box.width,y=(e.clientY-box.top)*240/box.height,t=performance.now()/1000,list=animals().filter(f=>f.owner==='phone'),hit=motion.hit(list,x,y,height);if(hit){motion.turn(hit.id,t);say(`${names[hit.id]}转身了。`)}else if(list.length){motion.feed(x,y,list,t,width,height);say('撒下一小撮，慢慢吃。')}else say('手机鱼缸还没有伙伴，先接几位过来。');});
canvas.addEventListener('pointercancel',()=>{press=null;});
restoreResidents();render();refresh();requestAnimationFrame(draw);setInterval(()=>{if(seamView.active()||Date.now()-(lastPoll)>260){lastPoll=Date.now();refresh()}},100);setInterval(savePositions,3000);
addEventListener('online',refresh);addEventListener('pagehide',()=>{savePositions();closePortal()});document.addEventListener('visibilitychange',()=>{if(document.hidden){savePositions();closePortal()}else refresh()});

// ---- 顶部状态栏：本地时间 + IP 定位天气（ESP32 只做热点，没有外网，由本页面代取并推送）----
const AMBIENT_REFRESH_MS=10*60*1000;
let homeWifiDirect=false;
async function refreshHomeWifi(){
 try{const j=await fetch('/api/homewifi/status',{cache:'no-store'}).then(r=>r.json());homeWifiDirect=!!(j.configured&&j.connected);
  const el=$('homeWifiNote');if(el)el.textContent=j.connected?`已连接 ${j.ssid}，鱼缸正在自行校时取天气`:j.configured?`已保存 ${j.ssid}，正在连接…`:'未配置：天气暂时依赖手机网络';
 }catch{}
}
$('homeWifiSave').onclick=async()=>{
 const ssid=$('homeSsid').value.trim(),pass=$('homePass').value;
 if(!ssid){$('homeWifiNote').textContent='请先填写 WiFi 名称';return}
 try{const r=await fetch('/api/homewifi',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams({ssid,pass})});const j=await r.json();$('homeWifiNote').textContent=j.ok?'已保存，正在连接…':'保存失败：'+(j.error||'未知错误');refreshHomeWifi()}catch(e){$('homeWifiNote').textContent='保存失败：无法连接鱼缸'}
};
refreshHomeWifi();setInterval(refreshHomeWifi,10000);
let ambientWeather=null;try{ambientWeather=JSON.parse(store.get('reef-weather')||'null')}catch{}
let ambientLastTry=0;
function ambientNote(s){const el=$('ambientStatus');if(el)el.textContent=s}
function validWeather(w){return w&&Number.isFinite(w.code)&&Number.isFinite(w.cur)&&Number.isFinite(w.hi)&&Number.isFinite(w.lo)&&Date.now()-w.at<6*3600e3}
function localMinutes(){try{const d=new Date();return d.getHours()*60+d.getMinutes()}catch{return Math.floor(Date.now()/60000)%1440}}
async function jsonGet(url,ms=6000){const signal=typeof AbortSignal!=='undefined'&&typeof AbortSignal.timeout==='function'?AbortSignal.timeout(ms):undefined;const r=await fetch(url,{signal,cache:'no-store'});if(!r.ok)throw new Error('http '+r.status);return await r.json()}
async function ipLocation(){
 for(const url of ['https://ipwho.is/','https://ipapi.co/json/','https://ipapi.is/json/']){
  try{const j=await jsonGet(url,5000),lat=Number(j.latitude??j.lat),lon=Number(j.longitude??j.lon);
   if(Number.isFinite(lat)&&Number.isFinite(lon)&&Math.abs(lat)<=90&&Math.abs(lon)<=180)
    return {lat,lon,city:String(j.city||j.city_name||j.region||'')};
  }catch{}
 }
 return null;
}
async function fetchWeather(){
 if(validWeather(ambientWeather)&&Date.now()-ambientWeather.at<AMBIENT_REFRESH_MS){ambientNote('天气：使用 10 分钟内缓存');return ambientWeather}
 let loc=null;try{loc=JSON.parse(store.get('reef-location')||'null')}catch{}
 if(!loc||!Number.isFinite(loc.lat)||!Number.isFinite(loc.lon)){
  ambientNote('天气：正在按 IP 定位…');loc=await ipLocation();
 }
 if(!loc){loc={lat:32.01,lon:119.59,city:'丹阳'};ambientNote('天气：IP 定位失败，使用默认位置…')}
 store.set('reef-location',JSON.stringify(loc));
 ambientNote('天气：正在获取实况…');
 const url=`https://api.open-meteo.com/v1/forecast?latitude=${loc.lat.toFixed(4)}&longitude=${loc.lon.toFixed(4)}&current=temperature_2m,weather_code&daily=temperature_2m_max,temperature_2m_min&timezone=auto&forecast_days=1`;
 const j=await jsonGet(url,7000);
 const w={code:Number(j.current?.weather_code??-1),cur:Math.round(Number(j.current?.temperature_2m??0)),hi:Math.round(Number(j.daily?.temperature_2m_max?.[0]??0)),lo:Math.round(Number(j.daily?.temperature_2m_min?.[0]??0)),at:Date.now(),city:loc.city||''};
 if(w.code<0||!Number.isFinite(w.cur)||!Number.isFinite(w.hi)||!Number.isFinite(w.lo))throw new Error('invalid weather');
 ambientWeather=w;store.set('reef-weather',JSON.stringify(w));
 ambientNote(`天气：已同步 · ${w.city||'IP位置'} ${w.cur}℃ (${w.lo}~${w.hi}℃)`);return w;
}
function pushAmbient(){
 const p=new URLSearchParams({min:String(localMinutes())}),w=ambientWeather;
 if(!homeWifiDirect&&validWeather(w)){p.set('code',String(w.code));p.set('cur',String(w.cur));p.set('hi',String(w.hi));p.set('lo',String(w.lo));if(w.city)p.set('city',w.city)}
 fetch('/api/ambient',{method:'POST',body:p,cache:'no-store'}).catch(()=>{});
}
async function ambientTick(){
 pushAmbient(); // 时间每 15 秒校准一次，关掉页面后 ESP32 自行走时
 if(ambientLastTry&&Date.now()-ambientLastTry<30*1000)return;
 if(validWeather(ambientWeather)&&Date.now()-ambientWeather.at<AMBIENT_REFRESH_MS)return;
 ambientLastTry=Date.now();
 try{await fetchWeather();pushAmbient()}
 catch(e){ambientNote('天气获取失败：手机需保持联网（连鱼缸热点时请开蜂窝数据），30 秒后重试。')}
}
ambientTick();setInterval(ambientTick,15000);
})();
</script>
</html>
)REEFPAGE";
