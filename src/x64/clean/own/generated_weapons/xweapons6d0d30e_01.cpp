// xweapons6d0d30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6d0d30e_calls.h"

namespace game::xweapons6d0d30e {
namespace {
// 6D0D30
s32 AirField_WeaponDirector(AirField* self) {
    return self->field_8C8;
}

// 6E0BE0
void kill_bullet_message_write(SessionMessage* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->direction, 3);
    exe::BitCursor_WriteUnsignedDwordBits(bitCursor, self->entries, 2);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, s32(floatBits(2.2e+04f)), 16);
    exe::BitCursor_WriteNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 2.0f, 10);
}

// 6E0C50
void kill_bullet_message_read(SessionMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->direction, 3);
    exe::BitCursor_ReadUnsignedDword(bitCursor, &self->entries, 2);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_24, 3, 0, 1, s32(floatBits(2.2e+04f)), 16);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->field_30, 3, 0, 1, 2.0f, 10);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::AirField_WeaponDirector), "auto_weapons", "AirField_WeaponDirector", GAME_MEMBER(AirField_WeaponDirector)},
    {EXE_ROW(fn::weapons::kill_bullet_message_write), "auto_weapons", "kill_bullet_message_write", GAME_MEMBER(kill_bullet_message_write)},
    {EXE_ROW(fn::weapons::kill_bullet_message_read), "auto_weapons", "kill_bullet_message_read", GAME_MEMBER(kill_bullet_message_read)},
};
const bool installed = install(rows);
}  // namespace
}
