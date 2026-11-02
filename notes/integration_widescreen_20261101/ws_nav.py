from ws_common import *
call('continue')
print('state', drv.state(), 'row', drv.read(0x80191AD5, 1), 'flag', hex(flag()))
snap('20_options_16x9check')
drv.tap('Cross', 1.0); snap('21_debug')
print('page', drv.read(0x8009E58C, 1), 'row', drv.read(0x80191AD5, 1))
