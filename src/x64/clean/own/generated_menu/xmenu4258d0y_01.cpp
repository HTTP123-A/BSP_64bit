// xmenu4258d0y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu4258d0y_calls.h"

namespace game::xmenu4258d0y {
namespace {
// 4258D0
s32 AutoTest_WatchdogThread(u32) {
    auto* object_2 = g_1090AB0.get();
    Object_1 local{};
    local.field_0 = 900;
    local.field_4 = 0;
    local.field_8 = 1;
    local.field_C = 0;
    u32 local2[4]{};
    const s32 addInto = exe::ClockTimestamp_AddInto(game::exe::var::data::data_E08060, local2, &local);
    u32 local3[4]{};
    if (exe::ClockTimestamp_Less(callVirtual<ClockTimestamp*>(object_2, 8, {local3}), addInto)) {
        s32 addInto2{};
        Object_2* object_22{};
        do {
            call(imported(kImport_Sleep), 0, {1000});
            if (g_E1AE75 != 0) return 0;
            object_22 = g_1090AB0.get();
            local.field_0 = 900;
            local.field_4 = 0;
            local.field_8 = 1;
            local.field_C = 0;
            addInto2 = exe::ClockTimestamp_AddInto(game::exe::var::data::data_E08060, local2, &local);
        } while (exe::ClockTimestamp_Less(callVirtual<ClockTimestamp*>(object_22, 8, {local3}), addInto2));
    }
    const s32 fopen = exe::fopen(kText_crash_log, s32(game::exe::var::rdata::rdata_CE3A2C));
    if (fopen != 0) {
        exe::function_BF80FD(fopen, game::exe::var::rdata::rdata_CE3A14 /* "Timed out.\n" */);
        exe::function_BF8081(fopen);
    }
    const s32 result = call<s32>(imported(kImport_GetCurrentProcess), 0);
    call(imported(kImport_TerminateProcess), 0, {result, 3});
    return 0;
}

// 522F10
// to polish: 5 places without a name
void HudUnitPickScreen_ConsiderUnit(EntityPose* entityPose, Ref<Object_5>* to, float* to2, s32 arg4, Unit* unit2, Ref<EntityPose>* to3) {
    auto* object_7 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(object_7, object_7->field_18EC * 4 + 6348)), 40) * 52;
    auto* object = as<Object_8>(advance(entityPose, value + 488));
    s32 value_4{};
    if (entityPose->items_1F8[value] == 0) {
        value_4 = object->field_4;
    }
    else {
        value_4 = object->field_8;
    }
    if (value_4 < 2 || !exe::Unit_SensorsDetectUnit(unit2, entityPose, arg4)) return;
    const bool result = callVirtual<bool>(g_E188D8.get(), 23, {24});
    auto* object_9 = g_E188D8.get();
    const bool yes = result && object_9->field_379 != 0;
    auto* attackMoveColour = exe::HudUnitPick_AttackMoveColour(object_9, entityPose);
    Object_5* result2{};
    if (!yes) {
        Object_10* table = pointer<Object_10>(g_E188D8->table);
        const s32 result3 = callVirtual<s32>(attackMoveColour, 1);
        result2 = call<Object_5*>(u32(table->field_16C), g_E188D8, {result3, entityPose});
        if (u8(addressOf(result2)) == 0) return;
    }
    else {
        result2 = attackMoveColour;
    }
    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result2);
    const float screenCentreDistanceSq = exe::HudUnitPickScreen_ScreenCentreDistanceSq(&entityPose->field_FC);
    if (*to2 > screenCentreDistanceSq && exe::HudUnitPick_UnitInLineOfSight(entityPose)) {
        (*to3).address = addressOf(entityPose);
        (*to).address = addressOf(attackMoveColour);
        *to2 = screenCentreDistanceSq;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_AutoTest_WatchdogThread), "auto_menu", "AutoTest_WatchdogThread", GAME_STDCALL(AutoTest_WatchdogThread)},
    {EXE_ROW(fn::menu::HudUnitPickScreen_ConsiderUnit), "auto_menu", "HudUnitPickScreen_ConsiderUnit", GAME_STDCALL(HudUnitPickScreen_ConsiderUnit)},
};
const bool installed = install(rows);
}  // namespace
}
