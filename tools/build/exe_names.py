# exe_names.py - the names of the game program's functions, variables and class tables: src/game/exe/exe.tsv -> functions.h, globals.h, vtables.h
#   python -B tools/build/exe_names.py          writes the three headers
#   python -B tools/build/exe_names.py check    fails when a header is old, or when a source file of src/game has more raw addresses of the game
#                                               than src/game/exe/raw_baseline.tsv allows (build.py runs this before it compiles)
#   python -B tools/build/exe_names.py count    writes raw_baseline.tsv anew: do it after addresses went away, never to let new ones in
# A raw address = a number 0x401000 .. 0x1260FFF in C++ text, outside comments, outside src/game/exe and outside the rows that say which function
# of the game a C++ function replaces ({0x..., "module", "name", GAME_MEMBER(...)} and the like).
import collections, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
EXE = ROOT + '/src/game/exe'; TSV = EXE + '/exe.tsv'; BASELINE = EXE + '/raw_baseline.tsv'
LOW, HIGH = 0x401000, 0x1261000                                              # .text .. .ultra2 of bsp_hybrid.exe
CALL = {'thiscall': 'script::thiscall', 'fastcall': 'script::fastcall', 'stdcall': 'script::stdcall_', 'cdecl': 'script::cdecl_'}
HEAD = '// %s - made by tools/build/exe_names.py from exe.tsv: do not edit, change exe.tsv.\n// %s\n#pragma once\n'

def rows():
    out = []
    for n, line in enumerate(open(TSV, encoding='utf-8'), 1):
        if not line.strip() or line.startswith('#'): continue
        f = line.rstrip('\n').split('\t') + [''] * 6
        kind, address, name, signature, state, note = f[:6]
        if kind not in ('fn', 'var', 'vtable', 'slot'): sys.exit('exe.tsv:%d: kind %r' % (n, kind))
        out.append(dict(kind=kind, address=int(address, 16), text=address, name=name, signature=signature, state=state, note=note, line=n))
    seen = collections.Counter((r['kind'], r['name']) for r in out); twice = [k for k, c in seen.items() if c > 1]
    if twice: sys.exit('exe.tsv: twice: %s' % twice)
    return out

def grouped(items, render):                                                  # namespace a::b::name -> nested blocks, in the order of the table
    blocks = collections.OrderedDict()
    for r in items: space, _, short = r['name'].rpartition('::'); blocks.setdefault(space, []).append(render(r, short))
    s = ''
    for space, lines in blocks.items(): s += ('namespace %s {\n' % space if space else '') + ''.join(lines) + ('}  // namespace %s\n' % space if space else '')
    return s

def comment(r): return '   // ' + '; '.join(x for x in (r['state'], r['note']) if x and x != '-') if r['state'] not in ('', '-') or r['note'] else ''
def function(r, short):
    m = re.fullmatch(r'\s*(.+?)\s+(thiscall|fastcall|stdcall|cdecl)\s*\((.*)\)\s*', r['signature'])
    if not m: sys.exit('exe.tsv:%d: signature %r' % (r['line'], r['signature']))
    result, convention, parameters = m.groups(); names = [re.findall(r'(\w+)\s*$', p)[0] for p in parameters.split(',') if p.strip()]
    if convention in ('thiscall', 'fastcall') and not names: sys.exit('exe.tsv:%d: %s needs the object first' % (r['line'], convention))
    return 'inline %s %s(%s) { return %s<%s, %s>(%s); }%s\n' % (result, short, parameters, CALL[convention], result, r['text'], ', '.join(names), comment(r))
def variable(r, short): return 'inline %s& %s() { return variable<%s>(%s); }%s\n' % (r['signature'], short, r['signature'], r['text'], comment(r))
def constant(r, short): return 'constexpr u32 %s = %s;%s\n' % (short, r['text'], comment(r))

