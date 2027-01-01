// WebAssembly is exercised by its upstream JS platform runner. Expectations
// come from the native BenLang test driver, not a second selection algorithm.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import {loadPure} from '../browser/pure.mjs';
const policy=await loadPure(new Uint8Array(fs.readFileSync(process.argv[2])));
const cases=JSON.parse(fs.readFileSync(process.argv[3],'utf8'));
for(const [index,item]of cases.entries()){
  assert.deepEqual(JSON.parse(policy.selection(item.state,item.command,item.count,item.visible)),JSON.parse(item.expected),`native/WASM selection case ${index}`);
}
for(const [rows,visible,marked,expected] of [
  ['0,1',[3,1],[3,1],'all'],
  ['1,1,-2,99',[3,1],[3],'none'],
  ['0,1',[3,1],[1],'mixed'],
  ['',[],[],'none'],
]){
  assert.equal(policy.membership(rows,visible,marked),expected);
}
const afterMatrix=policy.memoryBytes();
for(let iteration=0;iteration<5000;iteration++){
  const item=cases[iteration%cases.length];
  assert.deepEqual(JSON.parse(policy.selection(item.state,item.command,item.count,item.visible)),JSON.parse(item.expected),`repeated selection ${iteration}`);
}
assert.equal(policy.memoryBytes(),afterMatrix,'repeated pure calls must release their allocation arena');
console.log(`PASS ${cases.length} native/WASM selection cases and 5000 repeated calls; ${afterMatrix} bytes retained WASM memory`);
