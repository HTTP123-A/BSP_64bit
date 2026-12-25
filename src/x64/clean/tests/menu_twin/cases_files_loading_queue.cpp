// cases_files_loading_queue.cpp - own/files/loading_queue.cpp against the frozen translation: the same calls (only the sleeps differ) and the same end; and how long it waits
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/files/loading_queue.cpp
// lifted: 5092E0
// helpers: 41DD40 509190 506BF0 501620
#include "world_files.h"
#include <atomic>
#include <chrono>
#include <thread>
#if defined(_WIN32)
#define NOMINMAX
#include <windows.h>
#endif
using namespace twin;

// The queue as the game lays it out. Its step (509190), the end of a job (506BF0) and the start of the work (501620) are the game's own; the thread is played by the event
constexpr u32 kQueueBytes = 0x20, kJobBytes = 0x24, kItemBytes = 16, kFreed = 0xDDDDDDDD;
enum State : u32 { Waiting = 0, Requested = 1, FileReady = 2, Working = 3 };
static u32 g_clock, g_event, g_queue, g_finish;                          // of this round, in the arena: the clock (ms, only the sleeps move it); {table, is set, finishes at}
static bool g_byTime;                                                    // the work takes g_work ms of the clock; else so many looks at the event
static u32 g_work, g_fileComes;                                          // for each job
static u32 front() { return m32(m32(g_queue + 0x10)); }
static void finishWork() {                                               // as 501510: the model into the job, then the event; the job is not touched after that
    m32(m32(m32(g_queue + 8) + 8) + 0xC) = 0x00770000 + m32(m32(m32(g_queue + 8) + 8) + 8); m32(g_event + 4) = 0;
}
static u32 job(u32 state, u32 items) {
    const u32 j = arena(kJobBytes), list = arena(kItemBytes * 4);
    m32(j) = state; m32(j + 8) = list; m32(j + 0xC) = items; m32(j + 0x10) = 4; putString(j + 0x14, oneOf<const char*>({"giachievement_model_load_temp", "mpak/Class_own7.mpak"}));
    for (u32 i = 0; i < items; ++i) { putString(list + kItemBytes * i, "models/x.mmod"); m32(list + kItemBytes * i + 8) = 0x100 + number(1000); }
    m32(j + 0x1C) = chance(0.8f) ? g_finish : 0; return j;
}
static u32 block() { const u32 b = arena(8), t = arena(8); m32(b) = t; m32(t + 4) = madeUp({"fileBlock.delete", "i x i", 1, Gives::Eax}); return b; }
static void world(bool byTime) {
    memory(0x2000); through(0x41DD40); through(0x509190); through(0x506BF0); through(0x501620); g_byTime = byTime; g_clock = arena(4); g_fileComes = 1 + number(4);
    const u32 renderer = arena(4), rt = arena(0x40), files = arena(0x80), et = arena(0x20), blocks = arena(4 * 8); for (u32 i = 0; i < 8; ++i) m32(blocks + 4 * i) = block();
    m32(0xF8D394) = renderer; m32(renderer) = rt; m32(rt + 4 * 6) = madeUp({"renderer.beforeStop", "i x", 0, Gives::Nothing}); m32(rt + 4 * 7) = madeUp({"renderer.afterStop", "i x", 0, Gives::Nothing});
    m32(0x109CEEC) = files; m8(files + 0x78) = number(2); const u32 ticks = arena(4), made = arena(4), store = arena(4);
    callee(0x4254B0, {"log", "x x i", 1, Gives::Nothing, {}, Pops::None});
    m32(0xCE2230) = madeUp({"Sleep", "x x x", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(g_clock) += argument(c, 0); }, Pops::All, false});
    callee(0xBDB0B0, {"files.tick", "i x", 0, Gives::Nothing, [=](Cpu&, Answer&) { if (m32(front()) == Requested && ++m32(ticks) >= g_fileComes) { m32(front()) = FileReady; m32(ticks) = 0; } }, Pops::All, !byTime});
    g_event = arena(12); m32(g_event) = et;
    m32(et + 4) = madeUp({"event.set", "i x", 0, Gives::Nothing, [](Cpu&, Answer&) { m32(g_event + 4) = 1; m32(g_event + 8) = (g_byTime ? m32(g_clock) : 0) + g_work; }});
    m32(et + 4 * 4) = madeUp({"event.isSet", "i x", 0, Gives::Al, [](Cpu&, Answer& r) {
        if (m32(g_event + 4) && (g_byTime ? m32(g_clock) >= m32(g_event + 8) : m32(g_event + 8)-- == 0)) finishWork();
        r.eax = m32(g_event + 4); }, Pops::All, !byTime});
    g_finish = madeUp({"finished", "x x i i", 2, Gives::Nothing});
    callee(0x4FC150, {"fileStores", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = store; }}); callee(0xBE80B0, {"fileStore", "i x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = store; }});
    callee(0xBE7CD0, {"store.request", "i x p8 i", 2, Gives::Al}); callee(0xBE7130, {"store.remove", "i x p8", 1, Gives::Nothing});
    callee(0x504790, {"job.openFile", "i x", 0, Gives::Nothing, [=](Cpu& c, Answer&) { m32(c.ecx + 0x20) = m32(blocks + 4 * (m32(made)++ & 7)); }});
    callee(0x483850, {"letGoOfModel", "p4 x", 0, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx) = 0; }});
    callee(0x501670, {"items.erase", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { const u32 list = m32(c.ecx); for (u32 i = 1; i < m32(c.ecx + 4); ++i) std::memcpy(&m8(list + kItemBytes * (i - 1)), &m8(list + kItemBytes * i), kItemBytes); --m32(c.ecx + 4); }});
    callee(0x5051A0, {"job.end", "i x", 0, Gives::Nothing}); callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 at = 0; at < kJobBytes; at += 4) m32(argument(c, 0) + at) = kFreed; }, Pops::None});
}
static void queueOf(std::initializer_list<u32> jobs) {
    g_queue = arena(kQueueBytes); const u32 list = arena(16); u32 n = 0; for (u32 j : jobs) m32(list + 4 * n++) = j;
    m32(g_queue + 0xC) = g_event; m32(g_queue + 0x10) = list; m32(g_queue + 0x14) = n; m32(g_queue + 0x18) = 4; m32(g_queue + 0x1C) = 0x88;       // the thread is there
    if (n && m32(front()) == Working) { m32(g_queue + 8) = front(); m32(g_event + 4) = 1; m32(g_event + 8) = g_work; }
}
constexpr Function kStop{0x5092E0, "stopAndWait", 0, Pops::All, Gives::Nothing};

