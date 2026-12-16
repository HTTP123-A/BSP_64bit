// xships9539e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships9539e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships9539e0e {
namespace {
// 9539E0
// to polish: 2 places without a name
bool ship_spectate_last_catapulted(Object_1* self) {
    const s32 value_630 = self->field_630;
    if (value_630 >= 0) {
        Object_2* object = pointer<Object_2>(at<s32>(self, value_630 * 24 + 1360));
        if (object) {
            if (!callVirtual<bool>(object, 23, {24})) {
                if (object->field_5C != 0 && object->field_5D == 0 && object->field_60 == 0 && object->field_5E == 0) {
                    exe::InGameHudRoot_SetSpectatedUnit(g_E198C4->inGameHudRoot_40, object);
                    return true;
                }
            }
            else {
                auto* unitInstance_3D0 = object->unitInstance_3D0.get();
                if (unitInstance_3D0 && exe::UnitInstance_IsAliveAndVisible(unitInstance_3D0)) {
                    exe::InGameHudRoot_SetSpectatedUnit(g_E198C4->inGameHudRoot_40, object);
                    return true;
                }
            }
        }
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ship_spectate_last_catapulted_009539e0), "auto_ships", "ship_spectate_last_catapulted", GAME_MEMBER(ship_spectate_last_catapulted)},
};
extern "C" const x32::Fn k3a_009539E0 = GAME_MEMBER(ship_spectate_last_catapulted); extern "C" void k3_009539E0(x32::Cpu& c) { k3a_009539E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
