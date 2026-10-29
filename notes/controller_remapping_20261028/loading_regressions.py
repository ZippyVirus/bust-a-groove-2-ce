from pathlib import Path
source=Path('notes/options_popup_20261027/loading.py').read_text()
source=source.replace("row['clock']>750", "(row['clock']>750 or label=='hamm_conditional_vs')")
pos=source.index('for index,label,conditional')
exec(source[:pos]);HERE=ROOT/'notes/controller_remapping_20261028'
def call(tool,**args):
 if tool in ('read_memory','write_memory'):
  a=int(args['address'],16)
  if 0x8005e2e0<=a<0x8008d2f8:args['address']=hex(a+0x14a0)
 with NativeMCP() as c:r=c.call(tool,args)
 if r.get('isError'):raise RuntimeError(r)
 value=json.loads(r['content'][0]['text']);log.append(dict(tool=tool,args=args,result=value));return value
exec(source[pos:])
