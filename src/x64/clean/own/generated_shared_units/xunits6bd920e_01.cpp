// xunits6bd920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits6bd920e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout6bd920e {
namespace {
// 6BDBF0
// to polish: 2 places without a name
s32 UnitHandle_Resolve20(UnitHandle* self) {
    const s32 value_20 = self->field_20;
    if (value_20 >= g_F89A10) return at<s32>(g_F89AA8, (value_20 - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value_20 - g_F89A0C) * 16 + 12);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_UnitHandle_Resolve20_006bdbf0), "auto_shared_units", "UnitHandle_Resolve20", GAME_MEMBER(UnitHandle_Resolve20)},
};
extern "C" const x32::Fn k3a_006BDBF0 = GAME_MEMBER(UnitHandle_Resolve20); extern "C" void k3_006BDBF0(x32::Cpu& c) { k3a_006BDBF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
