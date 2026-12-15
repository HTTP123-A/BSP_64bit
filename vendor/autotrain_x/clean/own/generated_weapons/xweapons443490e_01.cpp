// xweapons443490e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons443490e_calls.h"

namespace game::xweapons443490e {
namespace {
// 443490
Object_2* DeviceClass_ResolveAndActivate(DeviceClass* self, s32 extra) {
    auto* resolveFromLua = exe::DeviceClass_ResolveFromLua(self, extra);
    if (resolveFromLua && resolveFromLua->field_44 == 0) {
        callVirtual(resolveFromLua, 4, {0});
        callVirtual(resolveFromLua, 5);
    }
    return resolveFromLua;
}

x32::Rep rows[] = {
    {0x443490, "auto_weapons", "DeviceClass_ResolveAndActivate", GAME_REGISTERS(DeviceClass_ResolveAndActivate)},
};
const bool installed = install(rows);
}  // namespace
}
