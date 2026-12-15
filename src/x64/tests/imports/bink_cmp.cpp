// bink_cmp.cpp (64 bits) - bink64.dll + bik_file.h against bink_ref.exe, frame by frame. bink_cmp.exe <bink_ref.exe> <bink64.dll> <film> <RGB every> <max frames> [dump file for one frame with Y, V, U, BGRX]
#define NOMINMAX
#include "../../imports/films/bik_file.h"
#include "../../imports/films/bik_rgb.h"
#define BINK64_API
#include "../../imports/films/bink64/glue/bink64.h"
#include <cstdio>
#include <cmath>
#include <string>
#include <algorithm>
using namespace films;
int main(int c, char** v) {
    if (c < 6) return 1; HMODULE d = LoadLibraryA(v[2]); if (!d) return printf("no dll\n"), 1;
#define G(n) auto p_##n = (decltype(&n))GetProcAddress(d, #n); if (!p_##n) return printf("no " #n "\n"), 1;
    G(bink64_video_open) G(bink64_video_decode) G(bink64_video_close) G(bink64_audio_open) G(bink64_audio_decode) G(bink64_audio_close)
    BikFile b; if (!b.open(CreateFileA(v[3], GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, 0, 0))) return printf("%s: not opened\n", v[3]), 1; auto* vid = p_bink64_video_open(b.width, b.height, b.tag, b.flags); if (!vid) return printf("no decoder\n"), 1; std::vector<Bink64Audio*> au; for (auto& t : b.tracks) au.push_back(p_bink64_audio_open(t.rate, t.channels(), t.dct(), b.tag));
    FILE* r = _popen(("\"\"" + std::string(v[1]) + "\" \"" + v[3] + "\" " + v[4] + " " + v[5] + "\"").c_str(), "rb"); unsigned h[6]; if (fread(h, 4, 6, r) != 6) return printf("no reference\n"), 1; const unsigned w = h[0], ht = h[1], n = h[2], p = (w + 15) & ~15, q = (ht + 15) & ~15; std::vector<uint8_t> y(p * q * 3 / 2), rgb(w * ht * 4);
    double sum[3]{}, cnt[3]{}; int mx[3]{}; unsigned bad = 0, firstBad = 0, nc = 0; size_t cbad = 0; double tc = 0; std::vector<uint8_t> ours; std::vector<double> es(au.size()), ss(au.size()), ns(au.size()); std::vector<int> ms(au.size()), lenBad(au.size()); std::vector<float> f(1 << 20); std::vector<short> s; LARGE_INTEGER t0, t1, fr; QueryPerformanceFrequency(&fr); double tv = 0, tmax = 0, ta = 0;
    for (unsigned i = 0; i < n; ++i) {
        if (fread(y.data(), 1, y.size(), r) != y.size()) return printf("reference ended at %u\n", i), 1; if (!b.read(i)) return printf("read %u\n", i), 1; const uint8_t* pl[4]; int st[4]; QueryPerformanceCounter(&t0); const int e = p_bink64_video_decode(vid, b.picture.p, b.picture.size, pl, st); QueryPerformanceCounter(&t1); const double ms1 = 1e3 * (t1.QuadPart - t0.QuadPart) / fr.QuadPart; tv += ms1; tmax = std::max(tmax, ms1); if (e) return printf("frame %u: error %d\n", i, e), 1;
        bool diff = false; for (int k = 0; k < 3; ++k) { const unsigned W = k ? (w + 1) / 2 : w, H = k ? (ht + 1) / 2 : ht, P = k ? p / 2 : p; const uint8_t* a = &y[k == 0 ? 0 : k == 2 ? p * q : p * q * 5 / 4]; for (unsigned yy = 0; yy < H; ++yy) for (unsigned x = 0; x < W; ++x) { const int z = abs(a[yy * P + x] - pl[k][yy * st[k] + x]); sum[k] += z; if (z > mx[k]) mx[k] = z; diff |= z != 0; } cnt[k] += W * H; } if (diff && !bad++) firstBad = i;
        unsigned k; fread(&k, 4, 1, r); if (k) { fread(rgb.data(), 1, rgb.size(), r); ours.resize(rgb.size()); QueryPerformanceCounter(&t0); bik_bgrx(pl, st, w, ht, ours.data(), w * 4); QueryPerformanceCounter(&t1); tc += 1e3 * (t1.QuadPart - t0.QuadPart) / fr.QuadPart; ++nc; for (size_t x = 0; x < rgb.size(); ++x) cbad += rgb[x] != ours[x]; if (c > 6) { FILE* o = fopen(v[6], "ab"); fwrite(y.data(), 1, y.size(), o); fwrite(rgb.data(), 1, rgb.size(), o); fclose(o); } }
        for (size_t j = 0; j < au.size(); ++j) { fread(&k, 4, 1, r); s.resize(k / 2 + 1); fread(s.data(), 1, k, r); const int ch = b.tracks[j].channels(); QueryPerformanceCounter(&t0); int m = p_bink64_audio_decode(au[j], b.sound[j].p, b.sound[j].size, f.data(), (int)f.size() / 2); QueryPerformanceCounter(&t1); ta += 1e3 * (t1.QuadPart - t0.QuadPart) / fr.QuadPart; unsigned want = 0; if (b.sound[j].size >= 4) memcpy(&want, b.sound[j].p, 4); m = std::min<int>(m, want / (2 * ch));
            if (m < 0) { printf("sound %zu frame %u broken\n", j, i); continue; } if ((unsigned)m * ch * 2 != k) { if (lenBad[j]++ < 2) printf("  sound %zu frame %u: original %u bytes, ours %d, packet says %u\n", j, i, k, m * ch * 2, want); } for (unsigned x = 0; x < std::min<unsigned>(k / 2, m * ch); ++x) { const double a = s[x], o = f[x] * 32768.0; const double z = std::clamp(o, -32768., 32767.) - a; es[j] += z * z; ss[j] += a * a; ns[j] += 1; ms[j] = std::max(ms[j], (int)std::lround(std::fabs(z))); } }
    }
    printf("%ux%u %u frames: Y max %d mean %.6f, U max %d mean %.6f, V max %d mean %.6f; frames with a difference %u (first %u); %u pictures as BGRX, bytes different %zu; picture %.2f ms mean %.2f max, BGRX %.2f ms, sound %.3f ms per frame\n", w, ht, n, mx[0], sum[0] / cnt[0], mx[1], sum[1] / cnt[1], mx[2], sum[2] / cnt[2], bad, firstBad, nc, cbad, tv / n, tmax, tc / std::max(1u, nc), ta / n);
    for (size_t j = 0; j < au.size(); ++j) printf("  sound %zu: %u Hz %d ch, %.1f s, largest difference %d, rms %.3f of 32768 (signal rms %.0f), frames of other length %d\n", j, b.tracks[j].rate, b.tracks[j].channels(), ns[j] / b.tracks[j].rate / b.tracks[j].channels(), ms[j], sqrt(es[j] / std::max(1., ns[j])), sqrt(ss[j] / std::max(1., ns[j])), lenBad[j]); return 0;
}
