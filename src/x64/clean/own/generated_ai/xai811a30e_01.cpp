// xai811a30e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai811a30e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai811a30e {
namespace {
// 811A30
float Unit_TurnCircleRadiusAtThrottle(Unit* self, float x1) {
    auto* gameplayModifiers = g_F88C30.get();
    if (!gameplayModifiers) return exe::ShipClass_TurnCircleRadiusAtThrottle(self->unitClass, x1);
    auto* unitClass = self->unitClass.get();
    float productForUnit{};
    if (g_E0C978 != 0 && gameplayModifiers->field_C4 != 0) {
        productForUnit = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 5, self);
    }
    else {
        productForUnit = 1.0f;
    }
    return exe::ShipClass_TurnCircleRadiusAtThrottle(unitClass, x1) / productForUnit;
}

// 811D10
void UnitAiOrderSlot_Copy(UnitAiOrderSlot* self, Object_5* src) {
    self->distance40 = src->field_0;
    self->heading44 = src->field_4;
    self->distance48 = src->field_8;
    self->field_C = src->field_C;
    self->field_10 = src->field_10;
    self->field_14 = src->field_14;
    self->field_18 = src->field_18;
    self->field_1C = src->field_1C;
    self->field_20 = src->field_20;
    self->field_24 = src->field_24;
    self->field_28 = src->field_28;
    self->field_2C = src->field_2C;
    self->field_30 = src->field_30;
    self->field_34 = src->field_34;
    self->field_38 = src->field_38;
    self->field_3C = src->field_3C;
}

// 811D80
float UnitAiOrder_TurnLimitAt(UnitAiOrder* self, Object_7* object) {
    float global_E0E304 = g_E0E304;
    if (self->field_14 != 0) {
        const float x = self->field_18 - object->field_0;
        const float x2 = self->field_1C - object->field_4;
        if (4e+02f > x * x + x2 * x2) {
            auto* p = &self->field_10;
            if (0.0f > self->field_10) {
                global_E0E304 = -exe::Math_ClampFloatByRef(self, p, &self->field_C);
            }
            else {
                global_E0E304 = exe::Math_ClampFloatByRef(self, &self->field_C, p);
            }
        }
    }
    if (self->field_30 != 0) {
        const float x3 = self->field_34 - object->field_0;
        const float x4 = self->field_38 - object->field_4;
        if (4e+02f > x3 * x3 + x4 * x4) {
            auto* p2 = &self->field_2C;
            if (0.0f > self->field_2C) return -exe::Math_ClampFloatByRef(self, p2, &self->field_28);
            const float clampFloatByRef = exe::Math_ClampFloatByRef(self, &self->field_28, p2);
            return clampFloatByRef;
        }
    }
    return global_E0E304;
}

// 812C90
bool ShipUnit_IsPointOutsideAvoidZones(SubmarineUnit* self, Vec3* to) {
    auto* shipClass_538 = self->shipClass_538.get();
    Object_9 local{};
    local.field_0 = to->x;
    local.field_4 = to->z;
    return exe::AvoidZoneGroup_ZoneContainingPoint(exe::ShipClass_NavigationGroupAtDepth(shipClass_538, 0), &local) == 0;
}

// 835940
void WeaponDirector_SendTorpedoAvoidanceMessage(WeaponDirector* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 90);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_WeaponDirector;
    sessionMessage.entries = 7;
    sessionMessage.field_24 = u8(arg1);
    exe::Session_RouteMessage(self->session_34, &sessionMessage, 7, 0);
}

// 8359C0
void WeaponDirector_SendShipCollisionAvoidanceMessage(WeaponDirector* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 90);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_WeaponDirector;
    sessionMessage.entries = 8;
    sessionMessage.field_24 = u8(arg1);
    exe::Session_RouteMessage(self->session_34, &sessionMessage, 7, 0);
}

// 835A40
void WeaponDirector_SendLandCollisionAvoidanceMessage(WeaponDirector* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 90);
    sessionMessage.name = 0;
    sessionMessage.field_1A = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.direction = 0;
    sessionMessage.vtable = kTable_WeaponDirector;
    sessionMessage.entries = 9;
    sessionMessage.field_24 = u8(arg1);
    exe::Session_RouteMessage(self->session_34, &sessionMessage, 7, 0);
}

// 85C910
bool Math_BoxMeetsSegment2D(Math* self, Object_14* maximum, Object_15* b0, Object_16* b1) {
    const float x_0 = b1->field_0;
    const float x_02 = b0->field_0;
    const u32 value = bitsOf((x_0 - x_02) * 0.5f);
    const float x_03 = maximum->field_0;
    const float x_04 = self->field_0;
    const s32 value2 = value & 0x7FFFFFFFu;
    const float x = (x_03 - x_04) * 0.5f;
    const float x2 = (x_0 + x_02 - (x_04 + x_03)) * 0.5f;
    if (!(std::fabs(x2) > floatOf(value2) + x)) {
        const float x_4 = b1->field_4;
        const float x_42 = b0->field_4;
        const float x3 = (x_4 - x_42) * 0.5f;
        const float x_43 = maximum->field_4;
        const float x_44 = self->field_4;
        const float x4 = 0.5f * (x_4 + x_42 - (x_44 + x_43));
        const float x5 = std::fabs(x3);
        const float x6 = (x_43 - x_44) * 0.5f;
        if (!(std::fabs(x4) > x5 + x6) && !(std::fabs(x4 * floatOf(value) - x2 * x3) > x5 * x + x6 * floatOf(value2))) return true;
    }
    return false;
}

