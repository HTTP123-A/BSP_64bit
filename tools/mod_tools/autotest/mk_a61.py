"""python mk_a61.py DLLMD5 n0_base=MD5 n1_undecided=MD5 n2_memory=MD5 n3_multiplayer=MD5 n4_writers=MD5   (MD5s from L's MESSAGE, at least 8 digits, not from the files)
Writes a61.json (LG, the ladder: stops at the first group that fails) and a61lap.json (laptop: base ini, menus, other missions), ends the A60 laptop plan and starts both."""
import sys,json,hashlib,subprocess,os,time
A=os.path.dirname(os.path.abspath(__file__)); D=r'C:\BSP\Battlestation Pacifics\MOD\pipeline\staged_a61'; dll=sys.argv[1].upper()[:8]; M={k:v.upper()[:8] for k,v in (x.split('=') for x in sys.argv[2:])}
md=lambda f:hashlib.md5(open(f,'rb').read()).hexdigest().upper()[:8]
assert md(D+r'\bsp_ultra.dll')==dll,'DLL hash differs'
for k,v in M.items(): assert md(D+'\\'+k+'.ini')==v,k+' hash differs'
F=lambda t,i,m,c,mi,**k:dict(tag=t,ini=i+'.ini',inimd5=M[i],machine=m,copy=c,missions=mi,must_not_log=['REFUSED'],prio=450,**k)
five='IJN01+USN01+USN21+USN03+USN05'; alt='IJN01+IJN36+USN21+USN03+USN05'
N0=[['AUTOTEST_A61M.md','A61M_N0 CLEAN'],['AUTOTEST_A61N.md','A61N_BASE CLEAN'],['AUTOTEST_A61NL.md','A61NL_BASE CLEAN']]   # DX11 13/12 12:40: n1 laptop, n2 LG, n3 main in parallel once n0 is clean on one machine
L=[F('BASE','n0_base','lggram','game_big4a54',five,startup=True,go_on=True),F('G2','n2_memory','lggram','game_big4a54',five,startup=True,go_on=True,after=N0),F('G1R','n1_undecided','lggram','game_big4a54','',startup=True,only_startup=True,go_on=True,after=N0),F('G3','n3_multiplayer','lggram','game_big4a54',alt,startup=True,go_on=True,after=N0)]
json.dump(dict(name='A61N',dir='staged_a61',dll=dll,ok=[dll],steps=L),open(A+r'\a61.json','w'),indent=1)
json.dump(dict(name='A61NL',dir='staged_a61',dll=dll,ok=[dll],steps=[F('BASE','n0_base','laptop','game_big3','BSM01+IJN37+CHG08+IJN15+USN05',menu=True,go_on=True),F('G1','n1_undecided','laptop','game_big3',alt,go_on=True,after=N0)]),open(A+r'\a61lap.json','w'),indent=1)
for n in ('a61','a61lap'):
    p=subprocess.Popen([sys.executable,'-u','fly_build.py',n+'.json'],cwd=A,stdout=open(A+f'\\{n}.out.txt','w'),stderr=open(A+f'\\{n}.err.txt','w'),creationflags=0x08000000|0x200,env=dict(os.environ,PYTHONIOENCODING='utf-8')); print(n,'PID',p.pid)
print('Both wait for DX11\'s line with',dll,'in MAIN_DLL_OK.txt. End the A60 laptop plan (fly_build.py a60lap.json) by its PID when that line is there.')
