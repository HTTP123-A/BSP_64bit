// film_hash_test.cpp - plan P4 (linux_p): the game's film player (imports/films/film_play.h: bik_file.h reads, bink64 decodes on the film's thread,
// bik_rgb.h makes BGRX) plays films with no window and no sound device; every picture is hashed, the first sound track is decoded and kept.
// The same source builds on Windows (media_win.py film: bink64.dll from build_bink64.py) and on Linux (media.mk: libbink64.so, dlopen).
// The Windows run writes the golden list; the Linux run compares with it.
//   film_hash_test LIB OUT.txt [--golden GOLDEN.txt] [--expect-fail] FILM...
// A film that was cut short (a copied head of a big film) is played up to its last whole frame.
// Lines: FRAME <film> <n> <hash of the BGRX picture>, SOUND <film> frames <n> hash <h>, FILM <film> frames <n> pictures-hash <h>.
// Verdict with --golden: every FRAME line equal (pictures are integer work: bit-equal is required), sound bit-equal or within 1e-5
// (float transforms; libm may differ by an ulp), same films and counts. Then FILM PASS | FILM FAIL ...; --expect-fail: FILM PLANT CAUGHT.
// Plant: FILM_PLANT=pixel changes one byte of picture 10 of the first film after it was made.
#include "../../../imports/films/film_play.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
using namespace films;
namespace {
uint64_t Fnv(const void* p, size_t n, uint64_t h = 1469598103934665603ull) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}
std::string Base(const std::string& p) { const size_t k = p.find_last_of("/\\"); return k == std::string::npos ? p : p.substr(k + 1); }
long long FileSize(const std::string& p) { FILE* f = std::fopen(p.c_str(), "rb"); if (!f) return -1; std::fseek(f, 0, SEEK_END); const long long n = std::ftell(f); std::fclose(f); return n; }
std::vector<uint8_t> ReadAll(const std::string& p) { std::vector<uint8_t> d; const long long n = FileSize(p); if (n < 0) return d; d.resize(size_t(n)); FILE* f = std::fopen(p.c_str(), "rb"); if (n && std::fread(d.data(), 1, d.size(), f) != d.size()) d.clear(); std::fclose(f); return d; }
}  // namespace

