// xweapons72b640e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons72b640e_calls.h"

namespace game::xweapons72b640e {
namespace {
// 72B640
void Gun_SendCreateMessage(TurningGunBase* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[288]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_GUN_CREATE_Construct(&sessionMessage, self->field_3F4->field_6C, self, self->field_38C));
    sessionMessage.vtable = kTable_SessionMessage;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::Gun_SendCreateMessage), "auto_weapons", "Gun_SendCreateMessage", GAME_MEMBER(Gun_SendCreateMessage)},
};
const bool installed = install(rows);
}  // namespace
}
