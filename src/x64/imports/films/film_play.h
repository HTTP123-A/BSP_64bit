// film_play.h - plays one Bink film the way binkw32.dll does for the game: one picture at a time, the clock says when the next one is due, sound runs through the mixer and leads the clock.
// Reading, decoding and the colour conversion of the NEXT picture run on a thread of the film, so the game's thread only copies. Frame numbers are 1-based like in Bink.
#pragma once
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <memory>
#include <mutex>
#include <thread>
#include <type_traits>
#ifndef _WIN32
#include <dlfcn.h>
#endif
#include "bik_file.h"
#include "bik_rgb.h"
#include "bink64/glue/bink64.h"
#include "../audio/miniaudio.h"
namespace films {
struct Dll {   // bink64.dll
    decltype(&bink64_video_open) vopen; decltype(&bink64_video_decode) vdec; decltype(&bink64_video_close) vclose; decltype(&bink64_audio_open) aopen; decltype(&bink64_audio_decode) adec; decltype(&bink64_audio_flush) aflush; decltype(&bink64_audio_close) aclose;
#ifdef _WIN32
    bool load(const wchar_t* path) { const HMODULE d = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32); if (!d) return false; const auto g = [&](auto& f, const char* n) { f = (std::remove_reference_t<decltype(f)>)GetProcAddress(d, n); return f != nullptr; };
#else   // Linux: libbink64.so (clean/linux/media/media.mk), same functions
    bool load(const char* path) { void* const d = dlopen(path, RTLD_NOW | RTLD_LOCAL); if (!d) return false; const auto g = [&](auto& f, const char* n) { f = (std::remove_reference_t<decltype(f)>)dlsym(d, n); return f != nullptr; };
#endif
        return g(vopen, "bink64_video_open") && g(vdec, "bink64_video_decode") && g(vclose, "bink64_video_close") && g(aopen, "bink64_audio_open") && g(adec, "bink64_audio_decode") && g(aflush, "bink64_audio_flush") && g(aclose, "bink64_audio_close"); }
};
#ifdef _WIN32
static inline double now() { static const double f = [] { LARGE_INTEGER q; QueryPerformanceFrequency(&q); return 1.0 / q.QuadPart; }(); LARGE_INTEGER q; QueryPerformanceCounter(&q); return q.QuadPart * f; }
#else
static inline double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
#endif
struct Film;
struct Source { ma_data_source_base base; Film* f; };   // what the mixer reads
struct Film {
    const Dll& d; BikFile b; Bink64Video* v = nullptr; Bink64Audio* a = nullptr; int track = -1; std::vector<uint8_t> pix[2]; int front = 0;
    uint32_t frame = 1, last = 0; bool taken = false, paused = false; double period = 0;                                  // frame: shown next / now; taken: its picture is in pix[front]
    // clock: at time t0 (seconds) frame `base` was due
    double t0 = 0; uint64_t index = 0; bool running = false;
    // the film's thread
    std::thread th; std::mutex m; std::condition_variable cv; uint32_t want = 0; bool quit = false, failed = false, good = false;       // want: frame to make ready, 0 = nothing to do
    uint32_t have = 0;                                                                                                     // frame whose picture the decoder holds
    double msMax = 0, msSum = 0; uint32_t made = 0;
    // sound
    ma_engine* eng = nullptr; Source src{}; ma_sound snd; bool sndOk = false; ma_pcm_rb rb; bool rbOk = false; std::atomic<uint64_t> played{0}; std::atomic<double> playedAt{0}; uint64_t drop = 0; std::vector<float> pcm;
    Film(const Dll& dll) : d(dll) {}
    ~Film() { { std::lock_guard l(m); quit = true; } cv.notify_all(); if (th.joinable()) th.join(); if (sndOk) { ma_sound_uninit(&snd); ma_data_source_uninit(&src.base); } if (rbOk) ma_pcm_rb_uninit(&rb); if (v) d.vclose(v); if (a) d.aclose(a); }

