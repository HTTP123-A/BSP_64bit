// render_thread_test.cpp - the REAL d3d9/ring.cpp with a stand-in renderer: the r4_ functions below read every byte they are given, so a buffer that is used again
// too early, a record out of order or a call from the wrong thread is seen (and ThreadSanitizer sees the race itself). run.py builds it with -fsanitize=thread.
//   render_thread_test SCENARIO RENDER_THREAD SEED
//   stream   one recording thread: records, uploads over 8 MB, a small throttle limit, pictures, new sync words. Prints the hash of everything the renderer was given: the same with 0 and 1
//   loader   a loader thread records and presents beside the game's thread
//   restart  the graphics card is lost three times
//   close    the way out from another thread, in the middle of the frames
//   noinit   the renderer does not start
//   wake     a slow renderer: the game goes on as soon as a batch is done, not at the end of some time limit
#ifndef RING
#define RING "../../../d3d9/ring.cpp"
#endif
#include RING
#include <map>
#include <random>
#include <cstdarg>
using namespace x32;
// gcc 11's ThreadSanitizer does not know pthread_cond_clockwait (std::condition_variable::wait_for) and reports a double lock: here it becomes the timed wait it knows
extern "C" int pthread_cond_clockwait(pthread_cond_t* c, pthread_mutex_t* m, clockid_t clock, const timespec* until) {
    timespec a, b; clock_gettime(clock, &a); clock_gettime(CLOCK_REALTIME, &b);
    const long long ns = std::max(0ll, (until->tv_sec - a.tv_sec) * 1000000000ll + until->tv_nsec - a.tv_nsec) + b.tv_nsec; b.tv_sec += ns / 1000000000; b.tv_nsec = ns % 1000000000; return pthread_cond_timedwait(c, m, &b);
}

namespace {
std::map<std::string, std::string> settings;
std::atomic<int> faults;
void fault(const char* what) { if (++faults < 20) fprintf(stderr, "FAULT %s\n", what); }
void check(bool ok, const char* what) { if (!ok) fault(what); }
}

// ---- what ring.cpp uses of the rest of the program
namespace x32 {
const std::string& home() { static const std::string h = "/tmp/render_thread/"; return h; }
void glog(const char* f, ...) { char b[1024]; va_list a; va_start(a, f); vsnprintf(b, sizeof b, f, a); va_end(a); if (getenv("RT_LOG")) fprintf(stderr, "%s\n", b); }
void quit_add(const char*, void (*)(), u32) {}
}
namespace x32::gfx {
int cfg(const char* key, int def) { const auto s = settings.find(key); return s == settings.end() ? def : atoi(s->second.c_str()); }
int cfg_in(const char*, const char*, int def) { return def; }
std::string cfg_text(const char* key) { const auto s = settings.find(key); return s == settings.end() ? "" : s->second; }
std::recursive_mutex facade;
Lock::Lock() { facade.lock(); }
Lock::~Lock() { facade.unlock(); }
}
namespace jobs { void start(int) {} int helpers() { return 0; } }

