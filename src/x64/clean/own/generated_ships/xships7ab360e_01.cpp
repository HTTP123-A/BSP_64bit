// xships7ab360e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships7ab360e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships7ab360e {
namespace {
// 7AB360
// to polish: 14 places without a name
Object_5* MParatrooper_UpdateChuteAndTarget(MParatrooper* self, float x1) {
    auto* matrix = as<Matrix>(advance(self, -880));
    matrix->up = g_F8758C;
    matrix->field_14 = g_F87590;
    matrix->field_18 = g_F87594;
    exe::Matrix_OrthonormalizeFromRowYThenZ(matrix);
    if (self->field_74 == 0) {
        auto* child_80 = self->field_80.get();
        self->field_88 = 0.0f;
        self->field_A8 = 0;
        if (child_80) {
            auto* child_C = child_80->field_C.get();
            if (child_C) return callVirtual<Object_5*>(child_C, 9, {self->field_B8, 0, 1});
        }
        return child_80;
    }
    const s32 value_B4 = self->field_B4;
    self->field_B0 += x1;
    float local{};
    if (value_B4 == self->field_B8) {
        auto* entityPose = as<EntityPose>(advance(self, -996));
        if (at<u8>(self, -796) == 0) exe::EntityPose_RefreshWorld(entityPose, value_B4);
        const bool groundHeightAt = exe::World_GroundHeightAt(g_E188A8->world_19CC, &entityPose->field_FC, &local);
        if (0.0f > local) local = 0.0f;
        if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, groundHeightAt);
        if (self->field_84 >= entityPose->field_100 - local) {
            self->field_D0 = 0.0f;
            self->field_B4 = self->field_C0;
            self->field_88 = 1.0f;
        }
    }
    else if (value_B4 == self->field_C0 && (self->field_8C != 0 || self->field_8E != 0)) {
        self->field_B4 = at<s32>(self, 200);
        self->field_D0 = 0.0f;
    }
    if (g_E188A8->field_1FE4 != 2) {
        const s32 value_A8 = self->field_A8;
        if (value_A8 != 0) {
            auto* party_54 = pointer<Object_9>(value_A8)->party_54.get();
            Party* party = pointer<Party>(at<s32>(self, -912));
            if (party_54 == party) {
                exe::MissionEntity_Kill(advance(self, -996), 2);
            }
            else if (exe::Party_RelativeTo(party, party_54) == 1) {
                const s32 value_A82 = self->field_A8;
                local = at<float>(pointer<u8>(at<s32>(self, -208)), 252) - pointer<Object_9>(value_A82)->field_368;
                const float local2 = local;
                if (local2 > 0.0f) {
                    local = local2 * x1;
                    callVirtual(pointer<void>(value_A82), 107, {local});
                }
            }
        }
    }
    auto* result = call<Object_5*>(u32(at<s32>(pointer<u8>(at<s32>(self, -996)), 412)), advance(self, -996), {at<float>(pointer<u8>(at<s32>(self, -208)), 92) * x1});
    return result;
}

