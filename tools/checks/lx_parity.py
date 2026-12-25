# lx_parity.py - check (lxparity 24.12): Windows and Linux do the same thing. Every feature / key / unit that only one of the two builds has must stand in
# tools/checks/lx_parity.tsv with its reason; a new one without a line fails, and so does a line whose difference is gone.
#   python -B tools/checks/lx_parity.py            exit 0 = every difference has a reason
#   python -B tools/checks/lx_parity.py --table    the whole table: every item of every kind against both builds (tab separated)
#   python -B tools/checks/lx_parity.py --plant    faults put into copies of the texts must each be found
# Kinds (what is compared):
#   bootini   the keys of the player's boot.ini that src/x64/boot/launcher.cpp / tools/linux_pkg/bsp.sh hand to the game
#   bootdef   the default of such a key, when the player does not write it (- = the key is not handed over then)
#   template  the keys in the boot.ini the player gets (src/x64/package/boot.ini / the text in bsp.sh)
#   live      the live switches the program reads (live("x"))          cfg    the d3d9.ini keys it reads (cfg, cfg_in, cfg_text)
#   env       the environment variables it reads                        ini    the bsp_ultra.ini keys it reads
#   import    the Windows functions the exe gets (IMP(dll, name))       quit   what is closed in order at the end (quit_add)
#   boot      the functions main() calls (boot/main.cpp / clean/linux/boot/main_linux.cpp)
#   unit      the source files one build compiles and the other does not (clean/modules.json: clean/linux/left_out_check.py)
#   flavour   compiler defines that make a test build of the player's program
#   ifdef     the shared files with blocks for one operating system: how many blocks each has
# The code is read as each compiler sees it: #if / #ifdef on _WIN32, __linux__, BSP_LINUX_BOOT ... are worked out, comments are left out. Generated and
# foreign code is not read. Not seen here: a difference in what a shared line does on each system (that needs a test or a flight).
import collections, functools, os, re, subprocess, sys
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')); X = 'src/x64/'; TSV = 'tools/checks/lx_parity.tsv'
KINDS = ('bootini', 'bootdef', 'template', 'live', 'cfg', 'env', 'ini', 'import', 'quit', 'boot', 'unit', 'flavour', 'ifdef')
OS = re.compile(r'\b(_WIN32|_WIN64|__linux__|__unix__|BSP_LINUX_BOOT)\b')
FACT = {'W': dict(_WIN32=1, _WIN64=1, _MSC_VER=1, __linux__=0, __unix__=0, BSP_LINUX_BOOT=0, __GNUC__=0, _M_X64=1), 'L': dict(_WIN32=0, _WIN64=0, _MSC_VER=0, __linux__=1, __unix__=1, BSP_LINUX_BOOT=1, __GNUC__=1, __x86_64__=1)}
FOREIGN = ('/tests/', '/test/', '/_retired', 'proto/', 'ffmpeg/', '/fsr2/', 'miniaudio', 'verblib', '/harness/', '/native_player/native_', '/lua64/l', 'renderer/tests/', 'renderer/replay/', '/audio/extras/', 'clean/gen_src/', 'rt_vk/rt_test', '/lifter/', '/k2/', '/k3/', '/tools/', '/autotrain/', '/watch/')

over = {}                                                  # --plant: path -> text, or None for "the file is gone"
@functools.lru_cache(None)
def disk(p): return open(os.path.join(REPO, p), encoding='latin1', newline='').read().replace('\r\n', '\n') if os.path.isfile(os.path.join(REPO, p)) else ''
def read(p): return over[p] or '' if p in over else disk(p)
@functools.lru_cache(None)
def tracked():
    r = subprocess.run(['git', 'ls-files', '--cached', '--others', '--exclude-standard', 'src/x64', 'src/shared', 'src/game'], cwd=REPO, capture_output=True, text=True)
    return [f for f in r.stdout.splitlines() if f.endswith(('.cpp', '.h', '.inc', '.inl', '.c', '.cc', '.asm', '.S')) and not any(x in f for x in FOREIGN)]
def files(): return sorted(set(tracked()) | {p for p in over if p.startswith('src/') and p.endswith(('.cpp', '.h', '.inl', '.inc'))} - {p for p in over if over[p] is None})

COMMENT = re.compile(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'|//[^\n]*|/\*.*?\*/', re.S)
@functools.lru_cache(None)
def bare(t): return COMMENT.sub(lambda m: m[0] if m[0][0] in '"\'' else '\n' * m[0].count('\n') or ' ', t)