    static ma_result read(ma_data_source* s, void* out, ma_uint64 n, ma_uint64* got) {   // mixer thread. Never ends: silence when nothing is there
        Film& f = *((Source*)s)->f; const int ch = f.b.tracks[f.track].channels(); ma_uint64 k = 0; while (k < n) { ma_uint32 c = (ma_uint32)(n - k); void* p; if (ma_pcm_rb_acquire_read(&f.rb, &c, &p) != MA_SUCCESS || !c) break; memcpy((float*)out + k * ch, p, (size_t)c * ch * 4); ma_pcm_rb_commit_read(&f.rb, c); k += c; }
        memset((float*)out + k * ch, 0, (size_t)(n - k) * ch * 4); if (k) { f.played += k; f.playedAt = now(); } if (got) *got = n; return MA_SUCCESS;
    }
    static ma_result seek(ma_data_source*, ma_uint64) { return MA_SUCCESS; }
    static ma_result format(ma_data_source* s, ma_format* f, ma_uint32* ch, ma_uint32* rate, ma_channel* map, size_t cap) { const BikTrack& t = ((Source*)s)->f->b.tracks[((Source*)s)->f->track]; if (f) *f = ma_format_f32; if (ch) *ch = t.channels(); if (rate) *rate = t.rate; if (map) ma_channel_map_init_standard(ma_standard_channel_map_default, map, cap, t.channels()); return MA_SUCCESS; }

    // tracks: the numbers the game asked for (BinkSetSoundTrack); the game only ever asks for one. engine: null = no sound
    bool open(FileHandle file, const std::vector<int>& tracks, ma_engine* engine) {
        if (!b.open(file) || !(v = d.vopen(b.width, b.height, b.tag, b.flags))) return false; period = (double)b.rateDiv / b.rate; for (auto& p : pix) p.assign((size_t)b.width * b.height * 4, 0);
        if (engine) for (int id : tracks) for (size_t i = 0; i < b.tracks.size() && track < 0; ++i) if ((int)b.tracks[i].id == id) track = (int)i;
        if (track >= 0) {
            const BikTrack& t = b.tracks[track]; a = d.aopen(t.rate, t.channels(), t.dct(), b.tag); pcm.resize((size_t)t.rate * 2 * t.channels()); rbOk = a && ma_pcm_rb_init(ma_format_f32, t.channels(), t.rate * 4, nullptr, nullptr, &rb) == MA_SUCCESS;
            if (rbOk) { static ma_data_source_vtable vt = {read, seek, format}; ma_data_source_config c = ma_data_source_config_init(); c.vtable = &vt; src.f = this; if (ma_data_source_init(&c, &src.base) == MA_SUCCESS) sndOk = ma_sound_init_from_data_source(engine, &src, MA_SOUND_FLAG_NO_SPATIALIZATION | MA_SOUND_FLAG_NO_PITCH, nullptr, &snd) == MA_SUCCESS; } if (!sndOk) track = -1;
        }
        want = 1; th = std::thread([this] { work(); }); return true;
    }
    void sound(uint32_t f0) {   // film thread: the sound packet of the frame just read
        if (track < 0) return; const BikPacket& p = b.sound[track]; if (p.size < 4) return; const int ch = b.tracks[track].channels(); uint32_t bytes; memcpy(&bytes, p.p, 4); int n = d.adec(a, p.p, (int)p.size, pcm.data(), (int)(pcm.size() / ch)); if (n < 0) return; n = std::min<int>(n, bytes / (2 * ch));   // the last packet is shorter than its block
        uint32_t o = (uint32_t)std::min<uint64_t>(drop, n); drop -= o; while (o < (uint32_t)n) { ma_uint32 c = n - o; void* w; if (ma_pcm_rb_acquire_write(&rb, &c, &w) != MA_SUCCESS || !c) break; memcpy(w, &pcm[(size_t)o * ch], (size_t)c * ch * 4); ma_pcm_rb_commit_write(&rb, c); o += c; } (void)f0;
    }
    uint32_t sound_from(uint32_t n) {   // after a jump to frame n: the packet with the sample that belongs to it (the sound lies ahead of the picture in the file)
        const int ch = b.tracks[track].channels(); const uint64_t s = (uint64_t)((n - 1) * period * b.tracks[track].rate); uint64_t sum = 0; for (uint32_t i = 0; i < n; ++i) { uint64_t at = b.at[i] & ~1u; uint32_t k[2] = {}; for (int t = 0; t <= track; ++t) { if (!b.get(at, k, 8)) return n; if (t < track) at += 4 + k[0]; } const uint64_t c = k[0] >= 4 ? k[1] / (2 * ch) : 0; if (sum + c > s) { drop = s - sum; return i + 1; } sum += c; } return n;
    }
    void work() {
        for (;;) {
            uint32_t n; { std::unique_lock l(m); cv.wait(l, [&] { return quit || want; }); if (quit) return; n = want; } const double t = now(); bool ok = true;
            uint32_t from = n, snd0 = n; if (n != have + 1) { while (!b.key(from - 1)) --from; if (have < n && have + 1 > from) from = have + 1; if (track >= 0) { d.aflush(a); snd0 = n == 1 ? 1 : sound_from(n); } }   // a jump: from the key frame before it
            const uint8_t* pl[4]; int st[4]; for (uint32_t i = std::min(from, snd0); i <= n ; ++i) { ok = b.read(i - 1); if (ok && i >= snd0) sound(i); if (ok && i >= from) ok = !d.vdec(v, b.picture.p, (int)b.picture.size, pl, st); }
            if (ok) bik_bgrx(pl, st, b.width, b.height, pix[front ^ 1].data(), (size_t)b.width * 4); const double ms = (now() - t) * 1e3; std::lock_guard l(m); have = n; good = ok; failed |= !ok; want = 0; msMax = std::max(msMax, ms); msSum += ms; ++made; cv.notify_all();   // broken frame: the old picture stays
        }
    }
    void idle() { std::unique_lock l(m); cv.wait(l, [&] { return !want; }); }
    void ask(uint32_t n) { { std::lock_guard l(m); want = n; } cv.notify_all(); }

