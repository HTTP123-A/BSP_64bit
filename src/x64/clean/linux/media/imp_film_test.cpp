// imp_film_test.cpp - plan L6: the game's films through binkw32's import entry points (imports/imp_films.cpp) on the test runtime media_rt.cpp,
// called the way the exe calls them (stdcall words on the guest stack), with live switch films=2 (films without sound).
// Every picture is copied out by BinkCopyToBuffer (kind 3 = B G R 0, pitch = width * 4) into guest memory and hashed (FNV-1a 64), and the list
// is compared with the Windows golden of film_hash_test.cpp (the player used directly): the pictures must be bit-equal.
//   imp_film_test LIB OUT.txt [--golden GOLDEN.txt] [--expect-fail] FILM...
// LIB: the film library; its folder is the runtime's home, where the shim looks for it (media_os.h kBinkLib).
// A film that was cut short is played up to its last whole frame. Also checked: BinkGoto (to a middle frame and back to frame 1, same pictures),
// BinkWait and BinkPause answers, BinkGetRealtime words, a missing file (the black stand-in, 16x16, 2 frames), BinkClose, the stdcall pops.
// Lines: IMPFILM FRAME <film> <n> <hash>, IMPFILM <film> frames <n> pictures-hash <h>, then IMPFILM PASS ... | IMPFILM FAIL why;
// --expect-fail: a FAIL becomes IMPFILM PLANT CAUGHT (exit 0). Plant: IMPFILM_PLANT=pixel changes one byte of picture 10 of the first film after
// it was copied out.
#include "media_rt.h"
#ifdef _WIN32
#include <windows.h>
#endif
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <thread>
#include <vector>
using x32::u32;
namespace {
const char* const kDll = "binkw32";
const u32 kOpenFlags = 0x4000;   // as the exe opens its films
uint64_t Fnv(const void* p, size_t n, uint64_t h = 1469598103934665603ull) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}
std::string Base(const std::string& p) { const size_t k = p.find_last_of("/\\"); return k == std::string::npos ? p : p.substr(k + 1); }
std::string Folder(const std::string& p) { const size_t k = p.find_last_of("/\\"); return k == std::string::npos ? std::string(".") : p.substr(0, k); }
std::string Hex(uint64_t h) { char b[32]; std::snprintf(b, sizeof b, "%016llx", (unsigned long long)h); return b; }
// frames of the film whose bytes are all in the file (the Bink head read here, not by the shim); 0 = not a film
u32 WholeFrames(const std::string& path, u32& total) {
    total = 0; FILE* f = std::fopen(path.c_str(), "rb"); if (!f) return 0;
    std::fseek(f, 0, SEEK_END); const long long size = std::ftell(f); std::fseek(f, 0, SEEK_SET);
    u32 h[11]; if (std::fread(h, 4, 11, f) != 11 || (h[0] & 0xFFFFFF) != 0x4B4942) { std::fclose(f); return 0; }
    const u32 frames = h[2], tracks = h[10]; const long long pos = 44 + ((h[0] >> 24) == 'k' ? 4 : 0) + 12ll * tracks;
    std::vector<u32> at(frames + 1); std::fseek(f, (long)pos, SEEK_SET);
    const bool ok = std::fread(at.data(), 4, frames + 1, f) == frames + 1; std::fclose(f); if (!ok) return 0;
    at[frames] = h[1] + 8; total = frames;
    u32 whole = 0; while (whole < frames && (long long)(at[whole + 1] & ~1u) <= size) ++whole;
    return whole;
}
struct Golden { std::vector<std::string> hashes; u32 whole = 0, total = 0; std::string all; };
std::map<std::string, Golden> ReadGolden(const std::string& p) {
    std::map<std::string, Golden> g; FILE* f = std::fopen(p.c_str(), "rb"); if (!f) return g; char b[512];
    while (std::fgets(b, sizeof b, f)) {
        char name[256], hash[64]; unsigned n = 0, m = 0;
        if (std::sscanf(b, "FRAME %255s %u %63s", name, &n, hash) == 3) { Golden& x = g[name]; if (x.hashes.size() < n) x.hashes.resize(n); x.hashes[n - 1] = hash; }
        else if (std::sscanf(b, "FILM %255s frames %u of %u pictures-hash %63s", name, &n, &m, hash) == 4) { Golden& x = g[name]; x.whole = n; x.total = m; x.all = hash; }
    }   // SOUND lines are left out: films=2 plays no sound
    std::fclose(f); return g;
}
u32 Word(u32 g, int i) { return x32::gp<u32>(g)[i]; }   // BINK head: width, height, frames, frameNum, last, rate, rateDiv
}  // namespace

