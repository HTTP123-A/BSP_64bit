"""rt_gather_check.py - the tables of the RT geometry gathering (rt_gather.h) against the std containers they replaced, and the rules of the
duplicate-draw filter in rtg::snap (bsp_r4host_rt.inl): a draw may be left out only when EVERYTHING the worker reads is the same.

  python -B src/x64/renderer/rt_vk/rt_gather_check.py     exit 0 = the test passes and every plant is caught (a few seconds, no GPU)
"""
import os, re, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.normpath(os.path.join(HERE, '..', '..', '..', '..'))
read = lambda p: open(p, encoding='latin1').read().replace('\r\n', '\n')
head, rt = read(os.path.join(HERE, 'rt_gather.h')), read(os.path.join(HERE, '..', 'src', 'host_dx11', 'bsp_r4host_rt.inl')); host = read(os.path.join(HERE, '..', 'src', 'host_dx11', 'bsp_r4host.cpp'))
TEST = r'''
#include <cstdio>
#include <random>
#include <unordered_map>
#include <unordered_set>
%s
int main() {
    std::mt19937_64 g(11); long long bad = 0, asked = 0; using namespace rtgather;
    FlatMap set(16); Worlds prev, cur; Counter cnt;
    std::unordered_map<uint64_t, std::array<float, 16>> sp, sc;
    if (set.find(5)) bad++;
    for (int frame = 0; frame < 60; frame++) {
        if (frame == 20) set.stamp = cnt.stamp = 0xFFFFFFFDu;   // the stamp wraps in frame 22: what frames 0..19 left in the tables must stay dead
        set.clear(); cnt.clear(); std::unordered_map<uint64_t, uint32_t> s; std::unordered_map<uint32_t, uint32_t> c;
        std::swap(prev, cur); cur.clear(); std::swap(sp, sc); sc.clear();
        const int n = frame %% 7 ? (int)(g() %% 3000) : 0; const uint64_t span = 1 + g() %% 4000;
        for (int i = 0; i < n; i++) { asked++;
            const uint64_t k = frame & 1 ? g() %% span : mix(0, g() %% span); const uint32_t v = (uint32_t)g();
            bad += set.insert(k, v) != s.emplace(k, v).second; uint32_t* f = set.find(k); bad += !f || *f != s[k];
            const uint64_t q = g() %% span; bad += (set.find(q) != nullptr) != (s.count(q) != 0);
            const uint32_t id = (uint32_t)(g() %% 5000); bad += cnt.next(id) != c[id]++;
            std::array<float, 16> m; for (auto& x : m) x = (float)(g() %% 1000); cur.add(k, m.data()); sc.emplace(k, m);
            const float* p = prev.find(k); auto it = sp.find(k); bad += (p != nullptr) != (it != sp.end()) || (p && std::memcmp(p, it->second.data(), 64)); }
    }
    // hash: every single-bit change of a record-sized block gives another value; the length counts; no collision in 2 million close keys
    uint8_t b[140]; for (auto& x : b) x = (uint8_t)g(); std::unordered_set<uint64_t> h; h.insert(hash(b, 140));
    for (int k = 0; k < 140 * 8; k++) { b[k / 8] ^= 1 << k %% 8; bad += !h.insert(hash(b, 140)).second; b[k / 8] ^= 1 << k %% 8; }
    { uint8_t z[24] = {}; std::unordered_set<uint64_t> l; for (int n = 0; n <= 24; n++) bad += !l.insert(hash(z, n)).second; }
    { std::unordered_set<uint64_t> l; l.reserve(3000000); uint32_t kk[17] = {3, 0, 24, 0, 0, 4}; for (uint32_t i = 0; i < 2000000; i++) { kk[8] = i %% 2000 * 3; kk[10] = i / 2000; bad += !l.insert(hash(kk, sizeof kk)).second; } }
    { float m[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, -48090.7f, 28.4f, -47062.f, 1}; std::unordered_set<uint64_t> l; for (int i = 0; i < 200000; i++) { m[12] = -48090.7f + i * 0.0625f; bad += !l.insert(hash(m, 64, 77)).second; } }
    // the duplicate filter: every bit of every field of a key counts, equal keys are seen, and a crowded table never says "seen" of a new key
    { struct A { uint32_t d[6], u[8]; float S[4], O[4], W[16]; } a; static_assert(sizeof a == 152, ""); uint8_t* p = (uint8_t*)&a; for (size_t i = 0; i < sizeof a; i++) p[i] = (uint8_t)g(); std::unordered_set<uint64_t> l;
      auto H = [&]() { return hash(DrawKey(a.d, a.u[0], a.u[1], a.u[2], a.u[3], a.u[4], a.u[5], a.u[6], a.u[7], a.S, a.O, a.W)); }; l.insert(H());
      for (size_t i = 0; i < sizeof a * 8; i++) { p[i / 8] ^= 1 << i %% 8; bad += !l.insert(H()).second; p[i / 8] ^= 1 << i %% 8; }
      static Recent r; std::unordered_set<uint64_t> in; long long hit = 0, all = 0; std::memset(&a, 0, sizeof a);
      for (int f = 0; f < 40; f++) { a.u[5] = f; for (int pass = 0; pass < 3; pass++) for (uint32_t i = 0; i < 1500; i++) { a.u[0] = i / 30; a.d[4] = i %% 30 * 36; a.W[12] = (float)(i * 3); const uint64_t h = H();
          const bool was = in.count(h) != 0, s = r.seen(h); bad += s && !was; bad += !pass && s; if (pass) { all++; hit += s; } if (!s) { r.add(h); in.insert(h); } } }
      bad += hit * 10 < all * 6; asked += all; }
    std::printf("%%lld records, %%lld wrong\n", asked, bad); return bad != 0;
}
'''
# what process() reads of a plain record / a dynamic record, and that the filter compares it (text of bsp_r4host_rt.inl)
PLAIN = ['static_assert(sizeof d == 24,', 'const auto& st = STREAM[pe.Stream];', 'DrawKey(&d, st.id, st.off, st.stride, curIB, (uint32_t)pe.Offset | (uint32_t)pe.Type << 16, g_frame, g_resGen, g_staticUps, cS, cO, cW)']
DYN = ['q.d.type != d.type', 'q.d.minIndex != d.minIndex', 'q.d.numVertices != d.numVertices', 'q.stride != stride', 'q.ibFmt != ib->ibFmt', 'q.di->pe.Offset != pe.Offset', 'q.di->pe.Type != pe.Type',
       'q.x->dvLen != vl', 'q.x->dixLen != il', 'memcmp(q.x->dv, lv, vl)', 'memcmp(q.x->dix, li, il)', '!memcmp(q.S, cS, 16) && !memcmp(q.O, cO, 16) && !memcmp(q.W, cW, 64)']
