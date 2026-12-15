#pragma once
#include "ha44c20_types.h"

namespace game::ha44c20 {
namespace exe {
inline void Heap_PushUp(Found* first, s32 hole, s32 top, const Found* value) { callPlaced(0xA449A0, {{&Cpu::ecx, first}, {&Cpu::edx, hole}}, {top}, value); }     // takes value by value and frees its name
}
}
