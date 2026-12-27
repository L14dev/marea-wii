"""Run with Playwright and a local Chromium browser. No real console required."""
from pathlib import Path
import os
from playwright.sync_api import sync_playwright
page_source=Path("pan/index.html").read_text(encoding="utf-8")
errors=[]
packets=[]
with sync_playwright() as pw:
    browser=pw.chromium.launch(executable_path=os.getenv("CHROME_PATH"))
    page=browser.new_page(viewport={"width":390,"height":844},is_mobile=True,has_touch=True)
    page.on("pageerror",lambda e: errors.append(str(e)))
    def route(r):
        if "/k/" in r.request.url:
            packets.append(int(r.request.url.split("/k/")[1].split("/")[0]))
            r.fulfill(json=[4,2,15,0,1,1,4,65537,0x4c554c5a,0,0,0x48414341])
        else:
            r.fulfill(content_type="text/html; charset=utf-8",body=page_source)
    page.route("**/*",route)
    page.goto("https://marea.test/123456")
    page.set_default_timeout(4000)
    for _ in range(3): page.tap("#nextGuide")
    page.wait_for_selector("#channels:visible")
    assert page.inner_text("#target")=="Homebrew Channel"
    for direction,mask in [('1',1),('2',2),('4',4),('8',8)]:
        packets.clear()
        box=page.locator(f'#pad i[data-k="{direction}"]').bounding_box()
        page.touchscreen.tap(box['x']+box['width']/2,box['y']+box['height']/2)
        page.wait_for_timeout(150)
        assert mask in packets and 0 in packets[packets.index(mask)+1:],packets
    for key,mask in [("#nextTile",256),("#prevTile",64),("#current",16)]:
        packets.clear()
        page.tap(key)
        page.wait_for_timeout(150)
        assert mask in packets and 0 in packets[packets.index(mask)+1:],packets
    page.tap("#options")
    page.select_option("#theme","day")
    page.select_option("#profile","2")
    page.check("#lefty")
    page.check("#compact")
    page.check("#eco")
    page.select_option('#axes','ios')
    for name in ('#invertX','#invert','#swapXY'):page.check(name)
    page.fill("#presetName","Puntería")
    page.tap("#storePreset")
    page.fill("#presetName","Puntería")
    page.tap("#storePreset")
    assert page.locator("#presetList option").count()==1
    page.uncheck("#lefty")
    page.select_option("#profile","0")
    page.tap("#close")
    page.reload()
    page.wait_for_selector("#channels:visible")
    page.tap("#options")
    page.tap("#loadPreset")
    assert page.is_checked("#eco") and 'ms' in page.inner_text('#diagnostic')
    assert page.locator("body.day #main.classic.lefty.compact").count()==1
    assert page.input_value('#axes')=='ios'
    assert all(page.is_checked(name) for name in ('#invertX','#invert','#swapXY'))
    page.tap('#normalAxes')
    assert page.input_value('#axes')=='auto'
    assert not any(page.is_checked(name) for name in ('#invertX','#invert','#swapXY'))
    page.once("dialog",lambda dialog: dialog.accept())
    page.tap("#dropPreset")
    assert page.is_disabled("#loadPreset")
    page.tap("#close")
    for w,h in [(390,844),(320,568),(844,390)]:
        page.set_viewport_size(dict(width=w,height=h))
        page.wait_for_timeout(250)
        print(w,h,page.evaluate("document.body.scrollWidth"),page.evaluate("document.body.scrollHeight"))
        if os.getenv("MAREA_PREVIEW"):
            page.screenshot(path=f"dist/test-{w}.png")
        assert page.evaluate("document.body.scrollWidth<=innerWidth")
    assert not errors,errors
    browser.close()
