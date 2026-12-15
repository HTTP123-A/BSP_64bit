#pragma once
#include "hc37680_types.h"

namespace game::hc37680 {

namespace exe {
inline void DYN_TaskManager_WorkerLoop(Word manager) { callWith(0xC375F0, {{&Cpu::esi, manager}}, {}); }
}
}
