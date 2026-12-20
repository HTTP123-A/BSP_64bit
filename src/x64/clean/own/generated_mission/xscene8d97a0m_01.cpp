// xscene8d97a0m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8d97a0m_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8d97a0m {
namespace {
// 8E8A30
void PowerUpManager_RemoveItemsBoundTo(PowerUpManager* self, Object_4* binding) {
    auto* object = &self->field_20;
    s32 value = 0;
    Object_7* child_0{};
    PowerupItem* powerupItem{};
    bool leave{};
    for (;;) {
        child_0 = object->field_4->field_0.get();
        for (;;) {
            leave = false;
            if (child_0 == object->field_4.get()) break;
            powerupItem = &child_0->field_8;
            if (child_0->field_8.binding.get() == binding) {
                leave = true;
                break;
            }
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            child_0 = child_0->field_0.get();
        }
        if (leave) break;
        ++value;
        object = advance(object, 12);
        if (value >= 8) return;
    }
    exe::PowerupItem_ReleaseModifiers(powerupItem);
    if (g_E188A8->field_1FE4 == 1) {
        struct { SessionMessage67 part; u8 rest[12]; } sessionMessage67_{};
        SessionMessage67& sessionMessage67 = sessionMessage67_.part;
        const s32 constructFromClass = exe::SessionMessage67_ConstructFromClass(&sessionMessage67, value, powerupItem, 2, powerupItem->binding->field_4, 0);
        exe::function_76A9F0(&g_E188A8->field_1EF0, constructFromClass, 0);
        sessionMessage67.field_0 = kText__0Xv;
        sessionMessage67.field_1C.destroy();
        sessionMessage67.field_0 = kTable_SessionMessageRoot;
    }
    if (powerupItem->cls->field_8 == 2) {
        auto* object2 = &self->field_84;
        s32 value2 = 16;
        Object_11* child_02{};
        for (;;) {
            for (child_02 = object2->field_0->field_0.get(); child_02 != object2->field_0.get(); child_02 = child_02->field_0.get()) {
                if (child_02->powerupItem_8.get() == powerupItem) {
                    checked::checkIterator(child_02 != object2->field_0.get());
                    child_02->powerupItem_8.address = 0;
                }
                checked::checkIterator(child_02 != object2->field_0.get());
            }
            object2 = advance(object2, 12);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    bool erase = child_0 != object->field_4.get();
    if (!erase) {
        checked::checkIterator(false);
        erase = child_0 != object->field_4.get();
    }
    if (erase) {
        (*child_0->field_4.get()).address = child_0->field_0.address;
        child_0->field_0->field_4.address = child_0->field_4.address;
        auto* child_1C = child_0->field_1C.get();
        auto* child_03 = child_1C->field_0.get();
        child_1C->field_0.address = addressOf(child_1C);
        auto* child_1C2 = child_0->field_1C.get();
        child_1C2->field_4.address = addressOf(child_1C2);
        child_0->field_20 = 0;
        if (child_03 != child_0->field_1C.get()) {
            for (;;) {
                auto* child_04 = child_03->field_0.get();
                exe::free(child_03);
                if (child_04 == child_0->field_1C.get()) break;
                child_03 = child_04;
            }
        }
        exe::free(child_0->field_1C);
        child_0->field_1C.address = 0;
        exe::free(child_0);
        --object->field_8;
    }
    auto* object_13 = g_E198C4.get();
    if (object_13) {
        auto* hudPowerupManagerScreen_C0 = object_13->hudPowerupManagerScreen_C0.get();
        if (hudPowerupManagerScreen_C0->field_5 == 0) return;
        exe::HudPowerupManagerScreen_RebuildLists(hudPowerupManagerScreen_C0);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_PowerUpManager_RemoveItemsBoundTo), "auto_mission", "PowerUpManager_RemoveItemsBoundTo", GAME_MEMBER(PowerUpManager_RemoveItemsBoundTo)},
};
extern "C" const x32::Fn k3a_008E8A30 = GAME_MEMBER(PowerUpManager_RemoveItemsBoundTo); extern "C" void k3_008E8A30(x32::Cpu& c) { k3a_008E8A30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
