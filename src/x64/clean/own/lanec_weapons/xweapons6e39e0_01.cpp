#include "own/planes/airframe.h"
// xweapons6e39e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6e39e0_calls.h"
#include "own/shared/attack_trace.h"

namespace game::xweapons6e39e0 {
namespace {
// 6E39E0
void gun_fire_message_read(GunFireMessage* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadWordBits(bitCursor, &self->field_20, 12);
}

// 6E3CB0
void function_6E3CB0(u32) {

}

// 6E3CC0
void function_6E3CC0(u32) {

}

// 6E3DA0
bool function_6E3DA0() {
    return true;
}

// 6E3DE0
void Stub_Ret4(u32) {

}

// 6E3DF0
void function_6E3DF0(u32) {

}

// 6E3E00
void function_6E3E00(u32) {

}

// 6E3E70
void MBombPlatform_AttachNextRound(MBombPlatform* self) {
    if (self->field_5D == 0) {
        if (g_E0AF20 == 0 || g_E188A8->field_1FE4 != 2) {
            const s32 value_54 = self->field_3C->field_54;
            auto* result = callVirtual<Projectile*>(self->field_3F8->field_34.get(), 8, {0, value_54, game::exe::var::nowhere, game::exe::var::data::data_F87598, 0, 0, 0});
            if (result) {
                auto* bombProjectile_CC = result->bombProjectile_CC.get();
                bombProjectile_CC->field_58 = self->field_3F0->field_58;
                bombProjectile_CC->field_54 = self->field_3F0->field_54;
                callVirtual(bombProjectile_CC, 43 /* EntitySetParent */, {self});
                auto* bindOwner = exe::Projectile_BindOwner(result, self->field_3F0);
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, bindOwner);
                result->field_60 = self->field_FC;
                result->field_64 = self->field_100;
                result->field_68 = self->field_104;
                result->field_6C = self->field_FC;
                result->field_70 = self->field_100;
                result->field_74 = self->field_104;
                if ((self->field_3F4->field_E4 != 0 || callVirtual<bool>(bombProjectile_CC, 23 /* IsKindOf */, {49})) && callVirtual<bool>(bombProjectile_CC, 23 /* IsKindOf */, {42})) {
                    exe::BombProjectile_SetVisible(bombProjectile_CC, 0);
                }
            }
        }
        --self->field_484;
    }
}

// 6E4360
bool MMultipleBombPlatform_IsBusy() {
    return false;
}

// 6E4380
Gun* function_6E4380(MMultipleBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -784));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6E4390
Gun* function_6E4390(MMultipleBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -16));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6E43A0
Gun* function_6E43A0(MMultipleBombPlatform* self, u32 arg1) {
    auto* gun = as<Gun>(advance(self, -36));
    exe::Gun_Destruct(gun);
    if (arg1 & 1) exe::free(gun);
    return gun;
}

// 6E47A0
s32 Matrix_GetAngleVector(Matrix* self, s32 extra) {
    exe::Matrix_ExtractNormalizedBasisAngles(self, extra, extra + 4, extra + 8);
    return extra;
}