def truth(expr, side):
    """1 / 0, or None when it hangs on something else than the operating system"""
    fact = FACT[side]
    def with_(unknown):
        def one(m):
            n = m[1] or m[2] or m[3]
            if m[3]: return str(fact.get(n, unknown)) if not n.isdigit() else n
            return '1' if fact.get(n, unknown) else '0'
        e = re.sub(r'defined\s*\(\s*(\w+)\s*\)|defined\s+(\w+)|\b(\w+)\b', one, expr.replace('\\\n', ' '))
        e = re.sub(r'__has_include\s*\([^)]*\)', str(unknown), e); e = e.replace('&&', ' and ').replace('||', ' or '); e = re.sub(r'!(?!=)', ' not ', e)
        try: return bool(eval(e, {'__builtins__': {}}))
        except Exception: return None
    a, b = with_(0), with_(1); return int(a) if a == b and a is not None else None

DIRECTIVE = re.compile(r'^[ \t]*#[ \t]*(ifdef|ifndef|if|elif|else|endif)\b((?:\\\n|[^\n])*)', re.M)
@functools.lru_cache(None)
def seen(text, side):
    """the text as this side's compiler sees it"""
    out, stack, at, on = [], [], 0, True
    for m in DIRECTIVE.finditer(text):
        if on: out.append(text[at:m.start()])
        at = m.end(); d, e = m[1], m[2]
        if d in ('if', 'ifdef', 'ifndef'):
            v = truth(e if d == 'if' else 'defined(%s)' % e.strip().split()[0], side) if e.strip() else None
            if d == 'ifndef' and v is not None: v = 1 - v
            stack.append([on, v == 1, v != 0]); on = on and v != 0
        elif stack and d in ('elif', 'else'):
            outer, taken, _ = stack[-1]; v = 1 if d == 'else' else truth(e, side)
            on = outer and not taken and v != 0; stack[-1][1] = taken or v == 1
        elif stack: on = stack.pop()[0]
    if on: out.append(text[at:])
    return ''.join(out)

def blocks(text): return sum(1 for m in DIRECTIVE.finditer(text) if m[1] in ('if', 'ifdef', 'ifndef', 'elif') and OS.search(m[2]))

# ---- which files each build compiles (the program itself; clean/modules.json is left_out_check.py's)
def windows_units():
    b = read(X + 'build.py'); m = re.search(r'^rt=\[unit\(f\) for d in\(([^)]*)\)', b, re.M); dirs = re.findall(r"'(\w+)'", m[1]) if m else []
    if not dirs: return {'?? build.py: the list rt= is not found'}
    here = {X + d + '/' + n for d in dirs if os.path.isdir(os.path.join(REPO, X + d)) for n in os.listdir(os.path.join(REPO, X + d))} - {p for p in over if over[p] is None}   # the folder as build.py's glob sees it
    u = {f for f in here | set(files()) for d in dirs if re.fullmatch(re.escape(X + d) + r'/[^/]+\.(cpp|asm)', f)}
    r = read(X + 'renderer/build.py'); u |= {X + p for p in re.findall(r"cc\('(renderer/[\w/]+\.cpp)'", r) if 'test' not in p}
    return u
