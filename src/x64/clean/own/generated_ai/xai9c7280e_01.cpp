// xai9c7280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9c7280e_calls.h"

namespace game::xai9c7280e {
namespace {
// 9C7280
BotTaskDiveBomb* function_9C7280(BotTaskDiveBomb* self, s32 extra, u32 arg1) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9C7800
void BotStateDiveBombTurnDown_SetRollDirection(BotStateDiveBombTurnDown* self, s32 arg1) {
    const float x = arg1 < 0 ? -1.0f : 1.0f;
    self->field_18 = exe::Random_UniformFloatRange(1, s32(floatBits(0.8f)), 1.0f) * x;
}

// 9C7850
u8 BotStateDiveBombAimGlide_OutOfBombs(BotStateDiveBombAimGlide* self) {
    return u8(u8(exe::WeaponController_HasGeneralBombOrdnance(self->field_4->weaponController_4, 0) ? -1 : 0) + 1);
}

// 9C7900
bool BotTaskDiveBomb_HitNotice(BotTaskDiveBomb* self, u32) {
    self->field_4BC = 0.0f;
    return true;
}

// 9C7910
bool BotTaskDiveBomb_IsAttackingState(BotTaskDiveBomb* self, void* to) {
    if (to != &self->field_734 && to != &self->field_754 && to != &self->field_664 && to != &self->field_778 && to != &self->field_704 && to != &self->field_5C4 && to != &self->field_7BC && to != &self->field_79C) {
        return false;
    }
    return true;
}

// 9C79A0
s32 Static00E08F20_Get() {
    return s32(game::exe::var::ai::cmdBomb);
}

// 9C79C0
s32 BotTaskDiveBomb_GetName() {
    return kText_DiveBomb;
}

// 9C7A70
BotTaskDiveBomb* function_9C7A70(BotTaskDiveBomb* self, u32 arg1) {
    auto* botTaskDiveBomb = advance(self, -1244);
    exe::BotTaskDiveBomb_DestructBody(botTaskDiveBomb);
    if (arg1 & 1) exe::free(botTaskDiveBomb);
    return botTaskDiveBomb;
}

// 9C7EA0
bool BotStateDiveBombTurnDown_IsComplete(BotStateDiveBombTurnDown* self) {
    auto* child_4 = self->field_4->field_4.get();
    float x_C68 = child_4->field_C68;
    const float x_C64 = child_4->field_C64;
    if (!(x_C68 > 0.0f)) x_C68 = -0.0f - x_C68;
    if (!(-1.3f > x_C64) && (!(-1.0f > x_C64) || !(x_C68 > 2.3561945f))) return false;
    return true;
}

// 9C7F00
bool BotStateDiveBombGoAway_IsComplete(BotStateDiveBombGoAway* self) {
    auto* child_4 = self->field_4.get();
    float x = self->field_20 * 0.9f;
    float x_398 = child_4->field_C->field_398;
    const float x2 = child_4->field_AC + child_4->field_50;
    if (x_398 > x2) x_398 = x2;
    auto* child_C = child_4->field_C.get();
    if (child_C->field_369 != 0 && g_E17BF2 != 0) {
        if (child_4->field_D1 == 0) return false;
        x = 0.9f * x;
    }
    if (!(child_4->field_BC > x)) return false;
    auto* entityPose_4 = child_4->entityPose_4.get();
    if (entityPose_4->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_4, child_C);
    if (!(entityPose_4->field_100 > x_398 - 1e+02f)) return false;
    return true;
}

// 9C8060
s32 BotTaskDiveBomb_IsCommandStillValid(BotTaskDiveBomb* self) {
    auto* child_404 = self->field_404.get();
    if (!child_404) return 2;
    auto* result = callVirtual<WeaponDirector*>(child_404, 69);
    if (result && (exe::WeaponDirector_CurrentCommand(result) == game::exe::var::ai::cmdBomb || exe::WeaponDirector_CurrentCommand(result) == game::exe::var::attackMoveOrder)) {
        const s32 resolveObject = exe::CommandTarget_ResolveObject(exe::EntityCommand_ActiveTargetDescriptor(result));
        const s32 value_440 = self->field_440;
        if (value_440 == 0 || resolveObject == value_440) return 1;
    }
    return 0;
}

// 9C80D0
void BotTaskDiveBomb_DebugDraw(BotTaskDiveBomb* self) {
    exe::function_99B6E0();
    const u32 global_F8A5B8 = g_F8A5B8;
    if (!(global_F8A5B8 & 1)) {
        const u32 value = global_F8A5B8 | 1;
        g_F8A5B8 = value;
        g_F8A5A8 = 1.0f;
        g_F8A5AC = 0.0f;
        g_F8A5B0 = 0.0f;
        g_F8A5B4 = 1.0f;
        if (!(value & 1)) {
            g_F8A5B8 = value | 1;
            g_F8A5A8 = 1.0f;
            g_F8A5AC = 0.0f;
            g_F8A5B0 = 0.0f;
            g_F8A5B4 = 1.0f;
        }
    }
    exe::DebugDraw_WireSphereMarker(&self->field_4D0, game::exe::var::data::data_F8A5A8, 1e+01f, game::exe::var::data::data_F8A5A8, 0);
    const u32 global_F8A5A4 = g_F8A5A4;
    if (!(global_F8A5A4 & 1)) {
        const u32 value2 = global_F8A5A4 | 1;
        g_F8A5A4 = value2;
        g_F8A594 = 1.0f;
        g_F8A598 = 1.0f;
        g_F8A59C = 1.0f;
        g_F8A5A0 = 1.0f;
        if (!(value2 & 1)) {
            g_F8A5A4 = value2 | 1;
            g_F8A594 = 1.0f;
            g_F8A598 = 1.0f;
            g_F8A59C = 1.0f;
            g_F8A5A0 = 1.0f;
        }
    }
    u32 local[3]{};
    exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(*self->field_3F8.get()), &self->field_3F8, {local}), game::exe::var::data::data_F8A594, 1e+01f, game::exe::var::data::data_F8A594, 0);
}

