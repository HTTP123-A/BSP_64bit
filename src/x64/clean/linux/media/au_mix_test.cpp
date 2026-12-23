// au_mix_test.cpp - plan P3 (linux_p): the game's mixer (imports/audio/au_engine.cpp on miniaudio) plays a fixed list of the game's sound banks
// with no output device (EngineOpts.output = 2: miniaudio's engine without a device, the caller pulls frames) and hashes the mix.
// The same source builds on Windows (media_win.py: cl, au_engine through imports/live_engine.cpp + live_miniaudio.cpp, as boot.exe does) and on
// Linux (media.mk: g++/gcc). The Windows run writes the golden mix (float32 stereo 48 kHz); the Linux run compares with it.
//   au_mix_test BANKDIR OUT.f32 [--golden GOLDEN.f32] [--expect-fail]
// Lines: AU BANK ... (codec per bank), AU MIX frames F hash H rms R peak P, AU SECOND n hash (per second), then with --golden
//   AU PASS bit-equal | AU PASS within T (max diff D at frame F) | AU FAIL ...; --expect-fail turns a FAIL into "AU PLANT CAUGHT" (exit 0).
// Checks inside one run: the scenario is rendered twice in one process (fresh engine each time); both mixes must be bit-equal (threads or
// uninitialised state would show here), every bank must load with no decode error, every channel that was played must have started.
// Plant: AU_PLANT=sample adds 0.001 to one sample of the mix (frame 100000, left) after rendering: the golden compare must fail.
#include "../../../imports/audio/au_engine.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {
constexpr uint32_t kRate = 48000, kCh = 2, kTick = 480, kTicks = 800;   // 8 s in ticks of 10 ms (one EventSystem::update each)
constexpr float kTol = 1e-5f;                                            // largest allowed sample difference to the golden (libm ulps)

struct BankFile { uint32_t id; const char* file; uint32_t mode; bool stream; };
// FMOD modes: 0x2 LOOP_NORMAL, 0x8 2D, 0x10 3D, 0x80 CREATESTREAM. Codecs: see the AU BANK lines.
const BankFile kBanks[] = {
    {1, "explosion_big_ship.fsb", 0x10, false},                    // FSB4 MPEG mono, decoded to PCM, 3D
    {2, "engine_def_ptboat.fsb", 0x10 | 0x2, false},               // FSB4 IMA mono, 3D loop
    {3, "small_boat_engine_02_false_start.fsb", 0x8, false},      // FSB3 PCM16 mono, 2D
    {4, "JAP_defeat.fsb", 0x8 | 0x80, true},                       // FSB3 IMA stereo stream (IMA streamed, matrix source)
    {5, "JAP_plane_action.fsb", 0x8 | 0x80, true},                 // FSB4 MPEG stereo stream
    {6, "oh_the_misery.mp3", 0x8 | 0x80, true},                    // plain mp3 stream (music)
    {7, "PearlHarbour.fsb", 0x8 | 0x80, true},                     // FSB3 IMA 4 channels stream (speaker levels fold to stereo)
};

std::vector<uint8_t> ReadFile(const std::string& p) {
    std::vector<uint8_t> d;
    FILE* f = std::fopen(p.c_str(), "rb");
    if (!f) return d;
    std::fseek(f, 0, SEEK_END); const long n = std::ftell(f); std::fseek(f, 0, SEEK_SET);
    d.resize(size_t(n));
    if (n > 0 && std::fread(d.data(), 1, size_t(n), f) != size_t(n)) d.clear();
    std::fclose(f);
    return d;
}

uint64_t Fnv(const void* p, size_t n, uint64_t h = 1469598103934665603ull) {
    const uint8_t* b = static_cast<const uint8_t*>(p);
    for (size_t i = 0; i < n; ++i) { h ^= b[i]; h *= 1099511628211ull; }
    return h;
}

