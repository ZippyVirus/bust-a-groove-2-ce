"""Offline generated-source validation; does not control or reload a browser."""
import json,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(ROOT/'tools'))
import bag2font
html=(bag2font.DEFAULT_OUT/'BAG2_Lettering_Studio.html').read_text(encoding='utf-8')
script=html[html.index('<script>')+8:html.index('</script>')]
subprocess.run(['node','--check'],input=script,text=True,encoding='utf-8',check=True)
data,_=json.JSONDecoder().raw_decode(script[script.index('const FONT=')+len('const FONT='):])
assert data['palettes']==bag2font.lettering_palettes()
assert 'value="select-single"' in html and 'value="select-double"' in html
assert 'Frida select label' not in html
print('Generated Studio: JavaScript syntax, both native presets and exact retail palettes verified')
