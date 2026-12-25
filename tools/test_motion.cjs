const assert = require('node:assert/strict');
const vm = require('node:vm');
const src = require('node:fs').readFileSync('pan/index.html','utf8').split('<script>')[1].split('</script>')[0];
const elements = {}, events = {};
const el = id => elements[id] ??= {id,style:{},classList:{add(){},remove(){},toggle(){}}};
let timeout;
const ctx = vm.createContext({
 document:{getElementById:el,querySelectorAll:()=>[]},navigator:{},performance,
 screen:{orientation:{angle:0}},location:{protocol:'https:',pathname:'/123456'},
 window:{},setInterval(){},setTimeout(fn){timeout=fn},clearTimeout(){},
 addEventListener:(name,fn)=>events[name]=fn
});
const run = code => vm.runInContext(code,ctx);
run(src);
async function test(){
 assert.equal(run('intervalMs(false,false,true)'),1000/30);
 assert.equal(run('intervalMs(false,false,false)'),0);
 assert.equal(run('intervalMs(true,true,true)'),400);
 assert.equal(run('intervalMs(false,true,false)'),250);
 await el('motion').onclick();
 assert.match(el('sensor').textContent,/HTTPS/);
 ctx.window.isSecureContext=true;
 let permission='denied';
 ctx.window.DeviceMotionEvent=ctx.window.DeviceOrientationEvent={requestPermission:()=>permission};
 await el('motion').onclick();
 assert.equal(run('enabled'),false);
 permission='granted';
 await el('motion').onclick();
 timeout();
 assert.equal(run('enabled'),false);
 await el('motion').onclick();
 const orient=(alpha,beta)=>events.deviceorientation({alpha,beta,gamma:0});
 orient(null,0);
 assert.equal(run('latest'),null);
 orient(359,179);
 orient(1,-179);
 assert.equal(run('packet()'),'0/469/531/0/0');
 el('center').onclick();
 assert.equal(run('packet()'),'0/500/500/0/0');
 el('sensitivity').oninput({target:{value:'2'}});
 orient(3,-179);
 assert.equal(run('packet()'),'0/438/500/0/0');
 ctx.screen.orientation.angle=90;
 orient(40,0);
 assert.equal(run('packet()'),'0/500/500/0/0');
 orient(42,0);
 assert.equal(run('packet()'),'0/500/562/0/0');
 run('muted=true; busy=true');
 events.devicemotion({acceleration:{x:17,y:0,z:0}});
 assert.equal(run('m'),8192);
 timeout();
 assert.equal(run('m'),0);
 el('mode').value='gyro';
 el('mode').onchange();
 el('center').onclick();
 await el('motion').onclick();
 ctx.screen.orientation.angle=0;
 const rotate=t=>events.devicemotion({timeStamp:t,rotationRate:{gamma:65,beta:0}});
 rotate(100);rotate(150);
 assert.match(el('sensor').textContent,/Giroscopio/);
 assert.equal(run('packet()'),'0/400/500/0/0/0/0/0/0/65/0/999/999/999');
 rotate(500);
 assert.equal(run('packet()'),'0/400/500/0/0/0/0/0/0/65/0/999/999/999');
 el('center').onclick();
 rotate(510);
 assert.equal(run('packet()'),'0/500/500/0/0/0/0/0/0/65/0/999/999/999');
 timeout();
 assert.equal(run('enabled'),false);
 delete ctx.window.DeviceOrientationEvent;
 await el('motion').onclick();
 assert.equal(run('enabled'),true);
 ctx.document.hidden=true;
 ctx.document.onvisibilitychange();
 assert.equal(run('enabled'),false);
 run("queue=[];held.set(1,16);update();x=1;held.clear();update()");
 assert.equal(run("queue.join(',')"),'16/500/500/0/0,0/1000/500/0/0');
 let now=1000;
 ctx.performance={now:()=>now};
 ctx.document.hidden=false;
 ctx.AbortController=AbortController;
 run('busy=false;queue=[];enabled=true;gyroTime=null');
 for(let i=0;i<20;i++){
   now+=20;
   events.devicemotion({timeStamp:now,rotationRate:{gamma:1.5,beta:1}})
 }
 el('center').onclick();
 assert.equal(run('biasX'),1.5);
 for(let i=0;i<5;i++){
   now+=20;
   events.devicemotion({timeStamp:now,rotationRate:{gamma:1.5,beta:1}})
 }
 assert.equal(run('packet()'),'0/500/500/0/0/0/0/0/0/0/0/999/999/999');
 events.devicemotion({timeStamp:now+20,rotationRate:{beta:1,gamma:1.5,alpha:40},accelerationIncludingGravity:{x:0,y:0,z:9.80665}});
 assert.equal(run('packet()'),'0/500/500/0/0/0/0/0/0/0/40/0/0/100');
 now+=201;
 assert.equal(run('packet()'),'0/500/500/0/0');
 let urls=[];
 ctx.fetch=async url=>{urls.push(url);throw Error('offline')};
 await run('send()');
 assert.equal(run('failures'),1);
 run('diagnostics()');assert.equal(el('retry').disabled,false);
 assert.match(el('diagnostic').textContent,/Intentos fallidos: 1/);
 await run('send()');
 assert.equal(urls.length,1);
 now+=250;
 ctx.fetch=async url=>{urls.push(url);return {ok:true,json:async()=>[4,2,15,0,0,0,0,0,0,0,0,0,1]}};
 await run('send()');
 assert.equal(urls[1],'/123456/k/0/500/500/0/0');
 assert.equal(run('failures'),0);
 run('diagnostics()');assert.equal(el('retry').disabled,true);
 assert.match(el('diagnostic').textContent,/Reconexiones: 1/);
 assert.equal(el('led').textContent,'● ○ ○ ○');
 assert.match(el('info').textContent,/FPS/);
 ctx.fetch=async()=>({ok:true,json:async()=>[4,2,15,0,1,1,2,65537,0x4c554c5a,0]});
 await run('send()');
 assert.match(el('channelCode').textContent,/LULZ/);
 assert.equal(el('target').textContent,'Homebrew Channel');
 run('showChannels([0,0,0,0,1,1,3,65537,0x41424344,0,0,0x48414341])');
 assert.equal(el('target').textContent,'Canal ABCD');
 assert.match(el('nextTile').textContent,/HACA/);
 run('showChannels([0,0,0,0,3,0,2,1,2,60])');
 assert.equal(el('hold').value,60);
 run('showChannels([0,0,0,0,0,0,2,0,0,0])');
 assert.equal(el('channels').hidden,true);
 ctx.fetch=async()=>({status:404});
 await run('send()');
 assert.equal(run('expired'),true);
 run('diagnostics()');assert.equal(el('retry').disabled,true);
 assert.match(el('diagnostic').textContent,/caducada/);
 run('selectProfile(2);rx=0.5;ry=-1;dx=-0.75;dy=0.25');
 assert.equal(run('packet(16384)'), '16384/500/500/-75/25/50/-100/2');
 assert.equal(run('axis(0.1,0)[0]'),0);
 assert.equal(run('axis(1,0)[0]'),1);
 run('selectProfile(1)');
 assert.equal(run('packet()'),'0/500/500/0/0/0/0/1');
 const store=new Map();
 ctx.localStorage={getItem:k=>store.get(k),setItem:(k,v)=>store.set(k,v)};
 run("selectProfile(2);dead=.25;$('theme').value='day';savePrefs();selectProfile(0);dead=0;restorePrefs()");
 assert.equal(run('profile'),2);
 assert.equal(run('dead'),.25);
 assert.equal(el('theme').value,'day');
 const menu=vm.createContext({
   ...ctx,document:{...ctx.document,hidden:false},location:{protocol:'http:',pathname:'/'+ 'a'.repeat(32)},
   Option:class {},window:{},setInterval(){},addEventListener(){}
 });
 el('profile').add=()=>{};
 vm.runInContext(src.replace('const bridge=false;', 'const bridge=true;'),menu);
 assert.equal(vm.runInContext('remote',menu),true);
 assert.equal(vm.runInContext('selectProfile(3);enabled=true;gyroAxes=[45,-90,120];packet()',menu),'0/500/500/0/0/0/0/3/45/-90/120');
 console.log('Motion, calibration, input and reconnection simulation passed');
}
test().catch(error=>{console.error(error);process.exitCode=1});
