"""build.py: reproducible Bust a Groove 2 CE build.

What it does, in order:
  1. Reads every patch file in patches/ (files ending in .patch; anything else is ignored).
  2. Copies each file a patch touches from extracted/<REGION>/ into the build folder.
     The originals in extracted/ are NEVER modified.
  3. For each patch line, checks that the ORIGINAL bytes are what the patch expects
     (so a patch can't silently land on the wrong version or the wrong address),
     then writes the new bytes.
  4. Writes a mkpsxiso XML that points patched files at the build copies and every other
     file at the untouched extracted originals.
  5. Runs mkpsxiso to produce a .bin/.cue, then writes a manifest (patches applied, MD5s).

Usage (from the "Bust a Groove 2 CE" folder):
    python tools\\build.py                      # build with all patches in patches\\
    python tools\\build.py --no-patches         # rebuild the untouched disc (sanity check)
    python tools\\build.py --check              # only verify patches, don't build
Options:
    --region USA|JPN       (default USA)
    --out DIR              build folder (default: the project's BAG2_build folder)
    --mkpsxiso PATH        mkpsxiso executable (default: mkpsxiso.exe in the project folder)
    --extra-patches DIR    also apply the .patch files in DIR, after patches\\ (repeatable; experiments)
    --replace NAME=PATH    use PATH instead of extracted/<REGION>/NAME for disc file NAME (repeatable)

Patch file format (patches/<name>.patch):
    # name: short name
    # region: USA
    # file: SLUS_011.59
    # description: what and why (one or more lines)
    # tested: how it was tested (or "untested")
    80035774: 20 00 22 2a -> e0 00 22 2a    ; optional comment
    @0x1234: aa bb -> cc dd                 ; '@' = raw file offset instead of RAM address
For the main executable (a PS-X EXE), plain addresses are RAM addresses; the tool converts them
using the EXE header (file offset = address - load address + 0x800).
"""
import argparse, hashlib, json, os, re, shutil, struct, subprocess, sys, xml.etree.ElementTree as ET

HERE = os.path.dirname(os.path.abspath(__file__))
PROJECT = os.path.dirname(HERE)


class PatchError(Exception):
    pass


def parse_patch(path):
    meta, lines = {}, []
    for n, raw in enumerate(open(path, encoding='utf-8'), 1):
        line = raw.strip()
        if not line:
            continue
        if line.startswith('#'):
            m = re.match(r'#\s*(\w+)\s*:\s*(.*)', line)
            if m:
                key = m.group(1).lower()
                meta[key] = (meta.get(key, '') + ' ' + m.group(2)).strip()
            continue
        body = line.split(';', 1)[0].strip()
        m = re.match(r'(@?)(?:0x)?([0-9A-Fa-f]+)\s*:\s*([0-9A-Fa-f ]+?)\s*->\s*([0-9A-Fa-f ]+)$', body)
        if not m:
            raise PatchError(f"{path}:{n}: can't read line: {raw.rstrip()}")
        raw_off = m.group(1) == '@'
        addr = int(m.group(2), 16)
        old = bytes.fromhex(m.group(3))
        new = bytes.fromhex(m.group(4))
        if len(old) != len(new):
            raise PatchError(f"{path}:{n}: original and new byte counts differ ({len(old)} vs {len(new)})")
        lines.append((n, raw_off, addr, old, new))
    for key in ('name', 'region', 'file'):
        if key not in meta:
            raise PatchError(f"{path}: missing '# {key}:' header")
    return meta, lines


def exe_offset(data, addr):
    if data[:8] != b'PS-X EXE':
        raise PatchError("RAM addresses only work on PS-X EXE files; use '@offset' for other files")
    load = struct.unpack_from('<I', data, 0x18)[0]
    size = struct.unpack_from('<I', data, 0x1C)[0]
    if not load <= addr < load + size:
        raise PatchError(f"address {addr:08X} is outside the executable ({load:08X}-{load + size - 1:08X})")
    return addr - load + 0x800


