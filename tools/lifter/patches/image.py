# image.py [--check]: the exe image the lifter and boot read = bsp_hybrid.exe + every change bsp_ultra.dll makes to its code at run time (image/sites.tsv, image/stubs.cpp).
# Writes obj/bsp_guest.exe and obj/bsp_guest.json (input, output, settings, every place). Same input = same bytes. Never touches the game folder.
#  --check: exit 1 when obj/bsp_guest.exe does not belong to the present exe, settings, stubs or site list.
import sys,os,struct,hashlib,subprocess,json,re,configparser
H=os.path.dirname(os.path.abspath(__file__)); ROOT=os.path.normpath(H+'/../../..').replace('\\','/'); EXE=os.environ.get('BSP_GAME_EXE',ROOT+'/assets/ref/bsp_hybrid.exe'); INI=ROOT+'/config/game/bsp_ultra.ini'
IN_MD5='70602C3A2B74E4C7AC76155ADF62925D'; OUT=ROOT+'/out/bsp_guest.exe'; CODE,END=0x1252000,0x1255000; md5=lambda b:hashlib.md5(b).hexdigest().upper()
def ini():
    v={};s=''
    for l in open(INI,encoding='utf-8',errors='replace'):
        l=l.split(';')[0].strip()
        if l.startswith('['): s=l[1:l.index(']')]
        elif '=' in l: k,x=l.split('=',1); v.setdefault((s,k.strip()),x.strip())
    return lambda sec,k,d: type(d)(v.get((sec,k),d))
g=ini()
VAL={'JL_FACTOR':g('jetland','factor',4.0),'JL_MIN_MAXSPD':g('jetland','min_maxspd',110.0),'JL_CAP_MAX':g('jetland','cap_max',0.0) or 1e30,'BINOC_ZOOM':g('scale','binoc_zoom',0.25),'DRAW_CAP':g('exefix','drawlist_cap',40000)}
fx=g('engine_fx','enabled',0)
ON={'jetland':g('jetland','enabled',0),'scale_offset':g('scale','enabled',0) and not g('scale','binoc_offset',1),'scale_zoom':g('scale','enabled',0) and 0.1<=VAL['BINOC_ZOOM']<=0.9 and VAL['BINOC_ZOOM']!=0.25,
 'drawlist':VAL['DRAW_CAP']>10000,'exitfix':g('exitfix','enabled',0),'listener':g('fix','remove_listener',1),'fade':g('exefix','fade_keep',1),'fx_guard':g('exefix','fx_guard',1),'flame':g('exefix','flame_release',1),
 'engine_fx':fx and g('engine_fx','jet_flame',1) and g('engine_fx','prop_air',1),'safepos':g('safepos','enabled',0),'sandbox':g('lua','sandbox',1),'recoil':1,'args':1}
KEY=md5(''.join([IN_MD5,repr(sorted(VAL.items())),repr(sorted((k,bool(x)) for k,x in ON.items()))]+[open(H+'/'+f,encoding='utf-8').read() for f in('image.py','image/stubs.cpp','image/sites.tsv')]).encode())
if '--check' in sys.argv:
    try: j=json.load(open(OUT[:-3]+'json')); ok=j['key']==KEY and md5(open(OUT,'rb').read())==j['output_md5']
    except OSError: ok=False
    print('image: up to date' if ok else 'image: obj/bsp_guest.exe is missing or older than its sources: run patches/image.py'); sys.exit(not ok)
raw=open(EXE,'rb').read()
if md5(raw)!=IN_MD5: sys.exit('image: %s has MD5 %s, expected %s. Look at its new changes first (PATCHES.tsv), then change IN_MD5'%(EXE,md5(raw),IN_MD5))
b=bytearray(raw); pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o0=pe+24+struct.unpack_from('<H',b,pe+20)[0]; S=[struct.unpack_from('<IIII',b,o0+40*i+8) for i in range(n)]
def off(v):
    for vs,va,rs,ra in S:
        if va<=v-0x400000<va+rs: return ra+v-0x400000-va
    raise SystemExit('image: %08X is not in the file'%v)
