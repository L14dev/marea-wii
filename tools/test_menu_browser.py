"""Run Playwright with the compiled host test_catalog executable as argv[1]."""
import json
import os
from pathlib import Path
import subprocess
import sys
from urllib.parse import urlsplit
from playwright.sync_api import sync_playwright

html=Path('pan/menu/index.html').read_text(encoding='utf8')
if len(sys.argv)>2:
    data=Path(sys.argv[2]).read_bytes()
    offset=data.index(b'<!doctype html>\n<html lang="es">')
    embedded=data[offset:data.index(b'</html>',offset)+7].decode('utf8')
    assert embedded==html.strip()
    html=embedded

with sync_playwright() as pw:
    chrome=os.environ.get('CHROME_PATH')
    if not chrome and os.name=='nt':chrome=r'C:\Program Files\Google\Chrome\Application\chrome.exe'
    browser=pw.chromium.launch(executable_path=chrome)
    for w,h in [(390,844),(320,568),(844,390)]:
        errors=[]
        packets=[]
        page=browser.new_page(viewport={'width':w,'height':h},has_touch=True,is_mobile=True)
        page.set_default_timeout(4000)
        page.on('pageerror',lambda err:errors.append(str(err)))
        with subprocess.Popen([sys.argv[1],'--browser'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) as host:
            def handle(r):
                path=urlsplit(r.request.url).path
                if '/k/' not in path:
                    r.fulfill(content_type='text/html; charset=utf-8',body=html)
                    return
                k=path[path.index('/k/'):]
                packets.append(int(k.split('/')[2]))
                print(k,file=host.stdin,flush=True)
                r.fulfill(json=json.loads(host.stdout.readline()))
            page.route('**/*',handle)
            page.goto('https://marea.test/123456')
            def check(expr):
                page.wait_for_function('()=>snapshot && !queue.length && !active && ('+expr+')')
                assert not errors,errors
                assert page.evaluate('document.documentElement.scrollWidth<=innerWidth && document.documentElement.scrollHeight<=innerHeight && board.getBoundingClientRect().right<=innerWidth'),(w,h)
            def preview(label):
                if os.getenv('MAREA_PREVIEW'):
                    page.screenshot(path=f'dist/menu-{label}-{w}.png')
            check('snapshot.rows.length===9 && snapshot.at===0')
            preview('grid')
            page.tap('#board button:nth-child(2)');check('snapshot.at===1')
            page.tap('#a');check('snapshot.state===2')
            assert 'PAN' in page.inner_text('#board')
            page.tap('#plus');check('snapshot.state===2 && snapshot.pct===0')
            page.tap('#b');check('snapshot.state===1')
            page.tap('[data-key="4"]');check('snapshot.at===0')
            page.tap('#a');check('snapshot.view===1 && snapshot.rows.length===6')
            page.tap('#board button:nth-child(6)');check('snapshot.at===5')
            page.tap('#plus');check('snapshot.first===6 && snapshot.at===5')
            preview('list')
            page.tap('#a');check('snapshot.view===2')
            assert 'Solo lectura' in page.inner_text('#board')
            preview('detail')
            page.tap('#b');check('snapshot.view===1')
            page.tap('[data-key="128"]');check('snapshot.view===0 && snapshot.at===0')
            page.tap('#motion')
            page.wait_for_function('()=>tilt && ready()')
            page.evaluate('''()=>{
                const rad=(screen.orientation?.angle??window.orientation??0)*Math.PI/180;
                for(const value of [0,18,24])dispatchEvent(new DeviceOrientationEvent('deviceorientation',{
                    gamma:value*Math.cos(rad),beta:value*Math.sin(rad)}));
            }''')
            check('snapshot.at===1')
            page.tap('#a');check('snapshot.state===2')
            preview('confirm')
            box=page.locator('#plus').bounding_box();page.mouse.move(box['x']+10,box['y']+10);page.mouse.down()
            page.wait_for_function('()=>leaving');page.mouse.up()
            assert 512 in packets and 16 in packets and 32 in packets and 128 in packets
            assert not errors,errors
            page.close();host.stdin.close()
            assert host.wait(timeout=3)==0
        print(w,h,'touch, D-pad, tilt, list, detail, HOME, cancel and simulated hold OK')
    browser.close()