// 7AB7D0
void MParatrooper_SendCreateMessage(MParatrooper* self, s32 arg1) {
    SessionMessage sessionMessage{};
    exe::SessionMessage_BOMB_CREATE_Construct(&sessionMessage, 185, self->field_314->field_C, self);
    sessionMessage.field_120 = self->field_47C;
    sessionMessage.field_124 = self->field_480;
    const float x_484 = self->field_484;
    sessionMessage.vtable = kTable_SessionMessage;
    sessionMessage.field_128 = x_484;
    exe::Entity_SendMessageToPeer(self, arg1, &sessionMessage);
    sessionMessage.vtable = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 7AB8A0
void MParatrooper_SetLandingPosAdjust120(SessionMessage* self, MParatrooper* mParatrooper) {
    exe::MParatrooper_SetLandingPos(mParatrooper, &self->field_120);
}

// 7AB8C0
MParatrooper* MParatrooper_Construct(MParatrooper* self, s32 arg1) {
    exe::BombProjectile_Construct(self, arg1);
    self->field_0 = kTable_MParatrooper;
    self->field_10 = kTable_MParatrooper_;
    self->field_24 = kTable_MParatrooper__;
    self->field_170 = kTable_MParatrooper___;
    self->field_1E4 = kTable_MParatrooper____;
    self->field_310 = kTable_MParatrooper_____;
    self->field_3E4.prev = kTable_MParatrooper______;
    auto* singleton = exe::SoldierGlobals_GetSingleton(0);
    auto* singleton2 = exe::SoldierGlobals_GetSingleton(0);
    self->field_468 = exe::Random_UniformFloatRange(1, singleton2->field_14, singleton->field_18);
    self->field_470 = 0;
    self->field_471 = 0;
    self->field_472 = 0;
    self->field_478 = 0;
    self->field_48C = 0;
    self->field_490 = 0;
    self->field_458 = 0;
    self->field_488 = 0;
    self->field_46C = 0.0f;
    self->field_474 = 0.0f;
    self->field_C4 = 49;
    self->field_494 = 0.0f;
    self->mParatrooper_3DC.address = addressOf(self);
    self->field_4B8 = 8;
    return self;
}

// 7AC000
void MParatrooper_StepLanding(MParatrooper* self, s32 extra, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    if (self->field_470 == 0) {
        exe::Projectile_ExtrapolatePosition(self, local);
        if (self->field_472 == 0) {
            if (self->field_458 != 0) {
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, extra);
                const bool groundHeightAt = exe::World_GroundHeightAt(g_E188A8->world_19CC, &self->field_FC, &local);
                if (0.0f > local) {
                    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, groundHeightAt);
                    if (0.0f > self->field_100) self->field_472 = 1;
                }
                else {
                    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, groundHeightAt);
                    if (local >= self->field_100) {
                        self->field_470 = 1;
                        auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self);
                        const float x = worldPositionRefreshed->x;
                        const float local2 = local;
                        auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(self);
                        const float z = worldPositionRefreshed2->z;
                        self->field_A4 = x;
                        self->field_A8 = bitsOf(local2);
                        self->field_AC = z;
                        auto* worldPositionRefreshed3 = exe::EntityPose_GetWorldPositionRefreshed(self);
                        Vec3 place{};
                        if (exe::World_GroundNormalAt(g_E188A8->world_19CC, worldPositionRefreshed3, &place)) {
                            const float x2 = place.x * 0.0f + place.y + 0.0f * place.z;
                            if (x2 >= -1.0f && 1.0f >= x2) {
                                auto* singleton = exe::SoldierGlobals_GetSingleton(0);
                                if (std::acos(x2) > singleton->field_10) self->field_471 = 1;
                            }
                        }
                    }
                }
            }
        }
        else if (0.0f >= self->field_46C && g_E188A8->field_1FE4 != 2) exe::MissionEntity_Kill(self, 2);
    }
    else if (0.0f >= self->field_46C) {
        if (self->field_471 == 0) {
            if (self->field_478 == 0) {
                const s32 value_54 = self->field_54;
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, extra);
                const s32 nearestLandingSite = exe::CommandBuilding_FindNearestLandingSite(&self->field_FC, value_54, 0, &local);
                self->field_48C = nearestLandingSite;
                if (nearestLandingSite == 0) {
                    if (g_E188A8->field_1FE4 != 2) exe::MissionEntity_Kill(self, 2);
                }
                else {
                    self->field_490 = 1;
                    exe::FixedStepCallback_Register(&self->field_3E4, 0);
                }
            }
            if (self->field_474 >= self->field_314->field_F8 && g_E188A8->field_1FE4 != 2) exe::MissionEntity_Kill(self, 2);
        }
        else if (g_E188A8->field_1FE4 != 2) exe::MissionEntity_Kill(self, 2);
    }
}

// 803750
ReconTableScope* ReconTableScope_ConstructIndexed(ReconTableScope* self, Object_15* instance, s32 key) {
    self->vtable00 = kTable_ReconTableScope;
    self->field_4.address = addressOf(instance);
    const s32 value_4 = instance->field_4;
    exe::lua_checkstack(value_4, 2);
    exe::function_A67CD0(value_4, -1, key);
    const s32 result = exe::function_A675A0(value_4, -1);
    if (result == 0) {
        exe::function_A673E0(value_4, result - 2, result);
        exe::function_A67D10(value_4, 0, 0);
        exe::function_A67F00(value_4, -2, key);
        exe::function_A67CD0(value_4, -1, key);
    }
    return self;
}

// ---- functions whose arguments come in registers
void enter_7AC000(Cpu& c) { enterPrivate(c, 1, [&] { return MParatrooper_StepLanding(incoming<MParatrooper*>(c.ecx), incoming<s32>(c.eax), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::MParatrooper_UpdateChuteAndTarget), "auto_ships", "MParatrooper_UpdateChuteAndTarget", GAME_MEMBER(MParatrooper_UpdateChuteAndTarget)},
    {EXE_ROW(fn::ships::MParatrooper_SendCreateMessage), "auto_ships", "MParatrooper_SendCreateMessage", GAME_MEMBER(MParatrooper_SendCreateMessage)},
    {EXE_ROW(fn::ships::MParatrooper_SetLandingPosAdjust120), "auto_ships", "MParatrooper_SetLandingPosAdjust120", GAME_MEMBER(MParatrooper_SetLandingPosAdjust120)},
    {EXE_ROW(fn::units::paratrooper), "auto_ships", "MParatrooper_Construct", GAME_MEMBER(MParatrooper_Construct)},
    {s32(game::exe::fn::planes::BSP_MParatrooper_StepLanding), "auto_ships", "MParatrooper_StepLanding", enter_7AC000},
    {EXE_ROW(fn::other::BSP_ReconTableScope_ConstructIndexed), "auto_ships", "ReconTableScope_ConstructIndexed", GAME_MEMBER(ReconTableScope_ConstructIndexed)},
};
extern "C" const x32::Fn k3a_00803750 = GAME_MEMBER(ReconTableScope_ConstructIndexed); extern "C" void k3_00803750(x32::Cpu& c) { k3a_00803750(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