// 6E47C0
GunFireMessage* function_6E47C0(GunFireMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6E4A00
SessionMessage* CompilerGlue_SessionMessage_CompilerScalarDelete(SessionMessage* self, u32 arg1) {
    self->vtable = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6E4A20
GunFireMessage* function_6E4A20(GunFireMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6E4A40
GunFireMessage* function_6E4A40(GunFireMessage* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 6E4D50
// to polish: block left with break, long
void MBombPlatform_Drop(MMultipleBombPlatform* self, s32 arg1, float x2, float x3) {
    auto* child_3F8 = self->field_3F8.get();
    Object_16 local{};
    PointEffect pointEffect{};
    Object_17 local2{};
    if (child_3F8->owner_C) {
        auto* owner_3F0 = self->owner_3F0.get();
        local.field_10 = 0;
        local.field_C = 0;
        local.field_8 = 1;
        local2.field_34 = 1.0f;
        local2.field_38 = 0.0f;
        local2.field_3C = 0.0f;
        local2.field_40 = 0.0f;
        local2.field_44 = 0.0f;
        local2.field_48 = 1.0f;
        local2.field_4C = 0.0f;
        local2.field_50 = 0.0f;
        local2.field_54 = 0.0f;
        local2.field_58 = 0.0f;
        local2.field_5C = 1.0f;
        local2.field_60 = 0.0f;
        local2.field_64 = 0.0f;
        local2.field_68 = 0.0f;
        local2.field_6C = 0.0f;
        local2.field_70 = 1.0f;
        const s32 value_4A4 = owner_3F0->field_4A4;
        local.field_4.address = addressOf(&local2.field_34);
        local.owner_0.address = addressOf(owner_3F0);
        local.owner_0.address = 0;
        auto* owner_C = child_3F8->owner_C.get();
        if (owner_C) {
            local.owner_0.address = addressOf(owner_C);
            hold(owner_C);
        }
        exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, local.owner_0, local.field_4, local.field_8, local.field_C, local.field_10);
        const s32 table = pointEffect.table;
        if (table != 0) part<u8>(pointer<EntityPose>(table)->field_8, 1) = 1;
        callVirtual(self->owner_3F0.get(), 128, {0, 0});
        const s32 table2 = pointEffect.table;
        if (table2 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {table2 + 4}) == 0) callVirtual(pointer<void>(table2), 0);
    }
    do {
        s32 value_48 = self->field_48;
        if (value_48 == 0) {
            if (!callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {15})) break;
        }
        else {
            bool leave = false;
            do {
                if (callVirtual<bool>(pointer<void>(value_48), 23, {42})) {
                    leave = true;
                    break;
                }
                value_48 = pointer<EntityPose>(value_48)->field_44;
            } while (value_48 != 0);
            if (!leave) {
                if (!callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {15})) break;
            }
            else {
                pointEffect.table = value_48;
                if (u8(arg1) == 0) {
                    auto* owner_3F02 = self->owner_3F0.get();
                    float x_4 = self->field_3F8->field_4;
                    PilotBot* pilotBot_DF4{};
                    if (owner_3F02 && callVirtual<bool>(owner_3F02, 23, {15})) {
                        pilotBot_DF4 = owner_3F02->pilotBot_DF4.get();
                    }
                    else {
                        pilotBot_DF4 = nullptr;
                        owner_3F02 = nullptr;
                    }
                    if (pilotBot_DF4) {
                        const s32 value_1B0 = owner_3F02->field_1B0;
                        if (value_1B0 == 8 || exe::PartySlot_IsAiHeld(value_1B0)) {
                            x_4 = exe::PilotBot_ThrowMul(pilotBot_DF4, self->field_3F8->field_34) * x_4;
                        }
                    }
                    local.field_10 = bitsOf(3.1415927f);
                    local.field_C = bitsOf(0.0f);
                    self->field_400 = exe::Random_UniformFloatRange(1, local.field_C, local.field_10);
                    local.field_10 = bitsOf(x_4);
                    local.field_C = bitsOf(0.0f);
                    local.field_10 = bitsOf(exe::Random_UniformFloatRange(1, local.field_C, local.field_10));
                    self->field_404 = exe::Math_TangentX87Float(local.field_10);
                }
                else {
                    self->field_400 = x2;
                    self->field_404 = x3;
                }
                const float x = float(std::sin(double(self->field_400)));
                local2.field_18 = self->field_400;
                const float x4 = float(std::cos(double(local2.field_18)));
                local2.field_18 = self->field_404;
                auto* child_3F82 = self->field_3F8.get();
                const float x_18 = local2.field_18;
                auto* owner_3F03 = self->owner_3F0.get();
                local2.field_24 = 1.0f;
                local2.field_1C = x4 * x_18;
                local2.field_20 = x_18 * -x;
                const float x_8 = child_3F82->field_8;
                auto* result = callVirtual<Vec3*>(owner_3F03, 13, {&local2});
                local2.field_C = result->x;
                local2.field_10 = result->y;
                local2.field_14 = result->z;
                const float x_10 = local2.field_10;
                const float x_C = local2.field_C;
                const float x_14 = local2.field_14;
                const float x5 = std::sqrt(x_10 * x_10 + x_C * x_C + x_14 * x_14);
                const float x6 = !(x5 > 0.0f) ? 0.0f : 1.0f / x5;
                auto* p = &self->field_4EC;
                const float x7 = x6 * local2.field_C;
                self->field_4EC.y = 0.0f;
                local2.field_28 = x7;
                local2.field_2C = local2.field_10 * x6;
                local2.field_30 = x6 * local2.field_14;
                p->x = local2.field_30;
                self->field_4EC.z = -local2.field_28;
                const float x8 = -x_8;
                local.field_10 = bitsOf(x_8);
                local.field_C = bitsOf(x8);
                const float uniformFloatRange = exe::Random_UniformFloatRange(1, local.field_C, local.field_10);
                local2.field_0 = p->x * uniformFloatRange;
                local2.field_4 = p->y * uniformFloatRange;
                local2.field_8 = uniformFloatRange * p->z;
                p->x = local2.field_0;
                p->y = local2.field_4;
                p->z = local2.field_8;
                local.field_10 = bitsOf(x_8 * 0.3f);
                local.field_C = bitsOf(x8 * 0.5f);
                const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, local.field_C, local.field_10);
                local2.field_0 = uniformFloatRange2 * local2.field_28;
                local2.field_4 = local2.field_2C * uniformFloatRange2;
                local2.field_8 = uniformFloatRange2 * local2.field_30;
                p->x = local2.field_0 + p->x;
                p->y += local2.field_4;
                p->z += local2.field_8;
                if (pointer<EntityPose>(value_48)->worldValid == 0) exe::EntityPose_RefreshWorld(value_48, 0);
                auto* result2 = callVirtual<Object_23*>(pointer<void>(value_48), 66);
                if (callVirtual<bool>(pointer<void>(value_48), 23, {51}) && 0.0f >= pointer<EntityPose>(value_48)->field_314->field_E0) {
                    local2.field_24 = 1.0f;
                    local2.field_20 = 1.0f;
                    local2.field_1C = 1.0f;
                    self->field_4EC.z = 0.0f;
                    self->field_4EC.y = 0.0f;
                    p->x = 0.0f;
                }
                if (g_F876A4 - self->field_480 > 0.3f) {
                    self->field_480 = g_F876A4;
                }
                else {
                    result2->field_45 = 0;
                }
                auto* result3 = callVirtual<PointEffect*>(result2, 13, {&local2.field_1C, p});
                auto* child_3F4 = self->field_3F4.get();
                if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result3);
                const float x_DC = child_3F4->field_DC;
                local2.field_0 = x_DC * self->field_DC;
                local2.field_4 = self->field_E0 * x_DC;
                local2.field_8 = x_DC * self->field_E4;
                result2->field_8 = local2.field_0 + result2->field_8;
                result2->field_C = local2.field_4 + result2->field_C;
                result2->field_10 += local2.field_8;
                auto* bombProjectile_CC = result2->bombProjectile_CC.get();
                const u32 setVisible = exe::BombProjectile_SetVisible(bombProjectile_CC, 1);
                PointEffect* pointEffect2 = pointer<PointEffect>((setVisible & 0xFFFF0000u) | bombProjectile_CC->field_174);
                self->field_49A = addressOf(pointEffect2);
                self->field_49C = bombProjectile_CC->field_460;
                if (bombProjectile_CC->field_C8 == 0) exe::EntityPose_RefreshWorld(bombProjectile_CC, pointEffect2);
                self->field_4A0 = bombProjectile_CC->field_CC;
                self->field_4A4 = bombProjectile_CC->field_D0;
                self->field_4A8 = bombProjectile_CC->field_D4;
                self->field_4AC = bombProjectile_CC->field_D8;
                self->field_4B0 = bombProjectile_CC->field_DC;
                self->field_4B4 = bombProjectile_CC->field_E0;
                self->field_4B8 = bombProjectile_CC->field_E4;
                self->field_4BC = bombProjectile_CC->field_E8;
                self->field_4C0 = bombProjectile_CC->field_EC;
                self->field_4C4 = bombProjectile_CC->field_F0;
                self->field_4C8 = bombProjectile_CC->field_F4;
                self->field_4CC = bombProjectile_CC->field_F8;
                self->field_4D0 = bombProjectile_CC->field_FC;
                self->field_4D4 = bombProjectile_CC->field_100;
                self->field_4D8 = bombProjectile_CC->field_104;
                self->field_4DC = bombProjectile_CC->field_108;
                self->field_4E0 = bombProjectile_CC->field_318;
                self->field_4E4 = bombProjectile_CC->field_31C;
                self->field_4E8 = bombProjectile_CC->field_320;
                if (self->field_4F8 != 0 && callVirtual<bool>(pointer<void>(value_48), 23, {49})) {
                    const float x_500 = self->field_500;
                    local2.field_C = self->field_4FC;
                    local2.field_14 = self->field_504;
                    local2.field_10 = x_500;
                    local.field_10 = bitsOf(5e+01f);
                    local.field_C = bitsOf(-5e+01f);
                    const float uniformFloatRange3 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                    local2.field_C = uniformFloatRange3 + local2.field_C;
                    local.field_10 = bitsOf(5e+01f);
                    local.field_C = bitsOf(-5e+01f);
                    const float uniformFloatRange4 = exe::Random_UniformFloatRange(0, local.field_C, local.field_10);
                    local2.field_14 = uniformFloatRange4 + local2.field_14;
                    exe::MParatrooper_SetLandingPos(value_48, &local2.field_C);
                    const float x_494 = self->field_494;
                    local2.field_0 = self->field_508 * x_494;
                    local2.field_4 = self->field_50C * x_494;
                    local2.field_8 = x_494 * self->field_510;
                    self->field_4FC = local2.field_0 + self->field_4FC;
                    self->field_500 += local2.field_4;
                    self->field_504 = local2.field_8 + self->field_504;
                }
                do {
                    result2->field_1C = self->owner_3F0->field_1B0;
                    auto* object_4 = g_E188A8.get();
                    if (object_4->field_1FE4 == 0 && g_E188D8) {
                        auto* child_1ED4 = object_4->field_1ED4.get();
                        if (child_1ED4 && callVirtual<bool>(child_1ED4, 23, {78})) {
                            if (!callVirtual<bool>(g_E188D8.get(), 23, {24})) {
                                if (result2->field_AC.get() != g_E188D8.get()) break;
                            }
                            else {
                                auto* object_27 = g_E188D8.get();
                                const s32 value_3CC = object_27->field_3CC;
                                if (value_3CC <= 0) break;
                                auto* child_AC = result2->field_AC.get();
                                auto* object = &object_27->field_3D0;
                                s32 value = 0;
                                bool leave2 = false;
                                do {
                                    auto* object2 = u32(value) > 4u ? nullptr : object->field_0.get();
                                    if (child_AC == object2) {
                                        leave2 = true;
                                        break;
                                    }
                                    ++value;
                                    object = advance(object, 4);
                                } while (value < value_3CC);
                                if (!leave2) {
                                    value_48 = pointEffect.table;
                                    break;
                                }
                                value_48 = pointEffect.table;
                            }
                            result2->field_1C = 0;
                        }
                    }
                } while (false);
                auto* registerProjectile = exe::Owner_RegisterProjectile(self->owner_3F0, result2);
                if (attack_trace::listener) attack_trace::listener->event(self->owner_3F0.address, "event=shot_added");
                if (pointer<EntityPose>(value_48)->worldValid == 0) exe::EntityPose_RefreshWorld(value_48, registerProjectile);
                if (self->field_484 <= 0) {
                    self->field_4F8 = 0;
                    if (!callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {15})) break;
                }
                else {
                    callVirtual(self, 137 /* FillDisplayRounds */);
                    if (!callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {15})) break;
                }
            }
        }
        auto* entityAncestor = exe::EntityAncestor(self, 1);
        exe::WarningManager_DispatchAmmoTypeChannel(g_F8A0C4, entityAncestor->field_9D4);
    } while (false);
    if (callVirtual<bool>(exe::EntityAncestor(self, 1), 23, {15})) {
        auto* entityAncestor2 = exe::EntityAncestor(self, 1);
        const float x_E8C = entityAncestor2->field_E8C;
        const s32 value_9D4 = entityAncestor2->field_9D4;
        game::planes::statusOf(as<game::planes::Plane>(entityAncestor2)).commandTime = entityAncestor2->field_E8C = 0.0f;
        auto* child_3D0 = pointer<Object_29>(value_9D4)->field_3D0.get();
        pointEffect.table = bitsOf(g_F876A4 - x_E8C);
        if (child_3D0 == entityAncestor2 && entityAncestor2->field_1B0 > 7u && floatOf(pointEffect.table) > 0.0f && x_E8C > 0.0f) {
            const s32 value_E90 = entityAncestor2->field_E90;
            local.field_10 = value_9D4;
            local.field_10 = pointEffect.table;
            exe::MissionScoring_RecordDropInterval(g_E188A8->missionScoring_21A0, value_E90, entityAncestor2, local.field_10);
        }
    }
    self->field_490 = self->field_48C;
}

