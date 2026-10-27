const assert=require('node:assert/strict');
const fs=require('node:fs');
const path=require('node:path');
const core=require('./move_studio_core.js');
const catalog=JSON.parse(fs.readFileSync(path.join(__dirname,'../../BAG2_build/generated/typeface/bag2_move_catalog.json'),'utf8'));
let rows=0,copies=0;
for(const c of catalog.characters)for(const [mode,list] of Object.entries(c.modes))for(const r of list){
 rows++;for(const v of r.variants){copies++;assert.equal(core.problem(mode,v.inputs),'');assert.equal(core.encode(v.inputs),v.source.expected_sequence_hex);}
}
assert.equal(rows,4161);assert.equal(copies,16206);
// Known command proves first/last order rather than merely echoing the encoder.
assert.equal(core.encode(['up','right','cross']),'4000002000100000');
assert.equal(core.problem('easy',['circle']),'This mode does not support those inputs.');
assert.ok(core.problem('normal',['triangle']));assert.ok(core.problem('mix',['up']));
assert.ok(core.problem('mix',Array(8).fill('circle')));
const changes={'0/normal/1':['up','cross'],'18/mix/80':['left','triangle'],'2/easy/50':['right','left']};
const doc=core.makeExport(catalog,changes);
assert.deepEqual(core.readExport(catalog,JSON.parse(JSON.stringify(doc))),changes);
assert.equal(doc.changes.find(e=>e.character==='Frida').targets.length,2);
assert.equal(doc.changes.find(e=>e.character==='Heat').targets.length,4);
assert.equal(doc.changes.find(e=>e.character==='Heat').encoded_after_hex,'400000100000');
const full=core.makeExport(catalog,changes,true);
assert.equal(full.characters.length,19);
assert.deepEqual(full.characters[0].modes.normal[0].inputs,['up','cross']);
assert.deepEqual(full.characters[0].modes.normal[0].original_inputs,['circle']);
assert.equal(catalog.characters[0].modes.normal[0].variants[0].source.expected_sequence_hex,'20000000');
for(const mutate of [d=>d.catalog_id='wrong',d=>d.changes.push(d.changes[0]),d=>d.changes[0].before=['up'],d=>d.changes[0].after=['invalid'],d=>d.changes[0].encoded_after_hex='0000',d=>d.changes[0].move_id=99]){
 const bad=JSON.parse(JSON.stringify(doc));mutate(bad);assert.throws(()=>core.readExport(catalog,bad));
}
const invalid=core.makeExport(catalog,{'0/normal/1':['up']});
assert.equal(core.issues(catalog,{'0/normal/1':['up']}).length,1);
assert.throws(()=>core.readExport(catalog,invalid));
assert.deepEqual(core.readExport(catalog,invalid,true),{'0/normal/1':['up']});
console.log(`PASS: ${rows} logical moves and ${copies} binary copies; mode validation, changed/full exports, reimport, rejection and immutable baselines.`);
