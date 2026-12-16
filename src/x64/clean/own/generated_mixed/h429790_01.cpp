// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h429790_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h429790 {
namespace {
// 429790
void BitCursor_WriteNumericFloatArray(BitCursor* self, s32* values, u32 count, s32 zero, s32 isSigned, float scale, s32 width) {
    for (u32 i = 0u; i < count; ++i) exe::BitCursor_WriteNumericFloat(self, values[i], zero, isSigned, scale, width);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_WriteNumericFloatArray), "auto_mixed", "BitCursor_WriteNumericFloatArray", GAME_MEMBER(BitCursor_WriteNumericFloatArray)},
};
extern "C" const x32::Fn k3a_00429790 = GAME_MEMBER(BitCursor_WriteNumericFloatArray); extern "C" void k3_00429790(x32::Cpu& c) { k3a_00429790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
