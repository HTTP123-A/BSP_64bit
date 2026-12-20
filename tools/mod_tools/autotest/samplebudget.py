# python samplebudget.py RUN TAG MS_PER_FRAME T0 T1 TEND DLL_DIR : budget.py of ay_harbour_budget_1312 for any sampler run
"""Account the two recorded harbour flights. Run from this directory with guarded_run.py."""
import bisect
import csv
import ctypes as C
import re
import struct
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path

ROOT = Path(r'C:/BSP/Battlestation Pacifics/MOD')
HERE = ROOT/'agents/queue_1212/ay_harbour_budget_1312'
import sys,datetime,json
RUN,TAG,FRAME,T0,T1,TEND,DLLDIR=sys.argv[1],sys.argv[2],float(sys.argv[3]),*sys.argv[4:8]
se=lambda x:sum(float(a)*b for a,b in zip(x.split(':'),(3600,60,1)))
CASES=[(1,TAG,'x',FRAME,se(T0)-se(TEND),se(T1)-se(TEND))]   # window relative to the LAST record, which is taken to be TEND
rules = list(csv.DictReader((HERE / 'rules.tsv').open(), delimiter='\t'))
names = {int(r['address'], 16): (r['name'], r['subsystem']) for r in csv.DictReader(
    (ROOT / 'migrate/names_by_subsystem.tsv').open(encoding='utf8'), delimiter='\t')}
starts = sorted({int(line.split('\t')[0], 16) for line in
                 (ROOT / 'migrate/bsp_names.tsv').read_text(encoding='utf8').splitlines()} | names.keys())

# Use the same SYMBOL_INFO layout and API signatures as the shipped report.
class Symbol(C.Structure):
    _fields_ = [('size', C.c_ulong), ('type', C.c_ulong), ('reserved', C.c_uint64*2),
                ('index', C.c_ulong), ('length', C.c_ulong), ('base', C.c_uint64),
                ('flags', C.c_ulong), ('value', C.c_uint64), ('addr', C.c_uint64),
                ('reg', C.c_ulong), ('scope', C.c_ulong), ('tag', C.c_ulong),
                ('namelen', C.c_ulong), ('maxname', C.c_ulong), ('name', C.c_char*2048)]