def linux_units():
    mk = read(X + 'clean/linux/boot/boot.mk'); B = X + 'clean/linux/boot/'; u = set(); have = set(files())
    names = set(); m2 = read(B + 'm2_build.sh')
    for var in ('BOOT_RT', 'EH_O', r'IMP_O\?'):
        m = re.search(r'^%s=((?:[^\n]*\\\n)*[^\n]*)' % var, mk, re.M); names |= set(re.findall(r'o/(\w+)\.o', m[1])) if m else {'?? boot.mk: %s' % var}
    m = re.search(r'^bsp_boot_rows:([^\n]*)', mk, re.M); names |= set(re.findall(r'o/(\w+)\.o', m[1])) if m else {'?? boot.mk: bsp_boot_rows'}
    m = re.search(r'TEST_O=([^"]*)"', m2); names |= set(re.findall(r'o/(\w+)\.o', m[1])) if m else {'?? m2_build.sh: TEST_O'}
    PLACE = {'boot': (X + 'runtime/%s.cpp', B + '%s.cpp', B + '%s.S'), 'imp': (X + 'imports/%s.cpp', X + 'imports/linux/%s.cpp'), 'np': (X + 'clean/linux/native_player/%s.cpp',), 'eh': (X + 'eh/%s.cpp',),
             'bootm': (X + 'boot/%s.cpp', B + '%s.cpp'), 'patches': (X + 'patches/%s.cpp',), 'test': (X + 'test/%s.cpp',)}
    for n in names:
        if n.startswith('??'): u.add(n); continue
        pre, _, rest = n.partition('_'); rest = re.sub(r'^main_linux_rows$', 'main_linux', rest)
        rule = re.search(r'^o/%s\.o:\s*(\S+\.(?:cpp|S|c))' % re.escape(n), mk, re.M)
        hit = [rule[1].replace('$(B)', 'clean/linux/boot')] if rule else []
        hit = [X + h for h in hit] or [p % rest for p in PLACE.get(pre, ()) if p % rest in have or os.path.isfile(os.path.join(REPO, p % rest))]
        u.add(hit[0] if hit else '?? the source of o/%s.o' % n)
    rows = read(B + 'rows.mk')
    for o in re.findall(r'^o/\w+\.o:\s*((?:clean|boot)/[\w/]+\.cpp)', rows, re.M): u.add(X + o)
    ex = ' '.join(re.findall(r'^BOOT_EXTRA\+?=((?:[^\n]*\\\n)*[^\n]*)', rows, re.M)); u |= {X + 'clean/' + w for w in re.findall(r'(?<![\w/])[a-z_0-9]+\.cpp', ex)}
    if any(p.endswith('/ultra_x64.cpp') for p in files()): u.add(X + 'clean/ultra_x64.cpp') if 'ultra_x64.cpp is in the host list' in rows else None
    if 'for f in x64/d3d9/*.cpp' in read(X + 'd3d9/linux/build_l4.sh'): u |= {f for f in files() if re.fullmatch(X + r'd3d9/[^/]+\.cpp', f)}
    else: u.add('?? build_l4.sh: the list of d3d9/*.cpp')
    u |= {X + p for p in ('renderer/r4core.cpp', 'renderer/linux/r4api_linux.cpp', 'renderer/linux/win_shim_impl.cpp', 'renderer/rt_vk/rt_vk.cpp') if 'x64/' + p in m2 + read(X + 'd3d9/linux/build_l4.sh') or p.endswith('rt_vk.cpp') and '/rt_vk.cpp' in m2}
    return u

# ---- one side's texts: a file only one build compiles, and the headers only such files include, are read for that side alone
@functools.lru_cache(None)
def included(t): return {os.path.basename(i) for i in re.findall(r'^\s*#\s*include\s+"([^"]+)"', t, re.M)}
def texts():
    w, l = windows_units(), linux_units(); fs = files(); only = {f: 'W' for f in w - l}; only.update({f: 'L' for f in l - w})
    for f in fs:
        if '/linux/' in f and f not in only: only[f] = 'L' if '/clean/linux/' not in f or f in l else None    # clean/linux: hosts and tests beside the player's units
    near = [f for f in fs if re.match(X + r'(boot|runtime|eh|imports|patches|d3d9|test)/', f) or f in only]
    users = collections.defaultdict(set)
    for f in near:
        for i in included(read(f)): users[i].add(f)
    for _ in range(3):
        for f in near:
            if f in only or not f.endswith(('.h', '.inc', '.inl')): continue
            by = {only.get(u, 'both') for u in users.get(os.path.basename(f), ())}
            if len(by) == 1 and by & {'W', 'L'}: only[f] = by.pop()
    return fs, only

PATTERNS = {'live': re.compile(r'(?<![\w.:>])(?:x32::)?live\(\s*"(\w+)"'), 'env': re.compile(r'\b(?:getenv|_wgetenv|secure_getenv|GetEnvironmentVariable[AW]?|env)\s*\(\s*L?"([A-Z][A-Z0-9_]+)"'),
            'cfg': re.compile(r'\bcfg(?:_text)?\(\s*"(\w+)"|\bcfg_in\(\s*"(\w+)"\s*,\s*"(\w+)"'), 'ini': re.compile(r'\bIni(?:Int|Float|Text|String|Bool)\w*\(\s*"(\w+)"\s*,\s*"(\w+)"'),
            'import': re.compile(r'\bIMP\w*\(\s*(\w+)\s*,\s*(\w+)\s*,'), 'quit': re.compile(r'\bquit_add\(\s*"([^"]+)"')}
