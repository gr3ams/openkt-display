// Run the actual panel script with a small DOM stub and replay.cpp output.
const assert = require('node:assert/strict');
const fs = require('node:fs');
const vm = require('node:vm');
const html = fs.readFileSync(__dirname + '/../panel.html', 'utf8');
const replay = JSON.parse(fs.readFileSync(0, 'utf8'));
const elements = {};
for (const [,id] of html.matchAll(/\bid="([^"]+)"/g)) {
  elements[id] = {children:[], append(el){this.children.push(el)}, setAttribute(){}};
}
const document = {
  getElementById: id => elements[id], createElement: () => ({style:{}}),
  addEventListener(){}, hidden:true // drive draw() manually, no network requests
};
const context = {document, setInterval(){}};
vm.runInNewContext(html.split('<script>')[1].split('</script>')[0], context);
const draw = data => context.draw({ssid:'KT-test',ready:1,up:0,heap:0,flash:0,...data});
const value = id => elements[id].textContent;
draw({ok:0,total:0});
assert.equal(value('state'),'Ожидание KT');
elements.test.onclick();
draw({ok:1,good:2,age:10,ms:450,err:0,hex:'41 ...'});
assert.equal(value('speed'),'16,0');
elements.real.onclick();
draw(replay);
assert.equal(value('state'),'Нет телеметрии');
assert.match(value('hint'),/нет 0x41/);
assert.match(value('counts'),/0x00: 1182 · 0x41: 0/);
for (const id of ['speed','period','brake','error','age','more','hex'])
  assert.equal(value(id),'—',id);
draw({...replay,bytes41:1,bad:1});
assert.doesNotMatch(value('hint'),/нет 0x41/);
draw({...replay,good:1,bytes41:1,age:45});
assert.equal(value('state'),'Поиск кадров');
draw({...replay,good:2,bytes41:2,age:1000});
assert.equal(value('state'),'Связь потеряна');
console.log('PASS: idle, demo, capture, rejected candidate, first frame, timeout');
