import sys,os
P=r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\guest64_script\clean\port.py'
os.chdir(os.path.dirname(os.path.dirname(P)))
s=open(P,encoding='utf-8').read().replace("if 'error' in l]","if 'error' in l or ': note' in l or 'warning C4' in l]").replace('[:12]','[:40]')
for m in sys.argv[1:]:
    sys.argv=[P,'build',m]
    try: exec(compile(s,P,'exec'),{'__name__':'__main__','__file__':P})
    except SystemExit: pass
