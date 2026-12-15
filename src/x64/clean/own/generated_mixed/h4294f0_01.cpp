// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h4294f0_calls.h"

namespace game::h4294f0 {
namespace {
// 4294F0
void BitCursor_ReadNumericFloatArray(BitCursor* self, s32 values, u32 count, s32 zero, s32 isSigned, float scale, s32 width) {
    for (u32 i = 0; i < count; ++i) exe::BitCursor_ReadNumericFloat(self, values + 4 * i, zero, isSigned, scale, width);
}

x32::Rep rows[] = {
    {0x4294F0, "auto_mixed", "BitCursor_ReadNumericFloatArray", GAME_MEMBER(BitCursor_ReadNumericFloatArray)},
};
const bool installed = install(rows);
}  // namespace
}