int main(int argc, char** argv) {
    if (argc < 4) { std::fprintf(stderr, "usage: film_hash_test LIB OUT.txt [--golden G.txt] [--expect-fail] FILM...\n"); return 2; }
    const std::string lib = argv[1], out = argv[2];
    std::string golden; bool expectFail = false; std::vector<std::string> films;
    for (int i = 3; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--golden") && i + 1 < argc) golden = argv[++i];
        else if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true;
        else films.push_back(argv[i]);
    }
    auto fail = [&](const std::string& why) { std::printf("FILM FAIL %s\n", why.c_str()); if (expectFail) { std::printf("FILM PLANT CAUGHT\n"); return 0; } return 1; };
    Dll dll{};
#ifdef _WIN32
    const std::wstring wl(lib.begin(), lib.end());
    if (!dll.load(wl.c_str())) return fail("cannot load " + lib);
#else
    if (!dll.load(lib.c_str())) return fail(std::string("cannot load ") + lib + ": " + dlerror());
#endif
    const char* plant = std::getenv("FILM_PLANT");
    FILE* o = std::fopen(out.c_str(), "wb");   // binary: the same bytes (LF) on Windows and Linux
    if (!o) return fail("cannot write " + out);
    for (size_t fi = 0; fi < films.size(); ++fi) {
        const std::string& path = films[fi]; const std::string name = Base(path);
        const long long size = FileSize(path);
        BikFile probe;
        if (size < 0 || !probe.open(file_open(path.c_str()))) return fail("cannot open " + path);
        uint32_t whole = 0;   // frames whose bytes are all in the file
        while (whole < probe.frames && (long long)(probe.at[whole + 1] & ~1u) <= size) ++whole;
        if (!whole) return fail(name + ": no whole frame");
        // pictures through the player (the film's thread decodes the next one while this one is taken)
        uint64_t all = 1469598103934665603ull;
        {
            Film f(dll);
            if (!f.open(file_open(path.c_str()), {0}, nullptr)) return fail(name + ": the player cannot open it");
            for (uint32_t n = 1; n <= whole; ++n) {
                f.do_frame();
                if (f.last != n) { f.idle(); return fail(name + ": picture " + std::to_string(n) + " came as " + std::to_string(f.last)); }
                std::vector<uint8_t>& px = f.pix[f.front];
                if (plant && !std::strcmp(plant, "pixel") && fi == 0 && n == 10) { px[px.size() / 2] ^= 0x10; std::printf("FILM PLANT pixel: picture 10 of %s, one byte\n", name.c_str()); }
                const uint64_t h = Fnv(px.data(), px.size());
                all = Fnv(&h, 8, all);
                std::fprintf(o, "FRAME %s %u %016llx\n", name.c_str(), n, (unsigned long long)h);
                if (n < whole) f.next();
            }
            f.idle();
            if (f.failed) return fail(name + ": a broken picture among the first " + std::to_string(whole));
        }
        // sound track 0 (the game asks for track 0): every packet of the whole frames, as the film's thread decodes them
        std::vector<float> snd;
        if (!probe.tracks.empty()) {
            const BikTrack& t = probe.tracks[0]; const int ch = t.channels();
            Bink64Audio* a = dll.aopen(int(t.rate), ch, t.dct(), probe.tag);
            if (!a) return fail(name + ": no sound decoder");
            std::vector<float> pcm(size_t(t.rate) * 2 * ch);
            for (uint32_t i = 0; i < whole; ++i) {
                if (!probe.read(i)) { dll.aclose(a); return fail(name + ": read " + std::to_string(i)); }
                const BikPacket& p = probe.sound[0]; if (p.size < 4) continue;
                uint32_t bytes; std::memcpy(&bytes, p.p, 4);
                int n = dll.adec(a, p.p, int(p.size), pcm.data(), int(pcm.size() / ch));
                if (n < 0) { dll.aclose(a); return fail(name + ": broken sound packet " + std::to_string(i)); }
                n = std::min<int>(n, int(bytes / (2 * ch)));
                snd.insert(snd.end(), pcm.begin(), pcm.begin() + size_t(n) * ch);
            }
            dll.aclose(a);
            if (FILE* s = std::fopen((out + "." + name + ".f32").c_str(), "wb")) { std::fwrite(snd.data(), 4, snd.size(), s); std::fclose(s); }
        }
        std::fprintf(o, "SOUND %s frames %zu hash %016llx\n", name.c_str(), snd.size(), (unsigned long long)Fnv(snd.data(), snd.size() * 4));
        std::fprintf(o, "FILM %s frames %u of %u pictures-hash %016llx\n", name.c_str(), whole, probe.frames, (unsigned long long)all);
        std::printf("FILM %s %ux%u frames %u of %u pictures-hash %016llx sound %zu samples\n", name.c_str(), probe.width, probe.height, whole, probe.frames, (unsigned long long)all, snd.size());
    }
    std::fclose(o);
    if (golden.empty()) { std::printf("FILM WROTE %s\n", out.c_str()); return 0; }
    // compare
    auto lines = [](const std::string& p) { std::vector<std::string> v; FILE* f = std::fopen(p.c_str(), "rb"); if (!f) return v; char b[512]; while (std::fgets(b, sizeof b, f)) v.emplace_back(b); std::fclose(f); return v; };
    const std::vector<std::string> g = lines(golden), m = lines(out);
    if (g.empty()) return fail("no golden " + golden);
    size_t frames = 0, bad = 0; std::string first;
    for (size_t i = 0; i < std::max(g.size(), m.size()); ++i) {
        const std::string a = i < g.size() ? g[i] : "(none)\n", b = i < m.size() ? m[i] : "(none)\n";
        if (a.rfind("SOUND ", 0) == 0) continue;   // compared below, with a tolerance
        if (a.rfind("FRAME ", 0) == 0) ++frames;
        if (a != b) { if (!bad++) first = "golden " + a.substr(0, a.size() - 1) + " / ours " + b.substr(0, b.size() - 1); }
    }
    if (bad) return fail(std::to_string(bad) + " lines differ, first: " + first);
    for (const std::string& path : films) {
        const std::string name = Base(path);
        const std::vector<uint8_t> ga = ReadAll(golden + "." + name + ".f32"), ma = ReadAll(out + "." + name + ".f32");
        if (ga.size() != ma.size()) return fail(name + ": sound length " + std::to_string(ma.size() / 4) + " != golden " + std::to_string(ga.size() / 4));
        if (!ga.empty() && std::memcmp(ga.data(), ma.data(), ga.size())) {
            const float *x = reinterpret_cast<const float*>(ga.data()), *y = reinterpret_cast<const float*>(ma.data()); float worst = 0; size_t off = 0;
            for (size_t i = 0; i < ga.size() / 4; ++i) { const float d = std::fabs(x[i] - y[i]); if (d != 0) ++off; if (!(d <= worst)) worst = d; }
            std::printf("FILM SOUND %s: %zu of %zu samples differ, max %.3g\n", name.c_str(), off, ga.size() / 4, worst);
            if (!(worst <= 1e-5f)) return fail(name + ": sound differs by " + std::to_string(worst));
        } else std::printf("FILM SOUND %s: bit-equal (%zu samples)\n", name.c_str(), ga.size() / 4);
    }
    std::printf("FILM PASS %zu pictures bit-equal to the golden, %zu films\n", frames, films.size());
    return 0;
}
