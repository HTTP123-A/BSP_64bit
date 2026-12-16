// xscript880220e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript880220e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript880220e {
namespace {
// 880220
void forward_handle(Object_1* self, s32 arg1) {
    const s32 value_42C = self->field_42C;
    if (value_42C != 0) callVirtual(g_E188A8->field_19F0->field_A8.get(), 8, {value_42C, arg1});
}

// 8840B0
s32 native_string_compare(Object_4* self, Object_5* right) {
    if (self->field_0 == 0) return right->field_0 != 0 ? -1 : 0;
    if (right->field_0 == 0) return 1;
    auto* child_4 = right->field_4.get();
    auto* child_42 = self->field_4.get();
    s32 value_1{};
    do {
        const s32 value_0 = child_42->field_0;
        const u32 value_02 = child_4->field_0;
        bool yes = u8(value_0) < value_02;
        if (u8(value_0) != s32(value_02)) return -yes + 1 - yes;
        if (u8(value_0) == 0) break;
        value_1 = child_42->field_1;
        const u32 value_12 = child_4->field_1;
        yes = u8(value_1) < value_12;
        if (u8(value_1) != s32(value_12)) return -yes + 1 - yes;
        child_42 = advance(child_42, 2);
        child_4 = advance(child_4, 2);
    } while (u8(value_1) != 0);
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::forward::handle), "auto_script", "forward_handle", GAME_MEMBER(forward_handle)},
    {EXE_ROW(fn::other::native_string_compare_008840b0), "auto_script", "native_string_compare", GAME_MEMBER(native_string_compare)},
};
extern "C" const x32::Fn k3a_008840B0 = GAME_MEMBER(native_string_compare); extern "C" void k3_008840B0(x32::Cpu& c) { k3a_008840B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
