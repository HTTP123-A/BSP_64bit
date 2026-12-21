// xcontainers766550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers766550e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout766550e {
namespace {
// 766E30
void PairVector_Resize(Object_7* self, u32 arg1, s32 arg2, s32 arg3) {
    Object_8& local = argumentObject<Object_8>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 3) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        const s32 value_8 = self->field_8;
        exe::STL_Vector_InsertN(self, self, value_8, s32(arg1) - value2, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        if (arg1 < u32(value_82 - value_4 >> 3)) {
            const s32 value_42 = self->field_4;
            local.field_4 = value_42;
            const s32 value3 = value_42 + s32(arg1 * 8);
            exe::function_766790(self, &local, self, value3, self, value_82);
        }
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::function_766E30), "auto_shared_containers", "PairVector_Resize", GAME_MEMBER(PairVector_Resize)},
};
const bool installed = install(rows);
}  // namespace
}
