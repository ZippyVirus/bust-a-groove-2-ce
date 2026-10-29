"""Protect benchmark grading from false passes and check hand-authored oracles."""
import json
import unittest

from benchmark_decomp import CASES, grade


class BenchmarkTests(unittest.TestCase):
    def test_expected_values(self):
        mask = 0xFFFFFFFF
        self.assertEqual(CASES["unsigned_retry"]["expected"],
                         [int(((x + 1) & mask) < 2) for x in [0, -1, 1, -2, 2147483647]])
        self.assertEqual(CASES["branch_snapshot"]["expected"],
                         [(x + 1 if x == 0 else x + 11) & mask for x in [0, 1, -1]])
        counter, count = 2, 0
        while True:
            count += 1
            take_branch = counter >= 0
            counter -= 1  # branch delay slot
            if not take_branch:
                break
        self.assertEqual(CASES["loop_delay"]["expected"], [count])
        previous_v0, loaded_word = 7, 100
        v1 = previous_v0 + 1  # immediately following lw
        v0 = loaded_word
        v0 = v1  # jr delay slot
        self.assertEqual(CASES["load_delay"]["expected"], [v0])
        self.assertEqual(CASES["return_slot"]["expected"],
                         [((x + 1) << 2) & mask for x in [0, 2, -1, 1073741823]])
        self.assertEqual(CASES["byte_packing"]["expected"],
                         [int.from_bytes(bytes([0x12, 0x80, 0x56, 0x34]), "little")])

    def test_grades(self):
        answer = {k: v["expected"] for k, v in CASES.items()}
        self.assertEqual(grade(json.dumps(answer), True)["passed"], 6)
        self.assertEqual(grade(json.dumps(answer), False)["passed"], 0)
        self.assertEqual(grade("not json", True)["passed"], 0)
        self.assertEqual(grade("[]", True)["passed"], 0)
        answer["unsigned_retry"] = [True, True, False, False, False]
        self.assertEqual(grade(json.dumps(answer), True)["passed"], 5)
        answer["unsigned_retry"] = [1, 1, 0, 0, 0, 99]
        self.assertEqual(grade(json.dumps(answer), True)["passed"], 5)


if __name__ == "__main__":
    unittest.main()
