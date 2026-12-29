"""Host-only UI test. Requires Playwright and Chromium."""
from playwright.sync_api import sync_playwright
from pathlib import Path
import shutil
page=(Path(__file__).resolve().parents[1]/'panel.html').read_text(encoding='utf8')
with sync_playwright() as pw:
 b=pw.chromium.launch(executable_path=shutil.which('chrome-headless-shell'),args=['--no-sandbox'])
 p=b.new_page(viewport={'width':390,'height':844})
 errors=[]
 p.on('pageerror',lambda e: errors.append(str(e)))
 def fake(r):
  if '/data?' in r.request.url:
   s=int('demo=1' in r.request.url)
   r.fulfill(json=dict(sim=s,ready=1,ok=s,age=12,ms=450,brake=0,err=0,total=s*1152,good=s*96,bad=0,cut=0,heap=175000,up=9000,flash=4194304,ssid="KT-Display-B071",power=12,bars=16,hex='41 10 00 01 C2 00 CE 00 0C 11 00 00' if s else '',raw='',sum=65))
  else:r.fulfill(body=page,content_type='text/html')
 p.route('http://kt.test/**',fake)
 p.goto('http://kt.test/')
 p.wait_for_selector('text=Ожидание KT',timeout=3000)
 p.screenshot(path='/tmp/ktwaiting.png')
 p.click('#test')
 p.wait_for_selector('text=ДЕМО · симуляция',timeout=3000)
 assert p.inner_text('#speed')=='16,0'
 p.screenshot(path='/tmp/ktdemo.png')
 p.click('#freeze')
 p.wait_for_selector('text=ДЕМО · обрыв',timeout=2500)
 assert p.inner_text('#speed')=='—'
 p.click('#freeze')
 p.wait_for_selector('text=ДЕМО · симуляция',timeout=2500)
 p.click('#real')
 p.wait_for_selector('text=Ожидание KT',timeout=2500)
 assert p.inner_text('#hex')=='—'
 p.locator('summary').first.click()
 p.locator('#roll').fill('1234');p.click('#save')
 p.set_viewport_size(dict(width=320,height=700))
 assert p.evaluate('document.documentElement.scrollWidth')==320
 p.reload()
 p.wait_for_function('document.querySelector("#roll").value=="1234"',timeout=2500)
 assert not errors,errors
 print('PASS: idle, demo, stale, recovery, isolation, 320px width and persisted calibration')
 b.close()
