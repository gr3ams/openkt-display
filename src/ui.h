static const char PAGE[] PROGMEM=R"KTHTML(<!doctype html><html lang="ru"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#101416"><title>KT Display</title>
<style>
*{box-sizing:border-box}body{margin:0;background:#101416;color:#f5f7f5;font:15px/1.45 system-ui,sans-serif;--g:#c4ff63;--m:#a0aeb6;--p:#1a2024;--l:#303a3e;color-scheme:dark;font-variant-numeric:tabular-nums}
main{width:min(100%,550px);margin:auto;padding:20px 16px 54px}
header,.row,.pair,nav{display:flex;align-items:center;justify-content:space-between;gap:8px}header{margin-bottom:20px;font-size:19px;letter-spacing:-.7px}b strong{font-weight:500;color:var(--m)}header svg{vertical-align:-3px;margin-right:6px}
small,.mono,code{font:12px/1.5 ui-monospace,Menlo,monospace;letter-spacing:.1px}small,.sub,p{color:var(--m)}p{font-size:13px;margin:9px 0 0}nav{background:#080b0c;padding:4px;border-radius:13px}
button,a,input{font:inherit;border:0;border-radius:10px;padding:12px;cursor:pointer;background:var(--l);color:inherit;text-decoration:none;text-align:center}button,a{font-weight:650;font-size:14px;min-height:44px}
nav button{flex:1;background:transparent;color:var(--m)}[aria-pressed=true],a{background:var(--g);color:#132000}
#state{font-size:13px;font-weight:650;color:var(--g);display:flex;align-items:center;gap:8px}
#state:before{content:'';width:8px;height:8px;border-radius:100%;background:currentColor}#state.wait{color:#ffd697}
section,details{background:var(--p);border:1px solid #293236;border-radius:18px;margin-top:12px;padding:16px}
#hero{background:linear-gradient(145deg,#222c2d,#161c20 78%);overflow:hidden}
#meter{display:flex;align-items:baseline;justify-content:center;gap:12px;margin:16px 0 5px}
#speed{font-size:clamp(72px,23vw,108px);letter-spacing:-.065em;font-weight:700;line-height:1.04}
#ticks{display:flex;gap:3px;margin-top:18px}i{height:16px;background:#3a4548;flex:1;transform:skewX(-11deg);border-radius:1px}i:nth-child(8n+1),i:last-child{height:23px}
.scale{color:var(--m);margin:5px 0 15px}
.stats{border-top:1px solid var(--l);display:grid;grid-template-columns:repeat(3,1fr);gap:10px;padding-top:14px}
.stats span{font-size:12px;color:var(--m);display:block}.stats b{font-size:20px;font-weight:600;display:block;margin-top:4px}#hint{min-height:38px}
summary{font-weight:650;cursor:pointer}summary small{float:right}code{display:block;color:#c4e7fd;white-space:normal;overflow-wrap:anywhere;letter-spacing:0;font-size:13px;margin:5px 0 14px;min-height:20px}
footer{padding-top:16px;color:#99a5ad}a{display:block}input{width:112px;background:#0d1215;font-size:16px}label{font-size:14px}
#actions>*{flex:1}#actions{margin-top:12px}#more{line-height:1.8}
#lab{color:#d8e6e9;border:1px solid #40565e;background:transparent}
[hidden]{display:none!important}@media(max-width:365px){main{padding:14px 10px}section,details{padding:13px}.stats b{font-size:17px}small{font-size:11px}}
</style>
<main>
<header><b><svg width="26" height="19" viewBox="0 0 26 19" fill="#c4ff63"><path d="M0 19L8 0h6L6 19zm10 0L18 0h8l-9 9 2 10z"/></svg>KT <strong>Display</strong></b><small id="id">ESP32 / 0.1.1-dev</small></header>
<nav><button id="real" aria-pressed="true">Приём UART</button><button id="test" aria-pressed="false">Демо</button></nav>
<section id="hero">
<div class="row"><div id="state" class="wait" role="status">Подключение</div><small id="age">—</small></div>
<div id="meter"><div id="speed">—</div><span class="sub">км/ч</span></div>
<div id="ticks"></div><div class="row scale mono"><span>0</span><span>10</span><span>20</span><span>30</span><span>40</span></div>
<div class="stats"><div><span>Период</span><b id="period">—</b></div><div><span>Тормоз</span><b id="brake">—</b></div><div><span>Код B5</span><b id="error">—</b></div></div>
<p id="hint">Ожидание данных платы.</p>
<div id="actions" class="pair" hidden><button id="freeze">Тест обрыва</button></div>
</section>
<section>
<div class="row"><b id="source">UART2 · RX16</b><small>9600 8N1 · TX OFF</small></div>
<div class="stats" style="border:0;margin-bottom:12px"><div><span>Байт</span><b id="total">—</b></div><div><span>Принято</span><b id="good">—</b></div><div><span>Сбой XOR</span><b id="bad">—</b></div></div>
<div class="row"><small>Последний кадр</small><small id="check"></small></div>
<code id="hex">—</code>
<div id="log"><p class="mono" id="counts"></p><small>Последние 24 байта RX</small><code id="raw">—</code><a href="/rx.csv" download="KT-RX.csv">Скачать журнал RX · CSV</a></div>
<div id="lab" hidden style="padding:10px;border-radius:9px">Тестовые кадры в журнал RX не попадают.</div>
</section>
<details><summary>Калибровка скорости</summary>
<p>Укажи путь трайка за один период сигнала с учётом цепной передачи. До калибровки скорость скрыта. Демо использует 2000 мм.</p><br>
<div class="row"><label for="roll">мм за период</label><input id="roll" inputmode="numeric" type="number" min="1" max="20000" step="1" placeholder="—"><button id="save">ОК</button></div>
<p id="saved">Значение хранится в браузере.</p></details>
<details><summary>Диагностика <small id="heap"></small></summary><p class="mono" id="more"></p><p>Сбой XOR учитывается только для полных кандидатов. Ноль сбоев не подтверждает связь. Обрывы считаются при паузе свыше 40 мс внутри кандидата. Поля B1 и B8 показаны без пересчёта в вольты и ватты. Тайм-аут в 1 с скрывает показания. Управление приводом отсутствует.</p></details>
<footer class="row mono"><span>KT / 0.1.1-dev</span><span id="up">ESP32 WROOM</span></footer>
</main>
<script>
const $=id=>document.getElementById(id),put=(k,v)=>$(k).textContent=v,empty='—';
for(let n=0;n<33;n++)$('ticks').append(document.createElement('i'));
let sim=false, paused=false, seq=0, last=0, busy=false, circ=0, key='', known=false;
function clearValues(){
 for(const i of ['speed','period','brake','error','age','more'])put(i,empty);
 for(const i of $('ticks').children)i.style.background='';
}
function lost(msg,note){
 clearValues();put('state',msg);$('state').className='wait';put('hint',note)
}
function select(mode){
 sim=mode;paused=false;seq++;last=0;put('freeze','Тест обрыва');
 $('test').setAttribute('aria-pressed',String(sim));$('real').setAttribute('aria-pressed',String(!sim));
 $('actions').hidden=$('lab').hidden=!sim;$('log').hidden=sim;
 put('source',sim?'Симулятор':'UART2 · RX16');
 for(const k of ['counts','hex','raw','total','good','bad','check','up','heap'])put(k,empty);
 lost('Подключение','Ожидание данных платы.');poll()
}
$('real').onclick=()=>select(false);$('test').onclick=()=>select(true);
$('freeze').onclick=()=>{paused=!paused;seq++;put('freeze',paused?'Возобновить':'Тест обрыва');if(!paused)poll()};
$('save').onclick=()=>{
 const n=Number($('roll').value);
 if(!known||!Number.isInteger(n)||n<0||n>20000){put('saved','Нужна связь с платой и целое число от 1 до 20 000 мм.');return}
 circ=n;
 try{localStorage.setItem(key,String(n));put('saved',n?'Сохранено в этом браузере.':'Калибровка сброшена.')}catch{put('saved','Действует до закрытия страницы.')}
};
function draw(d){
 if(!known||key!==d.ssid){
  key=d.ssid;known=true;circ=0;try{circ=Number(localStorage.getItem(key))||0}catch{}
  $('roll').value=circ||''
 }
 put('id',d.ssid);put('up',Math.floor(d.up/1000)+' с · '+d.flash/1048576+' МБ');
 put('heap',Math.round(d.heap/1024)+' КБ свободно');
 for(const k of ['total','good','bad','hex','raw'])put(k,d[k]|| (typeof d[k]==='number'?0:empty));
 put('counts',!sim&&d.zeros!=null&&d.bytes41!=null?
  'С запуска · 0x00: '+d.zeros+' · 0x41: '+d.bytes41+' · Обрывы: '+d.cut:'');
 put('check',d.good?(d.sum?'XOR без B0':'XOR с B0'):'');
 if(!d.ok){
  if(!sim&&!d.ready)return lost('Ошибка UART','Перезапусти плату и проверь вывод через USB.')
  if(d.good&&d.age>=1000)return lost('Связь потеряна','Больше секунды без корректного кадра. Внизу остался последний принятый пакет.')
  if(!sim&&d.total&&!d.good)return lost('Нет телеметрии',d.bytes41===0?
   'Байты поступили, но среди них нет 0x41. Декодер не нашёл начала кадра.':
   'Ни один кадр не прошёл проверку. Сохрани журнал RX для анализа.')
  return lost(d.total?'Поиск кадров':'Ожидание KT',d.total?'Ждём два кадра одного формата. Сырые байты доступны в CSV.':'Без дисплея KT может молчать. Для проверки панели нажми «Демо».')
 }
 put('state',sim?'ДЕМО · симуляция':'Приём KT');$('state').className='';
 put('age',d.age+' мс');put('period',d.ms+' мс');put('brake',d.brake?'Да':'Нет');
 put('error','0x'+d.err.toString(16).padStart(2,'0').toUpperCase());
 const c=sim?2000:circ, v=d.ms?3.6*c/d.ms:0;
 put('speed',c&&(d.ms||sim)?(v>999?'>999':v.toFixed(1).replace('.',',')):empty);
 Array.from($('ticks').children).forEach((el,i)=>el.style.background=v>0&&i*1.25<=v?'var(--g)':'');
 put('hint',sim?'Тестовые данные. Путь за период 2000 мм. На контроллер ничего не передаётся.':!c?'Для расчёта скорости задай путь за период в разделе калибровки.':!d.ms?'Нулевой период. Скорость неизвестна.':'Расчёт по периоду сигнала и калибровке '+c+' мм.');
 put('more','B1 = '+d.bars+' · B8 = '+d.power+' · Обрывы пакетов = '+d.cut)
}
async function poll(){
 if(busy||paused||document.hidden)return;
 busy=true;const s=seq,a=new AbortController(),timer=setTimeout(()=>a.abort(),1200);
 try{
 const r=await fetch('/data?demo='+Number(sim),{cache:'no-store',signal:a.signal});
 if(!r.ok)throw Error();const d=await r.json();
 if(s===seq&&!!d.sim===sim){draw(d);last=Date.now()-Math.min(1000,d.ok?d.age:0)}
 }catch{if(s===seq)lost('Плата недоступна','Проверь Wi-Fi и открой 192.168.4.1.')}finally{clearTimeout(timer);busy=false}
}
setInterval(()=>{if(last&&Date.now()-last>=1000){lost(paused?'ДЕМО · обрыв':'Нет свежих данных',paused?'Показания скрыты. Нажми «Возобновить».':'Проверь подключение к точке доступа.');last=0}},100);
document.addEventListener('visibilitychange',()=>{seq++;if(document.hidden)clearValues();else poll()});
setInterval(poll,300);select(false);
</script></html>
)KTHTML";
