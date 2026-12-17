#pragma once
#include "function_a03e60_types.h"

namespace game::ai_function_a03e60 {

namespace exe {
// fills count elements with value; the two words behind it are empty objects of the library that nobody reads
inline void function_A01A00(Word first, Word count, Word value) { callWith<void>(game::exe::fn::shared::fn_A01A00, {{&Cpu::ecx, first}, {&Cpu::edx, count}}, {value, 0, 0, 0}); }
}
}
