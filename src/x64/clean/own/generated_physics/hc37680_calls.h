#pragma once
#include "hc37680_types.h"

namespace game::hc37680 {

namespace exe {
inline void DYN_TaskManager_WorkerLoop(Word manager) { callWith(game::exe::fn::ai::DYN_TaskManager_WorkerLoop_00C375F0, {{&Cpu::esi, manager}}, {}); }
}
}
