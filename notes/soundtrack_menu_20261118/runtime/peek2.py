import sys, json
sys.path.insert(0, __import__('os').path.dirname(__file__))
from st import *   # noqa
for name, a, n in [('state', STATE, 4), ('marker', MARKER, 1), ('submenu', SUBMENU, 1), ('popup', 0x80191AB9, 1),
                   ('leaving', 0x80191AA8, 1), ('soundrow', SOUND_ROW, 1), ('trans', 0x80191BE4, 4),
                   ('page', 0x8009E58C, 1)]:
    print(name, read(a, n))
print('head', rt(0x800A0000, 32).hex())
print('row code', rt(0x800A6600, 64).hex())
