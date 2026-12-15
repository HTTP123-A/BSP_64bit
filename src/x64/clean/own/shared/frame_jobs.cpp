// frame_jobs.cpp - the game's own job list: the game thread writes jobs into it, starts it and works on it together with the game's worker threads.
// In the exe every start costs, for each worker, two event calls, ResumeThread and a wait until that worker has woken up and gone to sleep again. Here the workers look at a counter: one that
// is still awake needs no system call, only as many are woken as there are jobs, and the game thread waits for the jobs and not for the workers.
// The jobs, their order (last one first) and the rule that all are done when start() returns are the exe's.
#include "game.h"
#define NOMINMAX
#include <windows.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <utility>
#pragma comment(lib, "synchronization.lib")

namespace game {
namespace {
constexpr u32 kResumeThread = 0xCE22CC, kScopeCount = 0x109DBE4;             // entry of the import table; starts that are running, nobody reads it
constexpr u32 kThreadBegins = 0xBD2FE0, kThreadEnds = 0xBD3050;              // the number of the thread for the random streams
constexpr s32 kMostJobs = 10000;
constexpr s32 kAwakeMicroseconds = 40, kWaitMicroseconds = 60;               // how long a worker looks for new jobs, the game thread for the last ones, before they sleep
constexpr u32 kLookAgainMilliseconds = 50;                                   // nobody relies on being woken: a sleeper looks again by itself. A job that a worker has begun is waited for, as in the exe: it cannot be done twice

struct Job { Ref<void> target; u32 argument; };
struct JobList {
    u32 table;
    Ref<u32> threads, threadNumbers;
    Ref<void> startEvents, doneEvents;                                       // not used here: "done" stays set, as it is after the start of the game
    s32 workers;
    u32 isRunning, isEnding;
    volatile s32 count;
    Job jobs[kMostJobs];
};
static_assert(offsetof(JobList, workers) == 0x14 && offsetof(JobList, count) == 0x20 && offsetof(JobList, jobs) == 0x24);

struct Board {                                                               // what the threads share about one list
    std::atomic<u32> list;
    std::atomic<bool> isResumed;
    alignas(64) std::atomic<u64> open;                                       // number of the start << 32 | jobs nobody has taken
    alignas(64) std::atomic<u32> start;                                      // a worker sleeps on it
    std::atomic<s32> asleep;
    alignas(64) std::atomic<s32> unfinished;                                 // the game thread sleeps on it
    std::atomic<bool> isWaitedFor;
};
Board g_boards[8];

Board* boardOf(const JobList* list) {
    const u32 address = addressOf(list);
    for (Board& b : g_boards) {
        u32 nobody = 0;
        if (b.list.load() == address || b.list.compare_exchange_strong(nobody, address) || nobody == address) return &b;
    }
    x32::gstop(x32::cur(), "frame_jobs: more than 8 job lists");
}
u64 ticksOf(s32 microseconds) {
    static const u64 perMicrosecond = [] {                                   // 2 ms, once per process, when the first list starts
        LARGE_INTEGER rate, from, now;
        QueryPerformanceFrequency(&rate);
        QueryPerformanceCounter(&from);
        const u64 ticks = __rdtsc();
        do QueryPerformanceCounter(&now); while ((now.QuadPart - from.QuadPart) * 500 < rate.QuadPart);
        return (__rdtsc() - ticks) * rate.QuadPart / (now.QuadPart - from.QuadPart) / 1000000;
    }();
    return perMicrosecond * microseconds;
}
void takeJobs(JobList* list, Board& board, u32 start) {
    for (u64 open = board.open.load();;) {
        if (static_cast<u32>(open >> 32) != start || static_cast<u32>(open) == 0) return;
        if (!board.open.compare_exchange_weak(open, open - 1)) continue;
        Job& job = list->jobs[static_cast<u32>(open) - 1];
        callVirtual(job.target.get(), 0, {job.argument});
        job = {};
        if (board.unfinished.fetch_sub(1) == 1 && board.isWaitedFor.load()) WakeByAddressAll(&board.unfinished);
        open = board.open.load();
    }
}
void waitForJobs(Board& board) {
    const u64 from = __rdtsc(), most = ticksOf(kWaitMicroseconds);
    while (board.unfinished.load(std::memory_order_acquire) != 0) {
        if (__rdtsc() - from < most) { _mm_pause(); continue; }
        board.isWaitedFor.store(true);
        for (s32 left; (left = board.unfinished.load()) != 0;) WaitOnAddress(&board.unfinished, &left, sizeof left, kLookAgainMilliseconds);
        board.isWaitedFor.store(false);
    }
}
void wake(Board& board, s32 wanted) {
    if (board.asleep.load() == 0) return;                                    // everybody is awake and sees the new number
    if (wanted >= board.asleep.load()) WakeByAddressAll(&board.start);
    else for (s32 i = 0; i < wanted; ++i) WakeByAddressSingle(&board.start);
}
void resumeThreads(const JobList* list, Board& board) {                      // the game makes them asleep; nothing stops them again
    if (board.isResumed.exchange(true)) return;
    for (s32 i = 0; i < list->workers; ++i) call(x32::m32(kResumeThread), 0, {list->threads[i]});
}

void start(JobList* list, u8 withWorkers) {
    Board& board = *boardOf(list);
    auto* scope = reinterpret_cast<volatile long*>(&x32::m32(kScopeCount));
    _InterlockedIncrement(scope);
    list->isRunning = 1;
    if (withWorkers) resumeThreads(list, board);
    if (list->isEnding) {
        board.start.fetch_add(1);
        WakeByAddressAll(&board.start);
    }
    for (s32 count = list->count; count > 0;) {
        board.unfinished.store(count);
        const u32 number = board.start.load() + 1;
        board.open.store(static_cast<u64>(number) << 32 | static_cast<u32>(count));
        board.start.store(number);
        if (withWorkers && count > 1) wake(board, std::min(list->workers, count - 1));
        takeJobs(list, board, number);
        waitForJobs(board);
        const s32 added = list->count - count;                               // by the jobs themselves: not seen in the exe, but then they run too
        for (s32 i = 0; i < added; ++i) list->jobs[i] = std::exchange(list->jobs[count + i], {});
        list->count = count = added;
    }
    list->count = 0;
    list->isRunning = 0;
    _InterlockedDecrement(scope);
}
void worker(JobList* list) {                                                 // the life of one worker thread
    call(kThreadBegins, 0);
    Board& board = *boardOf(list);
    const u64 most = ticksOf(kAwakeMicroseconds);
    for (u32 seen = 0; !list->isEnding;) {
        const u64 from = __rdtsc();
        while (board.start.load(std::memory_order_acquire) == seen && !list->isEnding) {
            if (__rdtsc() - from < most) { _mm_pause(); continue; }
            board.asleep.fetch_add(1);
            if (!list->isEnding) WaitOnAddress(&board.start, &seen, sizeof seen, 10 * kLookAgainMilliseconds);
            board.asleep.fetch_sub(1);
        }
        seen = board.start.load();
        takeJobs(list, board, seen);
    }
    call(kThreadEnds, 0);
}

x32::Rep rows[] = {
    {0xBE3150, "frame_jobs", "start", GAME_MEMBER(start)},
    {0xBE2EA0, "frame_jobs", "worker", GAME_MEMBER(worker)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
