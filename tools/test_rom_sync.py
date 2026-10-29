"""ROM-only copy and success/failure integration checks, without rebuilding a disc."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import ce_build


@unittest.skipUnless(shutil.which('powershell.exe'), 'Windows PowerShell required')
class RomCopyTests(unittest.TestCase):
    def test_copy_preview_idempotence_and_invalid_receipt(self):
        with tempfile.TemporaryDirectory(prefix='ROM sync ') as directory:
            root = Path(directory)
            script = root / 'sync-rom.ps1'
            shutil.copy2(ce_build.PROJECT / script.name, script)
            source = root / 'BAG2_build/candidate'
            source.mkdir(parents=True)
            files = {'BAG2CE_USA.bin': b'test disc bytes',
                     'BAG2CE_USA.cue': b'FILE "BAG2CE_USA.bin" BINARY\n'}
            for name, content in files.items():
                (source / name).write_bytes(content)
            receipt = {name: hashlib.sha256(content).hexdigest() for name, content in files.items()}
            (source / 'BUILD.json').write_text(json.dumps(receipt))
            (source / 'do-not-copy.zip').write_bytes(b'archive')
            (source / 'files').mkdir()
            (source / 'files/ignored.bin').write_bytes(b'nested file')
            target = root / 'OneDrive/ROMs/Bust a Groove 2 CE'
            command = ['powershell.exe', '-NoProfile', '-NonInteractive', '-ExecutionPolicy',
                       'Bypass', '-File', str(script)]
            env = dict(os.environ, OneDriveConsumer=str(root / 'OneDrive'))
            (root / 'OneDrive').mkdir()

            def run(*args):
                return subprocess.run(command + list(args), env=env, capture_output=True, text=True)

            preview = run('-WhatIf')
            self.assertEqual(preview.returncode, 0, preview.stderr)
            self.assertFalse(target.exists())
            copied = run()
            self.assertEqual(copied.returncode, 0, copied.stderr)
            self.assertEqual({p.name for p in target.iterdir()}, set(files))
            for name, content in files.items():
                self.assertEqual((target / name).read_bytes(), content)
            (target / 'unrelated.txt').write_text('preserve me')
            before = {name: (target / name).stat().st_mtime_ns for name in files}
            self.assertEqual(run().returncode, 0)
            self.assertEqual(before, {name: (target / name).stat().st_mtime_ns for name in files})
            (source / 'BAG2CE_USA.cue').write_text('modified after build')
            rejected = run()
            self.assertNotEqual(rejected.returncode, 0)
            self.assertEqual((target / 'BAG2CE_USA.cue').read_bytes(), files['BAG2CE_USA.cue'])
            self.assertEqual((target / 'unrelated.txt').read_text(), 'preserve me')
            (source / 'BUILD.json').unlink()
            self.assertNotEqual(run().returncode, 0)


class BuildHookTests(unittest.TestCase):
    def exercise(self, failure=None, profile='community'):
        with tempfile.TemporaryDirectory() as directory:
            candidate = Path(directory)
            for name in ce_build.FILES:
                (candidate / name).write_text('fixture')
            (candidate / 'patches').mkdir()
            (candidate / 'PORT_COMPATIBILITY.json').write_text('{}')
            fake_c = SimpleNamespace(require_synced=lambda: {
                'inputs': {}, 'tables': {}, 'toolchain': {}, 'functions': {}})
            fake_ghidra = SimpleNamespace(MANIFEST=candidate, validate_profile=lambda *a: None,
                                         read_edits=lambda: None, EDITS=candidate / 'edits.json')
            calls = []

            def run(command, **kwargs):
                calls.append(command)
                is_sync = command[0] == 'powershell.exe'
                if is_sync:
                    # Actual receipt must exist and contain the generated file digests.
                    receipt = json.loads((candidate / 'BUILD.json').read_text())
                    self.assertEqual(receipt[ce_build.FILES[0]], ce_build.digest(candidate / ce_build.FILES[0]))
                if ((failure == 'gate' and 'check_port_compatibility.py' in str(command)) or
                        (failure == 'generator' and 'build_debug_menu.py' in str(command)) or
                        (failure == 'sync' and is_sync)):
                    raise subprocess.CalledProcessError(1, command)

            with patch.object(ce_build, 'CANDIDATE', candidate), \
                    patch.dict(sys.modules, ce_c=fake_c, ce_ghidra=fake_ghidra), \
                    patch.object(sys, 'argv', ['ce_build.py', 'build', '--experiment', profile]), \
                    patch.object(ce_build.subprocess, 'run', side_effect=run):
                if failure == 'sync':
                    with self.assertRaisesRegex(SystemExit, 'built successfully.*copy failed'):
                        ce_build.main()
                elif failure:
                    with self.assertRaises(subprocess.CalledProcessError):
                        ce_build.main()
                else:
                    ce_build.main()
            sync_calls = [c for c in calls if c[0] == 'powershell.exe']
            self.assertEqual(len(sync_calls), 0 if failure in ('gate', 'generator') else 1)
            if sync_calls:
                self.assertEqual(json.loads((candidate / 'BUILD.json').read_text())['experiments'], ['community'])
                self.assertIs(calls[-1], sync_calls[0])

    def test_success_syncs_after_receipt(self):
        self.exercise()

    def test_legacy_profile_still_runs_mandatory_gate(self):
        self.exercise('gate', profile='frida')

    def test_failed_generator_does_not_sync(self):
        self.exercise('generator')

    def test_failed_mandatory_gate_does_not_sync(self):
        self.exercise('gate')

    def test_copy_failure_distinguishes_successful_build(self):
        self.exercise('sync')


if __name__ == '__main__':
    unittest.main()
