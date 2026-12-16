// xweapons8562a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons8562a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons8562a0e {
namespace {
// 8562A0
void TorpedoProjectile_Destruct(TorpedoProjectile* self) {
    self->field_0 = kTable_TorpedoProjectile;
    self->field_10 = kTable_TorpedoProjectile_;
    self->field_24 = kTable_TorpedoProjectile__;
    self->field_170 = kTable_TorpedoProjectile___;
    self->field_1E4 = kTable_TorpedoProjectile____;
    self->field_310 = kTable_TorpedoProjectile_____;
    self->field_3E4 = kTable_TorpedoProjectile______;
    exe::TargetObserver_Destruct(&self->field_4FC);
    exe::ObserverLink_DestroyBase(&self->field_4E4);
    exe::BombProjectile_Destruct(self);
}

// 857160
// to polish: 2 places without a name
Observer* TorpedoCreateMessage_ApplyToEntity(SessionMessage* self, Object_5* object) {
    object->field_46C = self->field_120;
    Observer* child_128 = pointer<Observer>(self->field_128);
    Observer* observer{};
    if (u16(addressOf(child_128)) == 0) {
        observer = nullptr;
    }
    else {
        const s32 value2 = u16(addressOf(child_128));
        s32 value{};
        Object_8* object_8{};
        if (value2 >= g_F89A10) {
            value = value2 - g_F89A60;
            object_8 = g_F89AA8.get();
        }
        else {
            value = value2 - g_F89A0C;
            object_8 = g_F89A54.get();
        }
        observer = pointer<Observer>(at<s32>(object_8, value * 16 + 12));
        child_128 = observer;
    }
    auto* observer_14 = object->field_4E4.observer_14.get();
    auto* object2 = &object->field_4E4;
    if (observer_14 != observer) {
        if (observer_14) child_128 = exe::Observer_UnregisterPair(observer_14, object2);
        object2->observer_14.address = addressOf(observer);
        if (observer) {
            auto* registerPair = exe::Observer_RegisterPair(observer, object2);
            return registerPair;
        }
    }
    return child_128;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_TorpedoProjectile_Destruct), "auto_weapons", "TorpedoProjectile_Destruct", GAME_MEMBER(TorpedoProjectile_Destruct)},
    {EXE_ROW(fn::weapons::TorpedoCreateMessage_ApplyToEntity), "auto_weapons", "TorpedoCreateMessage_ApplyToEntity", GAME_MEMBER(TorpedoCreateMessage_ApplyToEntity)},
};
extern "C" const x32::Fn k3a_008562A0 = GAME_MEMBER(TorpedoProjectile_Destruct); extern "C" void k3_008562A0(x32::Cpu& c) { k3a_008562A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
