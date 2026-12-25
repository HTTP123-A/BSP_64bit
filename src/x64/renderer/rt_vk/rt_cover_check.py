"""rt_cover_check.py - B20.10 review item 10: RT reads only bytes of a DYNAMIC buffer that the game wrote since its mirror started.

  python -B src/x64/renderer/rt_vk/rt_cover_check.py     exit 0 = the test passes and every plant is caught (a few seconds, no GPU)

1. rt_cover.h (covered / ready) is compiled together with the marking code of OP_UPLOAD_BUF, taken from bsp_r4host.cpp as it is, and checked
   against a byte-exact model over random uploads and questions.
2. rtg::snap (bsp_r4host_rt.inl) asks before each dynamic read: index range, bone / weight / UV range, instance rows, dynamic vertices.
Plants: the old rule and each guard taken out, in memory; each must be caught.
"""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); HOST = os.path.join(HERE, '..', 'src', 'host_dx11')
REPO = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..'))
read = lambda p: open(p, encoding='latin1').read().replace('\r\n', '\n')
cover, host, rt = read(os.path.join(HERE, 'rt_cover.h')), read(os.path.join(HOST, 'bsp_r4host.cpp')), read(os.path.join(HOST, 'bsp_r4host_rt.inl'))

MARK = re.compile(r'        if \(r && !r->rtCov\.empty\(\)[^\n]*\n[^\n]*rtCov\[k / 64\] \|= [^\n]*\n')
GUARDS = [   # what, the text that must be there
    ('index range of a static-vertex draw', 'if (!ready(ib, (size_t)d.startIndex * isz, n * isz)) { g_skR.add("uncovered", VI); return; }'),
    ('bone / weight / UV range', 'if (!ready(sr, (size_t)STREAM[ss[q]].off + (size_t)vFirst * st, (size_t)d.numVertices * st)) { g_skR.add("uncovered", VI); return; }'),
    ('instance rows', 'if (!ready(sb, off, len)) { g_skR.add("uncovered", VI); return; }'),
    ('dynamic vertices + indices', 'if (!covered(vb, v0, vl) || !covered(ib, i0, il)) { g_dynUncovered++; return; }')]
TEST = r'''
#include <algorithm>
#include <cstdio>
#include <memory>
#include <random>
%s
struct Res { std::vector<uint8_t> cpu; std::vector<uint64_t> rtCov; }; struct Up { size_t offset, bytes; };
static void mark(Res* r, const Up& b) {
%s}
int main() {
    std::mt19937 g(7); long asked = 0, yes = 0, bad = 0;
    for (int round = 0; round < 3000; round++) {
        const size_t size = 1 + g() %% 40000; Res r; r.cpu.assign(size, 0); r.rtCov.assign((size + 255) / 256 / 64 + 1, 0); std::vector<char> real(size, 0);
        for (int u = g() %% 6; u >= 0; u--) {   // the game uploads whole 256-byte blocks here, or up to the end: the bits are per block
            Up b{(size_t)(g() %% (size + 300)) / 256 * 256, 0}; b.bytes = (1 + g() %% 40) * 256; mark(&r, b);
            for (size_t k = b.offset; k < std::min(size, b.offset + b.bytes); k++) real[k] = 1; }
        for (int q = 0; q < 40; q++) {
            const size_t off = g() %% (size + 200), len = g() %% 3 ? g() %% 3000 : size - std::min(size, off) + g() %% 64; bool want = true;
            for (size_t k = off; k < std::min(size, off + len); k++) want = want && real[k];
            if (off < size && len) { const size_t a = off / 256 * 256, e = std::min(size, ((std::min(size, off + len) - 1) / 256 + 1) * 256); for (size_t k = a; k < e; k++) want = want && real[k]; }
            const bool got = rtcover::ready(r.rtCov, size, off, len); asked++; yes += got; bad += got != want;
            if (off + len <= size && len) bad += rtcover::covered(r.rtCov, off, len) != want;
        }
    }
    bad += !rtcover::ready({}, 100, 0, 50) || !rtcover::covered({}, 0, 50);   // static buffer
    std::printf("%%ld questions, %%ld ready, %%ld wrong\n", asked, yes, bad); return bad || yes < 1000 || yes > asked - 1000;
}
'''

def compiler():
    env = os.path.join(REPO, 'out', 'prebuilt', 'env64.txt')
    if os.name != 'nt': return None, None
    e = dict(l.rstrip('\n').split('=', 1) for l in open(env, errors='replace') if '=' in l)
    for p in e[next(k for k in e if k.upper() == 'PATH')].split(';'):
        if os.path.exists(os.path.join(p, 'cl.exe')): return os.path.join(p, 'cl.exe'), e
    sys.exit('rt_cover_check: no cl.exe in ' + env)
CL, ENV = compiler()

def run(cov, hst, tmp, n):   # -> (ok, text)
    m = MARK.search(hst)
    if not m: return False, 'bsp_r4host.cpp: OP_UPLOAD_BUF does not mark rtCov'
    src, exe = os.path.join(tmp, 't%d.cpp' % n), os.path.join(tmp, 't%d.exe' % n)
    open(src, 'w').write(TEST % (cov.replace('#pragma once\n', ''), m.group(0)))
    c = [CL, '/nologo', '/O1', '/EHsc', '/std:c++17', '/Fe' + exe, '/Fo' + exe + '.obj', src] if CL else ['g++', '-std=c++17', '-O1', '-o', exe, src]
    r = subprocess.run(c, env=ENV, cwd=tmp, capture_output=True, text=True, errors='replace')
    if r.returncode: return None, 'does not compile: ' + (r.stdout + r.stderr)[-800:]
    r = subprocess.run([exe], capture_output=True, text=True); return r.returncode == 0, r.stdout.strip()
def guards(text): return [w for w, g in GUARDS if g not in text]

with tempfile.TemporaryDirectory() as tmp:
    ok, text = run(cover, host, tmp, 0); missing = guards(rt); fail = 0
    print('rt_cover: %s; guards in rtg::snap: %s' % (text, 'all 4' if not missing else 'MISSING ' + ', '.join(missing))); fail += ok is not True or bool(missing)
    PLANTS = [('range past the end = ready (the first version)', cover.replace('return covered(cov, off, len < size - off ? len : size - off);', 'return off + len > size || covered(cov, off, len);'), host),
              ('mirrored is enough (B20.10)', cover.replace('if (cov.empty() || !len || off >= size) return true;', 'return true;'), host),
              ('only the first block asked', cover.replace('k <= e; k++)', 'k <= off / 256 && k <= e; k++)'), host),
              ('an upload marks one block too many', cover, host.replace('k <= e / 256 && k / 64', 'k <= e / 256 + 1 && k / 64'))]
    for n, (what, c, h) in enumerate(PLANTS, 1):
        if c == cover and h == host: print('  plant %s: NOT APPLIED' % what); fail += 1; continue
        ok, text = run(c, h, tmp, n); caught = ok is False; print('  plant %s: %s (%s)' % (what, 'caught' if caught else 'MISSED', text)); fail += not caught
    for w, g in GUARDS:
        caught = guards(rt.replace(g, '')) == [w]; print('  plant guard of the %s taken out: %s' % (w, 'caught' if caught else 'MISSED')); fail += not caught
print('rt_cover_check: ' + ('ok' if not fail else 'FAIL')); sys.exit(1 if fail else 0)
