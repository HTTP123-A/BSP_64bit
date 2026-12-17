#pragma once
#include "dyn_task_manager_worker_entry_types.h"

namespace game::physics_dyn_task_manager_worker_entry {

namespace exe {
inline void DYN_TaskManager_WorkerLoop(Word manager) { callWith(game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0, {{&Cpu::esi, manager}}, {}); }
}
}
