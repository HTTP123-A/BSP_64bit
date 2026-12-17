// by hand: fix_scene, 15.12.2026; the judge: proven
#include "dyn_task_manager_worker_entry_calls.h"

namespace game::physics_dyn_task_manager_worker_entry {
namespace {
// C37680
s32 DYN_TaskManager_WorkerEntry(void* manager) {
    exe::DYN_TaskManager_WorkerLoop(manager);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::DYN_TaskManager_WorkerEntry_00C37680), "physics_dyn_task_manager_worker_entry", "DYN_TaskManager_WorkerEntry", GAME_STDCALL(DYN_TaskManager_WorkerEntry)},
};
const bool installed = install(rows);
}  // namespace
}
