"""Run the given tools/test_*.py modules against this task's test image (BAG2CE_CANDIDATE).
Usage: python run_tests.py test_widescreen test_ported_presentation ..."""
import os
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
os.environ['BAG2CE_CANDIDATE'] = str(ROOT / 'BAG2_build/tests/widescreen/image')
os.chdir(ROOT / 'tools')
sys.path.insert(0, str(ROOT / 'tools'))
suite = unittest.defaultTestLoader.loadTestsFromNames(sys.argv[1:])
sys.exit(not unittest.TextTestRunner(verbosity=1).run(suite).wasSuccessful())