// 6E6940
PointEffect* Bullet_StopTrailEffect(FlakProjectile* self) {
    const s32 global_CE2220 = g_CE2220;
    auto* pointEffect_194 = self->pointEffect_194.get();
    if (pointEffect_194) {
        exe::PointEffect_StopChildren(pointEffect_194);
        self->pointEffect_194->field_9 = 1;
        auto* pointEffect_1942 = self->pointEffect_194.get();
        if (pointEffect_1942) {
            if (call<s32>(u32(global_CE2220), 0, {&pointEffect_1942->field_4}) == 0) callVirtual(pointEffect_1942, 0);
            self->pointEffect_194.address = 0;
        }
        self->pointEffect_194.address = 0;
    }
    PointEffect* child_0 = pointer<PointEffect>(self->field_198.field_0 != 0 ? -1 : 0);
    if (addressOf(child_0) & 0xE186ECu) {
        const s32 value_23C = self->field_23C;
        if (pointer<EntityPose>(value_23C)->worldValid == 0) exe::EntityPose_RefreshWorld(value_23C, child_0);
        exe::PointEffect_SetWorldPoint(self->field_198.field_0, value_23C + 252);
        exe::Effect_UpdateChildren(self->field_198.field_0, 0, g_E188A8->field_19FC);
        exe::PointEffect_StopChildren(self->field_198.field_0);
        child_0 = pointer<PointEffect>(self->field_198.field_0);
        child_0->field_9 = 1;
        PointEffect* child_02 = pointer<PointEffect>(self->field_198.field_0);
        if (child_02) {
            child_0 = call<PointEffect*>(u32(global_CE2220), 0, {&child_02->field_4});
            if (!child_0) child_0 = callVirtual<PointEffect*>(child_02, 0);
            self->field_198.field_0 = 0;
        }
        self->field_198.field_0 = 0;
    }
    auto* child_280 = self->field_280.get();
    if (child_280) {
        child_0 = callVirtual<PointEffect*>(child_280, 1, {1});
        self->field_280.address = 0;
    }
    return child_0;
}

