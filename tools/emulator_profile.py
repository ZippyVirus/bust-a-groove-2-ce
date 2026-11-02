"""Portable companion settings. Disc patches cannot configure an emulator."""
import hashlib
import json
from pathlib import Path

FILES = ('EMULATOR_SETTINGS.json', 'DuckStation-BAG2CE.ini', 'EMULATOR_SETTINGS.txt')
SETTINGS = {
    'GPU': {'WidescreenHack': False, 'PGXPEnable': False, 'PGXPDepthBuffer': False,
            'ResolutionScale': 0, 'TextureFilter': 'Nearest', 'SpriteTextureFilter': 'Nearest'},
    'Display': {'AspectRatio': '16:9', 'AutoResizeWindow': True, 'CropMode': 'Overscan', 'Force4_3For24Bit': True,
                'Scaling': 'BilinearSmooth', 'Scaling24Bit': 'BilinearSmooth', 'VSync': False},
    'CPU': {'OverclockEnable': False},
    'Emulation': {'EmulationSpeed': 1.0},
    'Audio': {'Backend': 'Cubeb', 'StretchMode': 'Resample', 'BufferMS': 20,
              'OutputLatencyMinimal': True},
}


def sha(path):
    with Path(path).open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def write(output, image_hashes):
    output=Path(output)
    manifest = dict(schema=1, profile='BAG2CE widescreen and low-latency audio',
        emulator='DuckStation', game_serial='SLUS-01159', image_sha256=image_hashes,
        auto_applied=False, settings=SETTINGS,
        in_game={'menu':'OPTIONS > TWEAKS > WIDESCREEN','value':'ON',
                 'persistence':'SAVE DATA uses the player memory card; no card is bundled or modified'},
        audio=dict(buffer_ms_is_device_dependent=True, fallback_buffer_ms=[30,50],
                   note='20 ms is a starting point. Increase it if audio crackles. Resampling changes pitch when emulation speed changes.'),
        installation=dict(ini=FILES[1], mode='merge-per-game',
            warning='BAG2CE shares SLUS-01159 with retail BAG2. Use an isolated emulator profile or a custom game serial to avoid applying these overrides to retail. Preserve unrelated keys.'),
        preserved_user_settings=['controller mappings','memory cards','BIOS paths','audio device','volume'],
        source='tools/emulator_profile.py')
    (output/FILES[0]).write_text(json.dumps(manifest,indent=2)+'\n',encoding='utf-8')
    ini=['; BAG2CE companion profile. Merge into the selected game profile, not global settings.',
         '; Enable OPTIONS > TWEAKS > WIDESCREEN in the game. See EMULATOR_SETTINGS.txt.']
    for section, values in SETTINGS.items():
        ini+=['',f'[{section}]']
        for key,value in values.items():
            ini.append(f'{key} = {str(value).lower() if isinstance(value,bool) else value}')
    (output/FILES[1]).write_text('\n'.join(ini)+'\n',encoding='utf-8')
    (output/FILES[2]).write_text(
        'BAG2CE emulator companion settings\n\n'
        'The BIN/CUE and binary patch cannot set emulator preferences. Merely putting\n'
        'these files next to a disc does not apply them. A patcher/launcher must read\n'
        'EMULATOR_SETTINGS.json and apply its settings, or the player must merge the\n'
        'INI into DuckStation\'s selected per-game configuration. Close DuckStation\n'
        'before editing its configuration and preserve unrelated keys.\n\n'
        'DuckStation per-game files live in its user directory under gamesettings.\n'
        'The normal serial is SLUS-01159, shared with the retail game. Prefer a\n'
        'separate portable profile or custom game serial when both are installed.\n'
        'Do not overwrite a player\'s global settings, bindings, BIOS or memory cards.\n\n'
        'Set the game\'s OPTIONS > TWEAKS > WIDESCREEN to ON. DuckStation must use\n'
        '16:9 with Widescreen Rendering OFF. Force 4:3 for FMVs is enabled.\n'
        'Automatically Resize Window is on so the window takes that shape. A 4:3-shaped\n'
        'window shows the 16:9 picture as a band with black bars above and below, and\n'
        'aspect Auto shows it squeezed: both look like no widescreen at all.\n'
        'For 4:3 play, turn the in-game setting OFF and set emulator aspect to 4:3.\n\n'
        'Audio: Cubeb, resampling, 20 ms buffer, minimal output latency. Increase\n'
        'the buffer to 30 or 50 ms if it crackles. Actual latency and stability\n'
        'depend on the output device. Volume and output-device choices are retained.\n\n'
        'Include all three companion files in downloads and derived build bundles.\n'
        'BUILD.json hashes them; the JSON also identifies the exact source disc.\n',encoding='utf-8')
    return {name:sha(output/name) for name in FILES}


def verify(output, expected):
    if set(expected)!=set(FILES): raise ValueError('Missing or unknown emulator companion file')
    for name,digest in expected.items():
        if sha(Path(output)/name)!=digest:
            raise ValueError(f'Emulator companion changed since build: {name}')
