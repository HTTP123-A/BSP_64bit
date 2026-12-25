// ring.cpp - producer side of the records. Mode 1: same names, events and order as r4shadow.cpp of the 32-bit DLL, so today's bsp_r4host.exe reads the ring unchanged.
// Mode 2: the renderer runs in this process, on its own thread (render_thread=1, what both players write into d3d9.ini: boot/launcher.cpp, tools/linux_pkg/bsp.sh): records are collected in plain memory
// and handed over at the end of a frame (or when 8 MB are waiting). The game goes on with the next frame meanwhile, render_lead=1 frames ahead at most.
// render_thread=0 (the default without that line: tests with their own ini): the thread that owns the window calls the renderer and waits for it.
#include "frame_audit.h"
#include "../clean/jobs.h"
#include "../clean/perf_threads.h"
#include "screen_pass.h"
#include "ring.h"
#include "player_root.h"
#include "../runtime/quit.h"
#include "../runtime/async_log.h"
#include "../runtime/frame_owner.h"   // whose time a frame was: the "hitch:" line of the renderer
#include "../renderer/src/host_dx11/weather_fx_packet.h"   // V4 rain / lightning: OP_WEATHER_FX
#include "../renderer/src/host_dx11/msaa_use.h"
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <string>
#include <deque>
#include <mutex>
#include <thread>
#include <vector>
namespace x32 { const std::string& home(); }   // runtime/home.cpp: the exe's folder or G64_HOME
namespace x32::gfx { int cfg(const char* key, int def); int cfg_in(const char* section, const char* key, int def); std::string cfg_text(const char* key); struct Lock { Lock(); ~Lock(); }; }   // Lock: facade.h, one lock for every facade call
// G6.3: the renderer linked into boot.exe (renderer/bsp_r4static.lib, r4dll.cpp with R4_STATIC). Where it is not linked (replay.exe) the names fall back to
// r4x_absent_*, so start_lib sees that and takes the DLL as before.
#ifdef _WIN32
extern "C" { int r4_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned); size_t r4_submit(const void*, size_t); void r4_pump(); int r4_close(); unsigned r4_lost(); void r4_sync(unsigned); int r4_savepng(const char*); volatile unsigned* r4_hostcaps(); int r4_reset(); void r4_ui(const void*, size_t);
    int r4x_absent_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned) { return 0; } size_t r4x_absent_submit(const void*, size_t) { return 0; } void r4x_absent_pump() {} int r4x_absent_close() { return 0; } unsigned r4x_absent_lost() { return 0; }
    void r4x_absent_sync(unsigned) {} int r4x_absent_savepng(const char*) { return 0; } volatile unsigned* r4x_absent_hostcaps() { return nullptr; } int r4x_absent_reset() { return 1; } void r4x_absent_ui(const void*, size_t) {} }
#pragma comment(linker, "/alternatename:r4_init=r4x_absent_init")
#pragma comment(linker, "/alternatename:r4_submit=r4x_absent_submit")
#pragma comment(linker, "/alternatename:r4_pump=r4x_absent_pump")
#pragma comment(linker, "/alternatename:r4_close=r4x_absent_close")
#pragma comment(linker, "/alternatename:r4_lost=r4x_absent_lost")
#pragma comment(linker, "/alternatename:r4_sync=r4x_absent_sync")
#pragma comment(linker, "/alternatename:r4_savepng=r4x_absent_savepng")
#pragma comment(linker, "/alternatename:r4_hostcaps=r4x_absent_hostcaps")
#pragma comment(linker, "/alternatename:r4_reset=r4x_absent_reset")
#pragma comment(linker, "/alternatename:r4_ui=r4x_absent_ui")
#else
// Linux (L4): the renderer is linked into the program (renderer/linux r4 lib) or absent; weak names, so a program without it still links and runs without picture
extern "C" { __attribute__((weak)) int r4_init(void*, const wchar_t*, const wchar_t*, const char*, int, unsigned); __attribute__((weak)) size_t r4_submit(const void*, size_t); __attribute__((weak)) void r4_pump(); __attribute__((weak)) int r4_close();
    __attribute__((weak)) unsigned r4_lost(); __attribute__((weak)) void r4_sync(unsigned); __attribute__((weak)) int r4_savepng(const char*); __attribute__((weak)) volatile unsigned* r4_hostcaps(); __attribute__((weak)) int r4_reset(); __attribute__((weak)) void r4_ui(const void*, size_t); }
