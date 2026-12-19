# wrap.py - out/wrap/<module>.cpp: the adapters between translated code (arguments on the game's stack) and the functions of a module. Every function with a body and an explicit calling
# convention in the module's preprocessed text gets a row; the module's own tables say which address of the game each one replaces.
import concurrent.futures as F, json, os, re, subprocess, sys
import toolchain
from locks import compiler_slot
CONVENTION = {'__fastcall': 'CC_FASTCALL', '__thiscall': 'CC_THISCALL', '__stdcall': 'CC_STDCALL', '__cdecl': 'CC_CDECL'}
OURS = re.compile(r'(?i)(?:^|/)src/(?:shared/|game/features/|game/(?!replace/)\w+/\w+/)')                     # module files, not the glue of src/game/replace and of the subject folders
TOKEN = re.compile(r'^[ \t]*#(?:line)? ?\d+ "([^"]*)"|\bnamespace\b\s*([\w:]*)\s*\{|\bextern "C"\s*\{|(__fastcall|__thiscall|__stdcall|__cdecl)\s+([A-Za-z_]\w*)\s*\(|[{}]', re.M)
BODY = re.compile(r'\s*(?:noexcept\s*)?(?:\n#[^\n]*\n\s*)*\{')
def entries(text):                                                           # [(convention, qualified name)]
    text = re.sub(r'"(?:\\.|[^"\\\n])*"', lambda m: m[0] if re.search(r'(?m)^[ \t]*#(?:line)? ?\d+ $', m.string[max(0, m.start() - 24):m.start()]) or m[0].startswith('"C') or 'naked' in m[0] else '""', text)
    out = []; seen = set(); stack = []; i = 0; ours = False
    while m := TOKEN.search(text, i):
        i = m.end(); t = m[0]
        if m[1] is not None: ours = bool(OURS.search(m[1].replace('\\\\', '/').replace('\\', '/'))) and '/register_' not in m[1].replace('\\', '/'); continue
        if t == '{': stack.append('{'); continue
        if t == '}': stack and stack.pop(); continue
        if t.startswith('namespace'): stack.append('n:' + (m[2] or '')); continue
        if t.startswith('extern'): stack.append('x'); continue
        if '{' in stack or not ours: continue
        depth = 1; k = i
        while depth and k < len(text): depth += (text[k] == '(') - (text[k] == ')'); k += 1
        if not BODY.match(text, k): continue
        head = text[max(text.rfind(c, 0, m.start()) for c in ';}{') + 1:m.start()]
        if 'template' in head or 'naked' in head or 'noreturn' in head: continue
        name = '::'.join([x[2:] for x in stack if x[:2] == 'n:' and len(x) > 2] + [m[4]])
        if name not in seen: seen.add(name); out.append((CONVENTION[m[3]], name))
    return out
def adapter(name, m, rows):
    s = '// made by tools/build/wrap.py from %s\n#include "../../%s"\n' % (m['source'], m['source'])
    if rows: s += 'static const x32::Abi x64_abi[] = {\n' + ''.join('    X64_ABI(%s, ::%s),\n' % r for r in rows) + '};\n'
    for f, condition, place in m.get('install', []):
        s += 'namespace ultra { int IniInt(const char*, const char*, int); } namespace %s { void Install(); }\nstatic const bool x64_at_%d = (x32::at_install([] { %s%s(); }, %d), true);\n' % (
            f.rsplit('::', 1)[0], place, 'if (%s) ' % condition if condition else '', f, place)
    s += 'static const bool x64_reg = [] { %s\n' % ('x32::abi_add(x64_abi, (int)std::size(x64_abi));' if rows else '')
    for t in m.get('tables', []): s += '    for (const auto& s : %s) x32::reg_site("%s", %s);\n' % (t, m.get('module', name), m.get('row', 's.addr, s.entry, s.pop, s.name'))
    return s + '    return true; }();\nextern "C" int x64_keep_%s() { return x64_reg; }\n' % name
def make(job):
    name, m, flags, roots = job; out = 'out/wrap/%s.cpp' % name; keep = out + '.dep'; key = json.dumps([m, flags]); made = os.path.getmtime(out) if os.path.exists(out) else 0
    if made and os.path.exists(keep):
        old, *files = open(keep).read().split('\n')
        if old == key and all(os.path.exists(f) and os.path.getmtime(f) < made for f in files): return
    c = [toolchain.tool('cl.exe'), *[x for x in flags if x != '/c'], *['/I' + i for i in m['include']], *roots, '/E', m['source']]
    with compiler_slot(): r = subprocess.run(c, env=toolchain.env(), capture_output=True, creationflags=0x40)
    text = r.stdout.decode('latin1').replace('\r\n', '\n')
    if r.returncode: sys.exit('%s: %s' % (m['source'], r.stderr.decode('mbcs', 'replace')[-1500:]))
    files = sorted({f.replace('\\\\', '\\') for f in re.findall(r'^#line \d+ "([^"]+)"', text, re.M) if re.search(r'(?i)(^|[\\/])src[\\/]', f)})
    open(out, 'w', newline='\n').write(adapter(name, m, entries(text))); open(keep, 'w').write('\n'.join([key] + files))
def sources(modules, flags, roots, jobs):                                      # (module, file to compile) for each
    os.makedirs('out/wrap', exist_ok=True); own = lambda m: 'tables' not in m
    with F.ThreadPoolExecutor(jobs) as p: list(p.map(make, [(n, m, flags, roots) for n, m in modules.items() if not own(m)]))
    return [(m, m['source'] if own(m) else 'out/wrap/%s.cpp' % n) for n, m in modules.items()]
