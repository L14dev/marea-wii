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
 assert.equal(run('packet()'),'0/400/500/0/0');
 rotate(500);
 assert.equal(run('packet()'),'0/400/500/0/0');
 el('center').onclick();
 rotate(510);
 assert.equal(run('packet()'),'0/500/500/0/0');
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
 console.log('Motion and input simulation passed');
}
test().catch(error=>{console.error(error);process.exitCode=1});