// 861CD0
void UnitGunneryAi_SetArtilleryGroupAllowed(UnitGunneryAi* self, s32 allowed) {
    const s32 value = u8(allowed);
    auto* p = pointer<s32>(game::exe::var::categories::artillery);
    s32 value2 = 0;
    while (table_E0A4F8[value2] < 12) {
        auto* p2 = &self->items_80[*p];
        if (u8(value) == 0) {
            *p2 &= 0xFFFFFFFDu;
        }
        else {
            *p2 |= 2;
        }
        ++value2;
        p = pointer<s32>(value2 * 4 + game::exe::var::categories::artillery);
    }
}

// 861D20
void UnitGunneryAi_SetAaGroupAllowed(UnitGunneryAi* self, s32 allowed) {
    const s32 value = u8(allowed);
    auto* p = pointer<s32>(game::exe::var::categories::antiAir);
    s32 value2 = 0;
    while (table_E0A510[value2] < 12) {
        auto* p2 = &self->items_80[*p];
        if (u8(value) == 0) {
            *p2 &= 0xFFFFFFFEu;
        }
        else {
            *p2 |= 1;
        }
        ++value2;
        p = pointer<s32>(value2 * 4 + game::exe::var::categories::antiAir);
    }
}

// 861D70
void UnitGunneryAi_SetTorpedoGroupAllowed(UnitGunneryAi* self, s32 allowed) {
    const s32 value = u8(allowed);
    auto* p = pointer<s32>(game::exe::var::categories::torpedoes);
    s32 value2 = 0;
    while (table_E0A520[value2] < 12) {
        const s32 p2 = *p;
        if (u8(value) == 0) {
            self->items_80[p2] = 0u;
        }
        else {
            self->items_80[p2] = 3u;
        }
        ++value2;
        p = pointer<s32>(value2 * 4 + game::exe::var::categories::torpedoes);
    }
    self->field_77 = u8(value);
}

// 862440
bool Entity_UnitAiSuppressesGunnery(Entity* self) {
    if (callVirtual<s32>(self, 80) != 0) {
        auto* result = callVirtual<Object_19*>(self, 80);
        if (result->field_1D4 != 0) return true;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unit::turnCircleRadiusAtThrottle), "auto_ai", "Unit_TurnCircleRadiusAtThrottle", GAME_MEMBER(Unit_TurnCircleRadiusAtThrottle)},
    {EXE_ROW(fn::unitAiOrderSlot::copy), "auto_ai", "UnitAiOrderSlot_Copy", GAME_MEMBER(UnitAiOrderSlot_Copy)},
    {EXE_ROW(fn::other::BSP_UnitAiOrder_TurnLimitAt), "auto_ai", "UnitAiOrder_TurnLimitAt", GAME_MEMBER(UnitAiOrder_TurnLimitAt)},
    {EXE_ROW(fn::ai::ShipUnit_IsPointOutsideAvoidZones), "auto_ai", "ShipUnit_IsPointOutsideAvoidZones", GAME_MEMBER(ShipUnit_IsPointOutsideAvoidZones)},
    {EXE_ROW(fn::weaponDirector::sendTorpedoAvoidanceMessage), "auto_ai", "WeaponDirector_SendTorpedoAvoidanceMessage", GAME_MEMBER(WeaponDirector_SendTorpedoAvoidanceMessage)},
    {EXE_ROW(fn::weaponDirector::sendShipCollisionAvoidanceMessage), "auto_ai", "WeaponDirector_SendShipCollisionAvoidanceMessage", GAME_MEMBER(WeaponDirector_SendShipCollisionAvoidanceMessage)},
    {EXE_ROW(fn::weaponDirector::sendLandCollisionAvoidanceMessage), "auto_ai", "WeaponDirector_SendLandCollisionAvoidanceMessage", GAME_MEMBER(WeaponDirector_SendLandCollisionAvoidanceMessage)},
    {EXE_ROW(fn::other::BSP_Math_BoxMeetsSegment2D), "auto_ai", "Math_BoxMeetsSegment2D", GAME_REGISTERS(Math_BoxMeetsSegment2D)},
    {EXE_ROW(fn::commander::allowArtillery), "auto_ai", "UnitGunneryAi_SetArtilleryGroupAllowed", GAME_MEMBER(UnitGunneryAi_SetArtilleryGroupAllowed)},
    {EXE_ROW(fn::commander::allowAntiAir), "auto_ai", "UnitGunneryAi_SetAaGroupAllowed", GAME_MEMBER(UnitGunneryAi_SetAaGroupAllowed)},
    {EXE_ROW(fn::commander::allowTorpedoes), "auto_ai", "UnitGunneryAi_SetTorpedoGroupAllowed", GAME_MEMBER(UnitGunneryAi_SetTorpedoGroupAllowed)},
    {EXE_ROW(fn::weapons::BSP_Entity_UnitAiSuppressesGunnery), "auto_ai", "Entity_UnitAiSuppressesGunnery", GAME_MEMBER(Entity_UnitAiSuppressesGunnery)},
};
extern "C" const x32::Fn k3a_00811A30 = GAME_MEMBER(Unit_TurnCircleRadiusAtThrottle); extern "C" void k3_00811A30(x32::Cpu& c) { k3a_00811A30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00811D80 = GAME_MEMBER(UnitAiOrder_TurnLimitAt); extern "C" void k3_00811D80(x32::Cpu& c) { k3a_00811D80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00862440 = GAME_MEMBER(Entity_UnitAiSuppressesGunnery); extern "C" void k3_00862440(x32::Cpu& c) { k3a_00862440(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00811D10 = GAME_MEMBER(UnitAiOrderSlot_Copy); extern "C" void k3_00811D10(x32::Cpu& c) { k3a_00811D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085C910 = GAME_REGISTERS(Math_BoxMeetsSegment2D); extern "C" void k3_0085C910(x32::Cpu& c) { k3a_0085C910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
