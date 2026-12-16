// xshared657465m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared657465m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared657465m {
namespace {
// 657465
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_657465(Cpu& c) {
    using namespace plain;
    const u32 entry = c.esp;
    c.esp = entry + 4; return;
}

// 65BE80
void HudSupportManagerScreen_SetTrackedUnitTarget(HudSupportManagerScreen* self, Object_3* unit2) {
    if (unit2 && callVirtual<bool>(unit2, 23, {2})) {
        auto* result = callVirtual<Observer*>(unit2, 80);
        auto* observer_14 = self->field_208.observer_14.get();
        auto* object = &self->field_208;
        if (observer_14 != result) {
            if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
            object->observer_14.address = addressOf(result);
            if (result) exe::Observer_RegisterPair(result, object);
        }
    }
    else {
        auto* observer_142 = self->field_208.observer_14.get();
        auto* object2 = &self->field_208;
        if (observer_142) {
            exe::Observer_UnregisterPair(observer_142, object2);
            object2->observer_14.address = 0;
        }
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_657465), "auto_mixed", "sub_657465", enter_657465},
    {EXE_ROW(fn::ai::BSP_HudSupportManagerScreen_SetTrackedUnitTarget), "auto_mixed", "HudSupportManagerScreen_SetTrackedUnitTarget", GAME_MEMBER(HudSupportManagerScreen_SetTrackedUnitTarget)},
};
extern "C" const x32::Fn k3a_0065BE80 = GAME_MEMBER(HudSupportManagerScreen_SetTrackedUnitTarget); extern "C" void k3_0065BE80(x32::Cpu& c) { k3a_0065BE80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