# who may enter the filter, and that a write into a static buffer ends every key (the content of a buffer is an input too)
ONLY = ['const bool plain = !SK && !SW && !VC.alphaT && !instanced;', 'if (plain && !((vb->usage | ib->usage) & D3DUSAGE_DYNAMIC)) g_recent.add(key);']
UPS = 'if (r && !(r->usage & D3DUSAGE_DYNAMIC)) g_staticUps++;'

def rules(t, h):
    a = re.search(r'if \(plain\) \{.*?g_repeats\+\+; return; \}', t, re.S); b = re.search(r'for \(uint32_t k : fb\.dynRecs\).*?g_repeats\+\+; return; \} \}', t, re.S)
    miss = [w for w in PLAIN if not a or w not in a[0]] + ['dynamic: ' + w for w in DYN if not b or w not in b[0]] + [w for w in ONLY if w not in t]
    return miss + ([] if re.search(r'case OP_UPLOAD_BUF: \{\s*auto& b = [^\n]*Res\* r = res\(b\.id\);[^\n]*\s*' + re.escape(UPS), h) else ['static uploads'])

def compiler():
    if os.name != 'nt': return None, None
    env = os.path.join(REPO, 'out', 'prebuilt', 'env64.txt')
    if not os.path.exists(env): env = 'C:/BSP/g2d_wt/out/prebuilt/env64.txt'
    e = dict(l.rstrip('\n').split('=', 1) for l in open(env, errors='replace') if '=' in l)
    for p in e[next(k for k in e if k.upper() == 'PATH')].split(';'):
        if os.path.exists(os.path.join(p, 'cl.exe')): return os.path.join(p, 'cl.exe'), e
    sys.exit('rt_gather_check: no cl.exe in ' + env)