// ---- the stand-in renderer
namespace {
constexpr u16 kOp = 0x3F0;                         // our records: thread, number, hash of the bytes after them
struct Mark { u32 thread, number, sum; };
u32 sumOf(const u8* p, size_t n) { u32 h = 2166136261u; for (size_t i = 0; i < n; ++i) h = (h ^ p[i]) * 16777619u; return h; }
struct Renderer {
    std::thread::id owner; u64 stream = 14695981039346656037ull; u32 next[2] = {}, frames = 0, pictures = 0, syncs = 0, inits = 0, closes = 0; bool open = false; std::minstd_rand random;
    void add(const void* p, size_t n) {            // 8 bytes at a time; every record is a multiple of 8
        for (size_t i = 0; i < n; i += 8) { u64 w = 0; memcpy(&w, static_cast<const u8*>(p) + i, std::min<size_t>(8, n - i)); stream = (stream ^ w) * 1099511628211ull; stream ^= stream >> 29; }
    }
} host;                                            // plain on purpose: only the renderer's thread may touch it
std::atomic<int> loseAt{-1}, slow{0}; std::atomic<bool> refuse; volatile unsigned caps; bool inlined;
void here(const char* what) { check(host.open && host.owner == std::this_thread::get_id(), what); }
}
extern "C" {
int r4_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned) { std::this_thread::sleep_for(std::chrono::milliseconds(20)); if (refuse) return 0; host.owner = std::this_thread::get_id(); host.open = true; ++host.inits; return 1; }
size_t r4_submit(const void* data, size_t bytes) {
    here("r4_submit from the wrong thread or a closed renderer");
    const u8* p = static_cast<const u8*>(data); host.add(p, bytes);
    for (size_t at = 0; at < bytes;) {
        const auto* r = reinterpret_cast<const r4::Rec*>(p + at); if (r->size < 8 || r->size > bytes - at) { fault("a broken record"); break; }
        if (r->op == kOp) { Mark m; memcpy(&m, r + 1, sizeof m); check(m.number == host.next[m.thread & 1]++, "records out of order"); check(m.sum == sumOf(p + at + 8 + sizeof m, r->size - 8 - sizeof m), "a record's bytes changed"); }
        if (r->op == r4::OP_FRAME_END) ++host.frames;
        at += r->size;
    }
    if (slow) std::this_thread::sleep_for(std::chrono::milliseconds(slow));
    if (host.random() % 4 == 0) std::this_thread::sleep_for(std::chrono::microseconds(host.random() % 700));
    return bytes;
}
void r4_pump() { here("r4_pump from the wrong thread"); }
int r4_close() { check(host.open && (inlined || host.owner == std::this_thread::get_id()), "r4_close from the wrong thread or twice");   // without a renderer thread the way out may call it, when nobody is inside
    host.open = false; ++host.closes; return 1; }
unsigned r4_lost() { here("r4_lost from the wrong thread"); int f = loseAt; if (f >= 0 && host.frames >= u32(f)) { loseAt = -1; return 0x887A0006; } return 0; }
void r4_sync(unsigned) { here("r4_sync from the wrong thread"); ++host.syncs; }
int r4_savepng(const char* name) { here("r4_savepng from the wrong thread"); host.add(name, strlen(name)); host.add(&host.frames, 4); ++host.pictures; return 1; }
volatile unsigned* r4_hostcaps() { return &caps; }
int r4_reset() { return 0; }
void r4_ui(const void*, size_t) {}
}

