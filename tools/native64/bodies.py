"""bodies.py - which exe functions run a body of ours in the shipped game: a row of our own C++ (src/x64/clean/own) or a hooked site of a port (src/game).
   python -B tools/native64/bodies.py VA ...      prints every registration of each address and the one the shipped switches run
Read from the sources: a registration is a table line that names the exe address (or its exe.tsv name) and our function; camera64 registers the steps of
its table (src/game/features/camera64_table.h). The switches are the shipped config/game/replace.ini, by the rule of rep_rules.h: ADDRESS:part, ADDRESS,
part, then the port the row moved from (modules.json "moved"), then all; no line = the exe code. Our row wins over a port's site at the same address;
a port runs unless its module is 0; a moved address is no site of its port any more.
Not bodies of ours: K3 targets (k3_direct), the twin rows of the judge, data tables (TYPE_NUMBER, DELETE_WITH), and the lifts of the lift lab
(lift_lab_*.inc, r2_lab_sites.inc): machine code translated as it is, which reads the shell as the exe does.
Known limit: a port site whose module is not found from its file counts as on."""
import glob, json, os, re, sys
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
SKIP = ('k3_direct', 'addresses.h', '/exe/functions.h', '_calls.h', 'marshal_', 'twin_rows', 'exe_names', 'keepregs', 'lift_lab_', 'r2_lab_sites', 'a3sh_table')
OWN_LINE = re.compile(r'(?:\{|\b(?!TYPE_NUMBER|DELETE_WITH)([A-Z][A-Z0-9_]*)\()\s*(?:0x0*([0-9A-Fa-f]{5,8})|(?:EXE_ROW|s32)\(\s*(?:(?:::)?game::exe::)?fn::(\w+::\w+)\))\s*,([^\n}]*?)"'   # several rows may share a line
                      r'|\bROW\(\s*0x0*([0-9A-Fa-f]{5,8})\s*,\s*\w+\s*\)')                        # ROW(VA, F) of a file whose ROW names the module itself
DEFINE = re.compile(r'#define (\w+)\([^)]*\)\s*\{\s*\w+\s*,\s*"(\w+)"')                    # a row macro of the file that names its module
SITE_LINE = re.compile(r'(?:S_\(|\{|B8_ENTRY|AIP\(|ANIM_ROW\()[^\n]*fn::(\w+::\w+)\b[^\n]*(?:const void\*|B8_ENTRY|"|AIP)')
SITE_HEX = re.compile(r'^\s*(?:ANIM_ROW|X)\(\s*0x0*([0-9A-Fa-f]{5,8})\s*,[^\n]*"', re.M)
CAM64 = re.compile(r'fn::(\w+::\w+)')
_inc = {}
def INCLUDES(path):
    if path not in _inc: _inc[path] = set(os.path.basename(i) for i in re.findall(r'#include\s+"([^"]+)"', open(path, encoding='utf-8', errors='replace').read())) if os.path.exists(path) else set()
    return _inc[path]

def names(root=ROOT):
    by = {}
    for line in open(root + '/src/game/exe/exe.tsv', encoding='utf-8'):
        p = line.rstrip('\n').split('\t')
        if p[0] == 'fn' and len(p) > 2: by[p[2]] = int(p[1], 16)
    return by

def files(root):
    for ext in ('cpp', 'h', 'inc'):
        yield from (f.replace('\\', '/') for f in glob.glob(root + '/**/*.' + ext, recursive=True))

def modules(root=ROOT):
    return json.load(open(root + '/src/x64/clean/modules.json', encoding='utf-8'))

def switches(root=ROOT):
    sw = {}
    for l in open(root + '/config/game/replace.ini', encoding='utf-8', errors='replace'):
        m = re.match(r'\s*([^=\s;]+)\s*=\s*(-?\d+)', l)
        if m: sw[m.group(1)] = int(m.group(2))
    return sw

def on(sw, part, va, before=''):
    """rep_rules.h: does the row of `part` at `va` run"""
    h = '%08X' % va
    for k in (h + ':' + part, h, part, h + ':' + before if before else '', before, 'all'):
        if k and k in sw: return sw[k] != 0
    return False

