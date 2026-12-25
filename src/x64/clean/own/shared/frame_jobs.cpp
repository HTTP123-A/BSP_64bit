// The game creates the guest threads and joins their handles at shutdown.
#include "frame_queue.h"
#include "game.h"
#include "limits.h"
#include <utility>
#include "../exe/addresses.h"
#pragma comment(lib, "synchronization.lib")

namespace game {
// fix2010 (23.12): true while this thread runs a job of a FrameJobPool list (the main thread runs jobs too). Code that reads the Lua state asks it:
// two jobs read the one Lua state at the same time (L20.10 JM05 / IJN01 STOPs "Lua error outside of a protected call", effect_library.cpp).
thread_local int t_frameJobDepth = 0;
bool inFrameJob() { return t_frameJobDepth > 0; }
namespace {
constexpr s32 kMostJobs = limits::kMostFrameJobs;                            // shared/limits.h: fixed by the game's JobList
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
    frame::Queue queue;
    std::atomic<int> exiting;
};
Board g_boards[8];

Board* boardOf(const JobList* list) {
    const u32 address = addressOf(list);
    for (Board& b : g_boards) if (b.list.load() == address) return &b;
    for (Board& b : g_boards) {
        u32 nobody = 0;
        if (b.list.compare_exchange_strong(nobody, address) || nobody == address) return &b;
    }
    x32::gstop(x32::cur(), "frame_jobs: more than 8 job lists");
}
void leaveBoard(Board& board) {
    // StopWorkers joins all handles before the list can be used again.
    if (board.exiting.fetch_sub(1) == 1) {
        board.queue.ending.store(false);
        board.queue.epoch.store(0);
        board.isResumed.store(false);
        board.list.store(0);
    }
}

void execute(JobList* list, int index) {
    Job& job = list->jobs[index];
    struct Depth { Depth() { ++t_frameJobDepth; } ~Depth() { --t_frameJobDepth; } } const depth;
    callVirtual(job.target.get(), 0, {job.argument});
    job = {};
}
void resumeThreads(const JobList* list, Board& board) {                      // the game makes them asleep; nothing stops them again
    if (board.isResumed.exchange(true)) return;
    for (s32 i = 0; i < list->workers; ++i) call(x32::m32(::game::exe::var::shared::resumeThread), 0, {list->threads[i]});
}

void start(JobList* list, u8 withWorkers) {
    Board& board = *boardOf(list);
    auto* scope = reinterpret_cast<volatile WinLong*>(&x32::m32(::game::exe::var::shared::scopeCount));
    _InterlockedIncrement(scope);
    list->isRunning = 1;
    if (withWorkers && (list->count > 1 || list->isEnding)) resumeThreads(list, board);
    for (s32 count = list->count; count > 0;) {
        board.queue.run(count, withWorkers ? list->workers : 0, [list](int i) { execute(list, i); });
        const s32 added = list->count - count;                               // by the jobs themselves: not seen in the exe, but then they run too
        for (s32 i = 0; i < added; ++i) list->jobs[i] = std::exchange(list->jobs[count + i], {});
        list->count = count = added;
    }
    list->count = 0;
    list->isRunning = 0;
    if (list->isEnding) {
        if (list->workers > 0) {
            board.exiting.store(list->workers + 1);
            board.queue.stop();
            leaveBoard(board);
        } else board.list.store(0);
    }
    _InterlockedDecrement(scope);
}
void worker(JobList* list) {                                                 // the life of one worker thread
    call(::game::exe::fn::shared::threadBegins, 0);
    Board& board = *boardOf(list);
    board.queue.work([list](int i) { execute(list, i); });
    call(::game::exe::fn::shared::threadEnds, 0);
    leaveBoard(board);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::FrameJobPool_Dispatch), "frame_jobs", "start", GAME_MEMBER(start)},
    {EXE_ROW(fn::mixed::FrameJobPool_WorkerMain), "frame_jobs", "worker", GAME_MEMBER(worker)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game
