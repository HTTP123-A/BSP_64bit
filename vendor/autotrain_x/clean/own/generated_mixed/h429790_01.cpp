// by hand: fix_rest, 15.12.2026; the judge: proven
#include "h429790_calls.h"

namespace game::h429790 {
namespace {
// 429790
void BitCursor_WriteNumericFloatArray(BitCursor* self, s32* values, u32 count, s32 zero, s32 isSigned, float scale, s32 width) {
    for (u32 i = 0u; i < count; ++i) exe::BitCursor_WriteNumericFloat(self, values[i], zero, isSigned, scale, width);
}

x32::Rep rows[] = {
    {0x429790, "auto_mixed", "BitCursor_WriteNumericFloatArray", GAME_MEMBER(BitCursor_WriteNumericFloatArray)},
};
const bool installed = install(rows);
}  // namespace
}