WORDS = {'live': ('live(',), 'env': ('env', 'Environment'), 'cfg': ('cfg',), 'ini': ('Ini',), 'import': ('IMP',), 'quit': ('quit_add',)}   # a quick look before the pattern
SYSTEMS = ('_WIN', '__linux__', '__unix__', 'BSP_LINUX_BOOT')
def for_one(t): return any(s in t for s in SYSTEMS) and OS.search(t)
@functools.lru_cache(None)
def scan(raw):
    """what this text reads: [(kind, item, on Windows, on Linux)], and how many blocks for one system it has"""
    out, os_ = [], for_one(raw); hits = {k for k, p in PATTERNS.items() if any(w in raw for w in WORDS[k]) and p.search(raw)}
    if hits:
        t = bare(raw); sides = [seen(t, s) if for_one(t) else t for s in 'WL']
        for k in hits:
            w, l = ({'.'.join(x for x in m.groups() if x) for m in PATTERNS[k].finditer(s)} for s in sides); out += [(k, x, x in w, x in l) for x in w | l]
    return out, blocks(raw) if os_ else 0

def launcher_keys(t):
    t = bare(t); keys = set(re.findall(r'\bget\("(\w+)"', t)) | set(re.findall(r'\bk\.count\("(\w+)"\)', t)) | set(re.findall(r'\["(\w+)"\]', t))
    for l in re.findall(r'for \(const char\* n : \{([^}]*)\}\)', t): keys |= set(re.findall(r'"(\w+)"', l))
    dflt = dict(re.findall(r'\bget\("(\w+)",\s*"([^"]*)"', t)); m = re.search(r'for \(const char\* n : \{([^}]*)\}\) \{ std::string v = get\(n, strcmp\(n, "(\w+)"\) \? "(\w+)" : "(\w+)"\)', t)
    if m: dflt.update({n: m[4] if n == m[2] else m[3] for n in re.findall(r'"(\w+)"', m[1])})
    return keys, {k: dflt.get(k, '-') for k in keys}
def bsp_keys(t):
    code = re.sub(r"<<'END'\n.*?\nEND\n", '\n', t, flags=re.S); code = '\n'.join(re.sub(r'(^|\s)#.*', '', l) for l in code.split('\n'))
    keys, dflt = set(), {}
    for n, d in re.findall(r'\bget (\w+) ("[^"]*"|\S*?)(?=[;\s])', code): keys.add(n); dflt.setdefault(n, d.strip('"'))
    keys |= set(re.findall(r'\bhas (\w+)(?=\s*(?:&&|\|\||;|\)))', code)) | set(re.findall(r'\bK\[(\w+)\]', code)) | set(re.findall(r's/\^(\w+)=(?:\\\(|//p)', code)) - {'options', 'game_dir'}
    for l, body in re.findall(r'\bfor n in ([\w ]+); do(.*?)\bdone', code, re.S):
        if re.search(r'\b(get|has) \$n', body): keys |= set(l.split())
        if re.search(r'\bget \$n \$d', body): m = re.search(r'\bd=(\w+)', body); dflt.update({n: '0' if '[ $n = %s ] && d=0' % n in body else m[1] if m else '??' for n in l.split()})
    return keys - {'n'}, {k: dflt.get(k, '-') for k in keys - {'n'}}
def template(t): return {m[1] for m in re.finditer(r'^(\w+)=', t, re.M)}
def body(t, side):
    """the names main() calls"""
    t = seen(bare(t), side); a = re.search(r'\bint main\([^)]*\)\s*\{', t)
    if not a: return {'?? main() not found'}
    t = t[a.end():]
    return {n for n in re.findall(r'(?<![\w.>])((?:\w+::)*\w+)\(', t)} - {'if', 'for', 'while', 'return', 'sizeof', 'switch', 'catch', 'defined', 'defined_', 'atoi', 'std::atoi', 'strtoul', 'std::strtoul', 'strlen', 'strncmp', 'fgets', 'fclose', 'fflush', 'S', 'b', 'w', 'std::string', 'std::wstring', 'wchar_t', 'd', 'n'}

