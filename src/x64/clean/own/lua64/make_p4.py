# makes this folder from the proved 64-bit port (MOD\migrate\lua\vm64\src): same C source, but every object in memory has the exe's 32-bit layout.
# pointers inside objects: 4 bytes (__ptr32 __uptr, named P32), size_t and ptrdiff_t: 32 bits, function pointers: addresses of the exe.   python make_p4.py <vm64 folder> <libs.tsv>
import re,sys,os
V=sys.argv[1]; D=os.path.dirname(os.path.abspath(__file__))
C='lapi lauxlib lbaselib lcode ldebug ldo ldump lfunc lgc llex lmathlib lmem lobject lopcodes lparser lstate lstring lstrlib ltable ltablib ltm lundump lvm lzio'.split()
H='lapi lauxlib lcode ldebug ldo lfunc lgc llex llimits lmem lobject lopcodes lparser lstate lstring ltable ltm lua luaconf lualib lundump lvm lzio vm64_num vm64_i10tab'.split()
F={}
for f in [c+'.c' for c in C]+[h+'.h' for h in H]+['vm64_num.c']: F[f]=open(V+'/src/'+f,encoding='latin1').read().replace('\r','')
def sub(f,a,b,n=1,rx=False):
    k=len(re.findall(a,F[f])) if rx else F[f].count(a); assert k==n if n else k,(f,a,k); F[f]=re.sub(a,b,F[f]) if rx else F[f].replace(a,b)
field=re.compile(r'^(\s+(?:const )?(?:struct )?\w+) +(\*+)\s*(\w+(?:\[\w+\])?;)',re.M)
def ptr(t): return field.sub(lambda m:m[1]+' '+'* P32 '*len(m[2])+m[3],t)
for f in('lobject.h','lstate.h'): F[f]=ptr(F[f])
F['lstate.h']=re.sub(r'^(\s+)StkId\s+(\w+;)',r'\1TValue * P32 \2',F['lstate.h'],flags=re.M); sub('lobject.h','GCObject *next; lu_byte tt','GCObject * P32 next; lu_byte tt'); sub('lobject.h','GCObject *gclist; \\','GCObject * P32 gclist; \\'); sub('lobject.h','struct Table *env\n','struct Table * P32 env\n')
sub('lzio.h','  char *buffer;','  char * P32 buffer;')
i=F['lua.h'].index('struct lua_Debug {'); F['lua.h']=F['lua.h'][:i]+ptr(F['lua.h'][i:]); i=F['lauxlib.h'].index('typedef struct luaL_Reg'); F['lauxlib.h']=F['lauxlib.h'][:i]+F['lauxlib.h'][i:].replace('const char *name;','const char * P32 name;',1)
sub('lua.h','typedef int (*lua_CFunction) (lua_State *L);','typedef unsigned int lua_CFunction;  /* address in the exe: int __fastcall f(lua_State*) */')
sub('lua.h','typedef void * (*lua_Alloc) (void *ud, void *ptr, size_t osize, size_t nsize);','typedef unsigned int lua_Alloc;  /* address in the exe */')
sub('lua.h','typedef void (*lua_Hook) (lua_State *L, lua_Debug *ar);','typedef unsigned int lua_Hook;  /* address in the exe */')
for t in('Proto','TString','GCObject'):
    for f in C:
        f+='.c'; F[f]=re.sub(r'(luaM_\w+\((?:[^;]|\n)*?, ?)'+t+r' \*(?=[,)])',r'\1'+t+' * P32',F[f]); F[f]=F[f].replace('sizeof(%s *)'%t,'sizeof(%s * P32)'%t)
