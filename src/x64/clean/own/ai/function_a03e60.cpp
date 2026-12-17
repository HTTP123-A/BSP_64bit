// by hand: fix_ai, 15.12.2026; the judge: proven
#include "function_a03e60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_function_a03e60 {
namespace {
// A03E60
Object_A03E60* function_A03E60(void*, Object_A03E60* first, s32 count, const Object_A03E60* value) {
    exe::function_A01A00(first, count, value);
    return first + count;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A03E60), "ai_function_a03e60", "function_A03E60", GAME_MEMBER(function_A03E60)},
};
extern "C" const x32::Fn k3a_00A03E60 = GAME_MEMBER(function_A03E60); extern "C" void k3_00A03E60(x32::Cpu& c) { k3a_00A03E60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
