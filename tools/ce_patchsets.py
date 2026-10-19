"""Consolidate guarded source patches, retaining order and feature provenance."""
import hashlib
import json
from pathlib import Path


def consolidate(patches, project, output):
    from build import parse_patch
    project, output = Path(project), Path(output)
    catalog = json.loads((project/'patches/manifest.json').read_text())
    owners = {}
    for feature, sources in catalog['features'].items():
        for source in sources:
            if source in owners:
                raise ValueError(f'Duplicate patch registration: {source}')
            owners[source] = feature
    packs = {}
    index = []
    for path, meta, lines in patches:
        source = Path(path).resolve().relative_to((project/'patches').resolve()).as_posix()
        if source not in owners:
            raise ValueError(f'Register the new patch in patches/manifest.json: {source}')
        key = (meta['region'], meta['file'])
        body = packs.setdefault(key, [])
        body.append(f'\n# Feature {owners[source]} | source {source} | {meta["name"]}\n')
        for _, raw, address, old, new in lines:
            body.append(f'{"@" if raw else ""}{address:X}: {old.hex(" ")} -> {new.hex(" ")}\n')
        index.append(dict(feature=owners[source], source=source, target=meta['file'],
                          changes=len(lines), sha256=hashlib.sha256(Path(path).read_bytes()).hexdigest(),
                          tested=meta.get('tested', 'unspecified')))
    destination = output/'patches'
    destination.mkdir(parents=True, exist_ok=True)
    result = []
    for (region, filename), body in packs.items():
        path = destination/f'{region}_{filename.replace("/", "_")}.patch'
        path.write_text(f'# name: CE consolidated {filename}\n# region: {region}\n# file: {filename}\n'+''.join(body), encoding='utf-8')
        meta, lines = parse_patch(path)
        result.append((str(path), meta, lines))
    (destination/'index.json').write_text(json.dumps(dict(schema=1, sources=index), indent=2)+'\n')
    print(f'  consolidated {len(patches)} sources into {len(result)} guarded file patches; provenance: {destination / "index.json"}')
    return result
