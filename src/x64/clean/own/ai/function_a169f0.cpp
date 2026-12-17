// by hand: fix_ai, 15.12.2026; the judge: proven
#include "function_a169f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_function_a169f0 {
namespace {
// A169F0
Object_1* function_A169F0(Object_1* self, u32 count, const Object_1* value, u32, u32, u32) {
    for (; count != 0; --count, ++self) {
        if (!self) continue;
        for (s32 i = 0; i < 7; ++i) self->words[i] = value->words[i];        // one after the other: value may stand in the range
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A169F0), "ai_function_a169f0", "function_A169F0", GAME_REGISTERS(function_A169F0)},
};
extern "C" const x32::Fn k3a_00A169F0 = GAME_REGISTERS(function_A169F0); extern "C" void k3_00A169F0(x32::Cpu& c) { k3a_00A169F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