def apply_patches(patches, region, src_dir, build_dir, replace=None):
    """Returns {disc filename: patched copy path}. replace = {disc filename: source used instead of src_dir}."""
    replace = replace or {}
    copies, touched = {}, {}
    for path, meta, lines in patches:
        if meta['region'].upper() != region:
            print(f"  skip {os.path.basename(path)} (region {meta['region']})")
            continue
        fname = meta['file']
        if fname not in copies:
            src = replace.get(fname, os.path.join(src_dir, fname))
            dst = os.path.join(build_dir, 'files', fname)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copyfile(src, dst)
            copies[fname] = dst
        data = bytearray(open(copies[fname], 'rb').read())
        for n, raw_off, addr, old, new in lines:
            off = addr if raw_off else exe_offset(data, addr)
            here = bytes(data[off:off + len(old)])
            key = (fname, off)
            if here != old:
                prev = touched.get(key)
                why = f" (already changed by {prev})" if prev else ""
                raise PatchError(f"{os.path.basename(path)} line {n}: expected {old.hex(' ')} at "
                                 f"{'offset' if raw_off else 'address'} {addr:X} but found {here.hex(' ')}{why}")
            data[off:off + len(new)] = new
            touched[key] = os.path.basename(path)
        open(copies[fname], 'wb').write(data)
        print(f"  applied {os.path.basename(path)}: {meta['name']} ({len(lines)} change(s))")
    return copies


# NEW CE: the USA image layout for real hardware (opening movie inward, DUMMY.BIN replaced by burned padding
# written after mkpsxiso, identical files sharing one extent, 71:00 data limit) lives in tools/disc_layout.py.
# History: 2026-11-12 dropped DUMMY.BIN for a 900-sector guard; 2026-11-27 replaced that guard (a PS2 could
# not start the movie from an 80-minute CD-R, notes/disc_71min_20261127/HANDOFF.md).


def write_xml(src_xml, region, src_dir, copies, out_xml, slim=False, credit=None):
    tree = ET.parse(src_xml)
    root = tree.getroot()
    for lic in root.iter('license'):
        lic.set('file', os.path.join(src_dir, 'license_data.dat'))
    for dt in root.iter('directory_tree'):
        dt.set('source', src_dir)

    def walk(node, rel):
        for child in node:
            if child.tag == 'file':
                name = child.get('name')
                path = os.path.join(rel, name) if rel else name
                child.set('source', copies.get(path.replace('\\', '/'), os.path.join(src_dir, path)))
            elif child.tag == 'dir':
                walk(child, os.path.join(rel, child.get('name')) if rel else child.get('name'))
    for dt in root.iter('directory_tree'):
        walk(dt, '')
        if slim:
            import disc_layout
            disc_layout.arrange(dt)
    if credit:
        # NEW CE 2026-11-28: developer credit in the PVD identifiers and CREDITS.TXT (tools/ce_credits.py).
        import ce_credits
        ce_credits.credit_xml(root, credit)
    tree.write(out_xml)