TWIN(sameCalls) {                                                          // the first job in every state, up to two behind it, work and files that take up to 4 looks
    world(false); g_work = number(5); const u32 n = number(4), state = number(4), a = job(state, 1 + number(3)), b = job(Waiting, 1 + number(3)), c = job(Waiting, 1);
    ignore(g_clock, 4); m8(a + 4) = number(2);
    if (n == 0) queueOf({}); else if (n == 1) queueOf({a}); else if (n == 2) queueOf({a, b}); else queueOf({a, b, c});
    if (n && state == Working && chance()) finishWork();                   // done before anybody asks
    both(kStop, g_queue, 0, {});
}
// ---- how long it waits, by the clock of the test: only the sleeps move it
static u32 waited() { u32 ms = 0; oursAlone(kStop, g_queue, {}, [&](u32) { ms = m32(g_clock); expect(m32(g_queue + 0x14) == 0, "the queue is empty at the end"); }); return ms; }
TWIN(waitByClock) {
    world(true); g_work = 30; queueOf({job(Working, 1)}); finishWork(); expect(waited() == 0, "the thread has finished: no wait at all");
    world(true); queueOf({job(FileReady, 1)}); expect(waited() == 0, "no work was given out: no wait at all");
    world(true); g_work = 1 + number(80); queueOf({job(Working, 1)}); { const u32 ms = waited(); expect(ms >= g_work && ms <= g_work + 1, "a busy thread is waited for, and not 2 ms longer"); }
    // several steps: the file comes at a tick, the job behind the cancelled one is asked for, opened, loaded (two models)
    world(true); g_work = 10 + number(20); g_fileComes = 3; m8(m32(0x109CEEC) + 0x78) = 0;
    { const u32 a = job(Requested, 1), b = job(FileReady, 2); queueOf({a, b}); const u32 ms = waited(); expect(ms >= 2 * g_work && ms <= 2 * g_work + 12, "several steps: the work itself and a few ms"); }
}
// ---- the same with a real thread and real sleeps
struct Waited { double all, afterTheThread; };                             // ms; the second: from the moment the thread had finished
static Waited realWait(int busyMs) {
    using Clock = std::chrono::steady_clock; static std::atomic<bool> set, touches; static double ms; static Clock::time_point finished; world(true); queueOf({job(Working, 1)}); set = busyMs != 0; touches = set.load(); if (!busyMs) finishWork();
    m32(0xCE2230) = madeUp({"Sleep", "x x x", 1, Gives::Nothing, [](Cpu& c, Answer&) { std::this_thread::sleep_for(std::chrono::milliseconds(argument(c, 0))); }, Pops::All, false});
    m32(m32(g_event) + 4 * 4) = madeUp({"event.isSet", "i x", 0, Gives::Al, [](Cpu&, Answer& r) { r.eax = set.load(); }, Pops::All, false});
    callee(0x5051A0, {"job.end", "i x", 0, Gives::Nothing, [](Cpu&, Answer&) { expect(!touches.load(), "the thread touches the job no more when it goes"); }});
    static u32 model; static int busyFor; static Clock::time_point from; static std::thread loader; model = m32(front() + 8) + 0xC; busyFor = busyMs;
    callee(0x4254B0, {"log", "x x i", 1, Gives::Nothing, [](Cpu&, Answer&) {                   // the first call of all: from here on it is ours that takes the time
        from = Clock::now(); if (busyFor) loader = std::thread([] { std::this_thread::sleep_until(from + std::chrono::milliseconds(busyFor)); m32(model) = 0x00770001; touches = false; finished = Clock::now(); set = false; }); }, Pops::None});
    oursAlone(kStop, g_queue, {}, [](u32) { ms = std::chrono::duration<double, std::milli>(Clock::now() - from).count(); });
    if (loader.joinable()) loader.join();
    return {ms, busyMs ? ms - std::chrono::duration<double, std::milli>(finished - from).count() : ms};
}
TWIN(waitByRealThread) {
    static int rounds = 0; if (rounds++ >= 2) return;                      // real time: not in every round
#if defined(_WIN32)
    static const auto finer = reinterpret_cast<UINT(WINAPI*)(UINT)>(GetProcAddress(LoadLibraryA("winmm.dll"), "timeBeginPeriod")); finer(1);                     // as the game does at its start (B29D40)
#endif
    Waited none{1e9, 1e9}, busy{1e9, 1e9}; const auto better = [](Waited& a, Waited b) { if (b.afterTheThread < a.afterTheThread) a = b; };
    for (int i = 0; i < 5; ++i) { better(none, realWait(0)); better(busy, realWait(30)); }                                  // the best of five: other programs may hold the PC (the thread itself then wakes late, too)
    std::printf("  real thread: finished before %.3f ms; busy for 30 ms %.1f ms, %.2f ms after the thread had finished\n", none.all, busy.all, busy.afterTheThread);
    expect(none.all < 1, "a finished thread costs less than 1 ms"); expect(busy.all >= 30 && busy.afterTheThread < 5, "a thread busy for 30 ms costs about 30 ms, not 100");
}
