"""Shared CE build workflow: build a candidate, test it, then publish that image.

Disc output is confined to the project's BAG2_build folder and its reusable
candidate directory. Publishing moves the previous published build into
BAG2_build/archive/ so earlier versions are kept. Memory cards are persistent
and are never replaced by either command.
"""
import argparse
from datetime import datetime, timezone
import hashlib
import json
import os
from pathlib import Path
import shutil
import re
import time
import subprocess
import sys

PROJECT = Path(__file__).resolve().parents[1]
ROOT = PROJECT / 'BAG2_build'
CANDIDATE = ROOT / 'candidate'
ARCHIVE = ROOT / 'archive'
FILES = ('BAG2CE_USA.bin', 'BAG2CE_USA.cue', 'BAG2CE_USA.xml', 'MANIFEST.txt')
from ce_profiles import normalize_experiments

# Opt-in profiles: name -> ([generators], [extra patch folders], [(disc file, replacement)]).
EXPERIMENTS = {
    'frida_song': (['tools/build_frida_song.py'], ['patches/experimental/frida_song'],
                   [('XA/BUST2_01.XA', 'BAG2_build/generated/frida_song/BUST2_01.XA')]),
    # Established CE additions, including the Frida and Hamm ports.
    'community': (['tools/build_frida_slot.py', 'tools/frida_select_plan.py',
               'tools/build_frida_select_art.py', 'tools/select_icons.py',
               'tools/build_frida_model.py', 'tools/build_frida_cpu.py',
               'tools/build_frida_stage.py', 'tools/build_frida_xa.py', 'tools/build_hamm.py',
               'tools/build_pinky.py', 'tools/build_gaso.py', 'tools/build_heat1.py',
               'tools/build_strike1.py', 'tools/build_bdog.py', 'tools/build_kelly1.py',
               'tools/build_shorty1.py', 'tools/build_hiro1.py', 'tools/build_kittyn1.py',
               'tools/build_capoeira1.py', 'tools/build_robo1.py', 'tools/build_columbo1.py',
               # Last: English ending subtitles edit the regenerated archive in place (guarded, same-size).
               'tools/ending_subtitles.py',
               # Port songs in extended ending files, on the retail ending files (Shorty (BAG1), 2026-11-09).
               'tools/xa_extend.py'],
              ['patches/experimental/frida', 'patches/experimental/frida_select', 'patches/experimental/frida_cpu',
               'patches/experimental/frida_stage'],
              [('BUST2.BIN', 'BAG2_build/generated/frida_model/BUST2.BIN')]
              # tools/xa_extend.py output (port_songs, after build_frida_model/build_frida_xa): BUST2_03/04 are
              # frida_model's with the moved clips 22/28/30 out and arcade songs in (tools/xa_track_map.py MOVES,
              # tools/arcade_songs.py); E01/E02/E04/E05/E06 take the moved clips; E19/E21/E22 carry the port songs
              # (Capoeira, Kitty-N, Robo-Z, Shorty, Hiro (BAG1)) and the arcade songs in the clips' old channels.
              + [(f'XA/{name}', f'BAG2_build/generated/port_songs/{name}')
                 for name in ('BUST2_03.XA', 'BUST2_04.XA', 'BUST2E01.XA', 'BUST2E02.XA', 'BUST2E04.XA', 'BUST2E05.XA',
                              'BUST2E06.XA', 'BUST2E19.XA', 'BUST2E21.XA', 'BUST2E22.XA')]),
}


def digest(path):
    h = hashlib.sha256()
    with path.open('rb') as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b''):
            h.update(block)
    return h.hexdigest()


def archive_published(receipt):
    """Move the current published build aside unless it is this exact candidate."""
    old = ROOT / 'BUILD.json'
    if not old.exists() or json.loads(old.read_text())[FILES[0]] == receipt[FILES[0]]:
        return
    stamp = time.strftime('%Y-%m-%d_%H%M', time.localtime(old.stat().st_mtime))
    dest = ARCHIVE / f'{stamp}_BAG2CE_USA'
    suffix = 1
    while dest.exists():
        dest = ARCHIVE / f'{stamp}_BAG2CE_USA_{suffix}'
        suffix += 1
    if not dest.resolve().is_relative_to(ARCHIVE.resolve()):
        raise ValueError('Archive destination escaped the archive root')
    dest.mkdir(parents=True)
    for name in (*FILES, 'BUILD.json', 'files', 'patches'):
        if (ROOT / name).exists():
            if not (ROOT/name).resolve().is_relative_to(ROOT.resolve()):
                raise ValueError('Published source escaped the build root')
            shutil.move(str(ROOT / name), str(dest / name))
    print(f'Archived previous build: {dest}')