#endif
namespace x32::ring {
#ifdef _WIN32
static const char* const kSep = "\\";
#else
static const char* const kSep = "/";
#endif
// files we write go beside the exe, never to the current folder: the game sets that to the owner's game folder
std::string out_path(const std::string& name) { if ((name.size() > 1 && name[1] == ':') || (!name.empty() && name[0] == '/')) return name; return x32::home() + name; }   // C:\... or (Linux) /...: already absolute   // runtime/home.cpp
using namespace r4; using gfx::cfg; using gfx::cfg_in; using gfx::cfg_text;
std::atomic<bool> on; bool drop; static int g_mode; static u32 g_id = kFirstId, g_max = 4u << 20, g_frame, g_draws; static FILE* g_trace;
static u32 g_size, g_mask, g_w, g_pub, g_lead; static R4Header* H; static u8* g_data; static HANDLE g_evData, g_evSpace, g_host;                         // mode 1
static u8* g_buf; static size_t g_cap, g_len; static DWORD g_owner; static size_t (*r4_submit)(const void*, size_t); static void (*r4_pump)(); static int (*r4_close)(); static u32 (*r4_lost)(); static void (*r4_sync)(u32); static int (*r4_savepng)(const char*); static void (*volatile r4_ui)(const void*, size_t);           // mode 2
Bound bound{{}, {}, {}, {1, 1}}; Hooks hooks; static u32 g_noCaps; static volatile u32* g_caps = &g_noCaps;
u32 frame() { return g_frame; } volatile u32* host_caps() { return g_caps; }
u32 host_word(u32 index) { return g_caps != &g_noCaps && index < 64 ? g_caps[(int)index - 37] : 0; }   // g_caps = &reserved[37] (r7s::kHostCapsIndex)
void destroyed(u32 id) { if (hooks.retired) hooks.retired(id); put(OP_DESTROY, {id}); }
u32 new_id() { return g_id++; }
static void stop(const char* why, u32 frame) { if (!on.exchange(false)) return; if (H) H->producerState = 2; glog("ring: stopped (%s) after %u frames, no picture from now on", why, frame); }
static void stop(const char* why) { stop(why, g_frame); }       // the recording side
// ---- time: every time_frames frames one line: frames a second, ms a frame in the renderer (mode 2) or waiting for it (mode 1)
static double now() { static LARGE_INTEGER f; if (!f.QuadPart) QueryPerformanceFrequency(&f); LARGE_INTEGER t; QueryPerformanceCounter(&t); return double(t.QuadPart) * 1000 / f.QuadPart; }
static double g_inside, g_bytes;                                   // the recording side
static double g_waiting, g_busy, g_present;                        // under g_queueLock
static std::mutex g_queueLock;
float mission_clock();
struct Inside { double t = now(); ~Inside() { g_inside += now() - t; } };
static void times(u32 draws) {
    static const u32 every = (u32)cfg("time_frames", 600); static double last = now(), prev = last, worst; static u32 n; static unsigned long long d; const double t = now(); worst = std::max(worst, t - prev); prev = t; d += draws; if (!every || ++n < every) return;
    double waiting, busy, present; { std::lock_guard l(g_queueLock); waiting = g_waiting; busy = g_busy; present = g_present; g_waiting = g_busy = g_present = 0; }
    glog("ring: frame %u: %.1f frames a second, %.2f ms a frame, slowest %.1f, %.2f ms of it in the renderer, %.2f waiting for its thread (%.2f busy), %.2f of the renderer's time is Present, %llu draws and %.0f KB a frame, mission clock %.1f", g_frame, n * 1000 / (t - last), (t - last) / n, worst, g_inside / n, waiting / n, busy / n, present / n, d / n, g_bytes / n / 1024, mission_clock()); last = t; n = 0; d = 0; worst = g_inside = g_bytes = 0;
}
// ---- mode 2
// Rules with render_thread=1. "Recording side" = whoever holds gfx::Lock (every put / begin / upload / frame_end is made under it); "renderer" = the thread that start_lib starts.
//  g_buf, g_cap, g_len, g_id, g_frame, hooks, bound ... : recording side only. The renderer gets the frame's number inside its batch.
//  a Batch's bytes: written by the recording side until hand_over() puts it into g_queue under g_queueLock; from then on the renderer's alone; it comes back through g_free
//    under the same lock after r4_submit has returned (the renderer keeps no pointer into a batch). At most 4 empty ones are kept, the rest is freed.
//  g_queue, g_free, g_waitingBytes, g_framesQueued, g_framesDone, g_batchesDone, g_waiting, g_busy, g_present: under g_queueLock. g_doneCv is woken after every batch: all who wait look again.
//  on, g_gone, g_closing, g_worker, g_sync: atomic words. on goes to false from any thread (lost device, close); only start / restart set it.
//  r4_submit, r4_pump, r4_lost, r4_savepng, r4_sync, r4_close, r4_init: called on the renderer's thread only. The game's thread asks through the queue (png) or a word (g_sync).
//    Two exceptions, both made for any thread: r4_ui copies its list under its own lock, r4_hostcaps gives the address of words that only the renderer changes.
//  the r4_ pointers, g_mode, the events: set before the thread starts, or after it has ended (restart waits for g_evClosed); constant in between.
struct Batch { u8* p = nullptr; size_t len = 0, cap = 0; bool end = false; u32 frame = 0; std::string png; };   // png: after these records the back buffer goes into this file
static std::atomic<bool> g_worker, g_closing; static std::atomic<int> g_running; static HANDLE g_evClosed, g_evWork, g_evDone; static std::deque<Batch> g_queue; static std::vector<Batch> g_free;
static std::condition_variable g_doneCv; static u32 g_framesQueued, g_framesDone; static LONG g_batchesDone; static size_t g_waitingBytes; static std::atomic<u32> g_sync{~0u};   // g_sync: the sync word the renderer takes next, ~0 = none
static const size_t kEnd = AlignUp((u32)sizeof(Rec) + 8);        // OP_FRAME_END, the last record of a frame: run alone, its time is the last pass on the picture, Present and waiting for the graphics card
static double run(const u8* p, size_t len, bool end) {            // -> ms of the last record
    const whose::InRenderer in; if (end && len >= kEnd) whose::g.shown = *(const u32*)(p + len - kEnd + sizeof(Rec));   // the frame whose record belongs to this picture
    double present = 0; const size_t a = end && len > kEnd ? len - kEnd : len; size_t n = r4_submit(p, a); if (n == a && a < len) { const double t = now(); n += r4_submit(p + a, kEnd); present = now() - t; } if (n != len) glog("ring: the renderer took %zu of %zu bytes", n, len); return present;
}
static void set_sync(u32 word) { if (!r4_sync) return; if (g_worker) g_sync = word; else r4_sync(word); }
static bool thread_gone() { return g_worker && g_evClosed && WaitForSingleObject(g_evClosed, 0) == WAIT_OBJECT_0; }
// waits until done() (called under g_queueLock) or the picture is off. The renderer's window is a child of the game's on Windows: it sends messages to this thread meanwhile, so there the wait is for the event
// and lets them through, 5 ms at most (two threads may wait for the one event). Linux has no such messages: every batch wakes every waiter, the 100 ms are for a thread that has ended.
template <class Done> static void wait_renderer(Done done) {
    const whose::Wait in(whose::Renderer, 0);
    const double t = now(); double said = t; std::unique_lock l(g_queueLock); LONG seen = g_batchesDone;
    while (on && !done()) {
        const LONG had = g_batchesDone;
#ifdef _WIN32
        l.unlock(); MsgWaitForMultipleObjectsEx(1, &g_evDone, 5, QS_SENDMESSAGE, 0); MSG m; PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | (QS_SENDMESSAGE << 16));
#else
        g_doneCv.wait_for(l, std::chrono::milliseconds(100), [&] { return g_batchesDone != had || !on; }); l.unlock();
#endif
        if (thread_gone()) { stop("the renderer thread has ended"); return; }   // never wait for a thread that is gone
        l.lock(); if (seen != g_batchesDone) { seen = g_batchesDone; said = now(); }
        else if (now() - said > 5000) { said = now(); const u32 f = g_framesDone; l.unlock(); glog("ring: thread %u waits %.0f s for the renderer, which has finished no batch for 5 s (%u frames done)", (u32)GetCurrentThreadId(), (now() - t) / 1000, f); l.lock(); }
    }
    g_waiting += now() - t;
}
static void hand_over(bool end, std::string png = {}) {
    { std::lock_guard l(g_queueLock); g_waitingBytes += g_len; g_framesQueued += end; g_queue.push_back({g_buf, g_len, g_cap, end, g_frame, std::move(png)}); Batch b; if (!g_free.empty()) { b = g_free.back(); g_free.pop_back(); } g_buf = b.p; g_cap = b.cap; g_len = 0; }
    SetEvent(g_evWork);
}
// a driver reset or a pulled card: everything in the renderer is lost. The game is told by Present and calls Reset, which calls restart(). lose_frame=N (test): as if it happened at frame N
static std::atomic<bool> g_gone; bool gone() { return g_gone; }
static bool lost(u32 frame) {
    if (g_gone) return true; static u32 test = (u32)cfg("lose_frame", 0); u32 r = r4_lost ? r4_lost() : 0; if (!r && test && frame >= test) { test = 0; r = 1; }
    if (r) { glog("ring: the graphics device is gone, reason %08X", r); stop("device lost", frame); g_gone = true; } return g_gone;
}
static void render_loop() {
    while (!g_closing && !g_gone) {
        Batch b; bool have; { std::lock_guard l(g_queueLock); if ((have = !g_queue.empty())) { b = std::move(g_queue.front()); g_queue.pop_front(); } }
        if (!have) { MsgWaitForMultipleObjectsEx(1, &g_evWork, 50, QS_ALLINPUT, MWMO_INPUTAVAILABLE); r4_pump(); continue; }
        if (const u32 word = g_sync.exchange(~0u); word != ~0u) r4_sync(word);
        const double t = now(); double present = 0; if (!lost(b.frame) && b.len) present = run(b.p, b.len, b.end);
        if (!b.png.empty()) glog("ring: %s: %s", b.png.c_str(), r4_savepng(b.png.c_str()) ? "saved" : "NOT saved");
        r4_pump(); bool keep; { std::lock_guard l(g_queueLock); g_busy += now() - t; g_present += present; g_waitingBytes -= b.len; if ((keep = b.p && g_free.size() < 4)) g_free.push_back({b.p, 0, b.cap}); g_framesDone += b.end; ++g_batchesDone; }
        g_doneCv.notify_all(); SetEvent(g_evDone); if (!keep) free(b.p);   // loading makes many: they are not kept
    }
}
static void submit(bool end = false) {                             // hands the records over; without a renderer thread: runs them
    if (!g_len) return; g_bytes += g_len; if (g_worker) return hand_over(end); const whose::Scope mine(whose::Renderer); Inside in; ++g_running; if (on) { const double present = run(g_buf, g_len, end); std::lock_guard l(g_queueLock); g_present += present; } --g_running; g_len = 0;
}
// loading: the game may record faster than the renderer works. More than 128 MB waiting: the recording thread waits, 2 s at most, then goes on (it holds the lock of the facade; the game's thread may want it)
static size_t g_full = 128u << 20;
static void throttle() {                                           // no window messages here: we are in the middle of a call of the game
    const whose::Wait in(whose::Renderer, 0); std::unique_lock l(g_queueLock); g_doneCv.wait_for(l, std::chrono::seconds(2), [] { return !on || g_gone || g_waitingBytes <= g_full; });
}
static u8* lib_room(u32 need) {
    if (g_len > (8u << 20) && (g_worker || GetCurrentThreadId() == g_owner)) { submit(); if (g_worker) throttle(); }
    if (g_len + need > g_cap) { const size_t c = std::max(g_cap * 2, g_len + need); u8* p = (u8*)realloc(g_buf, c); if (!p) { stop("no memory for records"); return nullptr; } g_buf = p; g_cap = c; }
    u8* p = g_buf + g_len; g_len += need; return p;
}
// ---- mode 1
static void publish() { if (g_pub == g_w) return; MemoryBarrier(); H->writePos = g_w; g_pub = g_w; SetEvent(g_evData); }
static bool alive() { return WaitForSingleObject(g_host, 0) == WAIT_TIMEOUT; }
static bool room(u32 need) {
    const ULONGLONG t = GetTickCount64();
    while (g_size - (g_w - H->readPos) < need) {
        publish(); WaitForSingleObject(g_evSpace, 20); if (!alive()) { stop("the renderer is gone"); return false; } if (GetTickCount64() - t > 5000) { stop("the renderer read nothing for 5 s"); return false; }
    }
    return true;
}
static u8* ring_room(u32 need, bool state) {                                   // only finished records are published: everything before this one is complete
    if (g_w - g_pub > (1u << 18)) publish(); if (need > g_size / 4) { glog("ring: a record of %u bytes is too large", need); return nullptr; }
    u32 at = g_w & g_mask; if (g_size - at < need) { const u32 tail = g_size - at; if (!room(tail)) return nullptr; *(Rec*)(g_data + at) = {OP_WRAP, 0, tail}; g_w += tail; at = 0; }
    // Reserve only bytes already free, up to the end of the ring.
    static u32 available;
    if (!state) available = 0;
    if (available < need) {
        u32 freeBytes = g_size - (g_w - H->readPos);
        if (freeBytes < need) {
            if (!room(need)) return nullptr;
            freeBytes = g_size - (g_w - H->readPos);
        }
        available = state ? std::min(g_size - at, freeBytes) : need;
    }
    available -= need;
    g_w += need;
    return g_data + at;
}
// ops_file=name (d3d9.ini, L20.1 ring parity): which packet OPs the game sent while the mission clock ran from 0 to ops_until (default 60 s),
// written once beside the exe as "op 0x1B2 N" lines (count of records). Windows and Linux run this same file: linux/ring_ops_check.py compares the sets.
static volatile bool g_opsOn; static u32 g_opsSeen[1024];
static void ops_watch() {
    static const std::string f = cfg_text("ops_file"); static int state; if (f.empty() || state == 2) return; const float c = mission_clock();
    if (!state && c >= 0) { state = 1; g_opsOn = true; glog("ring: ops_file: counting packet OPs from mission clock %.1f", c); }
    else if (state == 1 && (c < 0 || c >= (float)cfg("ops_until", 60))) {
        state = 2; g_opsOn = false; if (FILE* o = _fsopen(out_path(f).c_str(), "w", 0x20)) {
            u32 kinds = 0; for (u32 i = 0; i < 1024; ++i) if (g_opsSeen[i]) { fprintf(o, "op 0x%03X %u\n", i, g_opsSeen[i]); ++kinds; }
            fprintf(o, "ops end clock %.1f frame %u kinds %u\n", c, g_frame, kinds); fclose(o); glog("ring: ops_file: %u kinds of OP written to %s", kinds, out_path(f).c_str()); }
    }
}
static Rec* g_last;                                                // trace=file: a record is written when the next one begins (then it is complete)
static void trace() { if (g_last) fwrite(g_last, 1, g_last->size, g_trace); g_last = nullptr; }
u8* begin(u16 op, u32 bytes, u16 flags) {
    if (hooks.pending && *hooks.pending) hooks.record();
    if (!on) return nullptr; if (g_opsOn) ++g_opsSeen[op & 1023]; if (g_trace) trace(); const u32 need = AlignUp((u32)sizeof(Rec) + bytes); Rec* r = (Rec*)(g_mode == 2 ? lib_room(need) : ring_room(need, (op >= OP_SET_RS && op <= OP_SCISSOR) || (op >= OP_SET_VSC && op <= OP_SET_INDICES))); if (!r) return nullptr;
    *r = {op, flags, need}; if (need > 8 + bytes) memset((u8*)r + need - 8, 0, 8); if (g_trace) g_last = r; return (u8*)(r + 1);
}
void upload_tex(u32 res, u32 face, u32 level, u32 slice, u32 l, u32 t, u32 r, u32 b, u32 block, u32 bpb, const u8* src, u32 pitch) {
    if (!on || r <= l || b <= t) return; const u32 row = (r - l + block - 1) / block * bpb, rows = (b - t + block - 1) / block, per = std::max(1u, g_max / row);
    for (u32 first = 0; first < rows; first += per) {
        const u32 n = std::min(per, rows - first); auto* u = rec<UploadTexRec>(OP_UPLOAD_TEX, n * row); if (!u) return; *u = {res, face, level, slice, l, t, r, b, row, first, n, 0}; u8* d = (u8*)(u + 1);
        for (u32 i = 0; i < n; ++i) memcpy(d + (size_t)i * row, src + (size_t)(first + i) * pitch, row);
    }
}
void upload_buf(u32 id, u32 off, const u8* src, u32 n) {
    for (u32 k = 0; on && k < n;) { const u32 m = std::min(n - k, g_max); auto* u = rec<UploadBufRec>(OP_UPLOAD_BUF, m); if (!u) return; *u = {id, off + k, m, 0}; memcpy(u + 1, src + k, m); k += m; }
}
// fpscap 22/12: sync word = low byte DXGI interval, 0x100 adaptive (video_plan.h). sync_hook (d3d9/video_pace.cpp, boot.exe only) answers ~0u when
// d3d9.ini has no [video]: then [d3d9] sync, else the game's own PresentationInterval, as before. replay.exe links no hook.
u32 (*sync_hook)(u32 window, u32 game_interval) = nullptr;
static u32 g_gameInterval = 1, g_syncWindow;
static u32 sync_word(u32 window, u32 interval) { if (sync_hook) { const u32 w = sync_hook(window, interval); if (w != ~0u) return w; } const int s = cfg("sync", -1); return s >= 0 ? (u32)s : interval; }
void (*game_vsync_hook)(u32 game_interval) = nullptr;
void reset_info(u32 window, u32 interval) { if (!on) return; static int seen = -1; if (seen >= 0 && (int)interval != seen && game_vsync_hook) game_vsync_hook(interval); seen = (int)interval; g_gameInterval = interval; g_syncWindow = window; const u32 n = sync_word(window, interval); if (g_mode == 2) set_sync(n); if (H) { H->gameWindow = window; H->syncInterval = n; } }
void resync() { if (!on) return; const u32 n = sync_word(g_syncWindow, g_gameInterval); if (g_mode == 2) set_sync(n); if (H) H->syncInterval = n; }
// game time of the running mission in seconds (state 0Dh of the game object, as boot/autostart.cpp reads it), -1 = none
static bool game_here() {
#ifdef _WIN32
    static const bool game = [] { MEMORY_BASIC_INFORMATION m{}; return VirtualQuery((void*)0xE188A8, &m, sizeof m) && m.State == MEM_COMMIT && !(m.Protect & (PAGE_NOACCESS | PAGE_GUARD)); }();
#else
    static const bool game = d3d9p_mapped((void*)0xE188A8) && d3d9p_mapped((void*)0x1090AB0);
#endif
    return game;                                                   // renderer/replay: no game in this process
}
float mission_clock() {
    if (!game_here()) return -1;
    static float first = -1; const u32 g = m32(0xE188A8), p = m32(0x1090AB0); if (g < 0x10000 || p < 0x10000 || m32(g + 0x5D4) != 0x0D) { first = -1; return -1; } const float t = *gp<float>(p + 4); if (first < 0) first = t; return t - first;
}
// for the "hitch:" line. The state of the game object: 10 and 11 load a mission (scene/h4dfb70_01.cpp beginLoadingScreen), 12 ends the loading, 13 plays; below: menus
static whose::Phase frame_phase() {
    if (!game_here()) return whose::Menu; const u32 g = m32(0xE188A8), state = g < 0x10000 ? 0 : m32(g + 0x5D4);
    return state == 0x0D ? whose::Play : state >= 0x0A && state <= 0x0C ? whose::Loading : whose::Menu;
}
static void shots() {                                              // shots=300,600 and shot_dir=<folder>: these frames as PNG (renderer=2), taken from the finished back buffer, window or not
    static const std::string list = "," + cfg_text("shots") + ",", dir = out_path(cfg_text("shot_dir")); static const u32 each = (u32)cfg("shot_every", 0);
    static const float every = (float)cfg("shot_clock", 0); static float next = 0; static const float bfrom = (float)cfg("burst_clock", -1), bsecs = (float)cfg("burst_secs", 15); static const u32 bevery = (u32)std::max(1, cfg("burst_every", 6)); const float t = every > 0 || bfrom >= 0 ? mission_clock() : -1; bool due = every > 0 && t >= next && t >= 0; if (due) next = t + every; else if (t < 0) next = 0;   // shot_clock=5: every 5 s of game time in a mission
    if (bfrom >= 0 && t >= bfrom && t < bfrom + bsecs && g_frame % bevery == 0) due = true;   // burst_clock=60 burst_secs=15 burst_every=6: a short film (every 6th frame, ~10 a second) around an event the test script puts at that mission second; tools/win4060/flights/burst.py makes sheet + gif and deletes the raw
    if (!due && !(each && g_frame && g_frame % each == 0) && (list.size() < 3 || list.find("," + std::to_string(g_frame) + ",") == std::string::npos) || g_mode != 2 || !r4_savepng || GetCurrentThreadId() != g_owner) return;
    if (g_trace) trace(); const std::string f = dir + kSep + "frame_" + std::to_string(g_frame) + (due ? "_clock" + std::to_string((int)(t * 10)) : "") + ".png"; if (g_worker) { g_bytes += g_len; hand_over(false, f); return; }   // on the renderer's thread: the game does not wait
    submit(); glog("ring: %s: %s", f.c_str(), r4_savepng(f.c_str()) ? "saved" : "NOT saved");
}
// for measurements: record=<file> record_clock=20 record_frames=300: the renderer writes so many frames from this second of the mission on (renderer/replay plays them); gpu_file=<csv> gpu_clock=15: GPU time per pass from then on
static void note(const std::string& t) { gfx::Lock l; if (u8* p = begin(OP_NOTE, (u32)t.size() + 1)) memcpy(p, t.c_str(), t.size() + 1); }
bool screenshot() { if (!on) return false; note("shot"); return true; }   // the screenshot key (own/menu/screenshot_key.cpp): the renderer saves the next finished frame, no overlay (renderer bsp_r4host.cpp, namespace shot)
static void auditView(unsigned view,float fog) {
    note("view "+std::to_string(view)+" "+std::to_string(fog));
}
// replay.exe (renderer/build.py) links ring.cpp without the facade and the jobs pool: these stand in there, [perf] stays 0. boot.exe has the real ones.
// (mt2 4b79d2305, taken alone into B20.8: the renderer step failed with LNK2019 on cfg_in / jobs::helpers / jobs::start)
extern "C" int ring_no_cfg_in(const char*, const char*, int def) { return def; }
extern "C" int ring_no_helpers() { return 0; }
extern "C" void ring_no_start(int) {}
extern "C" void* ring_no_lock(void* self) { return self; }
extern "C" void ring_no_unlock(void*) {}
#pragma comment(linker, "/alternatename:??0Lock@gfx@x32@@QEAA@XZ=ring_no_lock")
#pragma comment(linker, "/alternatename:??1Lock@gfx@x32@@QEAA@XZ=ring_no_unlock")
#pragma comment(linker, "/alternatename:?cfg_in@gfx@x32@@YAHPEBD0H@Z=ring_no_cfg_in")
#pragma comment(linker, "/alternatename:?helpers@jobs@@YAHXZ=ring_no_helpers")
#pragma comment(linker, "/alternatename:?start@jobs@@YAXH@Z=ring_no_start")
// [perf] threads=1 (0 = as before): helpers wake each other (frame pool and jobs pool) and big sprite buffers are bounded on the jobs helpers.
// The jobs pool starts here when nobody started it (short_many): cores - 2 helpers, at most 7. Once, before any battle.
static void perfStart() {
    static bool done; if (done) return; done = true;
#ifdef _WIN32
    SYSTEM_INFO si; GetSystemInfo(&si); const int cores = static_cast<int>(si.dwNumberOfProcessors);
#else
    const int cores = static_cast<int>(std::thread::hardware_concurrency());
#endif
    // [perf] particle_jobs (not given = -1 = as before; 0 = old loop + cost line; 1 = big sprite stores in phases on the jobs helpers): own/effects/sprite_jobs.h
    const int particles = cfg_in("perf", "particle_jobs", -1);
    if (particles >= 0) {
        if (particles > 0 && !jobs::helpers()) jobs::start(std::clamp(cores - 2, 1, 7));
        perf::particleJobs.store(particles);
        glog("perf: particle_jobs=%d, %d jobs helpers", particles, jobs::helpers());
    }
    const int threads = cfg_in("perf", "threads", 0); if (threads <= 0) return;
    if (!jobs::helpers()) jobs::start(std::clamp(cores - 2, 1, 7));
    perf::threads.store(threads);
    glog("perf: threads=%d, %d cores, %d jobs helpers, chained waking on", threads, cores, jobs::helpers());
    perf::contacts.store(cfg_in("perf", "contacts", 0)); if (perf::contacts.load()) glog("perf: contacts=1: physics contact tests on the jobs helpers");   // own/physics/contact_jobs.h
}
static uint32_t repeatedSections;                                  // its bit in async_log.h; open until the program ends
static void auditStart() {
    screenpass::mark = [](bool begin) { note(begin ? "screen begin" : "screen end"); };
    if (!on) return;
    char path[MAX_PATH]{};
    const auto length=GetEnvironmentVariableA("G64_D3D9_INI",path,MAX_PATH);
    const std::string ini=length && length<MAX_PATH ? path : player_root("boot.ini");
    if (!GetPrivateProfileIntA("diag","frame_audit",0,ini.c_str())) return;
    if (!repeatedSections) {
        FILE* file=nullptr;
        fopen_s(&file,player_root("logs/frame_repeats.csv").c_str(),"wb");
        repeatedSections=alog::add_file(file,"frame_repeats.csv",alog::Lf);
        if (repeatedSections) alog::print(repeatedSections,"frame,view,mesh,material,section,count");
        else glog("frame audit: cannot open frame_repeats.csv");
    }
    frameaudit::mark=auditView;
    frameaudit::enabled=true;
    note("audit "+player_root("logs/frame"));
}
static void auditFrame() {
    using namespace frameaudit;
    auto& data=scene();
    Sample sample;
    for (int i=0;i<4;++i) sample.cpu[i]=elapsed[i].exchange(0)*1e-6;
    for (int i=0;i<Views;++i) sample.rows[i]=data.rows[i];
    sample.costs=static_cast<unsigned>(data.meshes.size());
    if (auto* p=begin(OP_NOTE,sizeof sample+sample.costs*sizeof(MeshCost))) {
        memcpy(p,&sample,sizeof sample);
        p+=sizeof sample;
        for (auto& [id,cost]:data.meshes) {
            MeshCost item{id,cost.count,cost.tris};
            memcpy(p,&item,sizeof item);
            p+=sizeof item;
        }
    }
    if (repeatedSections) {
        for (const auto& [key,count]:data.groups) if (count>1) {
            const auto& [view,mesh,material,section]=key;
            alog::print(repeatedSections,"%u,%s,%llu,%llu,%llu,%u",g_frame,names[view],mesh,material,section,count);
        }
    }
    data={};
}
static void measure() {
    static const std::string rec = cfg_text("record"), gpu = cfg_text("gpu_file"); static int state, g; if (rec.empty() && gpu.empty() || g_mode != 2) return; const float c = mission_clock();
    if (!rec.empty()) { if (!state && c >= cfg("record_clock", 20)) { state = 1; note("trace start"); glog("ring: recording from clock %.1f", c); } }
    if (!gpu.empty() && !g && c >= cfg("gpu_clock", 15)) { g = 1; note("gpuprof " + out_path(gpu)); } else if (g == 1 && c >= cfg("gpu_until", 100000)) { g = 2; note("gpuprof end"); }
}
// probe=x,y@clock|x,y@clock (d3d9.ini; flight tool --probe "x,y@654"): at that mission clock (seconds) the renderer dumps the next frame (every target as PNG, one log line per draw with shaders, blend, sRGB write, textures)
// and logs, after every draw that changes it, each probe pixel of that clock (FP16 / FP32 targets as floats) with the draw that wrote it. Triggered here, never by a key.
static void probes() {
    static const std::string spec = cfg_text("probe"); if (spec.empty() || g_mode != 2) return;
    struct P { int x, y; float clock; bool done; }; static std::vector<P> v; static bool parsed;
    if (!parsed) { parsed = true; size_t at = 0; while (at < spec.size()) { size_t e = spec.find('|', at); if (e == std::string::npos) e = spec.size(); P q{}; if (sscanf_s(spec.substr(at, e - at).c_str(), "%d,%d@%f", &q.x, &q.y, &q.clock) == 3) v.push_back(q); at = e + 1; } glog("ring: probe: %zu pixel(s) asked", v.size()); }
    const float c = mission_clock(); if (c < 0) return;
    for (auto& a : v) { if (a.done || c < a.clock) continue; std::string list = "probe"; for (auto& b : v) if (!b.done && b.clock == a.clock) { list += " " + std::to_string(b.x) + "," + std::to_string(b.y); b.done = true; }
        note(list); glog("ring: probe at clock %.1f: %s, frame dump asked (frame %u)", c, list.c_str(), g_frame); return; }
}
// V4 (22/12): the weather of this frame for the renderer's sea and sky (weather_fx_packet.h), only to a renderer that asks (kHostCapWeatherFx).
// Rain: game float [F87470] (0..1) in a mission, 0 below the streak threshold, x how heavy the scene's rain is (g_sceneRain). Flash: weatherfx::g_flash (clean/own/effects/lightning.cpp); a storm whose
// stepStorm has not run for 30 frames (effect gone, mission left) gives 0. 48 bytes a frame.
static void weather_fx() {
    using namespace weatherfx;
    if (!(*g_caps & kHostCapWeatherFx)) return;
    static u32 seenSteps, sameFrames;
    const Flash f = g_flash;
    sameFrames = f.steps == seenSteps ? sameFrames + 1 : 0; seenSteps = f.steps;
    const bool mission = mission_clock() >= 0;
    Packet p{}; p.version = 1;
    if (mission) { const float r = *gp<float>(kGameRain); p.rain = r == r && r >= kRainShown ? std::min(r, 1.0f) * g_sceneRain : 0.0f; p.waveHeight = *gp<float>(kGameWaveHeight); }
    p.flash = mission && sameFrames < 30 ? flashLevel(f.peak, f.age) : 0.0f;
    if (p.flash > 0.0f) { p.dirX = f.dirX; p.dirY = f.dirY; p.dirZ = f.dirZ; p.distance = f.distance; }
    p.age = f.age; p.flashes = f.count;
    if (u8* q = begin(OP_WEATHER_FX, sizeof p)) memcpy(q, &p, sizeof p);
}
void frame_end(u32 draws) {
    if (hooks.end) hooks.end(); if (!on) return; measure(); probes(); ops_watch(); times(draws); shots();
    weather_fx();
    if (frameaudit::enabled) auditFrame();
    put(OP_FRAME_END, {g_frame, drop ? 1u : 0u}); whose::frame_done(g_frame, frame_phase()); ++g_frame;   // the record before the hand-over: frame_owner.h says why
    g_draws = draws; if (g_trace) trace();
    if (g_mode == 2) {                                             // a Present from another thread leaves the records for the next one of the owner
        const size_t kb = g_len >> 10; if (g_worker || GetCurrentThreadId() == g_owner) submit(true); else { static int n; if (!n++) glog("ring: Present comes from thread %lu, not from the owner of the window", GetCurrentThreadId()); }
        if (g_frame % 1800 == 1) glog("ring: frame %u, %u draws, %zu KB of records", g_frame, draws, kb); return;
    }
    H->framesProduced = g_frame; if (drop) H->framesDropped = H->framesDropped + 1; publish(); const u32 used = g_w - H->readPos; drop = used > g_size / 2;
    if (g_frame % 1800 == 1) glog("ring: frame %u, %u draws, %u KB waiting, dropped %u, read %u, shown %u", g_frame, draws, used >> 10, H->framesDropped, H->framesConsumed, H->framesPresented); if (!alive()) stop("the renderer is gone");
}
// render_ab=150: so many frames without and with the renderer beside the game, in turn; a line per pair with the middle frame time of both blocks
static u32 turns(u32 ahead) {
    static const u32 each = (u32)cfg("render_ab", 0); if (!each) return ahead; static double last = now(), old, sumOld, sumNew; static std::vector<double> v; static u32 pairs; const double t = now(); const u32 at = g_frame % each, block = g_frame / each;
    if (at > 10) v.push_back(t - last); last = t;
    if (at == each - 1) {
        std::sort(v.begin(), v.end()); const double m = v[v.size() / 2]; v.clear(); if (!(block & 1)) old = mission_clock() >= 0 ? m : 0;
        else if (old > 0 && mission_clock() >= 0) { ++pairs; sumOld += old; sumNew += m; glog("ring A/B: pair %u: game waits for the renderer %.2f ms a frame, renderer beside it %.2f | mean %.2f -> %.2f", pairs, old, m, sumOld / pairs, sumNew / pairs); }
    }
    return block & 1 ? ahead : 0;
}
void pace() {                                                      // mode 2 waits inside the renderer's own Present (vsync)
    struct After { ~After() { if (hooks.start) hooks.start(); } } after; if (g_worker) { static const u32 ahead = (u32)std::clamp(cfg("render_lead", 1), 0, 2); const u32 lead = turns(ahead); u32 f; { std::lock_guard l(g_queueLock); f = g_framesQueued; } wait_renderer([&] { return (s32)(f - g_framesDone) <= (s32)lead; }); return; } const whose::Scope mine(whose::Renderer); Inside in; if (g_mode == 2) { ++g_running; if (on && GetCurrentThreadId() == g_owner) { r4_pump(); lost(g_frame); } --g_running; return; }
    const ULONGLONG t = GetTickCount64(); while (on && g_frame - H->framesConsumed > g_lead && GetTickCount64() - t < 100) WaitForSingleObject(g_evSpace, 2);
}
// ---- start
// the window the renderer presents into. Windows: the guest's HWND is the real one. Linux: the window side (L5, user32 on SDL2) gives the SDL_Window* of a
// guest HWND through window_of; without it, or for 0, the renderer runs off screen (no swap chain)
#ifdef _WIN32
static void* host_window(u32 w) { return (void*)(intptr_t)(s32)w; }
#else
void* (*window_of)(u32 guest_hwnd);
static void* host_window(u32 w) { return w && window_of && !cfg("offscreen", 0) ? window_of(w) : nullptr; }   // offscreen=1 (d3d9.ini): no swap chain even with a window (M2 picture checks, hidden runs)
#endif
static std::wstring wide(const std::string& s) { return std::wstring(s.begin(), s.end()); }
// 22.12: the player's picture settings (Options > Graphics / Sea and weather, clean/own/menu/options/video_page.cpp): [render] of <home>\boot\bsp_user.ini
// (G64_USER_INI), "k=v,k=v", appended to the shipped OPT (parseV: a later key wins). Only when boot\d3d9.ini has no options= (test switches stay exact).
static std::string user_render_options() {
#ifndef _WIN32
    return "";   // Linux: bsp.sh passes the player's picture settings as options (BSP_RENDER_OPTIONS)
#else
    char path[MAX_PATH] = {}; const DWORD n = GetEnvironmentVariableA("G64_USER_INI", path, MAX_PATH); const std::string file = n && n < MAX_PATH ? std::string(path) : out_path("boot\\bsp_user.ini");
    char pairs[4096] = {}; const DWORD len = GetPrivateProfileSectionA("render", pairs, sizeof pairs, file.c_str()); std::string out;
    for (const char* p = pairs; p < pairs + len && *p; p += strlen(p) + 1) if (*p != ';' && strchr(p, '=') && !strchr(p, ',')) out += (out.empty() ? "" : ",") + std::string(p);
    return out;
#endif
}
// the MSAA the device may use: boot\d3d9.ini msaa (launcher: boot.ini msaa=, default 4; no line, as bsp.sh leaves it: the options decide); a player who
// chose MSAA 8x in the menu ([render] msaa=8 in the options) gets 8 (the renderer takes the smaller of this and [v] msaa, so 2x / FXAA need nothing here)
static std::string g_userOpt;                                     // the player's part of the options of this start: user_render_options(), or on Linux what bsp.sh put after OPT in options=
static std::string g_allOpt;                                      // every option of this start
static unsigned msaa_cap() { return bsp::msaa::launcherCap(cfg("msaa", -1), g_allOpt, g_userOpt); }   // renderer/src/host_dx11/msaa_use.h, checked by clean/tests/msaa
static bool start_lib(u32 window, u32 again = 0) {                                // boot\d3d9.ini: lib=<bsp_r4.dll>, analysis=<folder with shaders_sm5 and shaders_bin>, options=<[v] keys, comma separated>
    // nothing set: renderer\bsp_r4.dll and renderer\analysis beside the exe, the owner's picture settings of the hybrid ([v] in bsp_ultra.ini, 14/12). white_guard=0: the guard takes the menu logo for a fault and saves PNGs (0.2 - 0.3 s each)
    static const char* const OPT = "lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1,ocean_v5_look=0,look_smoke=0,look_terrain=0";   // thin=2 (thinaa 22/12): wires / railings at least 1 px with their MSAA coverage (+1.3 ms GTX 1650 at 3072x1920)
    const std::string here = out_path(""); std::string dll = cfg_text("lib"), an = cfg_text("analysis"), opt = cfg_text("options");
    if (an.empty()) an = home_file("renderer/analysis");
    g_userOpt.clear();
    if (opt.empty()) { opt = OPT; if (const std::string user = user_render_options(); !user.empty()) { g_userOpt = user; opt += "," + user; glog("ring: the player's picture settings (Options > Graphics / Sea and weather): %s", user.c_str()); } }
#ifndef _WIN32
    else if (const std::string shipped = std::string(OPT) + ","; opt.compare(0, shipped.size(), shipped) == 0) g_userOpt = opt.substr(shipped.size());
#endif
    g_allOpt = opt;
    for (const char* k : {"upscaler", "upscaler_quality"}) { const std::string v = cfg_text(k); if (!v.empty()) opt += std::string(",") + k + "=" + v; }   // taa 22/12: [d3d9] upscaler=off|fsr1|taa|fsr2|dlss, upscaler_quality=native..ultra (win over options=)
    for (const char* key : {"post_sun", "sun_glare", "sun_rays", "sun_sea"}) {   // V7 sun glare / rays ([d3d9] keys win; post_sun=1 ships in OPT, est. ~0.25 ms on a 1650 at 1080p)
        const auto value = cfg_text(key);
        if (!value.empty()) opt += std::string(",") + key + "=" + value;
    }
    // boot.exe: the renderer is linked in (renderer/bsp_r4static.lib). Only a program without it (replay.exe) loads bsp_r4.dll (lib= or renderer\\bsp_r4.dll)
#ifdef _WIN32
    const bool use_static = (void*)&::r4_init != (void*)&::r4x_absent_init;
#else
    const bool use_static = &::r4_init != nullptr; if (!use_static) { glog("ring: no renderer linked into this program (Linux loads no bsp_r4 library), no picture"); return false; }
#endif
    if (dll.empty()) dll = home_file("renderer/bsp_r4.dll"); wchar_t full[MAX_PATH]; GetFullPathNameW(wide(dll).c_str(), MAX_PATH, full, nullptr);
    decltype(&::r4_init) init = nullptr; decltype(&::r4_hostcaps) caps_fn = nullptr; HMODULE m = nullptr;
    if (use_static) {
        if (again && ::r4_reset() != 0) { glog("ring: the linked renderer cannot be reset (r4_reset), no new renderer"); return false; }   // the old session was closed by restart()
        init = ::r4_init; r4_submit = ::r4_submit; r4_close = ::r4_close; r4_lost = ::r4_lost; r4_sync = ::r4_sync; r4_pump = ::r4_pump; r4_savepng = ::r4_savepng; r4_ui = ::r4_ui; caps_fn = ::r4_hostcaps; wcscpy_s(full, L"(linked into boot.exe)");
    } else {
#ifdef _WIN32
    if (again) {                                                   // the renderer lives once per loaded DLL: a copy under another name is a new one
        const std::wstring copy = wide(out_path("bsp_r4_again" + std::to_string(again) + ".dll")); if (!CopyFileW(full, copy.c_str(), FALSE)) { glog("ring: cannot copy %ls (%lu)", full, GetLastError()); return false; } wcscpy_s(full, copy.c_str());
    }
    m = LoadLibraryExW(full, nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_SYSTEM32);   // never a d3d11 / dxgi from the game folder
    if (!m) { glog("ring: cannot load %ls (%lu)", full, GetLastError()); return false; }
    init = (decltype(init))GetProcAddress(m, "r4_init"); r4_submit = (decltype(r4_submit))GetProcAddress(m, "r4_submit"); r4_close = (decltype(r4_close))GetProcAddress(m, "r4_close"); r4_ui = (decltype(r4_ui))GetProcAddress(m, "r4_ui"); r4_lost = (decltype(r4_lost))GetProcAddress(m, "r4_lost"); r4_sync = (decltype(r4_sync))GetProcAddress(m, "r4_sync"); r4_pump = (decltype(r4_pump))GetProcAddress(m, "r4_pump"); r4_savepng = (decltype(r4_savepng))GetProcAddress(m, "r4_savepng"); caps_fn = (decltype(caps_fn))GetProcAddress(m, "r4_hostcaps"); if (!init || !r4_submit || !r4_pump) return false;
#endif
    }
    const auto begin_lib = [&] { return init(host_window(window), wide(an).c_str(), wide(out_path("bsp_r4lib.log")).c_str(), opt.c_str(), cfg("sync", 1), msaa_cap()); }; int ok = 0;
    if (cfg("render_thread", 0)) {                                 // the renderer starts on the thread it runs on: its window and COM belong to that thread
        g_evWork = CreateEventA(nullptr, FALSE, FALSE, nullptr); g_evDone = CreateEventA(nullptr, FALSE, FALSE, nullptr); g_evClosed = CreateEventA(nullptr, TRUE, FALSE, nullptr); static std::atomic<bool> begun; begun = false; g_sync = ~0u; g_worker = true;   // from here on close() asks the thread
        std::thread([&] {
#ifndef _WIN32
            pthread_setname_np(pthread_self(), "bsp_render");      // its name in top, perf and the A40 tools
#endif
            ok = begin_lib(); const bool go = ok; begun = true; if (go) { render_loop(); if (r4_close) r4_close(); } SetEvent(g_evClosed); }).detach();   // the thread uses our locals until begun: we wait for it whatever happens
        while (!begun) { MSG m; Sleep(1); PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | (QS_SENDMESSAGE << 16)); } g_worker = ok;
    } else ok = begin_lib();
    if (!ok) { glog("ring: the renderer did not start, see bsp_r4lib.log beside the exe"); return false; }
    if (caps_fn) g_caps = (volatile u32*)caps_fn(); g_owner = GetCurrentThreadId(); whose::adopt();
