#pragma once
#include "heap_adjust_types.h"

namespace game::shared_containers_heap_adjust {
namespace exe {
inline void Heap_PushUp(Found* first, s32 hole, s32 top, const Found* value) { callPlaced(game::exe::fn::shared::fn_A449A0, {{&Cpu::ecx, first}, {&Cpu::edx, hole}}, {top}, value); }     // takes value by value and frees its name
}
}
