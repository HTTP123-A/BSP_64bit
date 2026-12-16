// xweapons6e3b00e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e3b00e_calls.h"

namespace game::xweapons6e3b00e {
namespace {
// 6E3B00
void bomb_platform_reload_message_read(GunFireMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadSignedDword(bitCursor, &self->field_20, 6);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::bomb_platform_reload_message_read), "auto_weapons", "bomb_platform_reload_message_read", GAME_MEMBER(bomb_platform_reload_message_read)},
};
const bool installed = install(rows);
}  // namespace
}
