// xweapons6e3ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e3ba0e_calls.h"

namespace game::xweapons6e3ba0e {
namespace {
// 6E3BA0
void multi_bomb_generate_message_write(GunFireMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteSignedDwordBits(bitCursor, self->field_1C, 8);
}

// 6E48A0
void bomb_platform_fire_message_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->direction);
    exe::BitCursor_WriteWordBits(bitCursor, self->entries, 12);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_3C, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_48, 3, 0, 1, 0x7f7fffff, 32);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::multi_bomb_generate_message_write), "auto_weapons", "multi_bomb_generate_message_write", GAME_MEMBER(multi_bomb_generate_message_write)},
    {EXE_ROW(fn::weapons::bomb_platform_fire_message_write), "auto_weapons", "bomb_platform_fire_message_write", GAME_MEMBER(bomb_platform_fire_message_write)},
};
const bool installed = install(rows);
}  // namespace
}