// ---- the recording side
namespace {
struct Recorder {
    u32 thread, number = 0; std::minstd_rand random;
    Recorder(u32 t, u32 seed) : thread(t), random(seed * 2 + t + 1) {}
    void record(u32 bytes) {
        gfx::Lock l; bytes &= ~7u; if (u8* p = ring::begin(kOp, sizeof(Mark) + bytes + 4)) {
            u8* d = p + sizeof(Mark); for (u32 i = 0; i < bytes + 4; ++i) d[i] = u8(random());
            const Mark m{thread, number++, sumOf(d, bytes + 4)}; memcpy(p, &m, sizeof m); }
    }
    void upload(u32 bytes) { static std::vector<u8> src(24u << 20); gfx::Lock l; for (int i = 0; i < 64; ++i) src[random() % bytes] = u8(random()); ring::upload_buf(7, 0, src.data(), bytes); }
    void draws() { for (u32 n = random() % 40; n; --n) record(random() % 600); }
};
void present() { { gfx::Lock l; ring::frame_end(100); } if (ring::on) ring::pace(); }
void drain() { for (int i = 0; i < 20000; ++i) { { std::lock_guard l(ring::g_queueLock); if (ring::g_framesDone == ring::g_framesQueued) return; } std::this_thread::sleep_for(std::chrono::milliseconds(1)); } fault("the renderer never finishes"); }
double ms(std::chrono::steady_clock::time_point since) { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - since).count(); }
}
int main(int argc, char** argv) {
    if (argc < 4) return 2;
    const std::string scenario = argv[1]; const bool threaded = atoi(argv[2]); const u32 seed = atoi(argv[3]); inlined = !threaded;
    settings = {{"render_thread", threaded ? "1" : "0"}, {"time_frames", "50"}, {"shots", "7,30,31,120"}, {"shot_dir", "/tmp/render_thread"}, {"offscreen", "1"}};
    ring::g_full = 24u << 20;                      // the real limit is 128 MB
    refuse = scenario == "noinit"; const bool started = ring::start(0, 2);
    check(started == !refuse, "start"); Recorder game(0, seed); int restarts = 0;
    if (scenario == "stream") {
        for (u32 f = 0; f < 200; ++f) {
            game.draws(); if (f % 37 == 5) for (int i = 0; i < 4; ++i) game.upload((9u + game.random() % 8) << 20); if (f % 11 == 3) game.upload(4096 + game.random() % 4096);
            if (f % 29 == 0) ring::screenshot(); if (f % 41 == 0) { gfx::Lock l; ring::reset_info(1, f / 41 % 2); } if (f % 23 == 0) ring::resync();
            present();
            if (threaded) { std::lock_guard l(ring::g_queueLock); check(ring::g_framesQueued - ring::g_framesDone <= 1, "the game is more than a frame ahead"); }
        }
    } else if (scenario == "loader") {
        std::atomic<bool> loaded{false};
        std::thread loader([&] { Recorder r(1, seed); for (u32 i = 0; i < 1500; ++i) { r.record(r.random() % 3000); if (i % 300 == 7) r.upload(9u << 20); if (i % 60 == 9) present(); } loaded = true; });
        for (u32 f = 0; !loaded || f < 200; ++f) { game.draws(); if (f % 9 == 0) ring::screenshot(); if (f % 13 == 0) ring::resync(); present(); std::this_thread::sleep_for(std::chrono::microseconds(50)); }
        loader.join();
    } else if (scenario == "restart") {
        for (u32 f = 0; f < 200; ++f) {
            if (f % 50 == 20) loseAt = int(f); game.draws(); present();
            if (ring::gone()) { gfx::Lock l; check(ring::restart(0), "restart"); ++restarts; game.number = host.next[0]; }   // the renderer's thread has ended here: host is ours to read until the next record
        }
        check(restarts == 3 || restarts == 4, "the lost card was not seen three times");
    } else if (scenario == "wake") {
        slow = 1; const auto t = std::chrono::steady_clock::now(); for (u32 f = 0; f < 60; ++f) { game.record(64); present(); }   // 2 calls of r4_submit a frame
        check(ms(t) < 1500, "the game sleeps longer than the renderer works");
    } else if (scenario == "close") {
        std::thread quit([&] { std::this_thread::sleep_for(std::chrono::milliseconds(150)); const auto t = std::chrono::steady_clock::now(); check(ring::close(5000), "close: not closed"); check(ms(t) < 4000, "close took too long"); });
        const auto t = std::chrono::steady_clock::now(); while (ms(t) < 400) { game.draws(); if (ring::on) present(); else std::this_thread::sleep_for(std::chrono::milliseconds(1)); }
        quit.join(); check(!ring::on, "still on after close");
    }
    if (scenario != "close" && started && threaded) { drain(); check(ring::close(5000), "not closed"); }
    else if (started) check(ring::close(5000), "not closed");
    if (started) check(!host.open && host.closes == host.inits, "the renderer is still open");
    if (scenario == "stream") check(host.frames == 200 && host.pictures == 4 && host.next[0] == game.number && host.syncs > 4, "frames, pictures or records are missing");
    printf("%s render_thread=%d seed %u: %u frames, %u + %u records, %u pictures, %u renderers, stream %016llx, %s\n", scenario.c_str(), threaded, seed, host.frames, host.next[0], host.next[1], host.pictures, host.inits,
           (unsigned long long)host.stream, faults ? "FAULTS" : "ok");
    return faults ? 1 : 0;
}
