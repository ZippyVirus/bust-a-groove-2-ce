import sys,subprocess
# python ctx.py exe ADDR [before after]
m=sys.argv[1]; a=int(sys.argv[2],16); b=int(sys.argv[3]) if len(sys.argv)>3 else 12; f=int(sys.argv[4]) if len(sys.argv)>4 else 8
print(subprocess.run([sys.executable,'d.py',m,'%X'%(a-4*b),str(b+f)],capture_output=True,text=True).stdout)