CL, ENV = compiler()

def run(h, tmp, n):   # -> (ok, text); None = does not compile
    src, exe = os.path.join(tmp, 't%d.cpp' % n), os.path.join(tmp, 't%d.exe' % n); open(src, 'w').write(TEST % h.replace('#pragma once\n', ''))
    c = [CL, '/nologo', '/O2', '/EHsc', '/std:c++17', '/Fe' + exe, '/Fo' + exe + '.obj', src] if CL else ['g++', '-std=c++17', '-O2', '-o', exe, src]
    r = subprocess.run(c, env=ENV, cwd=tmp, capture_output=True, text=True, errors='replace')
    if r.returncode: return None, 'does not compile: ' + (r.stdout + r.stderr)[-600:]
    try: r = subprocess.run([exe], capture_output=True, text=True, timeout=60)
    except subprocess.TimeoutExpired: return False, 'hangs'
    return r.returncode == 0, r.stdout.strip()

fail = 0; N = len(PLAIN) + len(DYN) + len(ONLY) + 1
with tempfile.TemporaryDirectory() as tmp:
    ok, text = run(head, tmp, 0); miss = rules(rt, host); fail += ok is not True or bool(miss)
    print('rt_gather: %s; filter rules: %s' % (text, 'all %d' % N if not miss else 'MISSING ' + ', '.join(miss)))
    PLANTS = [('the tail of a block is not hashed', 'if (n) { uint64_t v = 0; std::memcpy(&v, b, n); h = mix(h, v); }', ''),
              ('grow forgets the entries', 'for (auto& s : o) if (s.stamp == was) insert(s.key, s.val);', ''),
              ('a wrapped stamp revives old entries', 'if (!++stamp) { for (auto& s : t) s.stamp = 0; stamp = 1; }', 'if (!++stamp) stamp = 1;'),
              ('a counter is not reset per frame', 'if (x[0] != stamp) x = {stamp, 0};', ''),
              ('find stops at the first slot', 'if (s.stamp != stamp) return nullptr; if (s.key == k) return &s.val; }', 'return s.stamp == stamp && s.key == k ? &s.val : nullptr; }'),
              ('the filter key leaves out the last words (the world matrix rows)', 'for (int i = 0; i < 20; i += 4)', 'for (int i = 0; i < 16; i += 4)'),
              ('the filter key leaves out the buffer generations', 'w[6] = two(resGen, ups);', 'w[6] = 0;'),
              ('sign bits of two lanes of the key cancel', 'mix(mix(mix(mix(0, a), b), c), d)', 'mix(mix(mix(a, b), c), d)'),
              ('the filter trusts the slot, not the key', 'return t[h >> 52] == h;', 'return t[h >> 52] != 0;')]
    for n, (what, a, b) in enumerate(PLANTS, 1):
        if head.count(a) != 1: print('  plant %s: NOT APPLIED' % what); fail += 1; continue
        ok, text = run(head.replace(a, b), tmp, n); print('  plant %s: %s (%s)' % (what, 'caught' if ok is False else 'MISSED', text)); fail += ok is not False
missed = [w for w in PLAIN + DYN + ONLY if not rules(rt.replace(w, 'true'), host)] + ([] if rules(rt, host.replace(UPS, '')) else [UPS])
print('  plant each of the %d comparisons taken out: %s' % (N, 'all caught' if not missed else 'MISSED ' + ', '.join(missed))); fail += bool(missed)
print('rt_gather_check: ' + ('ok' if not fail else 'FAIL')); sys.exit(1 if fail else 0)
