"""build.py [out]: compiles own/shared, own/ships and the tests here, links ships_test.exe. It runs fn_tools/ora/mybuild.py with three changes: only our tests and the common
harness instead of every writer's, the include folders of the Lua types, our object folder. '-' as out = only compile.   Run the result: python ../writer/capped.py ships_test.exe ships [name]"""
import os,sys,re
H=os.path.dirname(os.path.abspath(__file__)); G=os.path.abspath(H+'/../../..'); S=os.path.abspath(G+'/..'); O=S+'/fn_tools/ora'; out=sys.argv[1] if len(sys.argv)>1 else 'ships_test.exe'
t=open(O+'/mybuild.py',encoding='utf8').read()
def sub(a,b):
    global t
    assert a in t,a; t=t.replace(a,b,1)
sub("T=os.path.basename(out)=='test.exe'","T=True; F+=['/I%s/guest64/clean/gen_src/'%SUB+d for d in('modules/lua_cpp','modules/gui','modules')]; out=OUT")
sub("['../tests/writer']","['../tests/ships','../tests/writer']")
sub("sorted(glob.glob(G+'/clean/own/%s/*.cpp'%d))","[f for f in sorted(glob.glob(G+'/clean/own/%s/*.cpp'%d)) if 'writer' not in d or f.endswith('harness.cpp')]")
g={'__name__':'__main__','__file__':O+'/mybuild.py','SUB':S,'OUT':'-' if out=='-' else G+'/clean/tests/ships/'+out}
os.environ['SUBJECTS']='shared ships'; sys.argv=['mybuild.py',G,out]
exec(compile(t,'mybuild.py','exec'),g)