def headers():
    R = rows(); fn = [r for r in R if r['kind'] == 'fn']
    named = sorted({t for r in fn for t in re.findall(r'\b(\w+(?:::\w+)+)\s*\*', r['signature'])})        # result types of ours: declared, not included
    fwd = ''.join('namespace %s { struct %s; }\n' % tuple(t.rsplit('::', 1)) for t in named)
    out = {}
    out['functions.h'] = HEAD % ('functions.h', 'The functions of the game that our C++ calls. A row whose state is "cpp" should not be here: call the C++ function.') + \
        '#include "call_conv.h"\n\n' + fwd + '\nnamespace exe {\n' + grouped(fn, function) + '}  // namespace exe\n'
    out['globals.h'] = HEAD % ('globals.h', 'The variables of the game that our C++ reads or writes: exe::helmDelay() = 4.') + \
        '#include "call_conv.h"\n\nnamespace exe {\n' + grouped([r for r in R if r['kind'] == 'var'], variable) + '}  // namespace exe\n'
    out['vtables.h'] = HEAD % ('vtables.h', 'Class tables of the game (the first word of an object) and the places of functions in them (vcall<void, exe::slot::unit::afterPlacing>).') + \
        '#include "call_conv.h"\n\nnamespace exe::vtable {\n' + grouped([r for r in R if r['kind'] == 'vtable'], constant) + '}  // namespace exe::vtable\n' + \
        'namespace exe::slot {\n' + grouped([r for r in R if r['kind'] == 'slot'], constant) + '}  // namespace exe::slot\n'
    return out

# ---- raw addresses in the sources
HEX = re.compile(r'\b0x([0-9A-Fa-f]{6,8})[uU]?\b')
TABLE = re.compile(r'^\s*\{\s*0x[0-9A-Fa-f]+u?\s*,\s*["(&]|GAME_(?:MEMBER|METHOD|REGISTERS|STDCALL|CDECL)\s*\(|^\s*(?:X\d+_)?_?(?:MEMBER|CDECL|REGISTERS|STDCALL|DELETE_WITH|AIH|AIP|ANP|GUI_ROW|TYPE_NUMBER|S_)\s*\(')
def raw(path):
    text = open(path, encoding='utf-8', errors='replace').read()
    text = re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), text, flags=re.S)
    n = 0
    for line in text.split('\n'):
        line = re.sub(r'//.*', '', re.sub(r'"(?:\\.|[^"\\])*"', '""', line))
        if TABLE.search(line): continue
        n += sum(1 for m in HEX.finditer(line) if LOW <= int(m[1], 16) < HIGH)
    return n
def census():
    out = {}
    for d, _, fs in os.walk(ROOT + '/src/game'):
        d = d.replace('\\', '/')
        if d == EXE or d.startswith(EXE + '/'): continue
        for f in fs:
            if f.endswith(('.cpp', '.h', '.inc', '.hpp', '.c')) and f != 'argcount.inc':
                p = d + '/' + f; c = raw(p)
                if c: out[p[len(ROOT) + 1:]] = c
    return out

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else 'write'
    if what == 'write':
        for name, text in headers().items():
            p = EXE + '/' + name
            if not os.path.exists(p) or open(p, encoding='utf-8').read() != text: open(p, 'w', encoding='utf-8', newline='\n').write(text); print('wrote', p)
        return
    if what == 'count':
        c = census(); open(BASELINE, 'w', newline='\n').write('# raw_baseline.tsv - raw addresses of the game per source file (exe_names.py count). Only goes down.\n' +
                                                              ''.join('%d\t%s\n' % (n, p) for p, n in sorted(c.items()))); print('%d raw addresses in %d files' % (sum(c.values()), len(c))); return
    if what == 'check':
        bad = [n for n, t in headers().items() if not os.path.exists(EXE + '/' + n) or open(EXE + '/' + n, encoding='utf-8').read() != t]
        if bad: sys.exit('exe_names: %s older than exe.tsv: python -B tools/build/exe_names.py' % ', '.join(bad))
        allowed = {}
        if os.path.exists(BASELINE):
            for line in open(BASELINE):
                if line.strip() and not line.startswith('#'): n, p = line.rstrip('\n').split('\t'); allowed[p] = int(n)
        c = census(); more = [(p, n, allowed.get(p, 0)) for p, n in sorted(c.items()) if n > allowed.get(p, 0)]
        fewer = [p for p, n in allowed.items() if c.get(p, 0) < n]
        if fewer: print('exe_names: fewer raw addresses than the baseline in %d files: run "python -B tools/build/exe_names.py count" to keep it so' % len(fewer))
        if more: sys.exit('exe_names: new raw addresses of the game (name them in src/game/exe/exe.tsv):\n' + '\n'.join('   %s: %d, allowed %d' % m for m in more))
        print('exe_names: %d raw addresses in %d files, none new' % (sum(c.values()), len(c))); return
    sys.exit(__doc__ if False else 'use: exe_names.py [check|count]')
if __name__ == '__main__': main()
