# runtime_writes.py - the renderer host never writes a file under g_analysis (the installed package's analysis folder) while the game runs.
# Why (B20.9): thin_aa.inl wrote game/analysis/shaders_sm5/cso_thin/*.cso into the installed Linux package; the next start's package self-test
# (tools/linux_pkg/bsppkg.py) refused it: "in the folder but not in the manifest". Run-time shader blobs go to userCache() (bsp_r4host.cpp:
# %LOCALAPPDATA%\BSP\shader_cache, ~/.cache/bsp/shader_cache on Linux).
# Rule: every bspWriteBlob / D3DWriteBlobToFile / ofstream / fopen in src/x64/renderer/src/host_dx11 gets its path from userCache(...), directly or
# through local variables defined a few lines above; a path that is or comes from g_analysis (or variantCachePath, which builds one) fails
# (followed back through local variables up to 20 lines; a path that cannot be followed is not judged).
# A write that is not a player-run write (the bspWriteBlob body itself, the dev-only BSP_SHADER_CACHE=dump) carries "runtime-write-ok: <why>".
#   python -B tools/checks/runtime_writes.py            exit 0 = clean, 1 = a write under the package folder (listed)
#   python -B tools/checks/runtime_writes.py --plant    plants (a cso write under g_analysis, a variable from g_analysis) must be caught
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DIR = 'src/x64/renderer/src/host_dx11'
WRITE = re.compile(r'\b(?:bspWriteBlob|D3DWriteBlobToFile)\s*\(\s*[^,]+,\s*([^,)]+)|std::ofstream\s+\w+\s*\(\s*([^,)]+)|\b_?w?fopen(?:_s)?\s*\(\s*(?:&\w+\s*,\s*)?([^,]+?)\s*,\s*L?"[wa]')
BAD = re.compile(r'\bg_analysis\b|\bvariantCachePath\s*\(')
GOOD = re.compile(r'\buserCache\s*\(|\buserCacheDir\s*\(|\bg_out\b|\bg_lastDir\b')   # g_lastDir: whiterect dumps, only ever set from g_out (checked below)
OUTERMOST = re.compile(r'^\(*\s*(?:userCache|userCacheDir)\s*\(')
BACK = 20

def judge(path, lines):
    out = []
    for i, l in enumerate(lines):
        m = WRITE.search(l.split('//')[0])
        if not m: continue
        if 'runtime-write-ok' in l or (i and 'runtime-write-ok' in lines[i - 1]): continue
        expr = next(g for g in m.groups() if g).strip()
        verdict = resolve(expr, lines, i, 0)
        if verdict != 'ok': out.append('%s:%d: %s (path %s)' % (path, i + 1, verdict, expr))
    return out

def resolve(expr, lines, at, depth):
    if OUTERMOST.search(expr.strip()): return 'ok'                  # userCache(variantCachePath(..)): the package path mapped to the user's cache
    if BAD.search(expr): return 'writes under g_analysis (the installed package): use userCache()'
    if GOOD.search(expr): return 'ok'
    v = re.match(r'(\w+)(?:\.c_str\(\)|\.string\(\))?$', expr.strip())
    if not v or depth > 4: return 'ok'                              # not traced back to g_analysis (a log in g_out, a trace path, the cwd)
    name = v[1]
    for j in range(at - 1, max(-1, at - BACK), -1):
        code = lines[j].split('//')[0]
        d = re.search(r'\b%s\s*(?:=|\+=)\s*([^;{]+)' % re.escape(name), code) or re.search(r'\b(?:fs::path|auto|std::filesystem::path)\s+(?:\w+\s*=\s*[^,;]+,\s*)*%s\s*\(\s*([^;{]+)\)' % re.escape(name), code)
        if d:
            rhs = d[1]
            if '+=' in code[d.start():d.end()] and not BAD.search(rhs): continue   # tmp += ".tmp": look further up for where tmp came from
            return resolve(rhs.split(',')[0] if not BAD.search(rhs) and not GOOD.search(rhs) else rhs, lines, j, depth + 1)
    return 'ok'

def sources():
    d = os.path.join(R, DIR)
    return {os.path.join(DIR, f).replace('\\', '/'): open(os.path.join(d, f), encoding='latin-1').read().splitlines() for f in sorted(os.listdir(d)) if f.endswith(('.cpp', '.inl', '.h'))}

def run(files):
    bad = []
    for p, lines in files.items():
        bad += judge(p, lines)
        bad += ['%s:%d: g_lastDir set from g_analysis (whiterect dumps go to g_out)' % (p, i + 1) for i, l in enumerate(lines) if re.search(r'\bg_lastDir\s*=[^=][^;]*\bg_analysis\b', l.split('//')[0])]
    return bad

def main():
    files = sources(); bad = run(files)
    for b in bad: print('runtime_writes:', b)
    ok = not bad
    if '--plant' in sys.argv:
        plants = [('a cso written under g_analysis', ['    if (b) bspWriteBlob(b.Get(), g_analysis / "shaders_sm5" / "cso_thin" / "x.cso");']),
                  ('a variable that comes from g_analysis', ['    const fs::path cache = g_analysis / "shaders_sm5" / "cso_thin" / name;', '    std::error_code ec;', '    bspWriteBlob(b.Get(), cache);']),
                  ('a tmp copy of a package path', ['    const fs::path c = variantCachePath(name, key);', '    fs::path tmp = c; tmp += L".tmp";', '    bspWriteBlob(b, tmp);']),
                  ('a log opened in the package folder', ['    FILE* f = _wfopen((g_analysis / L"x.txt").c_str(), L"w");'])]
        for what, text in plants:
            hit = bool(run({'plant.inl': text})); ok &= hit
            print('runtime_writes plant: %-40s %s' % (what, 'caught' if hit else 'NOT CAUGHT'))
        good = run({'good.inl': ['    const fs::path mine = userCache(cache);', '    bspWriteBlob(b.Get(), mine);']})
        if good: ok = False; print('runtime_writes plant: a userCache write was refused: %s' % good)
    n = sum(1 for p, ls in files.items() for l in ls if WRITE.search(l.split('//')[0]))
    print('runtime_writes: %d file writes in %s, %s' % (n, DIR, 'none under the package folder' if not bad else 'FAIL (%d)' % len(bad)))
    return 0 if ok else 1

if __name__ == '__main__': sys.exit(main())
