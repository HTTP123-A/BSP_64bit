# k3deps.py - which clean modules (modules.json "own" entries) include a given set of files (quoted #include closure). Read only.
#   python -B k3/k3deps.py FILELIST      (paths relative to clean/, one per line)  -> prints module names, one per line
import json, os, re, sys, functools
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); C = W + '/clean'; G = C + '/gen_src'
M = json.load(open(C + '/modules.json'))
inc_re = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
@functools.lru_cache(None)
def incs(p):
    try: t = open(p, encoding='latin1').read()
    except OSError: return ()
    return tuple(inc_re.findall(t))
def closure(tu, dirs):
    seen, st = set(), [os.path.normpath(tu)]
    while st:
        p = st.pop()
        if p in seen: continue
        seen.add(p)
        for i in incs(p):
            for d in [os.path.dirname(p)] + dirs:
                q = os.path.normpath(os.path.join(d, i))
                if os.path.exists(q): st.append(q); break
    return seen
want = {os.path.normpath(C + '/' + l.strip()) for l in open(sys.argv[1]) if l.strip()}
for n, m in M.items():
    if 'own' not in m: continue
    dirs = [G + '/' + x for x in m['inc']] + [C]
    if closure(C + '/own/' + m['own'], dirs) & want: print(n)
