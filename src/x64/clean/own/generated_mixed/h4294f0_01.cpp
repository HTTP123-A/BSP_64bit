// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h4294f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4294f0 {
namespace {
// 4294F0
void BitCursor_ReadNumericFloatArray(BitCursor* self, s32 values, u32 count, s32 zero, s32 isSigned, float scale, s32 width) {
    for (u32 i = 0; i < count; ++i) exe::BitCursor_ReadNumericFloat(self, values + 4 * i, zero, isSigned, scale, width);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_ReadNumericFloatArray), "auto_mixed", "BitCursor_ReadNumericFloatArray", GAME_MEMBER(BitCursor_ReadNumericFloatArray)},
};
extern "C" const x32::Fn k3a_004294F0 = GAME_MEMBER(BitCursor_ReadNumericFloatArray); extern "C" void k3_004294F0(x32::Cpu& c) { k3a_004294F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
