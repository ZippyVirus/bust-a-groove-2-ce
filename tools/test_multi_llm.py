"""Exercise coordination in disposable Git repositories, without touching CE."""
import json
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
import multi_llm as M


class CoordinationTests(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)/'repo'; self.root.mkdir()
        self.g('init', '-q')
        self.g('config', 'user.name', 'Test'); self.g('config', 'user.email', 'test@example.invalid')
        self.g('config', 'commit.gpgsign', 'false')
        (self.root/'base').write_text('base')
        self.g('add', '.'); self.g('commit', '-qm', 'base')
        self.base = self.g('rev-parse', 'HEAD')
        self.path = M.common_dir(self.root)/'batch.json'

    def g(self, *args): return M.git(self.root, *args)

    def commit(self, file, text):
        p = self.root/file; p.parent.mkdir(parents=True, exist_ok=True); p.write_text(text)
        self.g('add', '.'); self.g('commit', '-qm', file)
        return self.g('rev-parse', 'HEAD')

    def batch(self, tasks):
        return dict(id='test', base=self.base, sealed=True, status='collecting', tasks=tasks)

    def test_lock_contention_and_release(self):
        code = 'import multi_llm as m,sys;\nwith m.exclusive(sys.argv[1], "build"): pass'
        args = [sys.executable, '-c', code, str(self.root)]
        with M.exclusive(self.root, 'build'):
            r = subprocess.run(args, cwd=Path(M.__file__).parent, capture_output=True)
            self.assertNotEqual(r.returncode, 0)
        self.assertEqual(subprocess.run(args, cwd=Path(M.__file__).parent, capture_output=True).returncode, 0)

    def test_cli_registration_sealing_and_dirty_completion(self):
        def cli(*args):
            return subprocess.run([sys.executable, M.__file__, '--root', str(self.root), *args],
                                  capture_output=True, text=True)
        self.assertEqual(cli('init', 'batch', '--base', self.base).returncode, 0)
        self.assertEqual(cli('register', 'batch', 'a', '--worktree', str(self.root)).returncode, 0)
        self.assertNotEqual(cli('register', 'batch', 'b', '--worktree', str(self.root)).returncode, 0)
        self.assertEqual(cli('seal', 'batch').returncode, 0)
        self.assertNotEqual(cli('register', 'batch', 'b', '--worktree', str(self.root)).returncode, 0)
        (self.root/'handoff.md').write_text('not committed')
        self.assertNotEqual(cli('ready', 'batch', 'a', '--evidence', 'handoff.md').returncode, 0)
        self.g('add', '.'); self.g('commit', '-qm', 'handoff')
        self.assertEqual(cli('ready', 'batch', 'a', '--evidence', 'handoff.md', '--integrate').returncode, 0)
        result=json.loads((M.common_dir(self.root)/'bag2ce-coordination/batch.json').read_text())
        self.assertEqual(result['status'], 'awaiting_validation')

    def test_wait_then_merge_pinned_commits_without_switching_primary(self):
        a = self.commit('a', 'a')
        self.g('checkout', '-qb', 'other', self.base)
        b = self.commit('b', 'b')
        batch = self.batch({'a':dict(status='ready', commit=a), 'b':dict(status='working')})
        M.integrate(self.root, self.path, batch)
        self.assertEqual(batch['status'], 'collecting')
        batch['tasks']['b'].update(status='ready', commit=b)
        M.integrate(self.root, self.path, batch)
        self.assertEqual(batch['status'], 'awaiting_validation')
        self.assertEqual(self.g('rev-parse', 'HEAD'), b)
        self.assertEqual((Path(batch['checkout'])/'a').read_text(), 'a')
        self.assertEqual((Path(batch['checkout'])/'b').read_text(), 'b')

    def test_protected_bytes_stop_before_merging(self):
        a = self.commit('patches/ghidra/edits.json', '{}')
        batch = self.batch({'a':dict(status='ready', commit=a)})
        with self.assertRaises(RuntimeError): M.integrate(self.root, self.path, batch)
        self.assertEqual(batch['status'], 'needs_studio_reconciliation')
        self.assertNotIn('checkout', batch)

    def test_conflict_aborts_only_current_merge(self):
        a = self.commit('base', 'a')
        self.g('checkout', '-qb', 'other', self.base)
        b = self.commit('base', 'b')
        batch = self.batch({'a':dict(status='ready', commit=a), 'b':dict(status='ready', commit=b)})
        with self.assertRaises(RuntimeError): M.integrate(self.root, self.path, batch)
        self.assertEqual(batch['status'], 'conflict')
        self.assertEqual(M.git(batch['checkout'], 'status', '--porcelain'), '')
        self.assertEqual((Path(batch['checkout'])/'base').read_text(), 'a')
        self.assertEqual(self.g('rev-parse', 'HEAD'), b)


if __name__ == '__main__': unittest.main()