// AU_SKIP=reverb,comp,lpf: leave these DSPs out (to find which part of the mix differs; the golden is made without AU_SKIP)
bool Skip(const char* what) { const char* s = std::getenv("AU_SKIP"); return s && std::strstr(s, what); }

au::AuChan Ch(uint32_t id, uint32_t dirty) {
    au::AuChan c{};
    c.chId = id; c.dirty = dirty; c.volume = 1.f; c.groupId = au::kMasterGroup; c.loopCount = -1;
    c.minDist = 1.f; c.maxDist = 10000.f; c.panLevel = 1.f;
    for (float& m : c.mix) m = 1.f;
    return c;
}

// one whole scenario on a fresh engine; returns the mix (kTicks * kTick frames, interleaved) or empty on a setup failure
std::vector<float> RunScenario(const std::string& dir, bool print, std::string& err) {
    au::Engine e;
    au::EngineOpts o; o.output = 2; o.sampleRate = kRate; o.channels = kCh;
    if (!e.Start(o)) { err = "engine start: " + e.lastError; return {}; }
    if (e.opts.sampleRate != kRate || e.opts.channels != kCh) { err = "engine format"; e.Shutdown(); return {}; }
    for (const BankFile& b : kBanks) {
        const std::vector<uint8_t> d = ReadFile(dir + "/" + b.file);
        if (d.empty()) { err = std::string("missing bank ") + b.file; e.Shutdown(); return {}; }
        if (!e.LoadSoundBytes(b.id, b.mode, b.stream, d.data(), d.size(), b.file)) { err = std::string("load failed ") + b.file + ": " + e.lastError; e.Shutdown(); return {}; }
        if (print) {
            std::lock_guard<std::mutex> lk(e.mu);
            const au::Sound& s = *e.sounds[b.id];
            const au::SubSound& u = s.subs.at(0);
            std::printf("AU BANK %u %s subs %zu ch %u rate %u frames %u %s\n", b.id, b.file, s.subs.size(), u.channels, u.rate, u.frames,
                        u.mpeg ? "mpeg-stream" : u.imaFile ? "ima-stream" : "pcm");
        }
    }
    if (e.loadErrors) { err = "decode errors: " + e.lastError; e.Shutdown(); return {}; }
    std::vector<float> mix(size_t(kTicks) * kTick * kCh, 0.f);
    const float lvL[8] = {1.f, 0.f, 0.7f, 0.f}, lvR[8] = {0.f, 1.f, 0.f, 0.7f};
    for (uint32_t t = 0; t < kTicks; ++t) {
        {
            std::lock_guard<std::mutex> lk(e.mu);
            if (t == 0) {
                au::AuInit in = e.init; in.speakerMode = 3; e.OnInit(in);   // FMOD_SPEAKERMODE_QUAD: the stream fold uses rows 0, 1, 4, 5
                e.Listener({0, 0, {0, 0, 0}, {0, 0, 0}, {0, 0, 1}, {0, 1, 0}});
                au::AuGroup g{100, au::GR_CREATE, 0, 0, 1.f, 1.f, {}}; std::strcpy(g.name, "sfx"); e.OnGroup(g);
                au::AuGroup m{101, au::GR_CREATE, 0, 0, 0.5f, 1.f, {}}; std::strcpy(m.name, "music"); e.OnGroup(m);
                if (!Skip("lpf")) { e.OnDsp({200, au::DS_CREATE, 3, 0, 0, 0}); e.OnDsp({200, au::DS_PARAM, 0, 0, 2000.f, 0}); e.OnDsp({200, au::DS_ATTACH_GROUP, 0, 0, 0, 100}); }
                if (!Skip("reverb")) { e.OnDsp({201, au::DS_CREATE, 18, 0, 0, 0}); e.OnDsp({201, au::DS_PARAM, 0, 1, -1200.f, 0}); e.OnDsp({201, au::DS_ATTACH_SYSTEM, 0, 0, 0, 0}); }
                if (!Skip("comp")) { e.OnDsp({202, au::DS_CREATE, 17, 0, 0, 0}); e.OnDsp({202, au::DS_ATTACH_GROUP, 0, 0, 0, 101}); }   // compressor on music
                e.Play({1, 3, 0xFFFFFFFFu, au::kMasterGroup, 1, 0});
                au::AuChan c = Ch(1, au::CH_VOLUME | au::CH_PAUSED); c.volume = 0.8f; e.OnChan(c);
                e.Play({2, 2, 0, 100, 1, 0});
                au::AuChan d = Ch(2, au::CH_3D | au::CH_MINMAX | au::CH_PAUSED | au::CH_LOOPCOUNT); d.pos[0] = 10; d.pos[2] = 20; d.minDist = 5; d.maxDist = 500; e.OnChan(d);
            }
            if (t > 0 && t < 600) { au::AuChan d = Ch(2, au::CH_3D); d.pos[0] = 10.f - 0.05f * t; d.pos[2] = 20.f - 0.02f * t; d.vel[0] = -5.f; e.OnChan(d); }
            if (t == 50) { e.Play({3, 1, 2, 100, 1, 0}); au::AuChan c = Ch(3, au::CH_3D | au::CH_MINMAX | au::CH_PAUSED); c.pos[0] = -30; c.pos[2] = 5; c.minDist = 10; c.maxDist = 2000; e.OnChan(c); }
            if (t == 100) {
                e.Play({4, 4, 0xFFFFFFFFu, 101, 1, 0});
                e.OnLevels({4, 0, 2, 0, {1.f, 0.2f}}); e.OnLevels({4, 1, 2, 0, {0.2f, 1.f}});
                au::AuChan c = Ch(4, au::CH_PAUSED | au::CH_GROUP); c.groupId = 101; e.OnChan(c);
            }
            if (t == 150) { e.Play({5, 5, 0xFFFFFFFFu, 101, 0, 0}); }
            if (t == 200) { au::AuChan c = Ch(5, au::CH_FREQ); c.frequency = 44100.f * 1.2f; e.OnChan(c); }
            if (t == 250) { e.Play({6, 6, 0xFFFFFFFFu, au::kMasterGroup, 1, 0}); au::AuChan c = Ch(6, au::CH_VOLUME | au::CH_PAUSED); c.volume = 0.6f; e.OnChan(c); }
            if (t == 300) {
                e.Stop(4);
                e.Play({7, 7, 0xFFFFFFFFu, 101, 1, 0});
                au::AuChanLevels a{7, 0, 4, 0, {}}; std::memcpy(a.levels, lvL, sizeof lvL); e.OnLevels(a);
                au::AuChanLevels b{7, 1, 4, 0, {}}; std::memcpy(b.levels, lvR, sizeof lvR); e.OnLevels(b);
                au::AuChan c = Ch(7, au::CH_PAUSED); e.OnChan(c);
            }
            if (t == 350) { au::AuChan c = Ch(2, au::CH_PAUSED); c.paused = 1; e.OnChan(c); }
            if (t == 400) { au::AuChan c = Ch(2, au::CH_PAUSED); e.OnChan(c); e.Play({8, 1, 0, 100, 0, 0}); }
            if (t == 450) {
                e.OnDsp({200, au::DS_PARAM, 0, 0, 800.f, 0});
                e.OnGroup({101, au::GR_SET, 0, 0, 0.3f, 1.1f, {}});
            }
            if (t == 500) { au::AuChan c = Ch(6, au::CH_POSITION); c.positionPcm = 44100 * 10; e.OnChan(c); }
            if (t == 550) { e.Listener({0, 0, {5, 0, 5}, {0, 0, 0}, {1, 0, 0}, {0, 1, 0}}); }
            if (t == 650) e.OnDsp({201, au::DS_REMOVE, 0, 0, 0, 0});
            if (t == 700) e.Stop(5);
            e.Update(nullptr);
        }
        std::lock_guard<std::mutex> lk(e.mu);
        ma_uint64 got = 0;
        ma_engine_read_pcm_frames(&e.eng, mix.data() + size_t(t) * kTick * kCh, kTick, &got);
        if (got != kTick) { err = "short read at tick " + std::to_string(t); break; }
    }
    if (err.empty() && e.playOk != e.playReq) err = "channels started " + std::to_string(e.playOk) + " of " + std::to_string(e.playReq);
    e.Shutdown();
    return mix;
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 3) { std::fprintf(stderr, "usage: au_mix_test BANKDIR OUT.f32 [--golden G.f32] [--expect-fail]\n"); return 2; }
    const std::string dir = argv[1], out = argv[2];
    std::string golden; bool expectFail = false;
    for (int i = 3; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--golden") && i + 1 < argc) golden = argv[++i];
        else if (!std::strcmp(argv[i], "--expect-fail")) expectFail = true;
    }
    std::string err;
    std::vector<float> a = RunScenario(dir, true, err);
    auto fail = [&](const std::string& why) {
        std::printf("AU FAIL %s\n", why.c_str());
        if (expectFail) { std::printf("AU PLANT CAUGHT\n"); return 0; }
        return 1;
    };
    if (!err.empty()) return fail(err);
    std::vector<float> b = RunScenario(dir, false, err);
    if (!err.empty()) return fail("second run: " + err);
    if (a.size() != b.size() || std::memcmp(a.data(), b.data(), a.size() * sizeof(float)))
        return fail("two runs of the same scenario in one process differ");
    const char* plant = std::getenv("AU_PLANT");
    if (plant && !std::strcmp(plant, "sample")) { a[size_t(100000) * kCh] += 0.001f; std::printf("AU PLANT sample: frame 100000 left +0.001\n"); }
    double ss = 0; float pk = 0;
    for (float v : a) { ss += double(v) * v; pk = std::max(pk, std::fabs(v)); }
    const size_t frames = a.size() / kCh;
    std::printf("AU MIX frames %zu hash %016llx rms %.6f peak %.6f\n", frames, (unsigned long long)Fnv(a.data(), a.size() * 4), std::sqrt(ss / a.size()), pk);
    for (size_t s = 0; s * kRate < frames; ++s) {
        const size_t n = std::min<size_t>(kRate, frames - s * kRate) * kCh;
        std::printf("AU SECOND %zu hash %016llx\n", s, (unsigned long long)Fnv(a.data() + s * kRate * kCh, n * 4));
    }
    if (std::sqrt(ss / a.size()) < 1e-3) return fail("the mix is silent");
    if (FILE* f = std::fopen(out.c_str(), "wb")) { std::fwrite(a.data(), 4, a.size(), f); std::fclose(f); }
    else return fail("cannot write " + out);
    if (golden.empty()) { std::printf("AU WROTE %s\n", out.c_str()); return 0; }
    const std::vector<uint8_t> g = ReadFile(golden);
    if (g.size() != a.size() * 4) return fail("golden size " + std::to_string(g.size()) + " != " + std::to_string(a.size() * 4));
    if (!std::memcmp(g.data(), a.data(), g.size())) { std::printf("AU PASS bit-equal to the golden\n"); return 0; }
    const float* gv = reinterpret_cast<const float*>(g.data());
    float worst = 0; size_t at = 0, off = 0;
    for (size_t i = 0; i < a.size(); ++i) {
        const float d = std::fabs(a[i] - gv[i]);
        if (d != 0) ++off;
        if (!(d <= worst)) { worst = d; at = i; }
    }
    std::printf("AU DIFF %zu of %zu samples differ, max %.3g at frame %zu ch %zu\n", off, a.size(), worst, at / kCh, at % kCh);
    if (worst > kTol || std::isnan(worst)) return fail("max difference " + std::to_string(worst) + " > " + std::to_string(kTol));
    std::printf("AU PASS within %.0e of the golden\n", kTol);
    return 0;
}
