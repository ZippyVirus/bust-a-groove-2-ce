"""Smoke checks for the final roster-based Stage Select. Start in a running match.

Uses real native-MCP controller input and memory reads. No save states or RAM
writes. Each test quits the preceding match, opens DEBUG > STAGE SELECT and
chooses an opponent through the normal roster. Heat must remain player 1.
"""
import json
import argparse
from pathlib import Path
import struct
import sys
import time

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools'))
from duckstation_http import NativeMCP

OUT = Path(__file__).resolve().parent


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bosses-only', action='store_true')
    args = parser.parse_args()
    reports = json.loads((OUT / 'final_match_validation.json').read_text()) if (OUT / 'final_match_validation.json').exists() else []
    with NativeMCP() as client:
        def call(name, **args):
            result = client.call(name, args)
            if result.get('isError'):
                raise RuntimeError(result)
            return json.loads(result['content'][0]['text'])

        def tap(button, delay=.35):
            call('press_button', button=button, duration_frames=8)
            time.sleep(delay)

        def read(address, size):
            return bytes.fromhex(call('read_memory', address=hex(address), size=size)['data'])

        cases = [
                ('COMET', 2, ['Right']),
                ('SUSHIBOY', 13, ['Down', 'Down', 'Down', 'Right', 'Right']),
                ('ROBO-Z', 11, ['Down', 'Down', 'Down']),
                ('PANDER', 6, ['Down', 'Down', 'Down', 'Right'])]
        for name, opponent, navigation in (cases[2:] if args.bosses_only else cases):
            tap('Start', .6); tap('Down'); tap('Cross', 5)
            tap('Up'); tap('Cross', 3)
            assert struct.unpack('<I', read(0x8005E7B4, 4))[0] == 21, 'Expected Options'
            # Ensure the main Options cursor is at DEBUG, independent of prior position.
            for _ in range(5):
                if read(0x80191AD5, 1)[0] == 4:
                    break
                tap('Down')
            assert read(0x80191AD5, 1)[0] == 4
            tap('Cross', .6)
            for _ in range(3):
                if read(0x8002ED48, 1) == b'\x02':
                    break
                tap('Cross', .7)
            time.sleep(6)
            assert read(0x8002ED48, 1) == b'\x02', 'Opponent-select mode was not armed'
            assert read(0x80096F16, 1) == b'\x00', 'Expected initial Heat roster cursor'
            for button in navigation:
                tap(button)
            assert read(0x80096F16, 1)[0] == opponent
            tap('Cross', 1); tap('Cross', 16)
            packed = read(0x8008A318, 2)
            ids = struct.unpack('<2I', read(0x8005FB90, 8))
            assert ids == (0, opponent), (name, ids, packed.hex())
            assert packed[0] == 0 and packed[1] & 31 == opponent, (name, ids, packed.hex())
            assert read(0x8002ED48, 1) == b'\x00', 'One-shot flag did not clear'
            report = {'opponent': name, 'expected_id': opponent, 'actual_ids': ids,
                      'packed_characters': packed.hex(), 'progression': read(0x8005FC7C, 1)[0],
                      'status': call('get_status', detail='full')}
            call('take_screenshot', path=str(OUT / f'final_match_{name.lower()}.png'))
            reports.append(report)
            (OUT / 'final_match_validation.json').write_text(json.dumps(reports, indent=2) + '\n')
            print(f'Heat vs {name}: expected CPU ID {opponent} loaded; packed {packed.hex()}', flush=True)


if __name__ == '__main__':
    main()
