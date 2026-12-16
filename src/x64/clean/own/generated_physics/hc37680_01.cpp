// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hc37680_calls.h"

namespace game::hc37680 {
namespace {
// C37680
s32 DYN_TaskManager_WorkerEntry(void* manager) {
    exe::DYN_TaskManager_WorkerLoop(manager);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::DYN_TaskManager_WorkerEntry_00C37680), "auto_physics", "DYN_TaskManager_WorkerEntry", GAME_STDCALL(DYN_TaskManager_WorkerEntry)},
};
const bool installed = install(rows);
}  // namespace
}
