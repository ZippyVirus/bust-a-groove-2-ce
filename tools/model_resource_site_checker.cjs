// Execute the supplied Models Resource checker unchanged in a local DOM runtime.
const fs=require('fs'),path=require('path'),crypto=require('crypto');
const {JSDOM}=require('C:/workspace/bag2-model-validator/node_modules/jsdom');
const root=path.resolve(process.argv[2]),checker=path.resolve(process.argv[3]);
const hash=x=>crypto.createHash('sha256').update(x).digest('hex');
const html=fs.readFileSync(checker,'utf8');
const checkerVersion=(html.match(/Version:\s*([0-9.]+)/)||[])[1]||'unknown';
const dom=new JSDOM(html,{runScripts:'outside-only',url:'https://local-model-checker.invalid/'});
const scripts=[...dom.window.document.querySelectorAll('script')].filter(x=>!x.src);
for(const s of scripts)dom.window.eval(s.textContent);
if(typeof dom.window.analyzeDae!=='function')throw Error('Checker failed to initialize');
const inputs=JSON.parse(fs.readFileSync(path.join(root,'evidence/site_checker_inputs.json')));
const results=[];
for(const input of inputs){
 const data=fs.readFileSync(input.file);
 if(hash(data)!==input.sha256)throw Error('File changed since ZIP comparison: '+input.file);
 const w=dom.window,key='0_'+path.basename(input.file);
 w.allfiles={};w.allfiles[key]={name:path.basename(input.file),format:'dae',data:data.toString('utf8')};
 for(const flag of ['jpgWarned','tgaWarned','pathWarned','noTexWarned','uvWarned','extraPointsWarned','rigAxisWarned'])w[flag]=0;
 const rendered=w.analyzeModel(key),fragment=JSDOM.fragment(rendered);
 const messages=[...fragment.querySelectorAll('li')].map(x=>({level:Number(x.className.replace('level','')),message:x.textContent,html:x.innerHTML}));
 const errors=messages.filter(x=>x.level===2).length,warnings=messages.filter(x=>x.level===1).length;
 results.push({...input,errors,warnings,messages});
 if(errors)process.stdout.write('ERROR '+input.member+' '+JSON.stringify(messages)+'\n');
 if(results.length%25===0)process.stdout.write('Checked '+results.length+' files\n');
}
const report={checker_file:checker,checker_sha256:hash(fs.readFileSync(checker)),checking_script_sha256:hash(scripts[0].textContent),method:'Unmodified downloaded checker scripts executed in JSDOM; same analyzeModel/analyzeDae functions, fresh warning flags per file; each input hash verified against its actual asset ZIP member. External tracking script not executed.',files:results,summary:{files:results.length,clean:results.filter(x=>!x.errors&&!x.warnings).length,with_errors:results.filter(x=>x.errors).length,with_warnings:results.filter(x=>x.warnings).length,errors:results.reduce((n,x)=>n+x.errors,0),warnings:results.reduce((n,x)=>n+x.warnings,0)}};
report.checker_version=checkerVersion;report.packaged_files=inputs.filter(x=>!x.review_only).length;report.review_only_files=inputs.filter(x=>x.review_only).length;
report.method='Unmodified supplied checker scripts executed in JSDOM; same analyzeModel/analyzeDae functions, fresh warning flags per file; packaged inputs SHA256-verified against actual ZIP members, review-only inputs labelled separately. External tracking script not executed.';
const out=path.join(root,'evidence/models_resource_checker');fs.mkdirSync(out,{recursive:true});
fs.writeFileSync(path.join(out,'results.json'),JSON.stringify(report,null,2));
fs.writeFileSync(path.join(out,'report.html'),'<!doctype html><meta charset="utf-8"><title>Models Resource Checker Results</title><style>body{font:15px system-ui;margin:30px}.level0{background:#dfd}.level1{background:#fec}.level2{background:#fdd}li{padding:8px}article{margin:24px 0}</style><h1>Models Resource Checker Results</h1><pre>'+JSON.stringify(report.summary,null,2)+'</pre><p>Unmodified supplied checker, local DOM execution; no files uploaded.</p>'+results.map(r=>'<article><h2>'+r.member+'</h2><p>'+r.zip+'</p><ul>'+r.messages.map(m=>'<li class="level'+m.level+'">'+m.html+'</li>').join('')+'</ul></article>').join(''));
fs.copyFileSync(checker,path.join(out,'checker_used.html'));
console.log(JSON.stringify(report.summary));dom.window.close();