def port_part(rel, site_part):
    """the module of a port's file: the module whose source is that file, or lies in its folder (unit_entity/src), or shares its prefix in dll/features (cam_)"""
    tail = rel.split('/')
    for src, k in site_part.items():
        if src.split('/')[-1] == tail[-1]: return k
    for src, k in site_part.items():
        s = src.split('/')
        if len(s) > 2 and len(tail) > 2 and s[-3:-1] == tail[-3:-1]: return k
        if src.startswith('dll/features/') and '/dll/features/' in rel and s[-1].split('_')[0] == tail[-1].split('_')[0]: return k
    return ''

def scan(root=ROOT):
    """[(va, file, kind, part)]: kind 'own' (our row) or 'port' (a hooked site in src/game); part the switch name ('' = not known)"""
    by, mods, found = names(root), modules(root), []
    own_part = {v['own']: k for k, v in mods.items() if 'own' in v}
    for f in files(root + '/src/x64/clean/own'):
        if any(s in f for s in SKIP): continue
        rel = os.path.relpath(f, root).replace('\\', '/'); text = open(f, encoding='utf-8', errors='replace').read()
        mine = own_part.get(rel[len('src/x64/clean/own/'):], '')
        if not mine and f.endswith('.inc'):                               # rows of an .inc: the module of the .cpp beside it that includes it
            stem = rel[len('src/x64/clean/own/'):-4]
            mine = own_part.get(stem + '.cpp', '') or next((k for o, k in own_part.items() if o.rsplit('/', 1)[0] == stem.rsplit('/', 1)[0] and os.path.basename(f) in INCLUDES(root + '/src/x64/clean/own/' + o)), '')
        macro = dict(DEFINE.findall(text))
        for m in OWN_LINE.finditer(text):
            if m.group(5): found.append((int(m.group(5), 16), rel, 'own', macro.get('ROW', mine))); continue
            va = int(m.group(2), 16) if m.group(2) else by.get(m.group(3))
            if not va: continue
            literal = re.match(r'"(\w+)"', text[m.end() - 1:]) if m.group(1) is None and not m.group(4).strip() else None   # {VA, "part", ...}
            found.append((va, rel, 'own', macro.get(m.group(1) or '', literal.group(1) if literal else mine)))
        if 'own(camx::kKinds[I].step' in text:                            # camera64: every step of the camera table
            table = open(root + '/src/game/features/camera64_table.h', encoding='utf-8').read()
            body = table[table.index('kKinds[] = {'):]; body = body[:body.index('};')]
            for line in body.split('\n'):
                steps = [by[n] for n in CAM64.findall(line) if n in by]
                if steps: found.append((steps[-1], rel, 'own', 'camera64'))
    site_part = {}
    for k, v in mods.items():
        for key in ('src', 'install'):
            if isinstance(v.get(key), str): site_part[v[key]] = k
    for f in files(root + '/src/game'):
        if any(s in f for s in SKIP): continue
        rel = os.path.relpath(f, root).replace('\\', '/'); text = open(f, encoding='utf-8', errors='replace').read()
        part = port_part(rel, site_part)
        for m in SITE_LINE.finditer(text):
            if m.group(1) in by: found.append((by[m.group(1)], rel, 'port', part))
        for m in SITE_HEX.finditer(text): found.append((int(m.group(1), 16), rel, 'port', part))
    return found

def running(root=ROOT, found=None):
    """{va: (file, kind)} of the body of ours that the shipped switches run at each address"""
    found = scan(root) if found is None else found
    sw, mods = switches(root), modules(root)
    moved = {}
    for k, v in mods.items():
        for vas in (v.get('moved') or {}).values():
            for a in vas: moved[int(a, 16)] = k
    run = {}
    for va, f, kind, part in found:
        if kind == 'own' and part and va not in run and on(sw, part, va, moved.get(va, '')): run[va] = (f, kind)
    for va, f, kind, part in found:
        if kind == 'port' and va not in run and va not in moved and not (part and sw.get(part) == 0): run[va] = (f, kind)
    return run

if __name__ == '__main__':
    found = scan(); run = running(found=found)
    for a in sys.argv[1:]:
        va = int(a, 16)
        regs = sorted({'%s(%s %s)' % (f, k, p or '?') for v, f, k, p in found if v == va})
        print('%08X runs %s; registered: %s' % (va, '%s (%s)' % run[va] if va in run else 'the exe code', ' '.join(regs) or 'nowhere'))
