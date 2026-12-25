# dead_code.py - check (tidy2, 23.12): code nobody uses, in three kinds (each one a key, count 1; a new key is a WARN):
#   header:<path>          a header under src/ whose file name no #include and no tool / table / script names (was: camera64_exe_free.h, lg_msl.h, ...)
#   fn:<path>:<name>       an inline / static function (or template) defined in src/ whose name occurs nowhere else in the tracked text
#                          (was: 49 helpers such as SpscCount, RegisterDyn, guns_call_aa); unused inline functions are never emitted, so removing one
#                          leaves the compiled code as it was
#   ifdef:<path>:<MACRO>   an #ifdef / #if defined() block on a macro that no file defines (#define, -D, /D, a tool or a table), outside the
#                          compiler / platform macros (was: 12 never-built LG_*_WORKER blocks)
# Left out: _retired/, vendor/, generated code (own/generated_*, own/lanec_*, *_calls.h, marshal_*.h: their generators write them back),
# the Linux compat shims (clean/linux, renderer/linux: they stand in for a whole API on purpose), upstream third-party code (ffmpeg, ffx, lua64, miniaudio). Word scan over tracked text files <= 16 MB.
# Bookkeeping: warns, never blocks (see tidy_common.py).  python -B tools/checks/dead_code.py [--list] [--update] [--strict] [--selftest]
import collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T

CODE = ('.cpp', '.h', '.inc', '.inl', '.c', '.cc', '.hpp', '.hlsl', '.hlsli', '.rc', '.asm', '.cs')
TEXT = CODE + ('.py', '.json', '.tsv', '.ini', '.txt', '.sh', '.bat', '.ps1', '.cmake', '.mk', '.lua', '.def', '.md')
NOT_A_READER = ('src/game/vendor_map.tsv', 'src/game/exe/raw_baseline.tsv')        # list every file of src/game: not a use
SKIP = re.compile(r'(^|/)(_retired|generated_[^/]*|lanec_[^/]*)/|_calls\.h$|/marshal_[^/]*\.h$|^src/x64/clean/linux/|^src/x64/renderer/linux/|^src/x64/d3d9/linux/|/ffmpeg/|/ffx/|/lua64/|miniaudio')   # last four: upstream third-party code
WORD = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
INC = re.compile(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]', re.M)
QUOTED_HDR = re.compile(r'"([\w./\\-]+\.(?:h|inc|inl|hpp))"')
ANY_HDR = re.compile(r'[\w.-]+\.(?:h|inc|inl|hpp)\b')
DEF = re.compile(r'^[ \t]*(?:template\s*<(?:[^<>\n]|<[^<>\n]*>)*>\s*)?(?:(?:static|inline|constexpr|__forceinline)\s+)+(?:const\s+)?[A-Za-z_][\w:<>,*& \t]*?[\s*&]([A-Za-z_]\w*)\s*\([^;{}]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{', re.M)
IFDEF = re.compile(r'^\s*#\s*(?:ifdef\s+([A-Za-z_]\w*)|if\s+defined\s*\(?\s*([A-Za-z_]\w*))', re.M)
NOT_FN = {'if', 'for', 'while', 'switch', 'return', 'operator', 'main', 'sizeof', 'defined'}
PLATFORM = re.compile(r'^(_|__|WIN|UNICODE$|NDEBUG$|DEBUG$|NOMINMAX$|BSP_|TEST|LG_TEST)|_H$|_H_$|_INCLUDED$')

