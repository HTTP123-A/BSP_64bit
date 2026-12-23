# tidy_markers.py - check (tidy1, 22.12): per directory the number of `#if 0` blocks, TODO/FIXME/XXX and commented-out statements (`// foo(bar);`) in code under src/ and tools/.
# Ratchet only: a count above its baseline is a WARN. Third-party code (miniaudio, lua64, ffx) and _retired / vendor are skipped.
# Bookkeeping: warns, never blocks (see tidy_common.py).
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import tidy_common as T
EXT = ('.cpp', '.h', '.inc', '.c', '.cc', '.hpp', '.py', '.hlsl')
SKIP = ('_retired', 'miniaudio', 'lua64', '/ffx', 'third_party', '/stb_', 'imgui')
IF0 = re.compile(r'^\s*#\s*if\s+0\b', re.M)
TODO = re.compile(r'\b(?:TODO|FIXME|XXX)\b')
CSTMT = re.compile(r'^\s*//\s*[A-Za-z_][\w:.\->\[\]\s,*()"+=&<>]*;\s*$', re.M)

def compute(root):
    out = {}
    for p in T.tracked(root):
        if not p.endswith(EXT) or not p.startswith(('src/', 'tools/')) or any(s in p for s in SKIP): continue
        t = T.read_text(os.path.join(root, p))
        if not t: continue
        d = '/'.join(p.split('/')[:-1][:5])
        for m, rx in (('if0', IF0), ('todo', TODO), ('commented_stmt', CSTMT)):
            if p.endswith('.py') and m != 'todo': continue
            n = len(rx.findall(t))
            if n: out['%s:%s' % (d, m)] = out.get('%s:%s' % (d, m), 0) + n
    return out

def selftest():
    return T.selftest(compute, {'src/a/x.cpp': 'int f(){return 1;}\n'},
                      {'src/a/y.cpp': '#if 0\nint g;\n#endif\n// TODO fix\n//   foo(bar);\n'},
                      ['src/a:if0', 'src/a:todo', 'src/a:commented_stmt'], 'tidy_markers')

if __name__ == '__main__': T.main('tidy_markers', compute, 'per directory: #if 0, TODO/FIXME, commented-out statements', selftest)
