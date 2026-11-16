"""Classify checker warnings against the original source, without suppressing them."""
import collections,json,sys,xml.etree.ElementTree as ET
from pathlib import Path
import bag2gltf as G
project=Path(sys.argv[1]);root=Path(sys.argv[2]);evidence=root/'evidence/models_resource_checker'
report=json.loads((evidence/'results.json').read_text());manifest=json.loads((root/'export_manifest.json').read_text())
models={(r['folder'],r['file']):r for r in manifest['models']};archives={}
for region in ['USA','JPN']:
    rows=[];G.inv.walk((project/'extracted'/region/'BUST2.BIN').read_bytes(),'',rows)
    archives[region]={p:b for p,k,s,b in rows}
ns={'c':'http://www.collada.org/2005/11/COLLADASchema'};review=[];by_package=collections.defaultdict(list)
for result in report['files']:
    if result.get('review_only'):
        assert not result['errors']and not result['warnings']
        review.append({'file':str(Path(result['file']).relative_to(root)),'errors':0,'warnings':0,'classification':'clean_review_only','basis':'Captured VRAM alternative excluded from submission ZIP; texture dimensions/UV normalization differ from source TIM.'});continue
    file=Path(result['file']);folder=file.parent.relative_to(root/'models').as_posix();stem=file.stem
    entry={'file':str(file.relative_to(root)),'errors':result['errors'],'warnings':result['warnings'],'classification':'clean' if not result['errors']and not result['warnings']else'unresolved'}
    if result['warnings']:
        assert not result['errors'] and all(m['level']==0 or m['message'].startswith('No textures found.')for m in result['messages'])
        tree=ET.parse(file);assert not tree.findall('.//c:library_images/c:image',ns)and not tree.findall('.//c:effect//c:texture',ns)
        secondary=stem.endswith('_secondary');key=stem[:-10]if secondary else stem
        rec=models[folder,key];nodes,order,end=G.M.parse_model(archives[rec['region']][rec['source_model']])
        if secondary:
            assert any(n['type']==4 for n in nodes)
            basis='Separate type-4 secondary geometry uses stored flat colours, without texture records.'
        else:
            prims=[k for n in nodes if n['type']==1 for k in n['mesh']['prims']]
            assert prims and all(not G.PT[k]['textured']for k in prims)
            basis='Every original type-1 primitive list in this prop is untextured; colour is carried by vertices.'
        entry.update({'classification':'expected_untextured_geometry','source_region':rec['region'],'source_model':rec['source_model'],'basis':basis})
    review.append(entry);by_package[folder].append(entry)
assert not any(x['errors']or x['classification']=='unresolved'for x in review)
for folder,items in by_package.items():
    dst=root/'submissions'/folder;meta=json.loads((dst/'submission.json').read_text())
    summary={'checker_version':report['checker_version'],'files_checked':len(items),'errors':sum(x['errors']for x in items),'warnings':sum(x['warnings']for x in items),'warnings_reviewed_as_expected':sum(x['classification']=='expected_untextured_geometry'for x in items),'report':'evidence/models_resource_checker/results.json','method':'Supplied unmodified checker executed locally in a DOM runtime'}
    meta['model_checker']=summary
    meta['review_blockers']=[b for b in meta.get('review_blockers',[])if b!='Online Model Checker and Preview Model Tester not run']
    if 'Preview Model Tester not run'not in meta['review_blockers']:meta['review_blockers'].append('Preview Model Tester not run')
    if summary['warnings']:
        note=' Includes original untextured vertex-coloured props/secondary geometry; the checker reports expected "No textures found" warnings for those DAE files.'
        if note not in meta['notes']:meta['notes']+=note
    (dst/'submission.json').write_text(json.dumps(meta,indent=2));(dst/'model_checker_results.json').write_text(json.dumps({'summary':summary,'files':items},indent=2))
(evidence/'warning_review.json').write_text(json.dumps({'files':review,'unresolved_errors':0,'unresolved_warnings':0,'expected_warning_files':sum(x['classification']=='expected_untextured_geometry'for x in review)},indent=2))
(evidence/'source_verification.json').write_text(json.dumps({'supplied_file':'E:/Users/NinSe/Downloads/checker.html','published_download':'https://models.spriters-resource.com/downloads/checker.html','published_version':'2026.11.07','supplied_version':report['checker_version'],'version_label_correction':'Previous handoff/metadata incorrectly said 2026.01.27. The archived checker bytes have always been SHA256 c5b3ee2757919feb267d4321b073e8abecd2fcb6ed44251986106f3e8caa45a5 and identify themselves as 2026.11.07. The checking code/input results were unaffected.','byte_comparison_with_live_download':'Not established: direct download returned HTTP 403 during initial run. Current official page and downloaded-page web reading both identify version 2026.11.07. Supplied bytes are archived and SHA256-pinned.'},indent=2))
print(json.dumps(report['summary']));print('All warnings verified as expected untextured source geometry; no findings hidden or checker rules changed.')