# 1. compile and link the stubs at CODE
W=ROOT+'/out/image'; os.makedirs(W,exist_ok=True); lit=lambda x:('%r'%x)+('f' if isinstance(x,float) else '')
open(W+'/settings.h','w').write(''.join('#define %s %s\n'%(k,lit(x) if k!='BINOC_ZOOM' else repr(x)) for k,x in VAL.items()))
X=sorted(set(re.findall(r'\bX([0-9A-F]{8})\b',open(H+'/image/stubs.cpp',encoding='utf-8').read()))); strs=b''; syms=b''
for x in X: syms+=struct.pack('<IIIhHBB',0,4+len(strs),(int(x,16)-(CODE-0x2000))&0xffffffff,-1,0,2,0); strs+=b'_X'+x.encode()+b'\0'   # COFF with absolute symbols; the linker adds the image base to them
open(W+'/exe_names.obj','wb').write(struct.pack('<HHIIIHH',0x14C,0,0,20,len(X),0,0)+syms+struct.pack('<I',4+len(strs))+strs)
sys.path.insert(0,ROOT+'/tools/build'); import toolchain; VC=toolchain.vcvars(32).replace('\\','/')   # any VS 2022 with C++ tools, any folder (vswhere / tools/setup/found_tools.json)
open(W+'/b.cmd','w').write('@echo off\nset VSLANG=1033\ncall "%s" >nul 2>&1\ncd /d "%s"\ncl /nologo /c /O1 /Oi /GS- /GR- /EHs-c- /arch:SSE2 /fp:precise /std:c++17 /W3 /Zl /I. "%s" /Fostubs.obj || exit 1\n'%(VC,W.replace('/','\\'),(H+'/image/stubs.cpp').replace('/','\\'))+
 'link /nologo /DLL /NOENTRY /NODEFAULTLIB /FIXED /BASE:0x%X /ALIGN:0x2000 /MERGE:.rdata=.text /MERGE:.data=.text /SECTION:.text,ERW /IGNORE:4254 /OPT:NOREF,NOICF /SAFESEH:NO /MAP:stubs.map /Brepro /OUT:stubs.bin stubs.obj exe_names.obj || exit 1\n'%(CODE-0x2000))
r=subprocess.run(['cmd','/c',W.replace('/','\\')+'\\b.cmd'],capture_output=True,text=True,creationflags=0x08004000)
if r.returncode: sys.exit('image: stubs.cpp does not build\n'+r.stdout+r.stderr)
s=open(W+'/stubs.bin','rb').read(); p=struct.unpack_from('<I',s,60)[0]; q=p+24+struct.unpack_from('<H',s,p+20)[0]; vs,va,rs,ra=struct.unpack_from('<IIII',s,q+8); assert s[q:q+5]==b'.text' and va==0x2000,s[q:q+8]
size=max(vs,0); assert CODE+size<=END,'stubs too large: %X'%size; assert not any(b[off(CODE):off(CODE)+END-CODE]),'0x1252000.. is not free'
blob=s[ra:ra+min(rs,vs)]; b[off(CODE):off(CODE)+len(blob)]=blob
MAP=[(m[1],int(m[2],16),m[3]=='f') for m in re.finditer(r'^ [0-9a-f]{4}:[0-9a-f]{8}\s+([?@_]\S+)\s+([0-9a-f]{8}) (.)',open(W+'/stubs.map').read(),re.M)]; SYM={k:v for k,v,f in MAP if CODE<=v<END}; FUN={k:v for k,v,f in MAP if f and CODE<=v<END}
def sym(x):
    c=[v for k,v in SYM.items() if k=='_'+x or re.fullmatch('@%s@\\d+|_%s@\\d+'%(x,x),k) or k.startswith('?%s@@'%x)]
    if len(c)!=1: sys.exit('image: name %s found %d times'%(x,len(c)))
    return c[0]
