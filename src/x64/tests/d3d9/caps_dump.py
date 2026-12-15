# caps_dump.py [d3d9.dll] : builds the 32-bit tool, writes d3d9/caps_table.inc
import os,subprocess,sys
H=os.path.dirname(os.path.abspath(__file__)); G=os.path.dirname(os.path.dirname(H)); O=G+'/out/d3d9_test'; os.makedirs(O,exist_ok=True)
env=dict(l.rstrip('\n').split('=',1) for l in open(G+'/proto/env32.txt',errors='replace') if '=' in l); P=env[next(x for x in env if x.upper()=='PATH')].split(';')
cl=next(p+'/cl.exe' for p in P if os.path.exists(p+'/cl.exe'))
subprocess.run([cl,'/nologo','/std:c++20','/EHsc','/O1','/w','/D_CRT_SECURE_NO_WARNINGS',H+'/caps_dump.cpp','/Fo'+O+'/caps_dump.obj','/Fe'+O+'/caps_dump.exe'],env=env,check=True)
subprocess.run([O+'/caps_dump.exe',sys.argv[1] if len(sys.argv)>1 else r'C:\BSP\Battlestation Pacifics\MOD\_backup_game32\out_game_20261214\d3d9.dll',G+'/d3d9/caps_table.inc'],cwd=O,check=True)