// 6E7250
PointEffect* bullet_update_effects(FlakProjectile* self, u32) {
    auto* result = call<PointEffect*>(u32(self->field_170->field_2C), &self->field_170);
    struct { Object_37 part; u8 rest[4]; } local_{};
    Object_37& local = local_.part;
    if (result) {
        PointEffect* pointEffect3 = pointer<PointEffect>(self->pointEffect_194 ? -1 : 0);
        if (!(addressOf(pointEffect3) & 0xE186ECu)) return pointEffect3;
        const s32 value_23C = self->field_23C;
        if (pointer<EntityPose>(value_23C)->worldValid == 0) exe::EntityPose_RefreshWorld(value_23C, pointEffect3);
        auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&self->field_19C, &local.field_C, value_23C + 204);
        exe::PointEffect_SetWorldPoint(self->pointEffect_194, transformAffinePoint);
        auto* pointEffect_194 = self->pointEffect_194.get();
        pointEffect_194->field_54 = callVirtualFloat(pointer<void>(value_23C), 14);
        if (pointer<EntityPose>(value_23C)->worldValid == 0) exe::EntityPose_RefreshWorld(value_23C, 0);
        auto* pointEffect_1942 = self->pointEffect_194.get();
        const float x_24 = pointer<EntityPose>(value_23C)->world.field_24;
        const float x_28 = pointer<EntityPose>(value_23C)->world.field_28;
        pointEffect_1942->field_68 = pointer<EntityPose>(value_23C)->world.field_20;
        pointEffect_1942->field_6C = x_24;
        pointEffect_1942->field_70 = x_28;
        pointEffect_1942->field_2C = 0;
        return pointer<PointEffect>(value_23C + 204);
    }
    auto* retainedReference = &self->field_198;
    PointEffect pointEffect{};
    if (self->field_198.field_0 == 0) {
        if (self->field_278 == 0) return result;
        const s32 value_1CC = self->field_1CC;
        PointEffect* pointEffect_174{};
        if (u8(value_1CC) == 0) {
            pointEffect_174 = self->pointEffect_174.get();
            if (pointEffect_174->field_40 == 0) return pointEffect_174;
        }
        else {
            pointEffect_174 = self->pointEffect_174.get();
            if (pointEffect_174->field_44 == 0) return pointEffect_174;
        }
        const s32 value_19EC = g_E188A8->field_19EC;
        const s32 value_1B4 = self->field_1B4;
        const s32 value_23C2 = self->field_23C;
        EntityPose entityPose{};
        entityPose.field_C = 0;
        entityPose.field_8 = value_1B4;
        PointEffect pointEffect2{};
        PointEffect* pointEffect4{};
        if (u8(value_1CC) == 0) {
            entityPose.field_4.address = value_23C2 + 116;
            entityPose.table = value_1B4;
            pointEffect2.table = addressOf(&entityPose);
            exe::function_440490(&entityPose, &pointEffect_174->field_40);
            exe::RetainedReference_Assign(retainedReference, exe::PointEffect_CreateFromMatrix(&pointEffect2, value_19EC, entityPose.table, entityPose.field_4, entityPose.field_8, entityPose.field_C));
            pointEffect4 = &pointEffect2;
        }
        else {
            entityPose.field_4.address = value_23C2 + 116;
            entityPose.table = value_1B4;
            pointEffect.table = addressOf(&entityPose);
            exe::function_440490(&entityPose, &pointEffect_174->field_44);
            exe::RetainedReference_Assign(retainedReference, exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, entityPose.table, entityPose.field_4, entityPose.field_8, entityPose.field_C));
            pointEffect4 = &pointEffect;
        }
        exe::RefPtrSlot_Release(pointEffect4);
        const s32 value_0 = retainedReference->field_0;
        PointEffect* pointEffect5 = pointer<PointEffect>(value_0 != 0 ? -1 : 0);
        if (!(addressOf(pointEffect5) & 0xE186ECu)) return pointEffect5;
        const s32 value_19FC = g_E188A8->field_19FC;
        entityPose.field_8 = value_0;
        entityPose.field_8 = bitsOf(0.0f);
        auto* updateChildren = exe::Effect_UpdateChildren(value_0, entityPose.field_8, value_19FC);
        return updateChildren;
    }
    const float x_17C = self->field_17C;
    local.field_0 = self->field_178;
    local.field_4 = x_17C;
    local.field_8 = self->field_180;
    const float x_8 = local.field_8;
    const float x_0 = local.field_0;
    if (!(x_8 * x_8 + x_0 * x_0 > 0.0005f)) {
        const float x_27C = self->field_27C;
        local.field_C = self->field_178 * x_27C;
        local.field_10 = self->field_17C * x_27C;
        const s32 value_23C3 = self->field_23C;
        const s32 worldValid = pointer<EntityPose>(value_23C3)->worldValid;
        local.field_14 = x_27C * self->field_180;
        if (worldValid == 0) exe::EntityPose_RefreshWorld(value_23C3, result);
        const s32 value_02 = retainedReference->field_0;
        const float x = at<float>(&pointer<EntityPose>(value_23C3)->world, 52) + local.field_10;
        pointEffect.table = bitsOf(at<float>(&pointer<EntityPose>(value_23C3)->world, 56) + local.field_14);
        local.field_0 = at<float>(&pointer<EntityPose>(value_23C3)->world, 48) + local.field_C;
        local.field_4 = x;
        local.field_8 = floatOf(pointEffect.table);
        return exe::PointEffect_SetWorldPoint(value_02, &local);
    }
    const s32 value_23C4 = self->field_23C;
    if (pointer<EntityPose>(value_23C4)->worldValid == 0) exe::EntityPose_RefreshWorld(value_23C4, result);
    const float x_02 = local.field_0;
    std::memcpy(&local.field_18, pointer<void>(value_23C4 + 204), 64u);
    local.field_38 = x_02;
    local.field_3C = local.field_4;
    local.field_40 = local.field_8;
    auto* orthonormalizeBasisRows = exe::Matrix_OrthonormalizeBasisRows(&local.field_18);
    const float x_27C2 = self->field_27C;
    local.field_0 = x_27C2 * self->field_178;
    local.field_4 = self->field_17C * x_27C2;
    const s32 value_23C5 = self->field_23C;
    const s32 worldValid2 = pointer<EntityPose>(value_23C5)->worldValid;
    local.field_8 = x_27C2 * self->field_180;
    if (worldValid2 == 0) exe::EntityPose_RefreshWorld(value_23C5, orthonormalizeBasisRows);
    const s32 value_03 = retainedReference->field_0;
    local.field_C = at<float>(&pointer<EntityPose>(value_23C5)->world, 48) + local.field_0;
    local.field_10 = at<float>(&pointer<EntityPose>(value_23C5)->world, 52) + local.field_4;
    local.field_14 = at<float>(&pointer<EntityPose>(value_23C5)->world, 56) + local.field_8;
    local.field_48 = local.field_C;
    local.field_4C = local.field_10;
    local.field_50 = local.field_14;
    return exe::PointEffect_SetWorldMatrix(value_03, &local.field_18);
}