def md5(path):
    h = hashlib.md5()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--region', default='USA')
    ap.add_argument('--out', default=os.path.join(PROJECT, 'BAG2_build'))
    ap.add_argument('--mkpsxiso', default=os.path.join(PROJECT, 'mkpsxiso.exe' if os.name == 'nt' else 'mkpsxiso'))
    ap.add_argument('--no-patches', action='store_true')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--extra-patches', action='append', default=[])
    ap.add_argument('--replace', action='append', default=[])
    a = ap.parse_args()
    region = a.region.upper()
    src_dir = os.path.join(PROJECT, 'extracted', region)
    src_xml = os.path.join(PROJECT, 'extracted', f'{region}.xml')

    patches = []
    pdir = os.path.join(PROJECT, 'patches')
    if not a.no_patches and os.path.isdir(pdir):
        for fn in sorted(os.listdir(pdir)):
            if fn.endswith('.patch'):
                p = os.path.join(pdir, fn)
                meta, lines = parse_patch(p)
                patches.append((p, meta, lines))
    for d in a.extra_patches:
        for fn in sorted(os.listdir(d)):
            if fn.endswith('.patch'):
                p = os.path.join(d, fn)
                meta, lines = parse_patch(p)
                patches.append((p, meta, lines))
    replace = {}
    for r in a.replace:
        name, path = r.split('=', 1)
        if not os.path.isfile(path):
            sys.exit(f"--replace: {path} not found")
        replace[name.replace('\\', '/')] = os.path.abspath(path)
    print(f"{len(patches)} patch file(s) found")

    os.makedirs(a.out, exist_ok=True)
    if os.path.isdir(os.path.join(a.out, 'files')):
        shutil.rmtree(os.path.join(a.out, 'files'))
    from ce_patchsets import consolidate
    patches = consolidate(patches, PROJECT, a.out)
    try:
        copies = apply_patches(patches, region, src_dir, a.out, replace)
    except PatchError as e:
        sys.exit(f"PATCH FAILED: {e}")
    if a.check:
        print("all patches verified OK (no disc built)")
        return

    if region == 'USA' and not a.no_patches:
        from build_title_logo import build as add_title_logo
        title_source = copies.get('BUST2.BIN', replace.get('BUST2.BIN', os.path.join(src_dir, 'BUST2.BIN')))
        title_output = os.path.join(a.out, 'files', 'BUST2.BIN')
        os.makedirs(os.path.dirname(title_output), exist_ok=True)
        with open(title_source, 'rb') as stream:
            title_data = add_title_logo(stream.read())
        with open(title_output, 'wb') as stream:
            stream.write(title_data)
        copies['BUST2.BIN'] = title_output
        print('  added Community Edition title artwork (original logo colors preserved)')

    if region == 'USA' and not a.no_patches:
        from build_options_menus import build as add_options_menus
        menu_output = copies['BUST2.BIN']
        with open(menu_output, 'rb') as stream:
            menu_data = add_options_menus(stream.read())
        with open(menu_output, 'wb') as stream:
            stream.write(menu_data)
        print('  added CE submenu code and supplied TIM headings')

    from ce_ghidra import apply_edits
    ghidra_digest = None if a.no_patches else apply_edits(region, copies, a.out)
    if ghidra_digest:
        print('  applied exported Ghidra workspace edits (baseline and bytes verified)')
        from campaign_icons import install_assets as add_campaign_icons
        with open(copies['BUST2.BIN'], 'rb') as stream:
            icon_archive = stream.read()
        with open(copies['SLUS_011.59'], 'rb') as stream:
            icon_exe = stream.read()
        icon_archive, icon_receipt = add_campaign_icons(icon_archive, icon_exe)
        if icon_receipt:
            with open(copies['BUST2.BIN'], 'wb') as stream:
                stream.write(icon_archive)
            with open(os.path.join(a.out, 'CAMPAIGN_ICONS.json'), 'w') as stream:
                json.dump(icon_receipt, stream, indent=2)
            print('  added Hamm campaign icon; existing map icons and connectors preserved')
    if ghidra_digest:
        from hud_hints import install as add_hud_hints
        with open(copies['BUST2.BIN'], 'rb') as stream:
            hint_archive, hint_receipt = add_hud_hints(stream.read())
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(hint_archive)
        with open(os.path.join(a.out, 'HUD_HINTS.json'), 'w') as stream:
            json.dump(hint_receipt, stream, indent=2)
        print('  added action hints in native HUD name lettering')
        # NEW CE 2026-11-26: SHOW STEALER! letters on the combo-word sheet (child 3, same size). Only its Game Flow
        # Extension code (meter_hud.c, CE_GFX_EXTENSION) draws them, so builds without the extension stay unchanged.
        if os.environ.get('BAG2CE_GF_EXTENSION') == '1':
            from show_stealer import install as add_show_stealer
            with open(copies['BUST2.BIN'], 'rb') as stream:
                stealer_archive, stealer_receipt = add_show_stealer(stream.read())
            with open(copies['BUST2.BIN'], 'wb') as stream:
                stream.write(stealer_archive)
            with open(os.path.join(a.out, 'SHOW_STEALER.json'), 'w') as stream:
                json.dump(stealer_receipt, stream, indent=2)
            print('  added SHOW STEALER! lettering to the combo-word sheet')
            # its crowd cheer (SFX 0x19) in the boot-resident common sound bank (entry 1), 2026-11-26
            from show_stealer_cheer import install as add_stealer_cheer
            with open(copies['BUST2.BIN'], 'rb') as stream:
                cheer_archive, cheer_receipt = add_stealer_cheer(stream.read())
            with open(copies['BUST2.BIN'], 'wb') as stream:
                stream.write(cheer_archive)
            stealer_receipt['cheer'] = cheer_receipt
            with open(os.path.join(a.out, 'SHOW_STEALER.json'), 'w') as stream:
                json.dump(stealer_receipt, stream, indent=2)
            print('  added the SHOW STEALER! crowd cheer (SFX 0x19) to the common sound bank')
        # After hud_hints (same pack, same-size sheet edit) and before the relink's compaction.
        from song_title import install as add_song_title
        with open(copies['BUST2.BIN'], 'rb') as stream:
            song_archive, song_receipt = add_song_title(stream.read())
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(song_archive)
        with open(os.path.join(a.out, 'SONG_TITLE.json'), 'w') as stream:
            json.dump(song_receipt, stream, indent=2)
        print('  added song title lettering and the arcade music note to the HUD pack')
        from select_caption import install as add_css_punctuation
        with open(copies['BUST2.BIN'], 'rb') as stream:
            caption_archive = add_css_punctuation(stream.read())
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(caption_archive)
        print('  added matching CSS colon and slash in blank resident font texels')
        from font_parens import install as add_options_parens
        with open(copies['BUST2.BIN'], 'rb') as stream:
            paren_archive = add_options_parens(stream.read())
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(paren_archive)
        print('  added Options-font parentheses in blank resident font texels')
        # Before the relink, so prelink/ holds these assets and files/ stays exactly its relink.
        from hiro_jp import install as restore_hiro_jp
        with open(copies['BUST2.BIN'], 'rb') as stream:
            hiro_archive = restore_hiro_jp(stream.read())
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(hiro_archive)
        print('  restored Hiro JPN model, textures, attack and select icons, and cigarette smoke')
        # Stage overlays must end below the per-frame draw work area (801EA000); Hamm's dead camera copy is cut
        # from the disc copy after the Studio edits, before the relink (tools/stage_overlay_limit.py, 2026-11-23).
        from stage_overlay_limit import install as limit_stage_overlays
        with open(copies['BUST2.BIN'], 'rb') as stream:
            limit_archive = stream.read()
        with open(copies['SLUS_011.59'], 'rb') as stream:
            limit_archive = limit_stage_overlays(limit_archive, stream.read(),
                                                 log=lambda text: print('  stage_overlay_limit:', text))
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(limit_archive)
        # Combat rebalance Phase D (2026-11-21): character effect modules after the overlays' bss, in their load
        # windows; after hiro_jp (Hiro's smoke code is appended first), before the relink (prelink layout).
        sys.path.insert(0, os.path.join(PROJECT, 'tools', 'combat'))
        from fx_modules import install as add_fx_modules
        with open(copies['BUST2.BIN'], 'rb') as stream:
            fx_archive = stream.read()
        with open(copies['SLUS_011.59'], 'rb') as stream:
            fx_archive = add_fx_modules(fx_archive, stream.read(), log=lambda text: print('  fx_modules:', text))
        with open(copies['BUST2.BIN'], 'wb') as stream:
            stream.write(fx_archive)
        print('  added the character effect modules (combat rebalance Phase D)')
    if region == 'USA' and not a.no_patches and 'SLUS_011.59' in copies:
        # NEW CE 2026-11-28: developer credit in the never-loaded PS-X EXE header pad (tools/ce_credits.py).
        # Before the relink, so prelink/, files/ and disc/ all carry it.
        import ce_credits
        ce_credits.sign_executable(copies['SLUS_011.59'])
        print(f'  signed the executable header: developed by {ce_credits.DEVELOPER}')
    relinked = False
    if region == 'USA' and not a.no_patches and {'SLUS_011.59', 'BUST2.BIN'} <= set(copies):
        # Final link step: move the executable's globals to make room for larger tables
        # (notes/native_ids/RELAYOUT.md). Studio keeps the original addresses.
        # The unrelinked files stay in prelink/: the port and integration checks read them in that
        # (Studio) layout; check_port_compatibility verifies files/ is exactly their relink.
        import relayout
        # Game Flow Extension (NEW CE 2026-11-23; default on the combat line, ce_build.py --no-gf-extension turns it
        # off): the timing pool variant that moves meter_hud.c out and the extension itself (its registered Studio
        # component, at Studio addresses; 2026-11-25) go in before the relink, so the relink translates them with
        # the program and the prelink checks see them.
        gf_extension = os.environ.get('BAG2CE_GF_EXTENSION') == '1'
        if gf_extension:
            import game_flow_extension
            game_flow_extension.install_pool(dict(copies))
            game_flow_extension.install(dict(copies))
        prelink = os.path.join(a.out, 'prelink')
        os.makedirs(prelink, exist_ok=True)
        for name in ('SLUS_011.59', 'BUST2.BIN'):
            shutil.copyfile(copies[name], os.path.join(prelink, name))
        # NEW CE (2026-11-27): repack every XA channel by length (tools/xa_regroup.py, lossless, verified per track);
        # the final link below installs the composed track map from its plan.
        import xa_regroup
        regrouped, regroup_plan = xa_regroup.regroup(xa_regroup.inputs_from(replace, src_dir))
        for name, path in regrouped.items():
            replace['XA/' + name] = str(path)
        print(f"  XA regroup: {regroup_plan['sectors_before']:,} -> {regroup_plan['sectors_after']:,} sectors, "
              f"{regroup_plan['used_files']} files, every track verified")
        relayout.apply(dict(copies), dict(copies))
        relinked = True
        # Whole-program decomp (opt-in, docs/DECOMP_PROJECT.md): BAG2CE_DECOMP=select installs the select
        # group built from src/ into the relinked files; the port gate replays the recorded install.
        if os.environ.get('BAG2CE_DECOMP'):
            import bag2_decomp
            bag2_decomp.install(dict(copies), os.environ['BAG2CE_DECOMP'],
                                receipt=os.path.join(a.out, 'DECOMP_INSTALL.json'))
        # ... and the check that the relinked extension equals the same code linked at final addresses.
        if gf_extension:
            game_flow_extension.install_extension(dict(copies), prelink, a.out)
    disc = {}
    if relinked:
        # NEW CE (2026-11-27): the disc gets LZB-compressed BUST2.BIN rows and an executable whose baked RAM directory
        # matches them (tools/archive_dir.py package_disc); files/ stays the uncompressed pair every tool reads.
        import archive_dir
        with open(copies['SLUS_011.59'], 'rb') as stream:
            exe_bytes = stream.read()
        with open(copies['BUST2.BIN'], 'rb') as stream:
            bin_bytes = stream.read()
        disc_exe, disc_bin, disc_report = archive_dir.package_disc(exe_bytes, bin_bytes)
        os.makedirs(os.path.join(a.out, 'disc'), exist_ok=True)
        for name, body in (('SLUS_011.59', disc_exe), ('BUST2.BIN', disc_bin)):
            disc[name] = os.path.join(a.out, 'disc', name)
            with open(disc[name], 'wb') as stream:
                stream.write(body)
        with open(os.path.join(a.out, 'disc', 'PACKAGE.json'), 'w') as stream:
            json.dump(disc_report, stream, indent=2)
        print(f"  BUST2.BIN compressed for the disc: {disc_report['sectors_before']:,} -> "
              f"{disc_report['sectors_after']:,} sectors, {disc_report['compressed_rows']} rows")
    out_xml = os.path.join(a.out, f'BAG2CE_{region}.xml')
    credit = None
    if region == 'USA' and not a.no_patches:
        import ce_credits
        credit = ce_credits.write_credit_file(os.path.join(a.out, 'disc'))
    write_xml(src_xml, region, src_dir, {**replace, **copies, **disc}, out_xml, slim=region == 'USA' and not a.no_patches,
              credit=credit)
    out_bin = os.path.join(a.out, f'BAG2CE_{region}.bin')
    out_cue = os.path.join(a.out, f'BAG2CE_{region}.cue')
    if not os.path.exists(a.mkpsxiso):
        sys.exit(f"mkpsxiso not found at {a.mkpsxiso} (use --mkpsxiso PATH)")
    r = subprocess.run([a.mkpsxiso, '-y', '-q', '-o', out_bin, '-c', out_cue, out_xml])
    if r.returncode != 0:
        sys.exit("mkpsxiso failed")
    if region == 'USA' and not a.no_patches:
        import disc_layout
        disc_layout.finish(out_bin, out_cue, a.out)
        import ce_credits
        exe_paths = [p for p in (copies.get('SLUS_011.59'), disc.get('SLUS_011.59')) if p]
        with open(os.path.join(a.out, 'CREDITS.json'), 'w') as stream:
            json.dump(ce_credits.verify_image(out_bin, exe_paths), stream, indent=2)
        print(f'  developer credit verified in the PVD, {ce_credits.CREDIT_FILE} and the executable header')

    with open(os.path.join(a.out, 'MANIFEST.txt'), 'w', encoding='utf-8') as m:
        m.write(f"Bust a Groove 2 CE build ({region})\n\n")
        m.write(f"disc image: {os.path.basename(out_bin)}  md5 {md5(out_bin)}\n\n")
        m.write("patches applied:\n")
        if ghidra_digest:
            m.write(f'  - Ghidra workspace edits [patches/ghidra/edits.json] sha256 {ghidra_digest}\n')
            m.write('  - Hiro JPN model, textures, attack and select icons, cigarette smoke [tools/hiro_jp.py]\n')
            m.write('  - character effect modules in the overlay load windows [tools/combat/fx_modules.py]\n')
            m.write('  - Song title lettering and arcade music note in the HUD pack [tools/song_title.py]\n')
        if region == 'USA' and not a.no_patches:
            m.write('  - Community Edition title artwork [tools/build_title_logo.py]\n')
            m.write('  - developer credit (ZippyVirus): PVD identifiers, CREDITS.TXT, executable header [tools/ce_credits.py]\n')
        if relinked:
            m.write('  - global-data relink: executable BSS moved for native tables [tools/relayout.py]\n')
            m.write('  - CE submenu transitions and headings [tools/build_options_menus.py]\n')
        for p, meta, lines in patches:
            if meta['region'].upper() == region:
                m.write(f"  - {meta['name']} [{os.path.basename(p)}] tested: {meta.get('tested', 'unspecified')}\n")
        for name, path in replace.items():
            m.write(f"  - replaced {name} with {path}\n")
        m.write("\npatched files:\n")
        for name, path in copies.items():
            m.write(f"  {name}  md5 {md5(path)}\n")
    print(f"built {out_bin}")
    print(f"manifest: {os.path.join(a.out, 'MANIFEST.txt')}")


if __name__ == '__main__':
    main()