def compare():
    """{kind: {item: [windows, linux]}}"""
    T = {k: collections.defaultdict(lambda: ['-', '-']) for k in KINDS}
    L, B = read(X + 'boot/launcher.cpp'), read('tools/linux_pkg/bsp.sh'); wk, wd = launcher_keys(L); lk, ld = bsp_keys(B)
    for i, keys, d in ((0, wk, wd), (1, lk, ld)):
        for k in keys: T['bootini'][k][i] = 'yes'
    for k in wk & lk: T['bootdef'][k] = [wd[k] or 'empty', ld[k] or 'empty']
    m = re.search(r"<<'END'\n(.*?)\nEND\n", B, re.S)
    for i, t in ((0, read(X + 'package/boot.ini')), (1, m[1] if m else '')):
        for k in template(t): T['template'][k][i] = 'yes'
    fs, only = texts()
    for f in fs:
        o = only.get(f, 'both')
        if o is None: continue
        found, n = scan(read(f))
        if o == 'both' and n: T['ifdef'][f] = ['%d blocks' % n, '%d blocks' % n]
        for k, x, *on in found:
            for i, side in enumerate('WL'):
                if on[i] and o in ('both', side): T[k][x][i] = 'yes'
    for i, (side, p) in enumerate((('W', 'boot/main.cpp'), ('L', 'clean/linux/boot/main_linux.cpp'))):
        for n in body(read(X + p), side): T['boot'][n.replace('x32::', '')][i] = 'yes'
    for i, u in enumerate((windows_units(), linux_units())):
        for f in u: T['unit'][f][i] = 'yes'
    flag = lambda t, var: set(re.findall(r'-D(BSP_CHECK_ADDRESSES|BSP_OWNER_PAGES|BSP_ASAN|BSP_WORD_WATCH|_DEBUG|BSP_ORACLE_RUNTIME|BSP_LISTS_MOVE)\b', ' '.join(re.findall(r'^(?:[^\s#:=]+:\s*)?%s\s*\+?=.*' % var, t, re.M))))   # also "o/x.o: F=...", the flags of one object
    for i, t in ((1, read(X + 'clean/linux/boot/rows.mk')), (1, read(X + 'clean/linux/boot/boot.mk'))):
        for d in flag(t, 'F'): T['flavour'][d][i] = 'yes'
    for d in re.findall(r"/D(BSP_CHECK_ADDRESSES|BSP_WORD_WATCH|_DEBUG)\b", read(X + 'clean/port.py') + read(X + 'build.py')): T['flavour'][d][0] = 'yes'
    return T

def reasons():
    r, bad = {}, []
    for n, l in enumerate(read(TSV).split('\n'), 1):
        if not l.strip() or l[0] == '#': continue
        c = l.split('\t')
        if len(c) != 5 or c[0] not in KINDS: bad.append('%s:%d: not "kind, item, windows, linux, reason": %s' % (TSV, n, l[:80])); continue
        if len(c[4].strip()) < 12: bad.append('%s:%d: %s %s has no reason' % (TSV, n, c[0], c[1]))
        if (c[0], c[1]) in r: bad.append('%s:%d: %s %s stands there twice' % (TSV, n, c[0], c[1]))
        r[c[0], c[1]] = (c[2], c[3])
    return r, bad

def judge(T=None):
    T = T or compare(); r, bad = reasons(); n = 0; open_ = set(r)
    for k in KINDS:
        if not T[k] and k != 'flavour': bad.append('%s: nothing found on either side, the check is blind (the code it reads moved?)' % k)
        for x, (w, l) in sorted(T[k].items()):
            n += 1
            if x.startswith('??'): bad.append('%s: %s (the check cannot read the build any more)' % (k, x)); continue
            if w == l and k != 'ifdef': continue
            open_.discard((k, x)); have = r.get((k, x))
            if have is None: bad.append('%s %s: Windows %s, Linux %s, and no reason in %s' % (k, x, w, l, TSV))
            elif have != (w, l): bad.append('%s %s: Windows %s, Linux %s; the reason was written for %s / %s: look again' % (k, x, w, l, *have))
    bad += ['%s %s: the reason in %s is for a difference that is gone' % (k, x, TSV) for k, x in sorted(open_)]
    return n, bad, T

