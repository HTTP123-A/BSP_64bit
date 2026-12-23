// m4_limiter_test.cpp - plan M4: imports/audio/au_limiter.h on its own (the same header the Windows and the Linux mixer use; no platform code in it).
//   g++ -std=c++17 -O2 -I../../../imports/audio m4_limiter_test.cpp && ./a.out     -> "LIMITER PASS ..." / "LIMITER FAIL ..."
// 1) a mix within full scale (noise + tones up to 0.999, 30 s) comes out bit for bit the same;  2) a mix with peaks of 2.6 comes out <= 1.0;
// 3) after the loud part the limiter lets go: a quiet mix 2 s later is bit for bit the input again;  4) off (G64_SOUND_LIMITER=0): untouched (the plant).
#include "au_limiter.h"
#include <cstdio>
#include <cstring>
#include <random>
#include <vector>
int main() {
    const uint32_t sr = 48000, ch = 2; int bad = 0; std::mt19937 r(7); std::uniform_real_distribution<float> u(-1.f, 1.f);
    auto quiet = [&](size_t n) { std::vector<float> v(n * ch); for (size_t i = 0; i < v.size(); ++i) v[i] = std::clamp(0.6f * u(r) + 0.399f * std::sin(i * 0.01f), -0.999f, 0.999f); return v; };
    { au::Limiter l; l.init(sr); auto a = quiet(30 * sr), b = a; l.process(b.data(), 30 * sr, ch); const bool same = !memcmp(a.data(), b.data(), a.size() * 4);
      printf("within full scale, 30 s: %s, %llu limited frames\n", same ? "bit for bit the same" : "CHANGED", (unsigned long long)l.hits); bad += !same || l.hits; }
    { au::Limiter l; l.init(sr); std::vector<float> v(5 * sr * ch); for (size_t i = 0; i < v.size(); ++i) v[i] = 2.6f * std::sin(i * 0.003f) * (0.5f + 0.5f * u(r));
      l.process(v.data(), 5 * sr, ch); float pk = 0; for (float x : v) pk = std::max(pk, std::fabs(x));
      printf("peaks of 2.6, 5 s: after the limiter peak %.6f, %llu limited frames\n", pk, (unsigned long long)l.hits); bad += pk > 1.f || !l.hits;
      std::vector<float> gap(2 * sr * ch, 0.f); l.process(gap.data(), 2 * sr, ch); auto a = quiet(5 * sr), b = a; l.process(b.data(), 5 * sr, ch);
      const bool same = !memcmp(a.data(), b.data(), a.size() * 4); printf("quiet mix 2 s after the loud part: %s (gain %.5f)\n", same ? "bit for bit the same" : "CHANGED", l.gain); bad += !same; }
    { setenv("G64_SOUND_LIMITER", "0", 1); au::Limiter l; l.init(sr); std::vector<float> v(sr * ch, 2.f), w = v; l.process(w.data(), sr, ch);
      const bool same = !memcmp(v.data(), w.data(), v.size() * 4); printf("limiter off (plant): %s\n", same ? "untouched, peaks 2.0 left in" : "CHANGED"); bad += !same; }
    printf("LIMITER %s\n", bad ? "FAIL" : "PASS"); return bad != 0;
}