sub('lstring.c','GCObject **newhash','GCObject * P32 *newhash'); sub('lfunc.c','GCObject **pp','GCObject * P32 *pp'); sub('lgc.c','GCObject **p = ','GCObject * P32 *p = '); sub('lgc.c','static GCObject **sweeplist (lua_State *L, GCObject **p,','static GCObject * P32 *sweeplist (lua_State *L, GCObject * P32 *p,')
F['ldebug.c']=F['ldebug.c'].replace('const char **name','const char * P32 *name').replace('const char *name = NULL;','const char * P32 name = NULL;')
F['lparser.c']=F['lparser.c'].replace('TString *, MAX_INT','TString * P32, MAX_INT'); F['lundump.c']=F['lundump.c'].replace('n,Proto*)','n,Proto * P32)').replace('n,TString*)','n,TString * P32)')
F['lfunc.h']=F['lfunc.h'].replace('sizeof(TValue *)','sizeof(TValue * P32)')
import re as _r; F['lstate.h']=_r.sub(r'\n  unsigned short baseCcalls;[^\n]*','',F['lstate.h'],count=1)   # came after 5.1.1: would move the hook fields
# a 4-byte pointer given to '...' leaves the upper half of the argument undefined: widen it
sub('lauxlib.c','ar.name, extramsg)','(const char *)ar.name, extramsg)',2); sub('ldebug.c','op, kind, name, t)','op, kind, (const char *)name, t)',1); sub('lundump.c','precompiled chunk",S->name,why)','precompiled chunk",(const char *)S->name,why)',1)
# calls out of the block
sub('ldo.c','(*curr_func(L)->c.f)(L)','lua64_callC(L, curr_func(L)->c.f)'); sub('ldo.c','(*hook)(L, &ar)','lua64_callhook(L, hook, &ar)'); sub('ldo.c','G(L)->panic(L)','lua64_callC(L, G(L)->panic)'); sub('ldo.c','exit(EXIT_FAILURE)','lua64_stop(lua64_unprotected_text)'); sub('ldo.c','    L->status = cast_byte(errcode);\n    if (G(L)->panic)','    lua64_unprotected(L, errcode);  /* the message + Lua call list to the log, before resetstack takes them */\n    L->status = cast_byte(errcode);\n    if (G(L)->panic)')
sub('lmem.c','(*g->frealloc)(g->ud, block, osize, nsize)','lua64_alloc(g->frealloc, g->ud, block, osize, nsize)'); sub('lstate.c','(*g->frealloc)(g->ud, fromstate(L), state_size(LG), 0)','lua64_alloc(g->frealloc, g->ud, fromstate(L), state_size(LG), 0)'); sub('lstate.c','(*f)(ud, NULL, 0, state_size(LG))','lua64_alloc(f, ud, NULL, 0, state_size(LG))')
# errors: lua64.cpp
t=F['ldo.c']; a=t.index('/* chain list of long jump buffers */'); b=t.index('void luaD_seterrorobj'); t=t[:a]+'/* struct lua_longjmp, luaD_rawrunprotected: lua64.cpp */\n'+t[b:]; a=t.index('int luaD_rawrunprotected'); b=t.index('/* }====',a); F['ldo.c']=t[:a]+t[b:]
sub('ldo.c','    L->errorJmp->status = errcode;\n    LUAI_THROW(L, L->errorJmp);','    lua64_throw(L, errcode);')
# constant objects at the exe's addresses: table nodes point at them
t=F['ltable.c']; a=t.index('static const Node dummynode_'); b=t.index('};',a)+2; F['ltable.c']=t[:a]+t[b:]; sub('ltable.c',r'#define dummynode\s+\(&dummynode_\)','#define dummynode ((Node *)(uintptr_t)0xD586A8)',1,True)
sub('lobject.c',r'const TValue luaO_nilobject_ = .*;','',1,True); sub('lobject.h','LUAI_DATA const TValue luaO_nilobject_;',''); sub('lobject.h','(&luaO_nilobject_)','((const TValue *)(uintptr_t)0xD583A0)')
sub('lobject.c','sprintf(buff, "%p", va_arg(argp, void *))','sprintf(buff, "%08X", (unsigned int)(uintptr_t)va_arg(argp, void *))')
# functions this code pushes itself: addresses of the exe
for f,n,va in(('lstrlib.c','gmatch_aux',0xA62EE0),('lbaselib.c','luaB_auxwrap',0xA66ED0),('lbaselib.c','luaB_cowrap',0)):
    pass
sub('lstrlib.c','lua_pushcclosure(L, gmatch_aux, 3)','lua_pushcclosure(L, 0xA62EE0, 3)'); sub('lbaselib.c',r'lua_pushcclosure\(L, \w*auxwrap, 1\)','lua_pushcclosure(L, 0xA66ED0, 1)',1,True)
# left translated (their tables too): opening of the libraries, files, print, luaL_newstate
def cut(f,start,end):
    t=F[f]; a=t.index(start); b=t.index(end,a) if end else len(t); F[f]=t[:a]+t[b:]
# C functions of the libraries: name -> address of the exe (world_motion\libs\libs.tsv) -> native body
import csv
MAP={}
for r in csv.reader(open(sys.argv[2],encoding='utf-8'),delimiter='\t'):
    if len(r)>3 and r[1]=='Lua': f,_,n=r[3].partition(':'); MAP[f,n]=int(r[0],16)
