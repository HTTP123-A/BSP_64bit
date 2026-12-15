# arity.py : every shim's word count against an independent source, then state + file + note in imports/IMPORTS.tsv
# Sources: x86 import libs of the Windows SDK (_Name@bytes), Microsoft's decorated C++ names, src/xlive/stub/abi_expected.tsv, `ret N` of D3DX9_40.dll / dsound / xinput read once (table below)
import re,glob,os,sys
H=os.path.normpath(os.path.dirname(os.path.abspath(__file__))+'/../..'); os.chdir(H)
LIB=r'C:\Program Files (x86)\Windows Kits\10\lib\10.0.26100.0\um\x86'
KNOWN={('d3dx9_40',k):v for k,v in dict(D3DXFloat16To32Array=3,D3DXFloat32To16Array=3,D3DXMatrixRotationYawPitchRoll=4,D3DXAssembleShader=7,D3DXCompileShader=10,D3DXDisassembleShader=4,D3DXSaveSurfaceToFileA=5,D3DXGetShaderConstantTable=2,
 D3DXGetImageInfoFromFileInMemory=3,D3DXCreateTextureFromFileInMemoryEx=15,D3DXCreateCubeTextureFromFileInMemory=4,D3DXCreateVolumeTextureFromFileInMemory=4,D3DXLoadSurfaceFromSurface=8,D3DXSaveTextureToFileA=4).items()}
KNOWN.update({('dsound','#1'):3,('dsound','#2'):2,('xinput1_3','#2'):2,('xinput1_3','#3'):2,('xinput1_3','#5'):1,('ws2_32','#9'):1,('fmodex','FMOD_Memory_GetStats'):2,('dinput8','DirectInput8Create'):5,('d3d9','Direct3DCreate9'):1,
 ('kernel32','GetEnvironmentStrings'):0,('advapi32','SystemFunction036'):2})
for l in open(__import__('os').environ.get('BSP_SRC32',r'C:\BSP\Battlestation Pacifics\MOD\agents\sub\src32')+r'\src\xlive\stub\abi_expected.tsv').read().splitlines()[1:]:
    f=l.split('\t'); KNOWN[('xlive','#'+f[0])]=int(f[2])//4
dec={}
for f in glob.glob(LIB+'/*.[lL]ib'):
    n=os.path.basename(f)[:-4].lower()
    if n in('kernel32','user32','gdi32','advapi32','shell32','ole32','winmm','ws2_32','powrprof'):
        for m in re.finditer(rb'__imp__(\w+)@(\d+)\0',open(f,'rb').read()): dec[(n,m[1].decode())]=int(m[2])//4
def mangled(s):   # ?name@Class@FMOD@@QAG<ret><args>@Z : public stdcall member: 1 + number of arguments
    t=s[s.index('@@QAG')+5:]; tbl=[]          # tbl = back-reference list of multi-letter types
    names=[]
    def typ(p):
        ch=t[p]
        if ch=='?': return typ(p+2)             # ?A return by value
        if ch in 'HIMJKNDEFG': return p+1
        if ch=='_': return p+2
        if ch=='X': return p+1
        if ch in '0123456789': return p+1
        if ch in 'UV': return qn(p+1)
        if ch=='W': return qn(p+2)
        if ch in 'PQA':
            if t[p+1]=='6':                     # function pointer: 6 G ret args @Z
                q=typ(p+3)
                while t[q]!='Z' and t[q]!='@': q=arg(q)
                if t[q]=='@': q+=1
                return q+(t[q]=='Z')
            return typ(p+2)
        raise ValueError(s+' at '+t[p:])
    def qn(p):
        while t[p]!='@':
            if t[p].isdigit(): p+=1
            else: p=t.index('@',p)+1
        return p+1
    def arg(p):
        q=typ(p)
        return q
    p=typ(0); n=0
    while p<len(t) and t[p] not in '@Z':
        if t[p]=='X': break
        p=arg(p); n+=1
    return n+1
def want(d,n):
    if (d,n) in KNOWN: return KNOWN[(d,n)]
    if '@@QAG' in n: return mangled(n)
    m=re.match(r'_\w+@(\d+)$',n)
    if m: return int(m[1])//4
    return dec.get((d,n))