int main(int argc, char** argv) {
#ifdef _WIN32
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
#endif
    if (argc < 4) { std::fprintf(stderr, "usage: imp_film_test LIB OUT.txt [--golden G.txt] [--expect-fail] FILM...\n"); return 2; }
    const std::string lib = argv[1], out = argv[2];
    std::string golden; bool expectFail = false; std::vector<std::string> list;
    for (int i = 3; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--golden") && i + 1 < argc) golden = argv[++i];
        else if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true;
        else list.push_back(argv[i]);
    }
    auto fail = [&](const std::string& why) { std::printf("IMPFILM FAIL %s\n", why.c_str()); std::fflush(stdout); if (expectFail) { std::printf("IMPFILM PLANT CAUGHT\n"); return 0; } return 1; };
    if (list.empty()) return fail("no film given");
    mrt::init(Folder(lib));
    mrt::set_live("films", 2);
    std::map<std::string, Golden> gold; if (!golden.empty()) { gold = ReadGolden(golden); if (gold.empty()) return fail("no golden " + golden); }
    const char* plantEnv = std::getenv("IMPFILM_PLANT"); const bool plant = plantEnv && !std::strcmp(plantEnv, "pixel");
    FILE* o = std::fopen(out.c_str(), "wb");   // binary: the same bytes (LF) on Windows and Linux
    if (!o) return fail("cannot write " + out);
    // the sound track list, as the exe sets it before every open: one track, id 0 (films=2 plays none)
    const u32 tracks = mrt::mem(4); mrt::call(kDll, "_BinkSetSoundTrack@8", {1, tracks});
    size_t pictures = 0, compared = 0;
    for (size_t fi = 0; fi < list.size(); ++fi) {
        const std::string& path = list[fi]; const std::string name = Base(path);
        u32 total = 0; const u32 whole = WholeFrames(path, total); if (!whole) return fail(name + ": not a film or no whole frame");
        const u32 f = mrt::call(kDll, "_BinkOpen@8", {mrt::str(path.c_str()), kOpenFlags});
        if (!f) return fail(name + ": BinkOpen answered 0");
        const u32 w = Word(f, 0), h = Word(f, 1);
        if (Word(f, 2) != total) return fail(name + ": BINK frames " + std::to_string(Word(f, 2)) + ", the file has " + std::to_string(total));
        if (w == 16 && h == 16 && total != 2) return fail(name + ": opened as the black stand-in");
        if (Word(f, 3) != 1) return fail(name + ": BINK frameNum " + std::to_string(Word(f, 3)) + " after open");
        const u32 pitch = w * 4, bytes = pitch * h, px = mrt::mem(bytes);
        if (!px) return fail(name + ": no guest memory for the picture");
        uint8_t* pix = x32::gp<uint8_t>(px);
        auto picture = [&](u32 n, uint64_t& hash) -> std::string {   // DoFrame + CopyToBuffer of the frame due; "" = good
            std::memset(pix, 0xCD, bytes);
            mrt::call(kDll, "_BinkDoFrame@4", {f});
            if (Word(f, 4) != n) return "picture " + std::to_string(n) + " came as " + std::to_string(Word(f, 4));
            mrt::call(kDll, "_BinkCopyToBuffer@28", {f, px, pitch, h, 0, 0, 3});
            hash = Fnv(pix, bytes); return "";
        };
        uint64_t all = 1469598103934665603ull; std::vector<uint64_t> mine;
        for (u32 n = 1; n <= whole; ++n) {
            uint64_t hash = 0; const std::string e = picture(n, hash); if (!e.empty()) return fail(name + ": " + e);
            if (plant && fi == 0 && n == 10) { pix[bytes / 2] ^= 0x10; hash = Fnv(pix, bytes); std::printf("IMPFILM PLANT pixel: picture 10 of %s, one byte\n", name.c_str()); }
            mine.push_back(hash); all = Fnv(&hash, 8, all); ++pictures;
            std::printf("IMPFILM FRAME %s %u %s\n", name.c_str(), n, Hex(hash).c_str());
            std::fprintf(o, "FRAME %s %u %s\n", name.c_str(), n, Hex(hash).c_str());
            if (n < whole) {   // not past the last whole frame of a film that was cut short
                mrt::call(kDll, "_BinkNextFrame@4", {f});
                if (Word(f, 3) != n + 1) return fail(name + ": BINK frameNum " + std::to_string(Word(f, 3)) + " after NextFrame of " + std::to_string(n));
            }
        }
        std::fprintf(o, "FILM %s frames %u of %u pictures-hash %s\n", name.c_str(), whole, total, Hex(all).c_str());
        std::printf("IMPFILM %s %ux%u frames %u of %u pictures-hash %s\n", name.c_str(), w, h, whole, total, Hex(all).c_str());
        if (!golden.empty()) {
            const auto k = gold.find(name); if (k == gold.end()) return fail(name + ": not in the golden");
            const Golden& g = k->second;
            if (g.whole != whole || g.hashes.size() != whole || g.total != total)
                return fail(name + ": " + std::to_string(whole) + " of " + std::to_string(total) + " frames, golden " + std::to_string(g.whole) + " of " + std::to_string(g.total) + " (" + std::to_string(g.hashes.size()) + " FRAME lines)");
            for (u32 n = 0; n < whole; ++n)
                if (g.hashes[n] != Hex(mine[n])) return fail(name + ": picture " + std::to_string(n + 1) + " " + Hex(mine[n]) + ", golden " + g.hashes[n]);
            if (g.all != Hex(all)) return fail(name + ": pictures-hash " + Hex(all) + ", golden " + g.all);
            compared += whole;
        }
        // jumps: to a frame between key frames, then back to frame 1; the pictures must be those of the run above
        const u32 mid = whole >= 40 ? 40 : whole;
        for (u32 to : {mid, 1u}) {
            mrt::call(kDll, "_BinkGoto@12", {f, to, 0});
            if (Word(f, 3) != to) return fail(name + ": BINK frameNum " + std::to_string(Word(f, 3)) + " after Goto " + std::to_string(to));
            uint64_t hash = 0; const std::string e = picture(to, hash); if (!e.empty()) return fail(name + ": after Goto: " + e);
            if (hash != mine[to - 1]) return fail(name + ": picture " + std::to_string(to) + " after Goto is " + Hex(hash) + ", before " + Hex(mine[to - 1]));
        }
        // clock: picture 1 is due at once after the jump; the next one not yet (about 1/30 s); paused = never due
        if (mrt::call(kDll, "_BinkWait@4", {f}) != 0) return fail(name + ": BinkWait 1 for the picture shown");
        const u32 rt = mrt::mem(64); mrt::call(kDll, "_BinkGetRealtime@12", {f, rt, 1});
        if (Word(rt, 0) != 1 || Word(rt, 1) != Word(f, 5) || Word(rt, 2) != Word(f, 6) || !Word(rt, 1) || !Word(rt, 2) || Word(rt, 3) != 1)
            return fail(name + ": BinkGetRealtime " + std::to_string(Word(rt, 0)) + " " + std::to_string(Word(rt, 1)) + "/" + std::to_string(Word(rt, 2)) + " " + std::to_string(Word(rt, 3)));
        mrt::call(kDll, "_BinkNextFrame@4", {f});
        if (whole > 1 && mrt::call(kDll, "_BinkWait@4", {f}) != 1) return fail(name + ": BinkWait 0 for picture 2 at once");
        if (mrt::call(kDll, "_BinkPause@8", {f, 1}) != 1) return fail(name + ": BinkPause 1 did not answer 1");
        if (mrt::call(kDll, "_BinkWait@4", {f}) != 1) return fail(name + ": BinkWait 0 while paused");
        if (mrt::call(kDll, "_BinkPause@8", {f, 0}) != 0) return fail(name + ": BinkPause 0 did not answer 0");
        std::this_thread::sleep_for(std::chrono::milliseconds(120));
        if (mrt::call(kDll, "_BinkWait@4", {f}) != 0) return fail(name + ": BinkWait 1 for picture 2 after 0.12 s");
        std::printf("IMPFILM %s goto %u and 1: same pictures; wait/pause/realtime %u/%u: good\n", name.c_str(), mid, Word(rt, 1), Word(rt, 2));
        mrt::call(kDll, "_BinkClose@4", {f});
    }
    std::fclose(o);
    // a missing file: the black stand-in of two pictures, no crash
    {
        const std::string none = Folder(out) + "/imp_film_none.bik"; std::remove(none.c_str());
        const u32 f = mrt::call(kDll, "_BinkOpen@8", {mrt::str(none.c_str()), kOpenFlags});
        if (!f) return fail("missing file: BinkOpen answered 0 (the exe would ask for the CD)");
        if (Word(f, 0) != 16 || Word(f, 1) != 16 || Word(f, 2) != 2 || Word(f, 3) != 1) return fail("missing file: not the 16x16 stand-in of 2 frames");
        const u32 px = mrt::mem(64 * 16); std::memset(x32::gp<uint8_t>(px), 7, 64 * 16);
        if (mrt::call(kDll, "_BinkWait@4", {f}) != 0) return fail("missing file: picture 1 not due at once");
        mrt::call(kDll, "_BinkDoFrame@4", {f}); mrt::call(kDll, "_BinkCopyToBuffer@28", {f, px, 64, 16, 0, 0, 3});
        for (u32 i = 0; i < 64 * 16; ++i) if (x32::gp<uint8_t>(px)[i]) return fail("missing file: the stand-in picture is not black");
        const u32 rt = mrt::mem(64); mrt::call(kDll, "_BinkGetRealtime@12", {f, rt, 1}); if (Word(rt, 0) != 1) return fail("missing file: BinkGetRealtime");
        mrt::call(kDll, "_BinkNextFrame@4", {f}); if (Word(f, 3) != 2) return fail("missing file: NextFrame did not go to frame 2");
        mrt::call(kDll, "_BinkClose@4", {f});
        std::printf("IMPFILM missing file: black 16x16 stand-in of 2 frames, closed\n");
    }
    if (mrt::bad_pops()) return fail(std::to_string(mrt::bad_pops()) + " calls popped a wrong number of stack words");
    if (golden.empty()) { std::printf("IMPFILM WROTE %s (%zu pictures)\n", out.c_str(), pictures); return 0; }
    std::printf("IMPFILM PASS %zu pictures bit-equal to the golden through binkw32's entry points, %zu films, stand-in good, 0 bad pops\n", compared, list.size());
    return 0;
}
