def f43f4(a0):
    if not (1<=a0<=0x24): return -1
    if a0>=0x1d: return 0x723-a0
    a1=0; v1=1; a1+=v1
    while a1<a0:
        v1+=1
        if v1>=0x1d: break
        a1+=v1
    v1-=1; a1-=a0
    return (v1<<8)+a1
def f4394(a0):
    if not (1<=a0<=0x1c): return -10
    if a0>=0x16: return a0+7
    a1=0; v1=1; a1+=v1
    while a1<a0:
        v1+=1
        if v1>=0x16: break
        a1+=v1
    return v1+a0
if __name__=='__main__':
  for i in range(1,36):
    r=f43f4(i); print(i, 'row',r>>8,'col',r&0xff,'next',f4394(i))
