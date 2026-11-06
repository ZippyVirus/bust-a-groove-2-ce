"""Proofreading pass over tools/assets/ending_subtitles/english.json (2026-11-06, user request).

Every change is (character, box, old, new); the old text must match exactly. Prints the change list.
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
PATH = ROOT / 'tools/assets/ending_subtitles/english.json'
SIGNOFF = "That's all from DANCING HEROES! See you next week!"

CHANGES = [
    # Heat
    (0, 11, "But, the sun didn't shine on him that day!", "But the sun didn't shine on him that day!"),
    (0, 12, "Heat's car spiraled out of control, and crashed into the wall, the car burst into flames, the crash was heard all around the race track.",
     "Heat's car spiraled out of control and crashed into the wall. The car burst into flames, and the crash was heard all around the race track."),
    (0, 15, 'The miracle happened, he made a miraculous recovery from his injuries and was out of the hospital in one week!',
     'a miracle happened! He made a miraculous recovery from his injuries and was out of the hospital in one week!'),
    (0, 16, "But, he didn't have the will or the strength to race again.", "But he didn't have the will or the strength to race again."),
    (0, 17, 'However, he felt a burning inner power within him!', 'However, he felt a burning power within him!'),
    (0, 19, 'From that point, Heat has been known as the fire boy, with an average body temperature of 45 °C',
     'From that point on, Heat has been known as the Fire Boy, with an average body temperature of 45 °C!'),
    # Strike
    (1, 1, 'And now for your entertainment pleasure, introducing the host of hosts',
     'And now for your entertainment pleasure, introducing the host of hosts,'),
    (1, 4, '"Lie, lie till your nose grow no more!"', '"Lie, lie till your nose grows no more!"'),
    (1, 6, "And now today's special Guest!", "And now, today's special guest!"),
    (1, 7, 'Strike has been gangbanging with Gangsters from birth. Two years ago, he was nabbed by the boys in blue, with some help from a snitch that has been running with him.',
     'Strike has been gangbanging with gangsters since birth. Two years ago, he was nabbed by the boys in blue, with some help from a snitch who had been running with him.'),
    (1, 9, 'Diligently, stuffing chopsticks into plastic bags everyday, he was out on good behavior. Having shaved fifteen years off his sentence,',
     'Diligently stuffing chopsticks into plastic bags every day, he got out on good behavior, having shaved fifteen years off his sentence.'),
    (1, 10, "all his gangta homeboys came to pick him up, but what do y'all think he did?",
     "All his gangsta homeboys came to pick him up, but what do y'all think he did?"),
    (1, 12, "While he was behind bars, he and his prison buddies formed a band called 'Notorious'",
     'While he was behind bars, he and his prison buddies formed a band called "Notorious,"'),
    (1, 16, "They'll always be Gangsters to the bone.", "They'll always be gangsters to the bone."),
    (1, 19, 'They are the street Kings, messing with their own lives and the lives of people who get in their way!',
     'They are the street kings, messing with their own lives and the lives of people who get in their way!'),
    (1, 27, 'BUST A MOVE!!', 'BUST A MOVE!'),
    # Comet
    (2, 4, '"Where were you when they were handing out brains."', '"Where were you when they were handing out brains?"'),
    (2, 8, 'Out of patience from not getting the ransom, the kidnappers were going to ice her when...',
     'Out of patience after not getting the ransom, the kidnappers were going to ice her when...'),
    (2, 9, 'In a flash, the kidnapper turned into a green pepper.', 'in a flash, one kidnapper turned into a green pepper!'),
    (2, 11, 'From then, Comet learned to love using her powers.', 'From then on, Comet learned to love using her powers.'),
    (2, 12, 'Even when she looks like she can be trusted, she just turns someone into whatever she wants to drink.',
     'Even though she looks like she can be trusted, she turns people into whatever she wants to drink.'),
    (2, 19, "Well that's all from DANCING HEROES, see you next week!", SIGNOFF),
    (2, 20, "And but before that, c'mon, change me back!", "But before that, c'mon, change me back!"),
    # Tsutomu
    (3, 11, "Tsutomu-Kun is short-tempered and once he blows up, there's no stopping him! But one of his shortcomings is when he loses his head!",
     "Tsutomu-Kun is short-tempered, and once he blows up, there's no stopping him! But his big weakness shows when he loses his head!"),
    (3, 13, 'Beside all this, Ms. Monroe, a teacher at his school was always kind to the little fella.',
     'Despite all this, Ms. Monroe, a teacher at his school, was always kind to the little fella.'),
    (3, 21, "That's all from DANCING HEROES, see you next week!", SIGNOFF),
    # Kelly
    (4, 3, 'One day, a patient asked his doctor "what\'s wrong with me? I can handle it, just give it to me straight!"',
     'One day, a patient asked his doctor, "What\'s wrong with me? I can handle it. Just give it to me straight!"'),
    (4, 4, "The doc's face became really grim. He said", "The doc's face became really grim. He said,"),
    (4, 5, '"it\'s so horrible, I can\'t even tell you!"', '"It\'s so horrible, I can\'t even tell you!"'),
    (4, 11, 'The manager sneered at Kelly and said "I had no idea you were into this kind of thing!"',
     'The manager sneered at Kelly and said, "I had no idea you were into this kind of thing!"'),
    (4, 12, 'Her heart was broken because of her secret, from that point on she...',
     'Her heart was broken because of her secret. From that point on, she...'),
    (4, 13, 'Said farewell to the baby suit that she always wore hence forth it would be the new police uniform!',
     'said farewell to the baby suit that she always wore. From now on, it would be the new police uniform!'),
    (4, 15, 'She was reborn, all the guys at work were making passes at her,',
     'She was reborn, and all the guys at work were making passes at her!'),
    (4, 17, 'Good luck officer Kelly!', 'Good luck, Officer Kelly!'),
    # Shorty
    (5, 8, 'He-heh, the other half of my brain came to life', 'He-heh, the other half of my brain came to life!'),
    (5, 9, 'and now, for this weeks guest!', "And now, for this week's guest!"),
    (5, 13, 'When she was scheming to do something mischievous', 'While she was scheming to do something mischievous,'),
    (5, 14, 'She spotted a present that her parents had left her.', 'she spotted a present that her parents had left her.'),
    (5, 15, 'As she was ecstatically opening her present', 'As she ecstatically started opening her present,'),
    (5, 16, 'The excitement building up again, she opened it!', 'the excitement building up again, she opened it!'),
    (5, 17, 'Out came a pet, that she had never seen before', 'Out came a pet that she had never seen before!'),
    (5, 19, "Shorty named the pet 'Columbo,' It devours any living creature that gets in its way!",
     'Shorty named the pet "Columbo." It devours any living creature that gets in its way!'),
    # Kitty-N
    (7, 3, 'Did I tell you about the time I went over to a cockroaches garbage pad?',
     "Did I tell you about the time I went over to a cockroach's garbage pad?"),
    (7, 4, 'He said, "hey sorry for the mess."', 'He said, "Hey, sorry for the mess."'),
    (7, 7, 'Kitty-N, host of primetime show, Miracle 5, which has made her a star!',
     'Kitty-N, host of the primetime show Miracle 5, which has made her a star!'),
    (7, 12, "But, Kitty didn't let this bother her and she continued to be a star!",
     "But Kitty didn't let this bother her, and she continued to be a star!"),
    (7, 15, "wouldn't even giver her the time of day.", "wouldn't even give her the time of day."),
    (7, 16, 'A secret hidden deep inside, Doi the instructor, is unable to fall for a girl!',
     'Doi, the instructor, hides a secret deep inside. He is unable to fall for a girl!'),
    (7, 17, 'This strengthen her love for her teacher!', 'This only strengthened her love for her teacher!'),
    (7, 18, 'Kitty-N, age 17 on a mission of love!', 'Kitty-N, age 17, on a mission of love!'),
    # Hiro
    (8, 3, "There was this corporate official who was held up, after he'd given all his money to the robber, he asked",
     "There was this corporate official who was held up. After he'd given all his money to the robber, he asked,"),
    (8, 9, 'He even dares bug to come close to his dew!', "He dares any bug to come close to his 'do!"),
    (8, 11, 'Normally he looks like an earnest guy, but look out! On Saturday night he transforms himself into a slick talking playboy!',
     'Normally, he looks like an earnest guy, but look out! On Saturday nights, he transforms himself into a slick-talking playboy!'),
    (8, 12, 'The chicks go crazy over him as he shows off his moves on the dancefloor!',
     'The chicks go crazy over him as he shows off his moves on the dance floor!'),
    # Bi-O
    (9, 3, 'One day, a stunt man was run over by a truck,', 'One day, a stuntman was run over by a truck.'),
    (9, 4, 'the paramedics come rushing in and ask the stuntman,', 'The paramedics came rushing in and asked the stuntman,'),
    (9, 9, 'One day, his lab freak son Gas-O came home.', 'One day, his lab-freak son, Gas-O, came home.'),
    (9, 10, 'He could not take looking at the peculiar gas mask that his son always wore and told him to take it off inside the house.',
     'He could not stand looking at the peculiar gas mask that his son always wore, and told him to take it off inside the house.'),
    (9, 11, 'Gas-O was proud, he refused and they got into a heated argument.',
     'Gas-O was proud. He refused, and they got into a heated argument.'),
    (9, 13, 'To protect himself, Gas-O sprayed his father with has gas!', 'To protect himself, Gas-O sprayed his father with his gas!'),
    (9, 14, 'The gas starting eating his father away!', 'The gas started eating his father away!'),
    (9, 15, "Gas-O's rage was uncontrollable, he took the axe from his father and hit him on the head!",
     "Gas-O's rage was uncontrollable. He took the axe from his father and hit him on the head!"),
    (9, 16, 'Because of his deformity, and the axe still stuck in his head, neighbors started calling him Bi-O.',
     'Because of his deformity and the axe still stuck in his head, the neighbors started calling him Bi-O.'),
    (9, 17, "None of the doctors could restore his face no matter how hard they tried, the axe wouldn't budge.",
     "No matter how hard they tried, none of the doctors could restore his face. The axe wouldn't budge."),
    # Capoeira
    (10, 3, "A guy is on a plane that's about to crash and looks frantically to the stewardess, she used to be a nurse.",
     "A guy on a plane that's about to crash looks frantically to the stewardess, who used to be a nurse."),
    (10, 4, 'She says, "don\'t worry, you won\'t feel a thing."', 'She says, "Don\'t worry, you won\'t feel a thing."'),
    (10, 5, "He-heh, now is this present from the coroner's lab?", "He-heh, now is this a present from the coroner's lab?"),
    (10, 8, 'Their race was supposed to conquer the planet earth but Kiki Lala has a personal goal!',
     'Their race was supposed to conquer planet Earth, but Kiki Lala has a personal goal!'),
    (10, 9, 'His goal was to be on an old Japanese tin plate signboard!', 'His goal is to be on an old Japanese tin-plate signboard!'),
    (10, 10, 'Starting with the Japanese star, Matsuyama Yoko who modeled for a curry signboard,',
     'Starting with the Japanese star Matsuyama Yoko, who modeled for a curry signboard,'),
    (10, 11, 'With every penny, he collected as many signboards as he could!',
     'with every penny he had, he collected as many signboards as he could!'),
    (10, 12, 'One day, Kiki Lala mail ordered a rare juice signboard costing 3 million yen!',
     'One day, Kiki Lala mail-ordered a rare juice signboard costing 3 million yen!'),
    (10, 14, 'There you have it, the careless capoeira alien Kiki Lala!', 'There you have it, the careless Capoeira alien Kiki Lala!'),
]


def main():
    data = json.loads(PATH.read_text(encoding='utf-8'))
    lines = []
    for char, box, old, new in CHANGES:
        entry = data[str(char)]
        if entry['boxes'][box] != old:
            raise SystemExit(f'{char}/{box}: expected {old!r}, found {entry["boxes"][box]!r}')
        entry['boxes'][box] = new
        lines.append(f"{entry['name']} box {box}: {old!r} -> {new!r}")
    PATH.write_text(json.dumps(data, indent=2, ensure_ascii=False) + '\n', encoding='utf-8')
    print('\n'.join(lines))
    print(len(CHANGES), 'changes')


if __name__ == '__main__':
    main()
