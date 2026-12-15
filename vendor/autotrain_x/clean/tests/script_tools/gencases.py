# gencases.py: facts for the script test from the machine code: which arguments a script function reads (and as what), and how the game functions it calls are called
import json,re,io,contextlib,glob,sys,struct
import ess as E
from ess import F,nm,unk,ess
W="C:/BSP/Battlestation Pacifics/MOD/agents/sub/guest64_script/clean/"
rows={}
for f in glob.glob(W+'own/script/*.cpp'):
    for a,n in re.findall(r'ROW\(0x([0-9A-F]+)(?:, CC_FASTCALL)?, (?:\(.*?\), )?"([^"]+)"',open(f).read()): rows[int(a,16)]=n
# functions of the game that run for real: Lua, strings, C library, mathematics and tiny ones
REAL=set(int(x,16) for x in '8F41A0 8F3710 8F2260 8F0DF0 43D8F0 8F8530 8F84D0 8F8610 8F8680 8F84A0 695870 B64640 B646E0 B64780 941FA0 9426D0 942CB0 945C30 949610 9481A0 946D70 9442A0 438E10 43D870 949750 945850 945A20 5826B0 58D860 58D930 4C8B80 4263B0 4261A0 88B7B0 7656E0 88B6D0 765590 88A900 450540 432050 5297C0 449AF0 4323D0 4322D0 927B40 8C9350 442220 435C40 449AF0 43EC50 6EDF00 426060 413920 4134F0 4142E0 414DB0 41E870 4260B0 42B2F0 42D0D0 42D2E0 467050 85DC80 B63D50 470470 4704B0 75B430 7EDEB0 80FF80 888760 88A810 88B840 88BA30 8889C0 888AA0 6B7E30 6B7E50 887120 887370 8875F0 887670 41DD20 41DD40 431F40 419CC0 7B4E90 C336C0 7B8A80 80E7B0 41E350 888960 888BE0 888D20'.split())
def isreal(t): return t!=0xB69D40 and t in REAL or 0xA60000<=t<0xA70000 or 0xB65000<=t<0xB6A200 and t!=0xB69D40 or 0xBD0000<=t<0xBD2000 or 0xBF0000<=t<0xCE0000 and t not in (0xC56CF0,0xBF6713)
# content of pointer arguments; first two letters = ecx, edx.  . as it is  - not compared  s String  c text  3 8 m # floats (m = 16, # = 12)  T target  M message   results: o float  O place  q byte  X target  B box  H hit
SPEC={0x74FAB0:'..',0xBF6713:'--',0x77D600:'.-.T.',0x77C2A0:'.-M..',0x770B50:'.-.M',0x88B1B0:'--.c',0x711210:'.-.s',0x72C170:'...33..',0x89A390:'s.',0x9290A0:'.-s...',0x9291D0:'.--',0x903860:'.-3o',0x98ADD0:'.-33.H.',0x98B450:'.-33',
0x4C7730:'.-3...',0x4CA760:'.-33',0xB0EA20:'.-8',0x741E90:'.-m',0x74E8F0:'.-oooooo',0x74E9C0:'.-oooooo',0x7AF800:'.-O.',0x8110F0:'.-3',0x467170:'c-',0x88A330:'.-c',0x84ACB0:'.-..c',0xC56CF0:'.-#',
0x6BD800:'--..',0x928630:'--..',0x4E5980:'--.',0xA38DA0:'n-',0xB69D40:'--s.',0x6C4780:'.-...',0x861C20:'.-...',0x6E6210:'n-',0x6E6270:'n-',0x95BA60:'nn',0x964790:'n-',0x874D00:'n-',0x925F20:'n-',0x7ED880:'.--'}
SPEC.update({5011248: '.-3.OO', 7455984: '.-3', 4758592: '--3', 4964640: '.-33OOOq', 4625536: '.-c', 8419920: '--', 8498496: '--.c', 4527264: '.-.c', 4529040: '.-.c', 4528784: '.-.c-----', 4479536: '.-.c', 5446400: '.-.s...s..-c.', 5421488: '.-.c.', 7555184: '.-.s-', 7555520: '.-.s-', 7556688: '.-.s-', 7553008: '.-...s-', 7555856: '.-.s', 7556080: '.-.s', 7553184: '.-o', 4471344: '.-III.', 8024176: '.-....s-', 7985264: '.-...s-', 8025328: '.------...s-', 8028544: '.-s..', 8013008: '.--', 9485728: '.-.c', 9485872: '.-.c', 9486016: '.-.c', 9486272: '.-s', 9498080: '.-.s..', 8373440: '.-s', 8375232: '.-ssss', 8374768: '.-sss.', 6574432: '..', 9503872: '.-.s.', 9498848: '.-.s.', 9499280: '.-.s.', 9498896: '.-.s.', 9498944: '.-.s.', 9498992: '.-.s.', 9499040: '.-.s.', 9499088: '.-.s.', 9499136: '.-.s.', 9499184: '.-.s.', 9499232: '.-.s.', 9488384: '.-.s', 9488496: '.-.s', 9488608: '.-.s', 9488720: '.-.s'})
SPEC.update({0x8DBF40:'--.c',0x8E1F80:'.-ss..',0x8DF9B0:'.-s.',0x8DF5D0:'.-s...',0x8DFC00:'.-s.',0x8DDD30:'.-s...',0x8E20D0:'.-ss.',0x8E2200:'.-ss.',0x690FD0:'.-s.',0x770870:'.-s',0x692FB0:'.-s',0x690C30:'.-s',0x690B20:'.-s',0x690B00:'.-s',0x68E600:'.-s',0x68E5B0:'.-S'})
SPEC.update({0x74FBB0:'.s',0x7505C0:'T-.',0x750790:'.-Ds',0x88B4B0:'.-s.',0x85ABA0:'.-..'})
SPEC.update({0x5A4020:'.-.c.',0x8CAEE0:'.-R1',0x5A16F0:'.-R1',0x5A5070:'.-O..',0x69FA40:'.-R1',0x52B400:'.-.A.c',0x52B780:'.-...c.c..',0x52B620:'.-...c.c',0xB72270:'.-s.',0xB72300:'.-ss',0xB6E750:'.-s.',0x5B9BA0:'.-..s',0x8D0060:'.-..s.',0x6A33F0:'.-.LL',0x450750:'.-L',0x794750:'P-......',0x976CB0:'.-V..',0x979670:'.-V..',0x77EDF0:'.-1',0x980C10:'.-ss-----',0x980D30:'.-ss',0x980E00:'.-ss',0x8E2E50:'n-..',0x8C9F80:'--'})
SPEC.update({0xBE0980:'.-s.',0xAA0D30:'.-s',0xAA5840:'.-s..',0x95BA60:'nn',0xBBDF60:'.-s',0x880220:'.-s',0x709620:'n3',0x4A5F30:'.------',0x49DC00:'.------',0x49DE90:'.-s',0x706760:'.-s.',0x706FC0:'.-s.',0x76A9F0:'.-M.',0x4D0640:'.-Rs',0x90ED90:'.-.s.',0x8E9FD0:'.--',0x8EAB00:'.-.-',0x8EDDC0:'.-.-',0x68A670:'.-ZZ',0x8003B0:'--.',0x8C8B80:'.-',0x437BD0:'.-'})
SPEC.update({0x694A60:'..',0x941D30:'n3.---',0x4691B0:'.-c',0x4C6BA0:'.-cc.',0x4C6BE0:'.-cc3.',0x46AAB0:'.-',0x949530:'.-G.F......s7s..'})
RES={0x941D30:'z',0x4691B0:'r',0x4C6BA0:'p',0x4C6BE0:'p',0xAA5840:'p',0x437F50:'p',0x439100:'t',0x8C9F80:'p',0xB72270:'p',0xB72300:'p',0xB6E750:'p',0x432650:'p',0x4BEC00:'p',0x77EDF0:'p',0x7505C0:'p',0x8DBF40:'i',0x54D3C0:'i',0x68E5B0:'O',0x81AD40:'i',0x80E130:'i',0x90C800:'i',0x90C870:'i',0x90C8E0:'i',0x90C950:'i',0x415870:'i',0x6BD800:'O',0x928630:'N',0x4E5980:'N',0x71BE40:'p',0x964790:'p',0x467170:'p'}      # O = its out argument (ecx), N = a new object
PURE=set(int(x,16) for x in '941D30 4691B0 4D1100 4C12B0 437F50 424C40 BBE290 439100 68A670 B72270 B72300 B6E750 432650 5547D0 794750 8C9F80 5A16F0 980E00 7B92E0 70D070 8DBF40 4E1CA0 690B00 68E600 68E5B0 54D3C0 71C4F0 489C40 4BC120 469480 81AD40 80E130 90C800 90C870 90C8E0 90C950 4BEC00 425D10 7F8D60 5CD160 5CD240 645160 443A30 4B4750 7FC4C0 88B1B0 903860 98ADD0 98B450 4C7730 74E8F0 74E9C0 7AF800 467170 42E630 521EA0 6BCD20 6BF5C0 6BF620 6E6210 6E6270 6F1F90 70EB00 71BE40 71EB60 778890 7788B0 7788D0 779B60 7AC9D0 7BCC80 7ED880 7EE150 80E490 80FC30 852820 923BE0 953920 953A60 964790 BD2F10 415870 4BCA50 6E8250 928630 4E5980 6BD800'.split())
stubs={}
def note(t):
    if t in stubs or isreal(t): return
    d=F(t) or {}
    if not d.get('calls') and (d.get('n') or 0)<=6 and t not in SPEC and t!=0xBF6713: return
    p=d.get('pops'); p=unk(t) if p is None or p<0 else p
    r=str(d.get('res') or '-'); x=''.join(q[1] for q in (d.get('xin') or []))
    s=SPEC.get(t) or (('.' if 'c' in x else '-')+('.' if 'd' in x else '-')+'.'*(max(p or 0,0)//4))
    stubs[t]=(s,RES.get(t) or ('f' if 'st' in r else 'b' if r=='al' else 'p' if r=='eax' else '-'),t in PURE)
FIXED={0x944680:'s,i,ut,n,n,n,n,n,s0,b',0x944FD0:'s,s0v,v,n',0x945450:'s,v,v,s',0x94C480:'w',0x946380:'s',0x946390:'s',0x8C44B0:'l',0x8C8F70:'i,i',0x8CC630:'i,i',0x8CC4B0:'i',0x8C61C0:'s,i',0x8C6490:'s,i',0x8D0140:'b,s',0x8EA610:'t',0x8EB350:'i',0x8EE410:'i,t',0x8C5B80:'t',0x8C5CD0:'t',0x8C3FE0:'i,s,i',0x8C3170:'s,b',0x8C3410:'s',0x8C1B10:'i,U,s',0x8C20D0:'i,i,s,s,i,i',0x8CA010:'s',0x8CA1F0:'s,b,b,b',0x8CA450:'s',0x8D1340:'b,s,nb,n',0x8D0430:'i,n,s,n',0x8D08B0:'i,sS,u,u',0x8D0EA0:'sS,u,u',0x8CFE40:'u,b',0x8C6760:'s,s,t',0x8C6990:'s,s',0x8C6BB0:'s,s',0x8BFA70:'v,v,n',0x8C0F90:'i,v',0x8CEFC0:'u,i',0x8CF350:'u,i,b',0x8C9730:'u,s0,s,t,n',0x8CD440:'i0,i0,s,s,s,b,utL,utL',0x8CDD60:'i0,i0,s,tL,tL,t',0x8CE510:'i0,i0,s,tL,tL,t',0x8BD340:'i0,i0,s,s0,b,b',0x8BD900:'i0,i0,s,s0,b,b',0x8D2850:'s',0x8B16E0:'s,i,n,s,n,s',0x8B0C10:'i,s,i,s,b',0x8B0E10:'i,s,i,s,b',0x8B1010:'i,s,i,s,b',0x8B4270:'u,n,b,n,s,i,s',0x8B4DA0:'ut,n,b,n,s,i,s',0x8B60C0:'u,b,n,s,i,s',0x8B2CC0:'u,b,b'}
cases=[]
for va,name in sorted(rows.items()):
    b=io.StringIO()
    with contextlib.redirect_stdout(b): ess(va)
    t=b.getvalue(); A={}
    def add(k,c): A.setdefault(int(k),set()).add(c)
    for pat,c in ((r'\bunit\((\d+)\)','u'),(r'ptrfield\((\d+)\)','u'),(r'\bnum\((\d+)\)','n'),(r'\bint\((\d+)\)','i'),(r'\bbool\((\d+)\)','b'),(r'text\((\d+)\)','s'),(r'ReadVector3@888760\(ecx=[^,]*, edx=arg(\d+)','v'),(r'ReadCommandTarget@88A810\(ecx=[^,]*, edx=arg(\d+)','t'),(r'IsNil[^(]*\(ecx=arg(\d+)','0'),(r"GetByName\w*@\w+\(ecx=arg(\d+)",'u'),(r'IsEntityHandle\w*@\w+\(ecx=arg(\d+)','u')):
        for k in re.findall(pat,t): add(k,c)
    if name in('SetPump','SetBeachFight','AddFire'): add(0,'u')
    if va in FIXED: A={k:set(x) for k,x in enumerate(FIXED[va].split(','))}
    n=max(A)+1 if A else 0
    for k in range(n): A.setdefault(k,{'i'})
    cases.append((va,name,','.join(''.join(sorted(A[k])) for k in range(n))))
    for a,q in (F(va) or {}).get('calls',[]): note(q)
src=''.join(open(f).read() for f in glob.glob(W+'own/script/calls*.h'))
for x in re.findall(r'<[^;{}]*?, 0x([0-9A-F]{6})>\(',src): note(int(x,16))
for x in (0x694A60,): note(x)
with open(W+'tests/script_data.inc','w',newline='\n') as o:
    o.write('// script functions: address, name, what it reads each argument as (u unit, n number, i integer, b boolean, s text, v place, t unit or place, 0 nil)\nstatic const Function kFunctions[] = {\n')
    for c in cases: o.write('    {0x%X, "%s", "%s"},\n'%c)
    o.write('};\n// functions of the game that only write down how they were called: ecx and edx, then the stack arguments; what they answer; true = a question, not written down\nstatic const Stub kStubs[] = {\n')
    for t in sorted(stubs): o.write('    {0x%X, "%s", \'%s\', %s, "%s"},\n'%(t,stubs[t][0],stubs[t][1],'true' if stubs[t][2] else 'false',nm(t).split('@')[0][:40]))
    o.write('};\n')
print(len(cases),len(stubs))
