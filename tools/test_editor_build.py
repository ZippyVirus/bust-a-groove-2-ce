"""Editor build sequencing, without touching Studio, compiler outputs or discs."""
from contextlib import contextmanager
import subprocess
import unittest
from unittest.mock import patch
import ce_c


class EditorBuildTests(unittest.TestCase):
    def exercise(self, fail_at=None):
        events=[]
        @contextmanager
        def lock(root, name):
            self.assertEqual(name, 'ghidra')
            events.append('lock')
            try: yield
            finally: events.append('unlock')
        def sync(build):
            self.assertFalse(build)
            events.append('sync')
            if fail_at=='sync': raise RuntimeError('sync failed')
        def command(args, **kwargs):
            name='timing' if args[1].endswith('timing_display.py') else 'build'
            events.append(name)
            self.assertTrue(kwargs['check'])
            if name==fail_at: raise subprocess.CalledProcessError(1,args)
        def export(script, args):
            self.assertEqual(script,'BAG2CE_ExportEdits.java')
            events.append('export')
            if fail_at=='export': raise RuntimeError('export failed')
        with patch('multi_llm.exclusive',lock), patch.object(ce_c,'run_studio',sync), \
             patch.object(ce_c,'run_studio_script',export), patch.object(ce_c.subprocess,'run',command):
            if fail_at:
                with self.assertRaises((RuntimeError,subprocess.CalledProcessError)):ce_c.build_edited_c()
            else:ce_c.build_edited_c()
        return events

    def test_both_imports_export_then_release_lock_before_build(self):
        self.assertEqual(self.exercise(),['lock','sync','timing','export','unlock','build'])

    def test_import_or_export_failure_never_builds_disc(self):
        for step in ('sync','timing','export'):
            events=self.exercise(step)
            self.assertNotIn('build',events)
            self.assertEqual(events[-1],'unlock')


if __name__=='__main__':unittest.main()
