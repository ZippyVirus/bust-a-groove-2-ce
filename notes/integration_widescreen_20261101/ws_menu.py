from ws_common import *
drv.boot(speed=2)
print('flag at boot', hex(flag()))
snap('01_title_off')
v = turn_on(); print('flag after ON', hex(v))
snap('14_options_on')
print('rows', drv.read(0x80191AD5, 1), 'page', drv.read(0x8009E58C, 1))
drv.options_row(4); snap('15_row4'); 
sheet(['01_title_off','10_tweaks_off','11_popup','12_popup_on','13_tweaks_on','14_options_on'], 'sheet_menu')
call('pause') 
