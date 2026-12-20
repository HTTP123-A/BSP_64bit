# python prep5.py COPY : stage 5 (A61 n4 without 4F8530 + 4F8710) into a laptop copy
import sys,shutil,os,re
sys.path.insert(0,r'C:\BSP\Battlestation Pacifics\MOD\hybrid\tools'); import make_test_copy as MT
A63='a63' in sys.argv; D=r'C:\BSP\Battlestation Pacifics\MOD\pipeline\staged_a6'+('3' if A63 else '1'); C=r'C:\BSP\Battlestation Pacifics\MOD\hybrid\out'+'\\'+sys.argv[1]; f=C+r'\bsp_ultra.ini.new'
shutil.copy2(D+(('\\bsp_ultra.ini' if 'off' in sys.argv else '\\w5_writers.ini') if A63 else r'\n4_writers.ini'),f); MT.ini_set(f,'crash','no_gpf_box','1'); MT.ini_set(f,'crash','dump_dir','D:\\BSP_dumps\\'+sys.argv[1])
v=re.search(r'(?ms)^\[lift_lab\].*?^skip=([^\r\n]*)',open(f,encoding='utf-8-sig').read())[1]
if not A63: MT.ini_set(f,'lift_lab','skip',v+',0x4F8530,0x4F8710'+(','+sys.argv[2] if len(sys.argv)>2 else ''))
os.replace(f,C+r'\bsp_ultra.ini'); shutil.copy2(D+r'\bsp_ultra.dll',C+r'\d.new'); os.replace(C+r'\d.new',C+r'\bsp_ultra.dll')
t=open(C+r'\bsp_ultra.ini',encoding='utf-8-sig').read(); print(re.findall(r'(?m)^(?:writers|multiplayer|memory|undecided)=.*',t),t.count('0x4F8530'))