// 6E7C40
Ref<Object_38>* Bullet_BulletBlock(FlakProjectile* self) {
    if (!self) return nullptr;
    return &self->field_170;
}

// 6E7C50
bool bullet_always_true() {
    return true;
}

// 6E7C90
float bullet_weapon_scale(FlakProjectile* self) {
    return self->field_240;
}

// 6E7E80
void Bullet_Activate(ProjectileTickableEntity* self) {
    exe::Entity_InheritRaceAndActivate(self);
    const s32 value_A8 = self->field_170.field_4->field_A8;
    OnGameStack<Object_40, 20> local_;
    Object_40& local = *local_.get();
    if (value_A8 == 0) {
        self->pointEffect_280.address = 0;
    }
    else {
        local.field_10 = value_A8;
        local.field_10 = bitsOf(1.0f);
        auto* result = callVirtual<PointEffect*>(pointer<void>(value_A8), 2, {0, local.field_10});
        self->pointEffect_280.address = addressOf(result);
        auto* node_C = result->node_C.get();
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, result);
        callVirtual(node_C, 13 /* SetWorldMatrix */, {&self->field_CC});
        const s32 value_19EC = g_E188A8->field_19EC;
        exe::Node_PropagateRootRegistration(self->pointEffect_280->node_C, value_19EC, value_19EC);
    }
    auto* child_C0 = self->field_C0.get();
    if (!child_C0 || child_C0->field_4 != 3) return;
    exe::SEntity_GetSavedEntityLuaData(self, &local);
    struct { LuaReader part; u8 rest[16]; } luaReader_{};
    LuaReader& luaReader = luaReader_.part;
    exe::LuaReader_Construct_placed(&luaReader, &local);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_bullet);
    exe::LuaReader_EnterKey(&luaReader, 0, kText_bulletBase);
    exe::BulletBase_ReadState(&self->field_170, &luaReader);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_LeaveKeyThunk(&luaReader);
    exe::LuaReader_DestroyStackInstance(&luaReader);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::gun_fire_message_read), "lanec_weapons", "gun_fire_message_read", GAME_MEMBER(gun_fire_message_read)},
    {EXE_ROW(fn::weapons::function_6E3CB0), "lanec_weapons", "function_6E3CB0", GAME_STDCALL(function_6E3CB0)},
    {EXE_ROW(fn::weapons::function_6E3CC0), "lanec_weapons", "function_6E3CC0", GAME_STDCALL(function_6E3CC0)},
    {EXE_ROW(fn::weapons::function_6E3DA0), "lanec_weapons", "function_6E3DA0", GAME_STDCALL(function_6E3DA0)},
    {EXE_ROW(fn::weapons::Stub_Ret4), "lanec_weapons", "Stub_Ret4", GAME_STDCALL(Stub_Ret4)},
    {EXE_ROW(fn::weapons::function_6E3DF0), "lanec_weapons", "function_6E3DF0", GAME_STDCALL(function_6E3DF0)},
    {EXE_ROW(fn::weapons::function_6E3E00), "lanec_weapons", "function_6E3E00", GAME_STDCALL(function_6E3E00)},
    {EXE_ROW(fn::weapons::MBombPlatform_AttachNextRound), "lanec_weapons", "MBombPlatform_AttachNextRound", GAME_MEMBER(MBombPlatform_AttachNextRound)},
    {EXE_ROW(fn::weapons::MMultipleBombPlatform_IsBusy), "lanec_weapons", "MMultipleBombPlatform_IsBusy", GAME_STDCALL(MMultipleBombPlatform_IsBusy)},
    {EXE_ROW(fn::weapons::function_6E4380), "lanec_weapons", "function_6E4380", GAME_MEMBER(function_6E4380)},
    {EXE_ROW(fn::weapons::function_6E4390), "lanec_weapons", "function_6E4390", GAME_MEMBER(function_6E4390)},
    {EXE_ROW(fn::weapons::function_6E43A0), "lanec_weapons", "function_6E43A0", GAME_MEMBER(function_6E43A0)},
    {EXE_ROW(fn::other::BSP_Matrix_GetAngleVector), "lanec_weapons", "Matrix_GetAngleVector", GAME_REGISTERS(Matrix_GetAngleVector)},
    {EXE_ROW(fn::weapons::function_6E47C0), "lanec_weapons", "function_6E47C0", GAME_MEMBER(function_6E47C0)},
    {EXE_ROW(fn::weapons::CompilerGlue_SessionMessage_CompilerScalarDelete), "lanec_weapons", "CompilerGlue_SessionMessage_CompilerScalarDelete", GAME_MEMBER(CompilerGlue_SessionMessage_CompilerScalarDelete)},
    {EXE_ROW(fn::weapons::function_6E4A20), "lanec_weapons", "function_6E4A20", GAME_MEMBER(function_6E4A20)},
    {EXE_ROW(fn::weapons::function_6E4A40), "lanec_weapons", "function_6E4A40", GAME_MEMBER(function_6E4A40)},
    {EXE_ROW(fn::weapons::MBombPlatform_Drop), "lanec_weapons", "MBombPlatform_Drop", GAME_MEMBER(MBombPlatform_Drop)},
    {EXE_ROW(fn::weapons::Bullet_StopTrailEffect), "lanec_weapons", "Bullet_StopTrailEffect", GAME_MEMBER(Bullet_StopTrailEffect)},
    {EXE_ROW(fn::weapons::bullet_update_effects), "lanec_weapons", "bullet_update_effects", GAME_MEMBER(bullet_update_effects)},
    {EXE_ROW(fn::weapons::Bullet_BulletBlock), "lanec_weapons", "Bullet_BulletBlock", GAME_MEMBER(Bullet_BulletBlock)},
    {EXE_ROW(fn::weapons::bullet_always_true), "lanec_weapons", "bullet_always_true", GAME_STDCALL(bullet_always_true)},
    {EXE_ROW(fn::weapons::BSP_bullet_weapon_scale_006e7c90), "lanec_weapons", "bullet_weapon_scale", GAME_MEMBER(bullet_weapon_scale)},
    {EXE_ROW(fn::weapons::BSP_Bullet_Activate), "lanec_weapons", "Bullet_Activate", GAME_MEMBER(Bullet_Activate)},
};
const bool installed = install(rows);
}  // namespace
}