def compute(root):
    files = [p for p in T.tracked(root) if p.endswith(TEXT) and not p.startswith('vendor/') and '_retired' not in p and p not in NOT_A_READER and not p.endswith('_baseline.tsv')]   # a baseline names the dead code: no use
    words, inc_named, defined, tool_words = collections.Counter(), collections.Counter(), set(), set()
    headers, defs, ifdefs, pasted_suffix, pasted_prefix = [], [], [], set(), set()
    for p in files:
        t = T.read_text(os.path.join(root, p), 16_000_000)   # rl3_lifted.h (3.4 MB) includes rl3_ticks.h
        if not t: continue
        words.update(WORD.findall(t))
        me = os.path.basename(p)
        names = [m for m in INC.findall(t)] + QUOTED_HDR.findall(t) if p.endswith(CODE) else ANY_HDR.findall(t)
        for b in {re.split(r'[/\\]', x)[-1] for x in names}:
            if b != me: inc_named[b] += 1
        code = re.sub(r'//[^\n]*', '', t) if p.endswith(CODE) else t     # '// #define X before including' is not a definition
        defined.update(re.findall(r'#\s*define\s+([A-Za-z_]\w*)', code))
        defined.update(re.findall(r'(?:^|[\s"\'(,\[])[-/]D\s*([A-Za-z_]\w*)', code))
        if not p.endswith(CODE): tool_words.update(WORD.findall(t))    # a build script or table may pass it as a define
        if p.endswith(CODE) and '##' in t:                                # NAME##_with / m_##NAME: a name a macro builds is no dead name
            pasted_suffix.update(re.findall(r'##\s*(_\w+)', t)); pasted_prefix.update(re.findall(r'(\w+_)\s*##', t))
        if not p.startswith('src/') or SKIP.search(p) or not p.endswith(CODE): continue
        if p.endswith(('.h', '.inc', '.inl', '.hpp')): headers.append(p)
        for m in DEF.finditer(t):
            if m.group(1) not in NOT_FN: defs.append((p, m.group(1)))
        for m in IFDEF.finditer(t):
            ifdefs.append((p, m.group(1) or m.group(2)))
    out = {}
    # gui_gen.py enumerates weapon packages by matching .inc and .h stems.
    packages = set(headers)
    for p in headers:
        if (os.path.dirname(p) == 'src/x64/clean/own/weapons' and p.endswith('.inc')
                and not p.endswith('/new_functions.inc') and p[:-4] + '.h' in packages):
            continue
        if inc_named[os.path.basename(p)] == 0: out['header:' + p] = 1
    def pasted(n):
        return any(n.endswith(x) and words[n[:-len(x)]] for x in pasted_suffix) or any(n.startswith(x) and words[n[len(x):]] for x in pasted_prefix)
    for p, n in defs:
        if words[n] == 1 and not pasted(n): out['fn:%s:%s' % (p, n)] = 1
    for p, mac in ifdefs:
        if mac not in defined and mac not in tool_words and not PLATFORM.search(mac): out['ifdef:%s:%s' % (p, mac)] = 1
    return out

def selftest():
    clean = {'src/a/used.h': '#pragma once\ninline int helper_used(int x) { return x + 1; }\n',
             'src/a/main.cpp': '#include "used.h"\nint f() { return helper_used(1); }\n#ifdef HAS_THING\nint g();\n#endif\n',
             'tools/build.py': "FLAGS = ['/DHAS_THING']\n",
             'src/a/rerun.h': '#define RERUN(name) inline void name() { name##_with(); }\ninline void rotate_with() { }\nRERUN(rotate)\n'}
    weapons = 'src/x64/clean/own/weapons/'
    clean.update({weapons + 'paired.inc': 'GUI_ROW(1)\n', weapons + 'paired.h': '#pragma once\n'})
    plant = {weapons + 'unpaired.inc': 'GUI_ROW(2)\n', 'src/a/orphan.h': '#pragma once\nint orphan_api();\n',
             'src/a/used.h': clean['src/a/used.h'] + 'inline int helper_nobody_calls(int x) { return x * 2; }\n',
             'src/a/worker.h': '#pragma once\n#ifdef NEVER_BUILT_WORKER\nvoid RegisterThing();\n#endif\n',
             'src/a/main.cpp': clean['src/a/main.cpp'] + '#include "worker.h"\n',
             'tools/checks/dead_code_baseline.tsv': 'fn:src/a/used.h:helper_nobody_calls\t1\nheader:src/a/orphan.h\t1\n'}   # a baseline is no reader
    bad = T.selftest(compute, clean, plant, ['header:' + weapons + 'unpaired.inc', 'header:src/a/orphan.h', 'fn:src/a/used.h:helper_nobody_calls', 'ifdef:src/a/worker.h:NEVER_BUILT_WORKER'], 'dead_code')
    root = T.plant_repo(dict(clean, **{'src/a/gen/generated_x/x_calls.h': 'inline int only_here_generated(int a) { return a; }\n'}))
    try:
        got = compute(root)
        if 'header:' + weapons + 'paired.inc' in got: bad.append('dead_code: gui_gen package reported')
        if any('only_here_generated' in k for k in got): bad.append('dead_code: a generated header was reported')
        if any('rotate_with' in k for k in got): bad.append('dead_code: a function a ## macro calls (rotate_with) was reported')
    finally:
        import shutil; shutil.rmtree(root, ignore_errors=True)
    return bad

if __name__ == '__main__': T.main('dead_code', compute, 'dead code: headers nobody includes, functions nobody calls, #ifdef blocks on macros nobody defines', selftest)
