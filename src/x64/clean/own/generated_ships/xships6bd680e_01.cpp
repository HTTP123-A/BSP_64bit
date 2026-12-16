// xships6bd680e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships6bd680e_calls.h"

namespace game::xships6bd680e {
namespace {
// 6BD680
void LandingSlotMessage_Write(LandingSlotMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, part<u8>(self->field_1C.field_0, 0));
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_20, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_24, 4);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_28, 10);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_2C, 6);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->field_30, 4);
    const bool yes = self->field_34 != 0;
    exe::BitCursor_WriteBoolean(bitCursor, (addressOf(bitCursor) & 0xFFFFFF00u) | yes);
    if (yes) exe::BitCursor_WriteWordBits(bitCursor, self->field_34, 12);
}

// 6BD710
void LandingSlotMessage_Read(LandingSlotMessage* self, s32 arg1) {
    Object_2 local{};
    local.field_0 = arg1;
    const s32 value_0 = local.field_0;
    exe::SessionMessage_ReadExtendedHeader(self, value_0);
    BitCursor* bitCursor = pointer<BitCursor>(value_0 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_20, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_24, 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_28, 10);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_2C, 6);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->field_30, 4);
    exe::BitCursor_ReadBoolean(bitCursor, &local);
    if (part<u8>(local.field_0, 0) == 0) {
        self->field_34 = 0;
        return;
    }
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_34, 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LandingSlotMessage_Write), "auto_ships", "LandingSlotMessage_Write", GAME_MEMBER(LandingSlotMessage_Write)},
    {EXE_ROW(fn::ships::LandingSlotMessage_Read), "auto_ships", "LandingSlotMessage_Read", GAME_MEMBER(LandingSlotMessage_Read)},
};
const bool installed = install(rows);
}  // namespace
}
