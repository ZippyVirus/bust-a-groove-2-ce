"""Ensure automatic note retrieval cannot leak grading answer-key files."""
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import qwen_worker


class ContextTests(unittest.TestCase):
    def test_answer_keys_and_model_drafts_are_excluded(self):
        with tempfile.TemporaryDirectory(dir=qwen_worker.ROOT / "notes/qwen_test") as folder:
            root = Path(folder)
            docs, notes = root / "docs", root / "notes"
            docs.mkdir()
            notes.mkdir()
            (docs / "REFERENCE.md").write_text("800238C0 permitted evidence", encoding="utf-8")
            (docs / "ANSWER_KEY_SESSION_2.md").write_text("800238C0 grading answer", encoding="utf-8")
            (docs / "answer_key_other.txt").write_text("800238C0 grading answer", encoding="utf-8")
            (notes / "qwen_out").mkdir()
            (notes / "qwen_out/draft.md").write_text("800238C0 unverified draft", encoding="utf-8")
            with patch.object(qwen_worker, "ROOT", root), \
                    patch.object(qwen_worker, "NOTE_DIRS", [docs, notes]):
                hits = qwen_worker.note_hits(["800238C0"])
            self.assertEqual(len(hits), 1)
            self.assertIn("permitted evidence", hits[0])


if __name__ == "__main__":
    unittest.main()