def account(case):
    number, tag, build, frame, lo, hi = case
    base = ROOT / f'analysis/campaign_matrix/{RUN}/cases'
    raw = (base / f'{tag}.sampler.bin').read_bytes()
    record = struct.Struct('<12I')
    zero = struct.unpack_from('<I', raw)[0]
    allr=[r for r in record.iter_unpack(raw)]; last=allr[-1][0]; rows = [r for r in allr if lo*1000 <= r[0]-last <= hi*1000]; print('records',len(allr),'span s',(last-zero)/1000,'in window',len(rows))
    tid, n = Counter(r[1] for r in rows).most_common(1)[0]
    modules = sorted((int(a,16), int(b,16), Path(c).name.lower()) for a,b,c in
                     (l.split(' ',2) for l in (base/f'{tag}.sampler.txt').read_text().splitlines()))
    bases = [m[0] for m in modules]
    dh = C.WinDLL('dbghelp')
    h = C.c_void_p(0x5100+number)
    dh.SymSetOptions(0x2 | 0x10 | 0x200)
    pdb = Path(DLLDIR)
    assert (pdb/'bsp_ultra.pdb').is_file()
    assert dh.SymInitialize(h, str(pdb).encode(), False)
    dh.SymLoadModuleEx.argtypes = [C.c_void_p,C.c_void_p,C.c_char_p,C.c_char_p,C.c_uint64,C.c_ulong,C.c_void_p,C.c_ulong]
    dh.SymLoadModuleEx.restype = C.c_uint64
    dh.SymFromAddr.argtypes = [C.c_void_p,C.c_uint64,C.POINTER(C.c_uint64),C.POINTER(Symbol)]
    for b,size,mod in modules:
        if mod == 'bsp_ultra.dll':
            file = Path(DLLDIR)/'bsp_ultra.dll'
        elif mod == 'ntdll.dll':
            file = Path('C:/Windows/SysWOW64')/mod
        else:
            continue
        assert dh.SymLoadModuleEx(h,None,str(file).encode('mbcs'),None,b,size,None,0)

    @lru_cache(None)
    def resolve(pc):
        i = bisect.bisect_right(bases,pc)-1
        b,size,mod = modules[i]
        if i < 0 or pc >= b+size: return 'unknown', 'outside mapped images', ''
        if b == 0x400000:
            va = starts[bisect.bisect_right(starts,pc)-1]
            name, sub = names.get(va, ('',''))
            return 'exe', f'{va:06X} {name}', sub
        if mod in ('ntdll.dll','bsp_ultra.dll'):
            s = Symbol(); s.size = 88; s.maxname = 2047
            disp = C.c_uint64()
            if dh.SymFromAddr(h,pc,C.byref(disp),C.byref(s)):
                if mod != 'ntdll.dll' or disp.value < 0x100:
                    return mod,s.name.decode('latin1'), ''
        return mod, f'{mod}+{pc-b:X}', ''

    counts = defaultdict(Counter)
    markers = Counter()
    retained = Counter()
    for tick,thread,pc,*stack in rows:
        if thread != tid: continue
        mod,fn,sub = resolve(pc)
        caller = next((resolve(x)[1] for x in stack if x), '')
        text = fn
        body = re.search(r'::lh?_([a-f0-9]{6})[<$]',fn)
        if body:
            name,sub = names.get(int(body[1],16), ('',''))
            text += ' '+name+' '+body[1]
        text += ' '+sub
        if mod in ('ntdll.dll','kernelbase.dll','kernel32.dll','win32u.dll','wow64cpu.dll'):
            text = 'SYS '+fn+' <- '+caller
        elif 'memcpy' in fn or 'memmove' in fn:
            text += ' <- '+caller
        group = next(r['group'] for r in rules if re.search(r['regex'],text,re.I))
        if group == 'recorder' and re.search(r'r4null::.*(Get|AddRef|Release)',fn): retained['synchronous null-device reads/lifetime'] += 1
        if group == 'recorder' and fn == 'memcpy' and re.search(r'Encoder::consts|Hk_Dev_Set(Vertex|Pixel)ShaderConstantF',caller): retained['input copy'] += 1
        if group == 'bridge' and re.search(r'phy::|ai::|guns::|anim::',fn): retained['non-draw bridge'] += 1
        counts[group][fn if not text.startswith('SYS ') else fn+' <- '+caller] += 1
        labels = set()
        for x in stack:
            if not x: continue
            sym = resolve(x)[1]
            if re.search(r'::lh?_(a8ae50|a8ea20|a8f3b0)<',sym): labels.add('shadow family')
            if (0xa8ae50 < x < 0xa8ae73 or 0xa8ea20 < x <= 0xa8eca0
                    or x == 0xa8f365): labels.add('shadow family')
            if x == 0xb9f6d5: labels.add('reflection')
            if x == 0xb9f3fe: labels.add('other ocean camera')
            if re.search(r'::lh?_(aa45a0|aa3e00|b4dcc0|b4def0)<|GuiManager_(DrawLayers|SubmitLayerPass)|PostEffect_(DrawFullscreenPrimitive|SubmitCurrentEntry)',sym):
                labels.add('GUI/post')
            if re.search(r'Game_SubmitMainSceneRender|::lh?_68a0d0<',sym): labels.add('world')
        if len(labels) == 1:
            markers[labels.pop()] += 1
            if group in ('render core','recorder','scene walk','effects','ocean terrain','GUI'):
                retained['markers within render denominator'] += 1
        elif labels: markers['conflicting'] += 1
    assert sum(c.total() for c in counts.values()) == n
    dh.SymCleanup(h)
    allf=Counter()
    for g,c in counts.items():
        for f,v in c.items(): allf[(g,f)]+=v
    print('TOP 40 (ms/frame, group, function <- caller for system calls)')
    for (g,f),v in allf.most_common(40): print(f'{frame*v/n:.2f}\t{g}\t{f[:150]}')
    print('GROUPS')
    print(tag,tid,n, 'pass markers',markers,'retained',retained)
    for g in dict.fromkeys(r['group'] for r in rules):
        c = counts[g]
        print(f'{g}\t{c.total()}\t{frame*c.total()/n:.3f}\t{100*c.total()/n:.2f}\t'+
              ' | '.join(f'{f} ({v})' for f,v in c.most_common(7 if g == 'unassigned' else 5)))
if __name__ == '__main__':
    for case in CASES: account(case)