    double sound_pos() const { return (played + std::min((now() - playedAt) * b.tracks[track].rate, 2048.0)) / b.tracks[track].rate; }
    bool do_frame() {   // BinkDoFrame
        if (!taken) { idle(); if (good) front ^= 1; good = false; taken = true; last = frame; } if (!running && !paused) { running = true; t0 = now() - index * period; if (sndOk) { playedAt = now(); ma_sound_start(&snd); } } return true;
    }
    void next() { if (!taken) do_frame(); frame = frame >= b.frames ? 1 : frame + 1; ++index; taken = false; ask(frame); }
    bool early() {      // BinkWait: 1 = the picture of `frame` is not due yet
        if (paused) return true; if (!running) return false; const double t = now();
        if (sndOk && played && ma_pcm_rb_available_read(&rb)) { const double e = sound_pos() - (t - t0); if (std::fabs(e) > 0.1) t0 -= e; else t0 -= e * 0.05; }   // sound leads while there is any
        const double late = t - t0 - index * period; if (late > 1) t0 += late;  // the game stood still: go on from here instead of rushing after it
        return late < 0;
    }
    void go(uint32_t n) {   // BinkGoto
        n = std::clamp(n, 1u, b.frames); idle(); if (sndOk) { d.aflush(a); ma_sound_stop(&snd); while (ma_sound_is_playing(&snd)) std::this_thread::sleep_for(std::chrono::milliseconds(1)); ma_pcm_rb_reset(&rb); played = 0; drop = 0; } have = n == 1 ? 0 : have; frame = n; index = 0; taken = false; running = false; if (n != 1 && have + 1 == n) have = 0; ask(n);
    }
    void pause(bool on) { if (on == paused) return; paused = on; if (on) { pausedAt = now(); if (sndOk) ma_sound_stop(&snd); } else if (running) { t0 += now() - pausedAt; if (sndOk) { playedAt = now(); ma_sound_start(&snd); } } } double pausedAt = 0;
    void volume(int v_) { if (sndOk) ma_sound_set_volume(&snd, std::clamp(v_, 0, 65536) / 32768.f); }
};
}
