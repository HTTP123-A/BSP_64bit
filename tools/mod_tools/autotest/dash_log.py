r"""dash_log.py FLIGHT_CASE_DIR : after an install, gives the progress page a real log of exactly the installed DLL + ini (analysis\progress_logs)."""
import sys,os,time,hashlib,shutil
M=r'C:\BSP\Battlestation Pacifics\MOD'; G=r'C:\BSP\BSP_Source\out\game'; md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest()[:8].upper()
d=md(G+r'\bsp_ultra.dll'); log=os.path.join(sys.argv[1],'bsp_ultra.log'); t=open(log,errors='replace').read().upper()
assert 'BSP_ULTRA LOADED MD5 '+d in t,'this flight used another DLL'
o=M+r'\analysis\progress_logs'+'\\'+d+time.strftime('_%Y%m%d_%H%M%S_')+'INSTALLED'
shutil.copyfile(log,o+'.log'); shutil.copyfile(G+r'\bsp_ultra.ini',o+'.ini'); print('OK',o)
