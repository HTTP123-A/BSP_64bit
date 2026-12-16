// xweapons803480e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons803480e_calls.h"

namespace game::xweapons803480e {
namespace {
// 803480
bool MRTGun_HandleNetworkMessage(RapidTurningGun* self, Object_2* object) {
    if (object->field_10 != 175) return exe::Gun_HandleNetworkMessage(self, object);
    callVirtual(self, 122 /* SetTriggerHeld */, {object->field_20});
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::MRTGun_HandleNetworkMessage), "auto_weapons", "MRTGun_HandleNetworkMessage", GAME_MEMBER(MRTGun_HandleNetworkMessage)},
};
const bool installed = install(rows);
}  // namespace
}
