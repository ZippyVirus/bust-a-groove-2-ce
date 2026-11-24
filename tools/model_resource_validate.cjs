const fs=require('fs'),path=require('path');
const validator=require('C:/workspace/bag2-model-validator/node_modules/gltf-validator');
const root=path.resolve(process.argv[2]);
function walk(d){return fs.readdirSync(d,{withFileTypes:true}).flatMap(x=>x.isDirectory()?walk(path.join(d,x.name)):[path.join(d,x.name)]);}
(async()=>{
 const review=path.join(root,'evidence/ending_runtime/render_alternative');
 const files=[...walk(path.join(root,'models')).filter(x=>x.endsWith('.gltf')),...walk(path.join(root,'submissions')).filter(x=>x.endsWith('.glb')),...(fs.existsSync(review)?walk(review).filter(x=>x.endsWith('.gltf')):[])];const results=[];
 for(const f of files){
  const report=await validator.validateBytes(new Uint8Array(fs.readFileSync(f)),{uri:path.basename(f),maxIssues:1000,externalResourceFunction:async uri=>new Uint8Array(fs.readFileSync(path.resolve(path.dirname(f),decodeURIComponent(uri))))});
  const codes={};for(const m of report.issues.messages)codes[m.code]=(codes[m.code]||0)+1;
  results.push({file:path.relative(root,f),errors:report.issues.numErrors,warnings:report.issues.numWarnings,codes,messages:report.issues.messages.slice(0,15)});
 }
 fs.writeFileSync(path.join(root,'evidence/khronos_validation.json'),JSON.stringify({version:validator.version(),files:results},null,2));
 const codes={};for(const r of results)for(const[k,n]of Object.entries(r.codes))codes[k]=(codes[k]||0)+n;
 console.log(JSON.stringify({files:results.length,errors:results.reduce((n,r)=>n+r.errors,0),warnings:results.reduce((n,r)=>n+r.warnings,0),codes}));
})().catch(e=>{console.error(e);process.exit(1)});