#ifdef _WIN32
    if (GetWindowThreadProcessId((HWND)(intptr_t)(s32)window, nullptr) != g_owner) glog("ring: window %08X belongs to another thread", window);
#endif
    if (r4_sync && sync_hook) { const u32 w = sync_hook(window, 1); if (w != ~0u) set_sync(w); }   // fpscap: interval / adaptive of [video] from the first frame (r4_init knows only on / off)
    if (!again) quit_add("renderer", stop_renderer); glog("ring: renderer in this process, %ls", full); return true;
}
#ifdef _WIN32
static bool start_host(u32 window) {                               // boot\d3d9.ini: host=<bsp_r4host.exe>, options=<more arguments>
    const std::string host = cfg_text("host"), opt = cfg_text("options"); char name[64]; if (host.empty()) { glog("ring: no host= in boot\\d3d9.ini"); return false; }
    const u32 pid = GetCurrentProcessId(); g_size = 1u << 26; g_mask = g_size - 1; g_lead = (u32)std::clamp(cfg("max_lead", 2), 1, 8);
    sprintf_s(name, "Local\\bsp_r4_ring_%u", pid); HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, kHeaderBytes + g_size, name); if (!m) return false; u8* base = (u8*)MapViewOfFile(m, FILE_MAP_ALL_ACCESS, 0, 0, 0); if (!base) return false;
    H = (R4Header*)base; g_data = base + kHeaderBytes; memset(H, 0, sizeof *H); H->magic = kMagic; H->version = kVersion; H->headerBytes = kHeaderBytes; H->dataBytes = g_size; H->gamePid = pid; H->gameWindow = window;
    H->presentMode = 1; H->nullDevice = 1; H->syncInterval = sync_hook && sync_hook(window, 1) != ~0u ? sync_hook(window, 1) : (u32)std::max(0, cfg("sync", 1)); H->presentEvery = 1; H->msaaMax = (u32)cfg("msaa", 4);
    sprintf_s(name, "Local\\bsp_r4_rb_%u", pid); CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, kReadbackBytes, name);   // the renderer opens it at start; we never ask: static buffers keep their bytes here
    sprintf_s(name, "Local\\bsp_r4_data_%u", pid); g_evData = CreateEventA(nullptr, FALSE, FALSE, name); sprintf_s(name, "Local\\bsp_r4_space_%u", pid); g_evSpace = CreateEventA(nullptr, FALSE, FALSE, name);
    std::string cmd = "\"" + host + "\" --pid " + std::to_string(pid); if (!opt.empty()) cmd += " --v \"" + opt + "\""; const size_t k = host.rfind('\\'); const std::string dir = k == std::string::npos ? "" : host.substr(0, k);
    STARTUPINFOA si{}; si.cb = sizeof si; si.dwFlags = STARTF_USESHOWWINDOW; si.wShowWindow = SW_SHOWNOACTIVATE; PROCESS_INFORMATION pi{};
    if (!CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, dir.empty() ? nullptr : dir.c_str(), &si, &pi)) { glog("ring: cannot start %s (%lu)", host.c_str(), GetLastError()); return false; }
    CloseHandle(pi.hThread); g_host = pi.hProcess; const ULONGLONG t = GetTickCount64();
    while (!H->hostReady) { if (!alive()) { glog("ring: the renderer ended during its start"); return false; } if (GetTickCount64() - t > 60000) { glog("ring: the renderer is not ready after 60 s"); return false; } Sleep(10); }
    H->producerState = 1; glog("ring: renderer %u attached, 64 MB, %u frames ahead at most", (u32)H->hostPid, g_lead); return true;
}
#else
static bool start_host(u32) { glog("ring: renderer=1 (bsp_r4host.exe beside the game) does not exist on Linux; use renderer=2"); return false; }
#endif
bool start(u32 window, int mode) {
    g_mode = mode; on = mode == 2 ? start_lib(window) : start_host(window); auditStart(); perfStart(); if (const std::string t = cfg_text("trace"); on && !t.empty()) g_trace = _fsopen(out_path(t).c_str(), "wb", 0x20); if (const std::string f = cfg_text("record"); on && mode == 2 && !f.empty()) note("trace on " + std::to_string(cfg("record_frames", 300)) + " " + out_path(f)); return on;
}
bool restart(u32 window) {                                         // the game's thread, inside Reset
    static u32 times; if (g_mode != 2 || times >= 9) return false;
    if (g_worker) { if (WaitForSingleObject(g_evClosed, 5000)) { glog("ring: the old renderer does not end"); return false; } } else if (r4_close) { r4_close(); r4_close = nullptr; }
    { std::lock_guard l(g_queueLock); for (Batch& b : g_queue) free(b.p); g_queue.clear(); g_waitingBytes = 0; g_framesDone = g_framesQueued; } g_len = 0; g_worker = false; g_gone = false; on = start_lib(window, ++times); auditStart(); if (!on) g_gone = true; glog("ring: new renderer %u: %s", times, on ? "works" : "did NOT start"); return on;
}
// ---- the way out. From any thread (the game's own one too), several times too; true = closed, false = not within ms
bool close(u32 ms) {
    static volatile LONG once; const bool first = !InterlockedExchange(&once, 1); on = false; g_doneCv.notify_all(); const ULONGLONG t = GetTickCount64();
    if (g_mode == 1) { if (!H) return true; H->producerState = 2; SetEvent(g_evData); return WaitForSingleObject(g_host, ms) == WAIT_OBJECT_0; }
    if (g_mode != 2 || !r4_submit) return true;
    if (!g_worker) {                                               // no renderer thread: the owner of the window may be inside the renderer
        static std::atomic<bool> closed; if (!first) return closed; while (g_running && GetTickCount64() - t < ms) Sleep(1); if (g_running) return false; if (r4_close) r4_close(); closed = true;
        glog("ring: renderer closed after %llu ms, %u frames", GetTickCount64() - t, g_frame); return true;
    }
    g_closing = true; SetEvent(g_evWork); bool ok = false;
    while (!ok && GetTickCount64() - t < ms) { ok = MsgWaitForMultipleObjectsEx(1, &g_evClosed, 20, QS_SENDMESSAGE, 0) == WAIT_OBJECT_0; MSG m; PeekMessageW(&m, nullptr, 0, 0, PM_NOREMOVE | (QS_SENDMESSAGE << 16)); }
    if (first) glog("ring: renderer %s after %llu ms, %u frames", ok ? "closed" : "NOT closed", GetTickCount64() - t, g_frame); return ok;
}
void stop_renderer() { close(1900); }
bool ui(const void* frame, size_t bytes) { const auto f = r4_ui; if (!f || g_mode != 2) return false; f(frame, bytes); return true; }   // imports/picker: the 2D layer (renderer/src/shared/ui_layer.h)
}
