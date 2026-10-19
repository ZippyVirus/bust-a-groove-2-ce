"""Consolidation must preserve chained guards and final file bytes."""
import contextlib
import io
from pathlib import Path
import tempfile
import unittest
from build import apply_patches, parse_patch, PatchError
from ce_patchsets import consolidate


class PatchsetTests(unittest.TestCase):
    def test_real_frida_sources_produce_identical_files(self):
        root=Path(__file__).resolve().parents[1]
        dirs=['patches','patches/experimental/frida','patches/experimental/frida_select',
              'patches/experimental/frida_cpu','patches/experimental/frida_stage','patches/debug_stage_select']
        patches=[]
        for folder in dirs:
            for p in sorted((root/folder).glob('*.patch')):
                patches.append((str(p),*parse_patch(p)))
        replacement={'BUST2.BIN':str(root/'BAG2_build/generated/frida_model/BUST2.BIN')}
        with tempfile.TemporaryDirectory(dir=root/'BAG2_build/generated') as tmp, contextlib.redirect_stdout(io.StringIO()):
            tmp=Path(tmp)
            packed=consolidate(patches,root,tmp/'packed')
            self.assertEqual(len(packed),2)
            old=apply_patches(patches,'USA',str(root/'extracted/USA'),str(tmp/'old'),replacement)
            new=apply_patches(packed,'USA',str(root/'extracted/USA'),str(tmp/'new'),replacement)
            self.assertEqual(old.keys(),new.keys())
            for name in old:
                self.assertEqual(Path(old[name]).read_bytes(),Path(new[name]).read_bytes(),name)
            # Reapplying the consolidated patch must still reject wrong original bytes.
            with self.assertRaises(PatchError):
                apply_patches(packed,'USA',str(root/'extracted/USA'),str(tmp/'bad'),new)


if __name__=='__main__':unittest.main()