def validate_publication(receipt, promoted):
    """Experimental publication needs an explicit, exact named promotion."""
    if receipt.get('costumes'):
        raise ValueError('Costume test candidates cannot be published.')
    if receipt.get('gf_extension'):
        raise ValueError('Game Flow Extension builds cannot be published yet (no real-hardware run); '
                         'build with --no-gf-extension to publish.')
    actual = set(normalize_experiments(receipt.get('experiments', [])))
    promoted = normalize_experiments(promoted)
    if actual != set(promoted):
        raise ValueError(f'Candidate experiments are {sorted(actual)}. Publication requires '
                         'an explicit --promote-experiment for exactly those experiments; '
                         'otherwise rebuild without experiments.')


# Studio runs this wrapper from the Ghidra process, whose launch.bat keeps the Java classpath
# in CPATH; GCC reads that as an include path and -Werror then fails every C generator.
COMPILER_ENV = ('CPATH', 'C_INCLUDE_PATH', 'CPLUS_INCLUDE_PATH', 'LIBRARY_PATH', 'GCC_EXEC_PREFIX')


def main():
    for name in COMPILER_ENV:
        os.environ.pop(name, None)
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('build', 'publish'))
    parser.add_argument('--experiment', action='append', default=[], choices=sorted([*EXPERIMENTS, 'frida']),
                        help='include a feature profile; community is the Studio profile (frida is its legacy alias)')
    parser.add_argument('--costume', action='append', default=[], metavar='ENTRY=PATH.glb',
                        help='replace a costume model with an edited .glb (tools/bag2_model_edit.py, '
                             'docs/MODEL_EDITING.md); the candidate cannot be published')
    parser.add_argument('--promote-experiment', action='append', default=[], choices=sorted([*EXPERIMENTS, 'frida']),
                        help='publish only: explicitly promote each tested experiment in this candidate')
    parser.add_argument('--out', help='build only: write a test build here instead of BAG2_build/candidate '
                             '(same gate, no OneDrive copy, never published)')
    parser.add_argument('--release-id', help='publish only: version label stored in the publication receipt')
    # The 16 KB Game Flow Extension (tools/game_flow_extension.py) is a registered Studio component and on by default
    # on the combat line since 2026-11-25; --gf-extension is kept as an accepted no-op for older command lines.
    parser.add_argument('--gf-extension', dest='gf_extension', action='store_true', default=True,
                        help='build only: the 16 KB Game Flow Extension in high RAM (default)')
    parser.add_argument('--no-gf-extension', dest='gf_extension', action='store_false',
                        help='build only: without the Game Flow Extension (byte-identical to the pre-extension '
                             'layout); needed to publish')
    args = parser.parse_args()
    os.environ.pop('BAG2CE_GF_EXTENSION', None)       # only the build option turns it on
    if args.command != 'build':
        args.gf_extension = False
    if args.gf_extension:
        os.environ['BAG2CE_GF_EXTENSION'] = '1'
    args.experiment = normalize_experiments(args.experiment)
    args.promote_experiment = normalize_experiments(args.promote_experiment)
    if args.command != 'publish' and (args.promote_experiment or args.release_id):
        parser.error('--promote-experiment and --release-id are publish-only options')
    if args.release_id and not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9._-]*', args.release_id):
        parser.error('release-id must contain only letters, digits, dots, underscores or hyphens')
    if args.command != 'build' and args.out:
        parser.error('--out is a build-only option')
    if args.command == 'build':
        out_dir = Path(args.out).resolve() if args.out else CANDIDATE
        os.environ['BAG2CE_CANDIDATE'] = str(out_dir)
        from ce_c import require_synced
        from ce_ghidra import MANIFEST as workspace_manifest
        # Initial workspace preparation must remain possible before a Studio import.
        c_source = require_synced() if workspace_manifest.exists() else None
        from timing_display import verify_import as verify_timing_import
        timing_source = verify_timing_import() if workspace_manifest.exists() else None
        from ce_ghidra import validate_profile
        validate_profile(args.experiment, args.costume)
        if c_source and 'community' in args.experiment:
            # Execute the compiled popup renderers and verify their Studio bytes.
            # Vibration is the permanent style reference, including ON/OFF order.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_options_style.py')], check=True)
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_widescreen.py')], check=True)
            # WIDESCREEN bars beside the endings' CG pictures (tools/ending_ws_bars.py, Stage Play edits), 2026-11-19.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_ending_ws_bars.py')], check=True)
            # Circle is back in the menus (tools/menu_circle_back.py: Pad_Read rewritten in place), 2026-11-19.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_menu_circle_back.py')], check=True)
            # VERSUS with one controller: P2 as a locked CPU (versus_cpu.c), 2026-11-19.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_versus_cpu.py')], check=True)
            # ... and its match needs controller 1 only (tools/versus_cpu_pad_check.py), 2026-11-20.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_versus_cpu_pad_check.py')], check=True)
            # The RANDOM cell and the wrapping grid (select_variants.c, select_grid.c), 2026-11-21.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_select_random.py')], check=True)
            # VERSUS P2 waits, joins (CPU or controller 2) and the CPU LEVEL box (select_variants.c), 2026-11-22.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_versus_join.py')], check=True)
            # Options DEBUG page (paging, UNLOCK ALL, STAGE SKIP, CPU LEVEL) and its GameFlow_Init loop.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_debug_page.py')], check=True)
            # SOUND OPTION > SOUNDTRACK row (Options chain head, launch into select marker 5) and its
            # select package / preloader (tools/select_soundtrack.py), NEW CE 2026-11-18.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_sound_soundtrack.py')], check=True)
            # The mesh draw tail, CE_MeshBoxCull and their hooks are generated code held as Studio edits:
            # execute the generator's output against the retail routine and a GTE model.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_mesh_draw_skip.py')], check=True)
            # The stage overlay routines of tools/stage_speed.py against the retail routines they replace.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_stage_speed.py')], check=True)
            # (Hamm's own floor clipper, tools/hamm_floor.py, was retired on 2026-11-27: his stage runs BAG1's floor
            # routine like every port; test_ported_presentation checks the sites.)
            # Shorty's tunnel with WIDESCREEN (tools/shorty_tunnel_clip.py, Shorty + Main Executable edits): the
            # assembly against its C reference and the retail renderers, the hooks, and Studio holding the receipt.
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_shorty_tunnel_clip.py')], check=True)
        if args.gf_extension:
            # The Game Flow Extension as a Studio component: carry layout, locators, refused Ghidra edits (2026-11-25).
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_game_flow_extension_studio.py')], check=True)
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_debug_menu.py')], check=True)
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_random_rivals.py')], check=True)
        extra = []
        for name in args.experiment:
            generators, patch_dirs, replace = EXPERIMENTS[name]
            for generator in generators:
                subprocess.run([sys.executable, str(PROJECT / generator)], check=True, stdout=subprocess.DEVNULL)
            extra += [arg for d in patch_dirs for arg in ('--extra-patches', str(PROJECT / d))]
            extra += [arg for disc, path in replace for arg in ('--replace', f'{disc}={PROJECT / path}')]
        # Test only: a throwaway character from BAG2CE_PORT_FIXTURE (tools/capacity_fixture.py). Never in a candidate.
        if os.environ.get('BAG2CE_PORT_FIXTURE'):
            if out_dir == CANDIDATE:
                raise SystemExit('BAG2CE_PORT_FIXTURE is for test builds: pass --out')
            subprocess.run([sys.executable, str(PROJECT / 'tools/capacity_fixture.py')], check=True)
        # Costume edits go on top of whichever BUST2.BIN the experiments produced (or the retail one).
        for k, spec in enumerate(args.costume):
            ent, glb = spec.split('=', 1)
            pairs = [(extra[i], extra[i + 1]) for i in range(0, len(extra), 2)]
            base = [v.split('=', 1)[1] for f, v in pairs if f == '--replace' and v.startswith('BUST2.BIN=')]
            base = base[-1] if base else str(PROJECT / 'extracted/USA/BUST2.BIN')
            out = PROJECT / f'BAG2_build/generated/costumes/BUST2_{k}.BIN'
            subprocess.run([sys.executable, str(PROJECT / 'tools/bag2_model_edit.py'), 'import', ent, glb,
                            '--bin', base, '--out', str(out)], check=True)
            pairs = [(f, v) for f, v in pairs if not (f == '--replace' and v.startswith('BUST2.BIN='))]
            extra = [x for pair in pairs for x in pair] + ['--replace', f'BUST2.BIN={out}']
        # Apply after Frida's generators/patches: this hook shares the proven
        # dead exe function, after the Frida CPU helpers, and keeps viewer mode.
        subprocess.run([sys.executable, str(PROJECT / 'tools/build_debug_stage_select.py')], check=True)
        extra += ['--extra-patches', str(PROJECT / 'patches/debug_stage_select')]
        subprocess.run([sys.executable, str(PROJECT / 'tools/build.py'), '--out', str(out_dir), *extra], check=True)
        # Studio's port profile must inherit known fixes on every build. This
        # gate is shared by Codex, Claude and the Ghidra Build Candidate action.
        if c_source and 'community' in args.experiment:
            subprocess.run([sys.executable, str(PROJECT / 'tools/check_port_compatibility.py')], check=True)
            # ... and Studio and the built executable hold exactly that output (and the GTE wait edits).
            subprocess.run([sys.executable, str(PROJECT / 'tools/test_draw_speed.py')], check=True)
        receipt = {name: digest(out_dir / name) for name in FILES}
        if timing_source:
            receipt['timing_display'] = timing_source
        if 'community' in args.experiment:
            from song_loudness import ASSET as level_asset, RECIPE as level_recipe, verify as verify_song_level
            verify_song_level()
            receipt['song_loudness'] = {'asset_sha256': digest(level_asset), 'recipe_sha256': digest(level_recipe)}
        # Disc copies with LZB-compressed BUST2.BIN rows (tools/archive_dir.py package_disc, 2026-11-27).
        if (out_dir / 'disc' / 'PACKAGE.json').exists():
            receipt['disc_package'] = {n: digest(out_dir / 'disc' / n) for n in ('SLUS_011.59', 'BUST2.BIN', 'PACKAGE.json')}
        # Real-hardware disc layout (tools/disc_layout.py): the 80-minute variant and the layout receipt.
        if (out_dir / 'DISC_LAYOUT.json').exists():
            receipt['disc_layout'] = digest(out_dir / 'DISC_LAYOUT.json')
            for name in ('BAG2CE_USA_80MIN.bin', 'BAG2CE_USA_80MIN.cue'):
                receipt[name] = digest(out_dir / name)
        # Developer credit (tools/ce_credits.py, 2026-11-28): PVD identifiers, CREDITS.TXT, executable header.
        if (out_dir / 'CREDITS.json').exists():
            receipt['credits'] = json.loads((out_dir / 'CREDITS.json').read_text())
        if (out_dir / 'HUD_HINTS.json').exists():
            receipt['hud_hints'] = digest(out_dir / 'HUD_HINTS.json')
        if (out_dir / 'SONG_TITLE.json').exists():
            receipt['song_title'] = digest(out_dir / 'SONG_TITLE.json')
        if (out_dir / 'CAMPAIGN_ICONS.json').exists():
            receipt['campaign_icons'] = digest(out_dir / 'CAMPAIGN_ICONS.json')
        if c_source and 'community' in args.experiment:
            receipt['port_compatibility'] = digest(out_dir / 'PORT_COMPATIBILITY.json')
        if c_source:
            receipt['c_source'] = {'inputs': c_source['inputs'], 'tables': c_source['tables'],
                                   'toolchain': c_source['toolchain'], 'functions': c_source['functions']}
        receipt['patch_bundles'] = {p.name: digest(p) for p in sorted((out_dir/'patches').glob('*')) if p.is_file()}
        from ce_ghidra import read_edits, EDITS
        if read_edits():
            receipt['ghidra_edits'] = digest(EDITS)
        if args.experiment:
            receipt['experiments'] = args.experiment
        if args.gf_extension:
            receipt['gf_extension'] = digest(out_dir / 'GFX_INSTALL.json')
        if os.environ.get('BAG2CE_PORT_FIXTURE'):
            receipt['test_fixture'] = os.environ['BAG2CE_PORT_FIXTURE']
        if args.costume:
            receipt['costumes'] = args.costume
        from emulator_profile import write as write_emulator_profile
        receipt['emulator_settings'] = write_emulator_profile(out_dir,
            {name:receipt[name] for name in FILES if name.endswith(('.bin','.cue'))})
        (out_dir / 'BUILD.json').write_text(json.dumps(receipt, indent=2) + '\n')
        # Every entry point (CLI, Studio and edited C) uses this success-only hook.
        # Never sync after a failed generator, compatibility gate or receipt write.
        # Test copies of the project (.claude/worktrees/...) never replace the user's ROM.
        if out_dir != CANDIDATE:
            print(f'Test build: OneDrive ROM copy skipped. Output: {out_dir}')
            return
        if PROJECT.parent.name == 'worktrees' and PROJECT.parent.parent.name == '.claude':
            print(f'Test copy of the project: OneDrive ROM copy skipped. Candidate: {out_dir}')
            return
        try:
            subprocess.run(['powershell.exe', '-NoProfile', '-NonInteractive',
                            '-ExecutionPolicy', 'Bypass', '-File', str(PROJECT / 'sync-rom.ps1')],
                           check=True)
        except (OSError, subprocess.CalledProcessError) as error:
            raise SystemExit('Candidate built successfully, but the OneDrive ROM copy failed. '
                             'Fix the destination and retry sync-rom.ps1; no rebuild is needed.') from error
        print('Candidate is the latest playable build. Cold-boot it over native MCP; publication is optional.')
    else:
        receipt = json.loads((CANDIDATE / 'BUILD.json').read_text())
        try:
            validate_publication(receipt, args.promote_experiment)
        except ValueError as error:
            raise SystemExit(str(error)) from error
        for name in FILES:
            if digest(CANDIDATE / name) != receipt[name]:
                raise SystemExit(f'Candidate changed since build: {name}. Rebuild and retest.')
        for name, expected in receipt.get('patch_bundles', {}).items():
            if Path(name).name != name or digest(CANDIDATE/'patches'/name) != expected:
                raise SystemExit('Consolidated patch provenance changed since build. Rebuild and retest.')
        if receipt.get('emulator_settings'):
            from emulator_profile import verify as verify_emulator_profile
            verify_emulator_profile(CANDIDATE, receipt['emulator_settings'])
        # Stop DuckStation before publishing; replacing a mounted disc is unsafe.
        ROOT.mkdir(parents=True, exist_ok=True)
        archive_published(receipt)
        for name in FILES:
            shutil.copy2(CANDIDATE / name, ROOT / name)
        for name in receipt.get('emulator_settings', {}):
            shutil.copy2(CANDIDATE / name, ROOT / name)
        shutil.copytree(CANDIDATE / 'files', ROOT / 'files', dirs_exist_ok=True)
        shutil.copytree(CANDIDATE / 'patches', ROOT / 'patches', dirs_exist_ok=True)
        xml = ROOT / 'BAG2CE_USA.xml'
        xml.write_text(xml.read_text().replace(str(CANDIDATE), str(ROOT)))
        publication = dict(receipt)
        if args.promote_experiment:
            publication['promoted_experiments'] = sorted(set(args.promote_experiment))
        if args.release_id:
            publication['release_id'] = args.release_id
        publication['published_at_utc'] = datetime.now(timezone.utc).isoformat()
        (ROOT/'BUILD.json').write_text(json.dumps(publication,indent=2)+'\n')
        assert digest(ROOT / FILES[0]) == receipt[FILES[0]]
        print(f'Published exact candidate: {ROOT / FILES[1]}')


if __name__ == '__main__':
    from multi_llm import exclusive, isolated_build_scope
    # An isolated worktree build (multi_llm.isolated_build_scope) locks only its own checkout; everything
    # else, publish included, takes the shared Studio and build locks as before.
    scope = isolated_build_scope(PROJECT, sys.argv[1:])
    with exclusive(PROJECT, 'ghidra' + scope), exclusive(PROJECT, 'build' + scope):
        main()