# every jump or call that leaves the new code must go to one of the X addresses, and every X address must be reached
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); V=sorted(set(FUN.values())); reach=set()
for v,e in zip(V,V[1:]+[min(x for x in list(SYM.values())+[CODE+size] if x>V[-1])]):
    a=v
    for x in md.disasm(bytes(b[off(v):off(v)+e-v]),v):
        a=x.address+x.size
        if x.mnemonic[0]=='j' or x.mnemonic=='call':
            if x.op_str.startswith('0x'):
                t=int(x.op_str,16)
                if not CODE<=t<CODE+size: reach.add('%08X'%t)
    if a!=e and any(b[off(a):off(e)]): sys.exit('image: code at %08X does not decode'%a)
if reach!=set(X): sys.exit('image: jumps out of the new code: wrong %s, missing %s'%(sorted(reach-set(X)),sorted(set(X)-reach)))
# 2. the places
def lua(name):                                                             # the one {name, function} pair of a script library
    q=0x400000-1; hit=[]; pat=b'\0'+name.encode()+b'\0'; i=raw.find(pat)
    while i>=0:
        for vs_,va_,rs_,ra_ in S:
            if ra_<=i+1<ra_+rs_:
                w=struct.pack('<I',0x400000+va_+i+1-ra_); k=raw.find(w)
                while k>=0:
                    f=struct.unpack_from('<I',raw,k+4)[0]
                    if 0xA60000<=f<0xA80000 or 0xC2F000<=f<0xC31000:
                        for a in S:
                            if a[3]<=k<a[3]+a[2]: hit.append((0x400000+a[1]+k-a[3]+4,f))
                    k=raw.find(w,k+1)
        i=raw.find(pat,i+1)
    if len(hit)!=1: sys.exit('image: script function %s: %s'%(name,[(hex(x),hex(y)) for x,y in hit]))
    return hit[0]
rows=[]; used=set()
for l in open(H+'/image/sites.tsv',encoding='utf-8'):
    if l.startswith('#') or not l.strip(): continue
    grp,v,old,kind,val,what=l.rstrip('\n').split('\t'); on=bool(ON[grp])
    if v.startswith('lua:'): v,f=lua(v[4:]); old=struct.pack('<I',f)
    else: v=int(v,16); old=bytes.fromhex(old)
    if kind=='bytes': new=bytes.fromhex(val)
    elif kind in('jmp','call'): new=(b'\xe9' if kind=='jmp' else b'\xe8')+struct.pack('<i',sym(val)-v-5)
    elif kind=='addr': new=struct.pack('<I',sym(val))
    elif kind=='i32': new=struct.pack('<i',eval(val,{},VAL))
    elif kind=='flag': new=b'\x80\x3d'+struct.pack('<I',sym(val))+b'\0'
    L=max(len(new),len(old)); new=new+b'\x90'*(len(old)-len(new)); full=old if len(old)==L else old+raw[off(v)+len(old):off(v)+L]
    if bytes(b[off(v):off(v)+len(old)])!=old: sys.exit('image: %08X (%s) holds %s, expected %s'%(v,what,b[off(v):off(v)+len(old)].hex(),old.hex()))
    assert len(new)==len(old),hex(v); assert not used&set(range(v,v+L)),hex(v); used|=set(range(v,v+L))
    if on: b[off(v):off(v)+L]=new
    rows.append(dict(group=grp,va='%08X'%v,old=old.hex(),new=new.hex(),on=on,what=what))
struct.pack_into('<I',b,pe+88,0)                                            # PE checksum: not kept
open(OUT,'wb').write(b)
json.dump(dict(key=KEY,input_md5=IN_MD5,output_md5=md5(b),settings=VAL,groups={k:bool(x) for k,x in ON.items()},code=['%08X'%CODE,'%08X'%(CODE+size)],command_line='%08X'%sym('command_line'),functions={re.sub(r'^[@_]|@\d+$','',k):'%08X'%v for k,v in sorted(FUN.items(),key=lambda x:x[1])},data={k.lstrip('_'):'%08X'%v for k,v in SYM.items() if k not in FUN and k[:2]!='__'},places=rows),open(OUT[:-3]+'json','w'),indent=1)
print('image: %s MD5 %s, %d places on, %d off, %d bytes of new code and data, command line buffer %08X'%(OUT,md5(b),sum(r['on'] for r in rows),sum(not r['on'] for r in rows),size,sym('command_line')))
