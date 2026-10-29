"""Publishing an experiment requires an explicit, matching promotion."""
import unittest
from ce_build import validate_publication


class PublicationTests(unittest.TestCase):
    def test_regular_candidate_needs_no_promotion(self):
        validate_publication({},[])

    def test_experimental_candidate_is_blocked_by_default(self):
        with self.assertRaises(ValueError):validate_publication({'experiments':['frida']},[])

    def test_promotion_must_match_every_experiment_exactly(self):
        validate_publication({'experiments':['frida']},['frida'])
        validate_publication({'experiments':['frida']},['community'])
        validate_publication({'experiments':['community']},['frida'])
        with self.assertRaises(ValueError):
            validate_publication({'experiments':['community']},[])
        validate_publication({'experiments':['frida','frida_song']},['frida_song','frida'])
        for actual,promoted in ((['frida'],['frida_song']),(['frida','frida_song'],['frida']),([],['frida'])):
            with self.assertRaises(ValueError):validate_publication({'experiments':actual},promoted)

    def test_costume_test_remains_unpublishable(self):
        with self.assertRaises(ValueError):
            validate_publication({'experiments':['frida'],'costumes':['0=test.glb']},['frida'])


if __name__=='__main__':unittest.main()
