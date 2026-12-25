// loading_queue.cpp - the end of a load in the background: the unit gallery and the list of ships leave a model that is still being loaded.
//   A job is a file and the models made from it. LoadingQueue_Update (509190, one step per frame) brings the first job on; the model itself is made by a thread of its
//   own (501510). "isWorking" is an event that stays set: Update sets it with the work (501620), the thread clears it after it has put the model into the job and
//   touches the job no more. A job marked "cancelled" is taken away by Update: at once while no work was given out, else as soon as the event is clear.
//   So the queue is only ever emptied by Update on this thread, and nothing has to rest before that: the model and the job are free when the event is clear.
//   The game slept 100 ms before it looked for the first time: every step to the next ship was a frame of 102-104 ms, mostly with a thread that had long finished.
#include "own/files/files.h"

namespace files {
namespace {
constexpr char kModule[] = "files_loading_queue";
constexpr u32 kLookAgainMs = 1;                                           // there is no event for "finished": the only one says "working"
constexpr int kBeforeLoadIsStopped = 6, kAfterLoadIsStopped = 7;          // of the renderer's class; empty in the Direct3D 9 one

struct LoadingJob {
    s32 state;
    u8 cancelled;
    GAP(05, 24);
};
AT_OFFSET(LoadingJob, cancelled, 4); static_assert(sizeof(LoadingJob) == 0x24);
struct LoadingQueue {
    u32 table, stopThread;
    Ref<LoadingJob> workOf;                                               // the job the thread works on
    Ref<void> isWorking;
    Array<Ref<LoadingJob>> jobs;
    u32 thread;
};
AT_OFFSET(LoadingQueue, isWorking, 0xC); AT_OFFSET(LoadingQueue, jobs, 0x10); static_assert(sizeof(LoadingQueue) == 0x20);

// Only the first job is cancelled; one behind it is still loaded to its end, as in the game.
void stopAndWait(LoadingQueue* queue) {
    call(exe::fn::planes::complain, 0, {exe::var::text::GIAchievements_StopLoadingThread});
    if (queue->jobs.count == 0) return;
    const auto& renderer = global<Ref<void>>(exe::var::mission::renderer);
    callVirtual(renderer.get(), kBeforeLoadIsStopped);
    queue->jobs[0]->cancelled = 1;
    for (;;) {
        call(exe::fn::files::BSP_VFS_TickProviders, global<Ref<void>>(exe::var::mission::fileSystem).get());   // brings the file that was asked for
        call(exe::fn::other::BSP_LoadingQueue_Update, queue);
        if (queue->jobs.count == 0) break;
        call(global<u32>(exe::var::import::kernel32_Sleep), 0, {kLookAgainMs});
    }
    callVirtual(renderer.get(), kAfterLoadIsStopped);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LoadingQueue_StopAndWait), kModule, "stopAndWait", GAME_MEMBER(stopAndWait)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_005092E0 = GAME_MEMBER(::files::stopAndWait); extern "C" void k3_005092E0(x32::Cpu& c) { k3a_005092E0(c); }   // K3 direct target