shim={}
for f in sorted(glob.glob('imports/*.cpp')+glob.glob('eh/*.cpp')+glob.glob('d3d9/*.cpp')):
    s=open(f,encoding='utf8',errors='replace').read(); b=os.path.basename(f); g=f.replace('\\','/')
    def add(d,n,k):
        if (d,n) in shim: print('TWO SHIMS',d,n,shim[(d,n)][1],b)
        shim[(d,n)]=(k,g)
    for m in re.finditer(r'^\s*IMP\((\w+),\s*(\w+),\s*(\d+)\)',s,re.M): add(m[1],m[2],int(m[3]))
    for m in re.finditer(r'\bIMPC\((\w+),\s*(\w+)\)',s): add(m[1],m[2],0)
    for m in re.finditer(r'\bIMPO\((\w+),\s*(\d+),\s*(\d+)\)',s): add(m[1],'#'+m[2],int(m[3]))
    for m in re.finditer(r'\b(IMPN\((\w+),|FX\(|CS\(|CV\(|EV\(|EP\(|BINK\()\s*(\w+),\s*"([^"]+)",\s*(\d+)',s): add(m[2] or {'F':'fmodex','C':'fmodex','E':'fmod_event','B':'binkw32'}[m[1][0]],m[4],int(m[5]))
    for m in re.finditer(r'^\s*XL\((\d+),\s*\w+,\s*(\d+)\)',s,re.M): add('xlive','#'+m[1],int(m[2]))
bad=unk=0
for (d,n),(k,f) in shim.items():
    w=want(d,n)
    if w is None: unk+=1; print('no reference:',d,n,k,f)
    elif w!=k: bad+=1; print('WRONG WORD COUNT',d,n,'shim',k,'reference',w,f)
print(len(shim),'shims,',bad,'wrong,',unk,'without reference')
STUB={}
def st(note,d,*ns):
    for n in ns: STUB[(d,n)]=note
st('never shown; the renderer window takes over later; window=1 shows it (never tried here)','user32','CreateWindowExA','ShowWindow','SetWindowPos','SetFocus','GetFocus','SetForegroundWindow','RedrawWindow','ShowCursor','SystemParametersInfoA')
st('logs the text, answers the default button','user32','MessageBoxA','MessageBoxW'); st('no key pressed; real with window=1','user32','GetKeyState')
st('refused + log','kernel32','CreateProcessA'); st('stops with a log','kernel32','DebugBreak','FatalAppExitA','UnhandledExceptionFilter'); st('ignored','kernel32','SetConsoleCtrlHandler','HeapDestroy')
st('refused + log','shell32','ShellExecuteExA'); st('class not registered (only the parental control asks)','ole32','CoCreateInstance'); st('does nothing','ole32','CoInitializeEx','CoInitializeSecurity','CoUninitialize')
st('answers no, the power plan stays','powrprof','GetActivePwrScheme','ReadPwrScheme','SetActivePwrScheme')
st('writes stay in memory','advapi32','RegSetValueExA','RegCreateKeyExA','RegDeleteKeyA')
T_=' Never tried on a real device / in the running exe.'
NOTE={'dinput8':'idle; live.ini input=1: real keyboard + mouse (Raw Input).'+T_,'xinput1_3':'no controller; pad=1: the system XInput.'+T_,'dsound':'no driver (only the hardware report asks)','binkw32':'film skipped; films=1: 64-bit player (bink64.dll, FFmpeg 8.1), 93 films, every picture equal to binkw32.dll, sound through the mixer','fmodex':'silent, right lengths; sound=1: 64-bit mixer, tried only without a sound card','fmod_event':'no events; sound=1/2: planes.fev player, all events with a bank compared with the real DLL'}
L=open('imports/IMPORTS.tsv',encoding='utf8').read().splitlines(); out=['iat\tdll\tname\tstate\towner_file\tcallers\tnote']; cnt={}
for l in L[1:]:
    f=(l.split('\t')+['']*7)[:7]; d=f[1][:-4].lower() if f[1].endswith('.dll') else f[1]; k=(d,f[2])
    if k in shim: f[6]=STUB.get(k) or NOTE.get(d) or ''; f[3]='stub' if k in STUB or d in NOTE else 'done'; f[4]=shim[k][1]
    else: f[3]='open'; f[4]=''
    if f[2] in('FMOD_Memory_GetStats',): f[3]='stub'
    cnt.setdefault(d,{}).setdefault(f[3],[]).append(f[2]); out.append('\t'.join(f))
if '--write' in sys.argv: open('imports/IMPORTS.tsv','w',encoding='utf8',newline='\n').write('\n'.join(out)+'\n')
for d,c in cnt.items(): print('%-12s'%d,{k:len(v) for k,v in c.items()},(c.get('open') or [])[:14])
sys.exit(bad>0)