# libs.tsv (MOD world_motion\libs) is gone from the disk and lacked most of the math library: the exe's mathlib table (luaL_Reg at 0xD57240, read 19/12 from the exe) is kept here.
# math_pow (0xA619A0) is left out on purpose: lua64.cpp names it by hand (math_pow_exe: the CRT's x87 pow, as the VM's ^).
for n,va in (('abs',0xA61640),('acos',0xA617C0),('asin',0xA61790),('atan2',0xA61820),('atan',0xA617F0),('ceil',0xA61870),('cosh',0xA61700),('cos',0xA616D0),('deg',0xA61A80),('exp',0xA61A50),('floor',0xA618A0),('fmod',0xA618D0),('frexp',0xA61AE0),('ldexp',0xA61B30),('log10',0xA61A20),('log',0xA619F0),('max',0xA61BE0),('min',0xA61B70),('modf',0xA61920),('rad',0xA61AB0),('sinh',0xA616A0),('sin',0xA61670),('sqrt',0xA61970),('tanh',0xA61760),('tan',0xA61730)): MAP.setdefault(('lmathlib.c','math_'+n),va)
N=[]
for f,tab in(('lbaselib.c','base_funcs'),('lbaselib.c','co_funcs'),('lmathlib.c','mathlib'),('lstrlib.c','strlib'),('ltablib.c','tab_funcs')):
    t=F[f]; a=t.index('static const luaL_Reg '+tab); N+=[(f,n) for n in re.findall(r'\{"\w+", (\w+)\}',t[a:t.index('};',a)])]
N+=[('lbaselib.c',n) for n in('ipairsaux','luaB_next','luaB_auxwrap','luaB_pairs','luaB_ipairs','luaB_newproxy')]+[('lstrlib.c','gmatch_aux')]
gone=('luaB_print','luaB_loadfile'); L={}
for f,n in N:
    if n in gone: continue
    n2=n if (f,n) in MAP else {'luaB_auxwrap':'auxwrap'}.get(n,n)
    if (f,n) in MAP: L[MAP[f,n]]=n2
    else: print('not in the exe:',n)
for f,n in(('lbaselib.c','static int luaB_print'),('lbaselib.c','static int luaB_loadfile')):
    t=F[f]; a=t.index(n); F[f]=t[:a]+t[t.index('\n}\n',a)+3:]
t=F['lbaselib.c']; a=t.index('static const luaL_Reg base_funcs'); F['lbaselib.c']=t[:a]+t[t.index('};',a)+2:]
cut('lbaselib.c','static const luaL_Reg co_funcs',None); cut('lmathlib.c','static const luaL_Reg mathlib',None); cut('lstrlib.c','static void createmetatable',None) if 'static void createmetatable' in F['lstrlib.c'] and F['lstrlib.c'].index('static void createmetatable')<F['lstrlib.c'].index('static const luaL_Reg strlib') else cut('lstrlib.c','static const luaL_Reg strlib',None); cut('ltablib.c','static const luaL_Reg tab_funcs',None)
cut('lauxlib.c','typedef struct LoadF','typedef struct LoadS'); cut('lauxlib.c','static void *l_alloc',None)
open(D+'/natives.inc','w',newline='\n').write(''.join('{0x%X, &%s},\n'%(v,n) for v,n in sorted(L.items())))
sub('luaconf.h','#define LUA_INTEGER	ptrdiff_t','#define LUA_INTEGER	int'); sub('luaconf.h','#define luai_numpow(a,b)	vm64_pow(a,b)','#define luai_numpow(a,b)	crt2008_pow(a, b, vm64_pc == 24 ? 0x7F : 0x27F)')
# "T * P32" -> "P32P(T)": lua64.cpp spells it __ptr32 __uptr for MSVC (the same tokens as before) and a 4-byte handle class for gcc/clang
_TY=r'(?:(?:const|struct) )*(?:P32P\((?:[^()]|\([^()]*\))*\)|\w+)'; _P32=re.compile(r'('+_TY+r') \* P32\b')
def p32types(t):
    prev=None
    while prev!=t: prev=t; t=_P32.sub(lambda m:'P32P(%s)'%m[1],t)
    return t
for f,t in F.items():
    t=p32types(t); t=re.sub(r'^#include [<"](?!l|vm64)[^\n]*\n','',t,flags=re.M); open(D+'/'+f,'w',encoding='latin1',newline='\n').write(t)
print(len(F),'files')
