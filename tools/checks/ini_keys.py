# ini_keys.py - check (tidy1, 22.12): (1) keys of config/game/bsp_ultra.ini and src/x64/boot/{d3d9,live}.ini that no source word mentions ("unref:"),
# (2) keys that code reads with GetPrivateProfile*("section", "key") from a section the ini has, but the ini does not list ("undoc:").
# Word match over tracked code (src/, tools/, config/; not _retired/vendor/ini files; files > 2 MB skipped). A key built from a prefix in code goes to
# tools/checks/ini_keys_allow.txt (one key or `prefix*` per line). Key = unref:<ini>:<section>.<key> / undoc:<section>.<key>, count 1; a new one is a WARN.
# Bookkeeping: warns, never blocks (see tidy_common.py).
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
INIS = ('config/game/bsp_ultra.ini', 'src/x64/boot/d3d9.ini', 'src/x64/boot/live.ini')
EXT = ('.cpp', '.h', '.inc', '.inl', '.c', '.cc', '.hpp', '.py', '.hlsl', '.lua', '.json', '.cs')
WORD = re.compile(r'[A-Za-z_][A-Za-z0-9_]*')
READ = re.compile(r'GetPrivateProfile(?:Int|String)[AW]?\s*\(\s*L?"([^"]+)"\s*,\s*L?"([^"]+)"')

def parse_ini(path):
    sec, keys = '', []
    for ln in open(path, encoding='utf-8', errors='replace'):
        s = ln.strip()
        if not s or s[0] in ';#': continue
        if s[0] == '[' and ']' in s: sec = s[1:s.index(']')]; continue
        if '=' in s: keys.append((sec, s.split('=', 1)[0].strip()))
    return keys

def allowed(root):
    p = os.path.join(root, 'tools', 'checks', 'ini_keys_allow.txt'); ex, pre = set(), []
    if os.path.exists(p):
        for ln in open(p, encoding='utf-8'):
            ln = ln.split('#')[0].strip()
            if ln.endswith('*'): pre.append(ln[:-1])
            elif ln: ex.add(ln)
    return ex, pre

def compute(root):
    inis = {i: parse_ini(os.path.join(root, i)) for i in INIS if os.path.exists(os.path.join(root, i))}
    words, reads = set(), set()
    for p in T.tracked(root):
        if not p.endswith(EXT) or not p.startswith(('src/', 'tools/', 'config/')) or '_retired' in p: continue
        t = T.read_text(os.path.join(root, p))
        words.update(WORD.findall(t))
        for m in READ.finditer(t): reads.add((m.group(1), m.group(2)))
    ex, pre = allowed(root); out = {}
    secs = {}
    for i, ks in inis.items():
        for s, k in ks:
            secs.setdefault(s, set()).add(k)
            if k not in words and k not in ex and not any(k.startswith(x) for x in pre): out['unref:%s:%s.%s' % (os.path.basename(i), s, k)] = 1
    for s, k in sorted(reads):
        if s in secs and k not in secs[s] and k not in ex and not any(k.startswith(x) for x in pre): out['undoc:%s.%s' % (s, k)] = 1
    return out

def selftest():
    ini = '[s]\n; c\na_key=1\n'
    code = 'int x = GetPrivateProfileIntA("s", "a_key", 0, f);\n'
    return T.selftest(compute, {'config/game/bsp_ultra.ini': ini, 'src/a.cpp': code},
                      {'config/game/bsp_ultra.ini': ini + 'zzz_unused=2\n', 'src/b.cpp': code.replace('a_key', 'qqq_hidden')},
                      ['unref:bsp_ultra.ini:s.zzz_unused', 'undoc:s.qqq_hidden'], 'ini_keys')

if __name__ == '__main__': T.main('ini_keys', compute, 'unreferenced / undocumented ini keys', selftest)