// ---- functions whose arguments come in registers
void enter_9C7280(Cpu& c) { enterPrivate(c, 1, [&] { return function_9C7280(incoming<BotTaskDiveBomb*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::AI::fn_9C7280), "auto_ai", "function_9C7280", enter_9C7280},
    {EXE_ROW(fn::ai::BotStateDiveBombTurnDown_SetRollDirection), "auto_ai", "BotStateDiveBombTurnDown_SetRollDirection", GAME_MEMBER(BotStateDiveBombTurnDown_SetRollDirection)},
    {EXE_ROW(fn::ai::BotStateDiveBombAimGlide_OutOfBombs), "auto_ai", "BotStateDiveBombAimGlide_OutOfBombs", GAME_MEMBER(BotStateDiveBombAimGlide_OutOfBombs)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_HitNotice), "auto_ai", "BotTaskDiveBomb_HitNotice", GAME_MEMBER(BotTaskDiveBomb_HitNotice)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_IsAttackingState), "auto_ai", "BotTaskDiveBomb_IsAttackingState", GAME_MEMBER(BotTaskDiveBomb_IsAttackingState)},
    {EXE_ROW(fn::ai::Static00E08F20_Get), "auto_ai", "Static00E08F20_Get", GAME_STDCALL(Static00E08F20_Get)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_GetName), "auto_ai", "BotTaskDiveBomb_GetName", GAME_STDCALL(BotTaskDiveBomb_GetName)},
    {EXE_ROW(fn::ai::function_9C7A70), "auto_ai", "function_9C7A70", GAME_MEMBER(function_9C7A70)},
    {EXE_ROW(fn::ai::BotStateDiveBombTurnDown_IsComplete), "auto_ai", "BotStateDiveBombTurnDown_IsComplete", GAME_MEMBER(BotStateDiveBombTurnDown_IsComplete)},
    {EXE_ROW(fn::ai::BotStateDiveBombGoAway_IsComplete), "auto_ai", "BotStateDiveBombGoAway_IsComplete", GAME_MEMBER(BotStateDiveBombGoAway_IsComplete)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_IsCommandStillValid), "auto_ai", "BotTaskDiveBomb_IsCommandStillValid", GAME_MEMBER(BotTaskDiveBomb_IsCommandStillValid)},
    {EXE_ROW(fn::ai::BotTaskDiveBomb_DebugDraw), "auto_ai", "BotTaskDiveBomb_DebugDraw", GAME_MEMBER(BotTaskDiveBomb_DebugDraw)},
};
const bool installed = install(rows);
}  // namespace
}