def plants():
    """(name, the file, the change, what must be named)"""
    P = X + 'boot/launcher.cpp'; S = 'tools/linux_pkg/bsp.sh'; I = X + 'imports/'
    ins = lambda at, new: lambda t: t.replace(at, new + at, 1)
    return [('a new boot.ini key on Windows only', P, ins('const std::string r = plain(root)', 'get("hdr_out", "0"); '), 'bootini hdr_out'),
            ('a new boot.ini key on Linux only', S, ins('exec 9>', 'has gamescope && echo x\n'), 'bootini gamescope'),
            ('sound off by default on Linux', S, lambda t: t.replace('d=1; [ $n = posted ] && d=0', 'd=0; [ $n = posted ] && d=0'), 'bootdef sound'),
            ('live.ini key read on Windows only', I + 'imp_live.cpp', lambda t: t + '\nint zz = x32::live("night_mode", 0);\n', 'live night_mode'),
            ('d3d9.ini key read inside #ifdef _WIN32', X + 'd3d9/ring.cpp', lambda t: t + '\n#ifdef _WIN32\nstatic int zz = cfg("vrr", 0);\n#endif\n', 'cfg vrr'),
            ('... and the block itself', X + 'd3d9/ring.cpp', lambda t: t + '\n#if defined(__linux__)\nstatic int zz;\n#endif\n', 'ifdef src/x64/d3d9/ring.cpp'),
            ('a bsp_ultra.ini key behind #ifndef _WIN32', X + 'clean/own/fx/night_light.cpp', lambda t: t + '\n#ifndef _WIN32\nint zz = ultra::IniInt("night", "moon_only", 0);\n#endif\n', 'ini night.moon_only'),
            ('an import answered on Windows only', I + 'imp_live.cpp', lambda t: t + '\nIMP(user32, FlashWindow, 2) { RET32(1); }\n', 'import user32.FlashWindow'),
            ('a new unit of the Windows runtime', X + 'runtime/hdr_probe.cpp', lambda t: 'int x;\n', 'unit src/x64/runtime/hdr_probe.cpp'),
            ('a unit taken out of the Linux build', X + 'clean/linux/boot/boot.mk', lambda t: t.replace(' o/imp_imp_films.o', ''), 'unit src/x64/imports/imp_films.cpp'),
            ('main() calls something new on Windows', X + 'boot/main.cpp', ins('g_args = v[3];', 'steam_init(); '), 'boot steam_init'),
            ('a stop step dropped on Linux', X + 'clean/linux/boot/main_linux.cpp', lambda t: t.replace('quit_add("sound and films"', 'nothing("sound and films"'), 'quit sound and films'),
            ('the test flavour in the player\'s build', X + 'clean/linux/boot/rows.mk', lambda t: t.replace('F=-std=c++20', 'F=-DBSP_CHECK_ADDRESSES -std=c++20', 1), 'flavour BSP_CHECK_ADDRESSES'),
            ('... in the flags of one object only', X + 'clean/linux/boot/rows.mk', lambda t: t.replace('o/draw_calls.o: F=-std=c++20', 'o/draw_calls.o: F=-DBSP_CHECK_ADDRESSES -std=c++20'), 'flavour BSP_CHECK_ADDRESSES'),
            ('a reason taken away', TSV, lambda t: re.sub(r'(?m)^(bootini\tgame\t.*\t)[^\t\n]*$', r'\1', t), 'bootini game has no reason'),
            ('a reason for nothing', TSV, lambda t: t + 'cfg\told_key\tyes\t-\tonce there was a reason\n', 'cfg old_key'),
            ('the launcher moved away', P, lambda t: '', 'bootini')]
def main():
    if '--table' in sys.argv:
        r, _ = reasons(); why = {tuple(l.split('\t')[:2]): l.split('\t')[4] for l in read(TSV).split('\n') if l.count('\t') == 4}
        print('kind\titem\twindows\tlinux\treason')
        for k, t in compare().items():
            for x, (w, l) in sorted(t.items()): print('\t'.join((k, x, w, l, why.get((k, x), '' if w == l and k != 'ifdef' else '?? NO REASON'))))
        return 0
    n, bad, T = judge()
    if '--plant' in sys.argv and not bad:
        for name, p, change, want in plants():
            old = read(p); new = change(old); over.clear(); over[p] = new or None
            try: w = [b for b in judge()[1] if want in b] if new != old else None
            finally: over.clear()
            print('plant %-46s %s' % (name, 'its place is gone' if w is None else 'caught: ' + w[0][:120] if w else 'NOT caught'))
            if not w: bad.append('plant "%s" not caught' % name)
    for b in bad: print('FAIL', b)
    print('LX_PARITY', 'FAIL %d' % len(bad) if bad else 'PASS', '(%d items of %d kinds: %s)' % (n, len(KINDS), ', '.join('%s %d' % (k, len(T[k])) for k in KINDS))); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
