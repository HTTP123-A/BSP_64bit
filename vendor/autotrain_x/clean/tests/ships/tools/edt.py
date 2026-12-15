import os,json
os.chdir(r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\ships64\clean')
T='tests/ships/ships_test.cpp'; M='tests/ships/make_cases.py'; O='own/ships/'
def ed(f,*r):
    t=open(f,encoding='utf8').read()
    for a,b in r:
        assert a in t,(f,a); t=t.replace(a,b)
    open(f,'w',encoding='utf8',newline='\n').write(t)
def reg(*mods):
    p='modules.json'; t=open(p,encoding='utf8').read().rstrip(); t=t[:t.rindex('}')].rstrip(); j=json.loads(t+'\n}')
    for m in mods:
        if 'ship_'+m not in j: t+=',\n "ship_%s": {\n  "own": "ships/%s.cpp",\n  "inc": [\n   "modules/lua_cpp",\n   "modules/gui",\n   "modules"\n  ]\n }'%(m,m); open('replace.ini','a',newline='\n').write('ship_%s=0\n'%m)
    json.loads(t+'\n}\n'); open(p,'w',encoding='utf8',newline='\n').write(t+'\n}\n')
