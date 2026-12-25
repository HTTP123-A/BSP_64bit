// media_os.h - the operating-system calls of the sound and film imports (imp_fmod.cpp, fmod_events.h, imp_films.cpp), one file for Windows and Linux (plan L6).
// Clocks, sleeps, events and plain threads are the C++ library's on both systems. What differs is here, one function each:
//   raise_priority  the mixing thread of sound=2 (Windows: above normal; Linux: unchanged, a normal user may not raise it)
//   low_thread      a host thread whose stack lies below 4 GB (the sound loader hands addresses of its locals to guest code)
//   audio_context   the sound device list (Windows: miniaudio's default, WASAPI first; Linux: PulseAudio, ALSA, then the null device, all by dlopen)
//   open_film       a film file by its real path, for films/bik_file.h
//   read_real       a whole file by its real path (the sound layer of imp_fmod.cpp)
#pragma once
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>
#include "../../runtime/guest.h"
#include "../films/bik_file.h"
#include "miniaudio.h"
#ifdef _WIN32
#include <windows.h>
#include "../../runtime/quit.h"
#include "../../clean/lowstack.h"
#else
#include <fcntl.h>
#include <pthread.h>
#include <strings.h>
#include <unistd.h>
#endif
namespace media {
static inline double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }   // seconds
static inline unsigned long long ms() { return (unsigned long long)std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static inline void sleep_ms(unsigned n) { std::this_thread::sleep_for(std::chrono::milliseconds(n)); }
static inline int icmp(const char* a, const char* b) {
#ifdef _WIN32
    return _stricmp(a, b);
#else
    return strcasecmp(a, b);
#endif
}
static inline FILE* open_wb(const char* path) {
#ifdef _WIN32
    FILE* f = nullptr; return fopen_s(&f, path, "wb") ? nullptr : f;
#else
    return std::fopen(path, "wb");
#endif
}
// an auto-reset event: signal wakes one wait, a wait that times out returns false
struct Event {
    std::mutex m; std::condition_variable cv; bool on = false;
    void signal() { { std::lock_guard l(m); on = true; } cv.notify_one(); }
    bool wait(unsigned msec) { std::unique_lock l(m); const bool got = cv.wait_for(l, std::chrono::milliseconds(msec), [&] { return on; }); on = false; return got; }
};
static inline void raise_priority() {
#ifdef _WIN32
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL);
#endif
}
// UTF-16 (Windows) or UTF-32 (Linux) wide text -> UTF-8
static inline std::string utf8(const std::wstring& w) {
    std::string s; for (size_t i = 0; i < w.size(); ++i) {
        uint32_t u = (uint32_t)w[i];
        if (sizeof(wchar_t) == 2 && u >= 0xD800 && u < 0xDC00 && i + 1 < w.size() && (uint32_t)w[i + 1] >= 0xDC00 && (uint32_t)w[i + 1] < 0xE000) u = 0x10000 + ((u - 0xD800) << 10) + ((uint32_t)w[++i] - 0xDC00);
        if (u < 0x80) s += (char)u; else if (u < 0x800) { s += (char)(0xC0 | u >> 6); s += (char)(0x80 | (u & 63)); }
        else if (u < 0x10000) { s += (char)(0xE0 | u >> 12); s += (char)(0x80 | (u >> 6 & 63)); s += (char)(0x80 | (u & 63)); }
        else { s += (char)(0xF0 | u >> 18); s += (char)(0x80 | (u >> 12 & 63)); s += (char)(0x80 | (u >> 6 & 63)); s += (char)(0x80 | (u & 63)); }
    }
    return s;
}
// fn runs on a new thread with a stack of `bytes` below 4 GB (guest pages). false = no thread
static inline bool low_thread(x32::u32 bytes, unsigned long long (*fn)(void*)) {
    struct Job { x32::u32 mem, bytes; unsigned long long (*fn)(void*); };
    const x32::u32 m = x32::gpages(bytes); if (!m) return false; Job* j = new Job{m, bytes, fn};
#ifdef _WIN32   // a normal thread that moves to the low stack (clean/lowstack.h), counted by the way out (runtime/quit.cpp)
    const HANDLE h = CreateThread(nullptr, 0, [](void* p) -> DWORD { const Job j = *(Job*)p; delete (Job*)p; if (!low_stack(x32::gp(j.mem), j.bytes)) x32::gstop(nullptr, "no host stack below 4 GB for a media thread"); return (DWORD)x32::run_low(x32::gp(j.mem), j.bytes, j.fn, nullptr); }, j, 0, nullptr);
    if (!h) { delete j; return false; } CloseHandle(h); return true;
#else           // the thread's own stack is the low one (no guard page)
    pthread_attr_t a; pthread_t t; if (pthread_attr_init(&a)) { delete j; return false; }
    const bool ok = !pthread_attr_setstack(&a, x32::gp(m), bytes) && !pthread_attr_setdetachstate(&a, PTHREAD_CREATE_DETACHED) &&
                    !pthread_create(&t, &a, [](void* p) -> void* { const Job j = *(Job*)p; delete (Job*)p; j.fn(nullptr); return nullptr; }, j);
    pthread_attr_destroy(&a); if (!ok) delete j; return ok;
#endif
}
// null = miniaudio's default list; else a context made once (never freed: the device lives as long as the process)
static inline ma_context* audio_context() {
#ifdef _WIN32
    return nullptr;
#else
    static ma_context ctx; static const bool ok = [] { const ma_backend b[] = {ma_backend_pulseaudio, ma_backend_alsa, ma_backend_null}; return ma_context_init(b, 3, nullptr, &ctx) == MA_SUCCESS; }();
    return ok ? &ctx : nullptr;
#endif
}
static inline films::FileHandle open_film(const std::wstring& real) {
#ifdef _WIN32
    return CreateFileW(real.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, nullptr);
#else
    return ::open(utf8(real).c_str(), O_RDONLY | O_CLOEXEC);
#endif
}
// a whole file by its real path (SFX_1223 sound layer, imp_fmod.cpp); false = missing or unreadable
static inline bool read_real(const std::wstring& real, std::vector<unsigned char>& out) {
#ifdef _WIN32
    FILE* f = nullptr; if (_wfopen_s(&f, real.c_str(), L"rb") || !f) return false;
#else
    FILE* f = std::fopen(utf8(real).c_str(), "rb"); if (!f) return false;
#endif
    out.clear(); unsigned char b[65536]; for (size_t n; (n = std::fread(b, 1, sizeof b, f)) > 0;) out.insert(out.end(), b, b + n); const bool ok = !std::ferror(f); std::fclose(f); return ok;
}
#ifdef _WIN32   // the film library beside boot.exe or in the source tree, tried in this order
static const char* const kBinkLib[] = {"bink64.dll", "imports\\films\\bink64\\bink64.dll", "..\\..\\imports\\films\\bink64\\bink64.dll"};
static const wchar_t* const kBinkByName = nullptr;
#else
static const char* const kBinkLib[] = {"libbink64.so", "imports/films/bink64/libbink64.so", "../../imports/films/bink64/libbink64.so"};
static const char* const kBinkByName = "libbink64.so";   // then by the loader: the package keeps it in lib/ (LD_LIBRARY_PATH of bsp.sh), and home() is the run folder there, not the package
#endif
}
