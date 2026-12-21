// xscene428d30_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "xscene428d30_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../weapons/parts/weapon_groups.h"   // HUD-DOTS: weapon_groups::isMissileLauncher

namespace game::xscene428d30 {
namespace {
// 428D30
void BitCursor_ReadSignedDword(BitCursor* self, u32* out, s32 bits) {
    *out = 0u;
    exe::BitCursor_ReadBits(self, out, bits);
    if (bits < 32) {
        const u32 value = 0xFFFFFFFFu << s32((bits - 1) & 0x1Fu);
        const u32 out2 = *out;
        if (value & out2) *out = out2 | value;
    }
}

// 429090
void BitCursor_WriteSignedDwordBits(BitCursor* self, s32 value, s32 bits) {
    Object_61& local = argumentObject<Object_61>(1);
    exe::BitCursor_WriteBits(self, &local, local.field_4);
}

// 4552C0
s32 function_4552C0(Object_62* self) {
    if (at<u32>(self, 0) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    if (at<u32>(self, 4) == at<u32>(at<u32>(self, 0), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
    return self->field_4 + 8;
}

// 468FB0
Object_58* SceneClassMap_FindNode(SceneClassMap* self, String* string, s32* to) {
    const s32 bucketInsensitive = exe::SceneClassMap_BucketInsensitive(string);
    *to = bucketInsensitive;
    auto* value = self->value[bucketInsensitive].get();
    if (value) {
        Object_13* length2 = pointer<Object_13>(string->length);
        do {
            if (value->field_0.get() == length2) {
                s32 value_4 = value->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_E18560;
                if (exe::CString_CompareInsensitive(exe::NativeString_DataOrEmpty(string), value_4) == 0) break;
            }
            value = value->field_C.get();
        } while (value);
    }
    return value;
}

// 48F290
Object_55* STL_CheckedBitVector_End(Object_54* self, Object_55* object) {
    const s32 value_8 = self->field_8;
    if (u32(value_8) > at<u32>(self, 12)) call(::game::exe::fn::crt::invalidParameter, 0);
    object->field_0.address = 0;
    object->field_4 = value_8;
    object->field_8 = 0;
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    object->field_0.address = addressOf(self);
    const s32 value_0 = self->field_0;
    if (value_0 != 0) exe::STL_BitIterator_Advance(object, value_0);
    return object;
}

// 518F30
u8 HudWeaponGroupState_IsEngaged(HudWeaponGroupState* self) {
    s32 value{};
    if (self->field_30 != 1 && self->field_34 == 0 && self->field_35 == 0) {
        value = 0;
    }
    else {
        value = 1;
    }
    return u8(value);
}

// 5452F0
void HudWeaponGroupScreen_HideSlotWidgets(HudWeaponGroupScreen* self) {
    auto* object = &self->field_5C;
    s32 value = 5;
    s32 value2{};
    s32 value3{};
    for (;;) {
        s32 value4 = 5;
        for (;;) {
            if (object->field_0) callVirtual(object->field_0.get(), 13, {0});
            object = advance(object, 4);
            value2 = value4 - 1;
            if (value4 == 1) break;
            value4 = value2;
        }
        value3 = value - 1;
        if (value == 1) break;
        value = value3;
    }
    callVirtual(self->field_C0.get(), 13, {value3});
    callVirtual(self->field_C4.get(), 13, {value3});
    callVirtual(self->field_C8.get(), 13, {value3});
    callVirtual(self->field_CC.get(), 13, {value3});
}

// 545B30
// to polish: 2 places without a name
bool HudWeaponGroupScreen_AnyUnitHasGroup(HudWeaponGroupScreen* self, s32 arg1) {
    const s32 value = 0;
    for (s32 i = 0; i < self->field_24; ++i) {
        auto* entries = self->entries.get();
        auto* p = as<Ref<Unit>>(advance(entries, i * 24 + 20));
        if (at<s32>(entries, i * 24 + 20) != 0 && exe::Unit_HasWeaponGroup(*p, arg1)) return true;
    }
    return false;
}

// 547480
// to polish: 13 places without a name
s32 HudWeaponGroup_GunSightStatus(HudWeaponGroup* self, SpatialIndex* singleton, Aim* aim, Gun* gun, s32 arg3, float* to, float x5, float x6) {
    gun->artilleryRange = 0;
    if (gun->inactive != 0) return 0;
    if (!exe::Gun_IsOperational(gun)) return 1;
    auto* entityPose_40 = self->entityPose_40.get();
    if (!entityPose_40) return 2;
    Object_31 local{};
    float local2{};
    Vector3f vector3f{};
    float local3{};
    Object_32 local4{};
    Lighting lighting{};
    struct { Object_34 part; u8 rest[80]; } local5_{};
    Object_34& local5 = local5_.part;
    double local22{};
    double global_E0B588{};
    if (gun->gunClass->field_80 == 7) {
        if (!exe::Gun_AnyBarrelTimerBelowThreshold(gun)) return 5;
        local.field_0 = float(-exe::Math_SubtractWrappedAngle(x6, callVirtualFloat(aim, 20)));
        double value_0 = local.field_0;
        if (value_0 > 3.1415927410125732) {
            local.field_0 = float(value_0 - 6.2831854820251465);
            value_0 = local.field_0;
        }
        if (-3.1415927410125732 >= value_0) {
            local.field_0 = float(value_0 + 6.2831854820251465);
            value_0 = local.field_0;
        }
        local.field_0 = exe::TurningGun_FilterHeadingToTraverse(gun, singleton, value_0, global<s32>(game::exe::var::torpedoYawSearch));
        const double value_02 = local.field_0;
        if (value_02 == 3.4028234663852886e+38) return 2;
        local2 = exe::Math_SubtractWrappedAngle(value_02, gun->field_480);
        global_E0B588 = g_E0B588;
        local2 = floatOf(bitsOf(local2) & 0x7FFFFFFFu);
        local22 = local2;
    }
    else {
        if (arg3 == 5) {
            exe::Direction_ToPitchYaw(exe::EntityPose_GetWorldMatrix(entityPose_40) + 32, &local, &local3);
            auto* child_54 = self->field_54.get();
            const s32 value_03 = bitsOf(local.field_0);
            const s32 local32 = bitsOf(local3);
            auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(self->entityPose_40);
            exe::function_957BD0(aim, gun, worldPositionRefreshed->field_0, worldPositionRefreshed->field_4, worldPositionRefreshed->field_8, local32, value_03, child_54, &local5);
            exe::Device_AimDirectionToLocalPair(gun, &local5, &local4, &local2);
        }
        else {
            exe::Lighting_DirectionFromAngles(&lighting, x5, x6);
            exe::Aim_ResolveRayToWorldPoint(aim, to, &lighting, &local5, gun);
            const s32 value_50 = gun->bulletRecord->field_34->field_50;
            if (!exe::Gun_SolveGravityArc(aim, &local5, exe::EntityPose_GetWorldPositionRefreshed(gun), value_50, &local4, &local2)) return 2;
        }
        if (callVirtual<bool>(pointer<void>(at<s32>(self->field_20, 20)), 23, {28})) {
            auto* child_20 = self->field_20.get();
            auto* child_542 = self->field_54.get();
            local.field_0 = float(double(at<s32>(pointer<u8>(at<s32>(child_20, 20)), 2000)));
            if (!child_542 || !exe::Entity_IsHostileToParty(at<s32>(child_20, 20), child_542->field_54)) {
                auto* worldPositionRefreshed2 = exe::EntityPose_GetWorldPositionRefreshed(at<s32>(child_20, 20));
                local3 = float(double(local5.field_0) - worldPositionRefreshed2->field_0);
                local4.field_4 = float(double(local5.field_4) - worldPositionRefreshed2->field_4);
                vector3f.field_0 = float(double(local5.field_8) - worldPositionRefreshed2->field_8);
                lighting.field_0 = local3;
                lighting.field_4 = local4.field_4;
                lighting.field_8 = vector3f.field_0;
                at<double>(&vector3f, 0) = local.field_0;
                const double lengthSquared2 = exe::Vector3f_LengthSquared(&lighting);
                const double value = at<double>(&vector3f, 0);
                vector3f.field_0 = float(value * value);
                if (vector3f.field_0 > lengthSquared2) {
                    gun->artilleryRange = 1;
                    return 2;
                }
            }
            exe::HitRecord_Reset(&local5.field_18);
            auto* worldPositionRefreshed3 = exe::EntityPose_GetWorldPositionRefreshed(gun);
            vector3f.field_0 = float(double(local5.field_0) - worldPositionRefreshed3->field_0);
            local4.field_4 = float(double(local5.field_4) - worldPositionRefreshed3->field_4);
            local3 = float(double(local5.field_8) - worldPositionRefreshed3->field_8);
            lighting.field_0 = vector3f.field_0;
            lighting.field_4 = local4.field_4;
            lighting.field_8 = local3;
            const s32 value_04 = bitsOf(local.field_0);
            exe::Vector3f_AddTo(worldPositionRefreshed3, &local5.field_C, exe::Vector3f_ScaleTo(exe::Vector3f_Normalize(&vector3f, &lighting), &lighting, value_04));
            singleton = exe::SpatialIndex_GetSingleton(worldPositionRefreshed3);
            if (exe::SpatialIndex_QuerySegment(singleton, worldPositionRefreshed3, &local5.field_C, callVirtual<s32>(gun->owner.get(), 8), &local5.field_18, 0)) {
                auto* unit2 = local5.field_18.unit.get();
                if (unit2 && callVirtual<bool>(unit2, 23 /* IsKindOf */, {5})) {
                    Entity* entity = pointer<Entity>(at<s32>(self->field_20, 20));
                    auto* unit3 = local5.field_18.unit.get();
                    if (unit3 == entity || unit3->entity_71C.get() == entity) {
                        gun->artilleryRange = 1;
                        exe::HitRecord_Destroy(&local5.field_18);
                        return 2;
                    }
                }
            }
            exe::HitRecord_Destroy(&local5.field_18);
        }
        auto* atGrow = exe::TMPL_RefPtrArray_AtGrow(aim->field_538 + 148, singleton, gun->mountIndex);
        if (!exe::GunPlatform_AnglesInFireWindow(*atGrow, local2, local4.field_0)) return 2;
        vector3f.field_0 = exe::Math_SubtractWrappedAngle(gun->now, local4.field_0);
        if (arg3 != 5) {
            vector3f.field_0 = floatOf(bitsOf(vector3f.field_0) & 0x7FFFFFFFu);
            if (vector3f.field_0 > 0.0872664675116539) return 3;
            vector3f.field_0 = exe::Math_SubtractWrappedAngle(gun->field_480, local2);
            vector3f.field_0 = floatOf(bitsOf(vector3f.field_0) & 0x7FFFFFFFu);
            if (vector3f.field_0 > 0.0872664675116539) return 3;
            return 4;
        }
        vector3f.field_0 = floatOf(bitsOf(vector3f.field_0) & 0x7FFFFFFFu);
        if (vector3f.field_0 > 0.05235987901687622) return 3;
        vector3f.field_0 = exe::Math_SubtractWrappedAngle(gun->field_480, local2);
        vector3f.field_0 = floatOf(bitsOf(vector3f.field_0) & 0x7FFFFFFFu);
        local22 = vector3f.field_0;
        global_E0B588 = 0.05235987901687622;
    }
    if (!(local22 > global_E0B588)) return 4;
    return 3;
}

// 547A20
// to polish: block left with break, long
void HudWeaponGroup_LayoutSightsForKind(HudWeaponGroup* self, s32 kind) {
    if (self->field_24 != 0) {
        auto* child_20 = self->field_20.get();
        if (at<s32>(child_20, 20) != 0) {
            auto* entityPose_40 = self->entityPose_40.get();
            if (entityPose_40) {
                self->field_D5 = 0;
                if (entityPose_40->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_40, child_20);
                auto* entityPose_402 = self->entityPose_40.get();
                auto* refreshWorld = &entityPose_40->world;
                Object_44 local{};
                local.field_24 = at<float>(&entityPose_40->world, 48);
                local.field_28 = refreshWorld->field_34;
                local.field_2C = refreshWorld->field_38;
                if (entityPose_402->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_402, refreshWorld);
                auto* entityPose_403 = self->entityPose_40.get();
                if (entityPose_403->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_403, refreshWorld);
                exe::Direction_ToPitchYaw(advance(&entityPose_403->world, 32), &local.field_18, &local.field_14);
                local.field_8 = optics::camera(g_E188A8->field_19FC.get()).angle;
                local.field_8 = float(local.field_8 * 0.5);
                exe::Math_TangentX87Float(local.field_8);
                self->field_E0 = 0;
                local.field_0 = 0.0f;
                local.field_5C.address = 0;
                local.field_60 = 0;
                local.field_64 = 0;
                local.field_4C.address = 0;
                local.field_50 = 0;
                local.field_54 = 0;
                const s32 value_24 = self->field_24;
                local.field_8 = 0.0f;
                s32 value_50{};
                s32 value_60{};
                s32 value{};
                if (value_24 <= 0) {
                    value = 0;
                    value_60 = 0;
                    value_50 = 0;
                }
                else {
                    s32 value2 = 0;
                    value = 0;
                    s32 value3{};
                    s32 indexOfReadiestBarrel{};
                    s32 value_242{};
                    double value4{};
                    s32 value5{};
                    s32* p2{};
                    s32* p3{};
                    s32 value_0{};
                    void* p4{};
                    double value6{};
                    float* p5{};
                    bool leave{};
                    s32 cloneSubtree{};
                    Object_26* object{};
                    s32 cloneSubtree2{};
                    s32 gunSightStatus{};
                    Object_27* object2{};
                    s32 value_8{};
                    double value_450{};
                    s32 value_82{};
                    s32 mountIndex{};
                    s32 value7{};
                    double value_4{};
                    s32 value8{};
                    do {
                        auto* child_202 = self->field_20.get();
                        auto* p = as<Ref<Object_46>>(advance(child_202, value2 + 20));
                        if (at<s32>(child_202, value2 + 20) != 0) {
                            auto* gun_48 = (*p)->gun_48.get();
                            RefCountedPointerArray* refCountedPointerArray = pointer<RefCountedPointerArray>((*p)->field_538 + 148);
                            if (gun_48) {
                                for (;;) {
                                    value5 = kind - 2;
                                    leave = false;
                                    switch (value5) {
                                    case 0: case 1: case 2: {
                                        if (!callVirtual<bool>(gun_48, 23 /* IsKindOf */, {36}) || !exe::Gun_IsArtilleryKind(gun_48)) {
                                            gun_48 = gun_48->next.get();
                                            if (gun_48) continue;
                                            leave = true;
                                        }
                                        break;
                                    }
                                    case 3: {
                                        if (!callVirtual<bool>(gun_48, 23 /* IsKindOf */, {36}) || !exe::Gun_IsTorpedoClassLauncher(gun_48)) {
                                            gun_48 = gun_48->next.get();
                                            if (gun_48) continue;
                                            leave = true;
                                        }
                                        break;
                                    }
                                    case 5: {
                                        if (!callVirtual<bool>(gun_48, 23 /* IsKindOf */, {36}) || gun_48->gunClass->field_80 != 7) {
                                            gun_48 = gun_48->next.get();
                                            if (gun_48) continue;
                                            leave = true;
                                        }
                                        break;
                                    }
                                    case 7: {
                                        if (callVirtual<bool>(gun_48, 23 /* IsKindOf */, {36}) && gun_48->gunClass->field_80 == 9) {
                                            self->field_D5 = 1;
                                        }
                                        else {
                                            gun_48 = gun_48->next.get();
                                            if (gun_48) continue;
                                            leave = true;
                                        }
                                        break;
                                    }
                                    default: {
                                        gun_48 = gun_48->next.get();
                                        if (gun_48) continue;
                                        leave = true;
                                        break;
                                    }
                                    }
                                    // MOD (HUD-DOTS 20/12): a missile launcher of the mod is no gun of a stock group (its Function puts it in one, the player fires it from
                                    // the missile groups 6 / 7): no icon, like the row 00547A20 of the weapon module that runs in the game (weapon_more4.h hud_layout_sights_t)
                                    if (!leave && weapon_groups::isMissileLauncher(addressOf(gun_48))) {
                                        gun_48 = gun_48->next.get();
                                        if (gun_48) continue;
                                        leave = true;
                                    }
                                    if (leave) break;
                                    if (self->field_E4.field_4 == value) {
                                        cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_FC, 0);
                                        object = &self->field_E4;
                                        local.field_4 = floatOf(cloneSubtree);
                                        value_8 = object->field_8;
                                        if (object->field_4 == value_8) {
                                            value7 = value_8 * 2;
                                            if (value7 <= 1) value7 = 1;
                                            exe::TMPL_PtrArray_Reserve(object, value7);
                                        }
                                        p3 = as<s32>(object->field_0.get() + object->field_4);
                                        if (p3) *p3 = bitsOf(local.field_4);
                                        ++object->field_4;
                                        cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_D8, 0);
                                        object2 = &self->field_F0;
                                        local.field_4 = floatOf(cloneSubtree2);
                                        value_82 = object2->field_8;
                                        if (object2->field_4 == value_82) {
                                            value8 = value_82 * 2;
                                            if (value8 <= 1) value8 = 1;
                                            exe::TMPL_PtrArray_Reserve_545D10(object2, value8);
                                        }
                                        p2 = as<s32>(object2->field_0.get() + object2->field_4);
                                        if (p2) *p2 = bitsOf(local.field_4);
                                        ++object2->field_4;
                                    }
                                    do {
                                        if (!exe::Gun_AnyBarrelReadyWithin(gun_48, 0) && exe::Gun_AnyBarrelTimerBelowThreshold(gun_48) && exe::Gun_IsOperational(gun_48)) {
                                            if (self->field_1C == 0) {
                                                callVirtual(self->field_E4.field_0.get()[value].get(), 13 /* SetVisible */, {1});
                                                if (self->field_1C == 0) callVirtual(self->field_F0.field_0.get()[value].get(), 13 /* SetVisible */, {1});
                                            }
                                            indexOfReadiestBarrel = exe::Gun_IndexOfReadiestBarrel(gun_48);
                                            value4 = gun_48->secondaryTimers.get()[indexOfReadiestBarrel];
                                            local.field_C = float(value4);
                                            if (value4 == 0.0) {
                                                gunSightStatus = 6;
                                                break;
                                            }
                                            value6 = double(gun_48->reloadTimers.get()[indexOfReadiestBarrel]) / local.field_C;
                                            local.field_10 = float(1.0);
                                            local.field_4 = float(value6);
                                            p5 = local.field_4 > 1.0 ? &local.field_10 : &local.field_4;
                                            local.field_4 = float(1.0 - *p5);
                                            value_4 = local.field_4;
                                        }
                                        else {
                                            if (self->field_1C != 0) {
                                                gunSightStatus = 0;
                                                break;
                                            }
                                            value_0 = bitsOf(local.field_18.field_0);
                                            gunSightStatus = exe::HudWeaponGroup_GunSightStatus(self, at<s32>(self->field_20, value2 + 20), gun_48, kind, &local.field_24, value_0, local.field_14);
                                            if (self->field_E0 == 0 && gunSightStatus == 4) self->field_E0 = 1;
                                            callVirtual(self->field_E4.field_0.get()[value].get(), 13 /* SetVisible */, {1});
                                            if (!(gun_48->field_450 > double(g_F876A4) - gun_48->field_474)) {
                                                callVirtual(self->field_F0.field_0.get()[value].get(), 13 /* SetVisible */, {0});
                                                break;
                                            }
                                            callVirtual(self->field_F0.field_0.get()[value].get(), 13 /* SetVisible */, {1});
                                            value_450 = gun_48->field_450;
                                            local.field_20 = float(value_450);
                                            if (!(value_450 >= 0.5)) {
                                                exe::GuiWidget_SetQuadFloats(self->field_F0.field_0.get()[value], 1.0f, 0, 0, 1.0f);
                                                break;
                                            }
                                            local.field_4 = float((double(g_F876A4) - gun_48->field_474) / local.field_20);
                                            value_4 = local.field_4;
                                        }
                                        exe::GuiWidget_SetQuadFloats(self->field_F0.field_0.get()[value], value_4, 0, 0, 1.0f);
                                        gunSightStatus = 6;
                                    } while (false);
                                    callVirtual(self->field_E4.field_0.get()[value].get(), 34, {gunSightStatus, 0, 1.0f});
                                    mountIndex = gun_48->mountIndex;
                                    if (mountIndex >= refCountedPointerArray->field_4) exe::RefCountedPointerArray_Resize(refCountedPointerArray, mountIndex + 1);
                                    p4 = refCountedPointerArray->field_0.get()[mountIndex]->field_E == 0 ? &local.field_48 : &local.field_58;
                                    exe::function_442190(p4, &local);
                                    ++value;
                                    local.field_0 = floatOf(value);
                                    gun_48 = gun_48->next.get();
                                    if (!gun_48) break;
                                }
                            }
                        }
                        value2 += 24;
                        value3 = s32(bitsOf(local.field_8)) + 1;
                        value_242 = self->field_24;
                        local.field_8 = floatOf(value3);
                    } while (value3 < value_242);
                    value_60 = local.field_60;
                    value_50 = local.field_50;
                }
                if (value < self->field_E4.field_4) {
                    do {
                        callVirtual(self->field_E4.field_0.get()[value].get(), 13 /* SetVisible */, {0});
                        callVirtual(self->field_F0.field_0.get()[value].get(), 13 /* SetVisible */, {0});
                        ++value;
                    } while (value < self->field_E4.field_4);
                    value_60 = local.field_60;
                    value_50 = local.field_50;
                }
                auto* child_5C = local.field_5C.get();
                const s32 value9 = child_5C ? value_60 - s32(addressOf(child_5C)) >> 2 : 0;
                local.field_4 = 0.0f;
                if (value9 > 0) {
                    local.field_20 = floatOf(value9 - 1);
                    at<double>(&local.field_18, 0) = double(s32(bitsOf(local.field_20))) * 0.5;
                    s32 value10 = 0;
                    do {
                        local.field_20 = float(double(s32(bitsOf(local.field_4))) - at<double>(&local.field_18, 0));
                        local.field_4 = float(local.field_20 * 0.20943951606750488);
                        local.field_20 = local.field_4;
                        local.field_8 = float(std::sin(local.field_20));
                        const double value11 = float(local.field_8 * 0.06299999356269836 + self->field_48);
                        local.field_20 = local.field_4;
                        local.field_0 = float(std::cos(local.field_20));
                        const double value_4C = self->field_4C;
                        auto* child_5C2 = local.field_5C.get();
                        local.field_38 = float(0.0);
                        local.field_4 = float(value_4C - local.field_0 * 0.08399999141693115);
                        local.field_30 = float(value11);
                        local.field_34 = local.field_4;
                        if (!child_5C2 || u32(value10) >= u32(local.field_60 - s32(addressOf(child_5C2)) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        auto* guiWidget = advance(self->field_E4.field_0, s32(u32(*advance(child_5C2, s32(u32(value10) << 2))) << 2))->get();
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget, &local.field_30);
                        auto* child_5C3 = local.field_5C.get();
                        local.field_3C = float(value11);
                        local.field_40 = local.field_4;
                        local.field_44 = float(-0.10000000149011612);
                        if (!child_5C3 || u32(value10) >= u32(local.field_60 - s32(addressOf(child_5C3)) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        auto* guiWidget2 = advance(self->field_F0.field_0, s32(u32(*advance(child_5C3, s32(u32(value10) << 2))) << 2))->get();
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget2, &local.field_3C);
                        ++value10;
                        local.field_4 = floatOf(value10);
                    } while (value10 < value9);
                    value_50 = local.field_50;
                }
                auto* child_4C = local.field_4C.get();
                const s32 value12 = child_4C ? value_50 - s32(addressOf(child_4C)) >> 2 : 0;
                local.field_4 = 0.0f;
                if (value12 > 0) {
                    local.field_20 = floatOf(value12 - 1);
                    at<double>(&local.field_18, 0) = double(s32(bitsOf(local.field_20))) * 0.5;
                    s32 value13 = 0;
                    do {
                        local.field_20 = float(double(s32(bitsOf(local.field_4))) - at<double>(&local.field_18, 0));
                        local.field_4 = float(local.field_20 * 0.20943951606750488);
                        local.field_20 = local.field_4;
                        local.field_8 = float(std::sin(local.field_20));
                        const double value14 = float(local.field_8 * 0.06299999356269836 + self->field_48);
                        local.field_20 = local.field_4;
                        local.field_0 = float(std::cos(local.field_20));
                        auto* child_4C2 = local.field_4C.get();
                        local.field_44 = float(0.0);
                        local.field_4 = float(local.field_0 * 0.08399999141693115 + self->field_4C);
                        local.field_3C = float(value14);
                        local.field_40 = local.field_4;
                        if (!child_4C2 || u32(value13) >= u32(local.field_50 - s32(addressOf(child_4C2)) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        auto* guiWidget3 = advance(self->field_E4.field_0, s32(u32(*advance(child_4C2, s32(u32(value13) << 2))) << 2))->get();
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget3, &local.field_3C);
                        auto* child_4C3 = local.field_4C.get();
                        local.field_30 = float(value14);
                        local.field_34 = local.field_4;
                        local.field_38 = float(-0.10000000149011612);
                        if (!child_4C3 || u32(value13) >= u32(local.field_50 - s32(addressOf(child_4C3)) >> 2)) call(::game::exe::fn::crt::invalidParameter, 0);
                        auto* guiWidget4 = advance(self->field_F0.field_0, s32(u32(*advance(child_4C3, s32(u32(value13) << 2))) << 2))->get();
                        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget4, &local.field_30);
                        ++value13;
                        local.field_4 = floatOf(value13);
                    } while (value13 < value12);
                }
                auto* child_4C4 = local.field_4C.get();
                if (child_4C4) exe::free(child_4C4);
                auto* child_5C4 = local.field_5C.get();
                local.field_4C.address = 0;
                local.field_50 = 0;
                local.field_54 = 0;
                if (child_5C4) exe::free(child_5C4);
            }
        }
    }
}

// 548300
void HudWeaponGroupScreen_UpdateGroupSight(HudWeaponGroupScreen* self, s32 extra) {
    if (self->field_40 != 0) {
        const s32 value_44 = self->field_44;
        switch (value_44) {
        case 0: {
            exe::HudScreen2E_ClearTimedEntries(self, extra);
            return;
        }
        case 2: {
            exe::HudWeaponGroup_LayoutSightsForKind(self, 5);
            return;
        }
        case 3: {
            exe::HudWeaponGroup_LayoutSightsForKind(self, 2);
            return;
        }
        case 4: {
            exe::HudWeaponGroup_LayoutSightsForKind(self, 7);
            return;
        }
        case 5: {
            exe::HudWeaponGroup_LayoutSightsForKind(self, 9);
            return;
        }
        }
    }
}

// 712B80
Object_2* STL_PartGroupRows_EraseChecked(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (arg3 != arg5) {
        const s32 assignForward = exe::STL_PartGroupRows_AssignForward(arg5, self->field_8, arg3);
        exe::STL_PartGroupRows_DestroyRange(assignForward, self->field_8, self, object);
        self->field_8 = assignForward;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 712F20
s32 STL_PartGroupRows_UninitializedFillAdapter(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_PartGroupRows_UninitializedFill(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 712F90
void STL_PartGroupRows_BackwardTransferAdapter(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_SwapBackward_Vector16(arg1, arg2, arg3);
}

// 712FF0
void STL_PartGroupRows_InsertCount(Object_3* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    Object_4 local{};
    local.field_14.address = addressOf(self);
    exe::STL_CheckedDwordVector_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::STL_xlen_throw();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::STL_PartGroupRows_TransferAdapter(self, value5, value_8, value_8);
                exe::STL_PartGroupRows_BackwardTransferAdapter(arg2, value5, local.field_10);
                exe::STL_PartGroupRows_AssignRepeated(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::STL_PartGroupRows_TransferAdapter(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::STL_PartGroupRows_UninitializedFillAdapter(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::STL_PartGroupRows_AssignRepeated(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            u32 value8 = u32(s32(maxItems(16)) - value7) >= value ? u32(s32(value) + value7) : 0u;
            const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (value8 < u32(value9 + s32(arg3))) {
                const s32 value10 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                value8 = value10 + s32(arg3);
            }
            const s32 allocate2 = exe::STL_PartGroupRows_Allocate(value8);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result = exe::STL_PartGroupRows_UninitializedFillAdapter(self, exe::STL_PartGroupRows_TransferConstruct(value_42, arg2, allocate2, self, allocate2, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::STL_PartGroupRows_TransferConstruct(arg2, value_83, result, self, result, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value11 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value12 = s32(arg3) + value11;
            if (value_43 != 0) {
                exe::STL_PartGroupRows_DestroyRange(value_43, self->field_8, self, result);
                exe::free(self->field_4);
            }
            self->field_C = s32(value8 * 16) + allocate2;
            self->field_8 = value12 * 16 + allocate2;
            self->field_4 = allocate2;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 713270
void STL_PartGroupRows_Resize(Object_5* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Object_7& local2 = argumentObject<Object_7>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 4) : 0u;
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (arg1 < u32(value_8 - value_4 >> 4)) {
                if (u32(value_4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value_42 = self->field_4;
                if (u32(value_42) > at<u32>(self, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
                const s32 value2 = s32(arg1 * 16) + value_42;
                Object_6 local{};
                local.field_4 = value_42;
                if (u32(value2) > at<u32>(self, 8) || u32(value2) < at<u32>(self, 4)) call(::game::exe::fn::crt::invalidParameter, 0);
                exe::STL_PartGroupRows_EraseChecked(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        const s32 value_82 = self->field_8;
        if (u32(value_4) > u32(value_82)) call(::game::exe::fn::crt::invalidParameter, 0);
        exe::STL_PartGroupRows_InsertCount(self, self, value_82, s32(arg1) - value3, &local2);
    }
    const s32 value_43 = local2.field_4;
    if (value_43 != 0) exe::free(value_43);
}

// 923050
void function_923050() {

}

// 923860
void function_923860() {

}

// 928030
Object_52* EntityList_EraseNode(EntityList* self, Object_52* object) {
    auto* child_0 = object->field_0.get();
    if (!child_0) {
        self->field_4.address = object->field_4.address;
    }
    else {
        child_0->field_4.address = object->field_4.address;
    }
    auto* child_02 = object->field_0.get();
    if (!object->field_4) {
        --self->field_0;
        self->field_8.address = addressOf(child_02);
        exe::free(object);
        return nullptr;
    }
    auto* child_4 = object->field_4.get();
    child_4->field_0.address = addressOf(child_02);
    --self->field_0;
    exe::free(object);
    return child_4;
}

// 928300
s32 EntityList_EraseByEntity(EntityList* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    while (child_4) {
        if (child_4->field_8 == arg1) {
            exe::EntityList_EraseNode(self, child_4);
            return arg1;
        }
        child_4 = child_4->field_4.get();
    }
    return arg1;
}

// 952340
Vector3f* Vector3f_RotateAboutPoint(Vector3f* self, Vec3* to, s32 arg1, Vec3* to2, float x3) {
    Vector3f vector3f{};
    vector3f.field_0 = to2->x - to->x;
    vector3f.field_4 = to2->y - to->y;
    vector3f.field_8 = to2->z - to->z;
    exe::Vector3f_RotateAboutAxis(&vector3f, &vector3f, arg1, x3);
    self->field_0 = to->x + vector3f.field_0;
    self->field_4 = vector3f.field_4 + to->y;
    self->field_8 = to->z + vector3f.field_8;
    return self;
}

// 954A10
GunAimMessage79* GunAimMessage79_Construct(GunAimMessage79* self, s32 arg1, float x2, float x3, float x4, float x5, float x6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    exe::SessionMessage_ConstructBase(self, 121);
    self->field_18 = 0;
    self->field_1A = 0;
    self->camera = 0;
    self->held34 = arg1;
    self->group = kTable_SessionMessage;
    self->target38 = x2;
    self->yaw2c = x3;
    self->pitch30 = x4;
    self->field_34 = u8(arg7);
    self->anglesCarried = x5;
    self->field_30 = x6;
    self->field_35 = u8(arg8);
    self->field_36 = u8(arg9);
    self->field_38 = u16(arg10);
    const float x_30 = self->field_30;
    if (-1.57f > x_30) {
        self->field_30 = -1.57f;
        return self;
    }
    if (!(x_30 > 1.57f)) {
        self->field_30 = x_30;
        return self;
    }
    self->field_30 = 1.57f;
    return self;
}

// B5B830
s32 NativeShaderConstantRecord_GetSourceSemantic_Provisional(Object_23* self) {
    return self->field_1C;
}

// ---- functions whose arguments come in registers
void enter_547480(Cpu& c) { enterPrivate(c, 6, [&] { return HudWeaponGroup_GunSightStatus(incoming<HudWeaponGroup*>(c.ecx), incoming<SpatialIndex*>(c.ebx), incomingArgument<Aim*>(c, 0), incomingArgument<Gun*>(c, 1), incomingArgument<s32>(c, 2), incomingArgument<float*>(c, 3), incomingArgument<float>(c, 4), incomingArgument<float>(c, 5)); }); }
void enter_548300(Cpu& c) { enterPrivate(c, 0, [&] { return HudWeaponGroupScreen_UpdateGroupSight(incoming<HudWeaponGroupScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::reader::word), "lanec_scene", "BitCursor_ReadSignedDword", GAME_MEMBER(BitCursor_ReadSignedDword)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedDwordBits), "lanec_scene", "BitCursor_WriteSignedDwordBits", GAME_MEMBER(BitCursor_WriteSignedDwordBits)},
    {EXE_ROW(fn::scene::function_4552C0), "lanec_scene", "function_4552C0", GAME_MEMBER(function_4552C0)},
    {EXE_ROW(fn::other::BSP_SceneClassMap_FindNode), "lanec_scene", "SceneClassMap_FindNode", GAME_MEMBER(SceneClassMap_FindNode)},
    {EXE_ROW(fn::other::STL_CheckedBitVector_End_0048F290), "lanec_scene", "STL_CheckedBitVector_End", GAME_MEMBER(STL_CheckedBitVector_End)},
    {EXE_ROW(fn::weapons::BSP_HudWeaponGroupState_IsEngaged), "lanec_scene", "HudWeaponGroupState_IsEngaged", GAME_MEMBER(HudWeaponGroupState_IsEngaged)},
    {EXE_ROW(fn::weaponGroups::hideSlots), "lanec_scene", "HudWeaponGroupScreen_HideSlotWidgets", GAME_MEMBER(HudWeaponGroupScreen_HideSlotWidgets)},
    {EXE_ROW(fn::weaponGroups::anyUnitHasGroup), "lanec_scene", "HudWeaponGroupScreen_AnyUnitHasGroup", GAME_MEMBER(HudWeaponGroupScreen_AnyUnitHasGroup)},
    {s32(game::exe::fn::weapons::BSP_HudWeaponGroup_GunSightStatus), "lanec_scene", "HudWeaponGroup_GunSightStatus", enter_547480},
    {EXE_ROW(fn::weaponGroups::layoutSights), "lanec_scene", "HudWeaponGroup_LayoutSightsForKind", GAME_MEMBER(HudWeaponGroup_LayoutSightsForKind)},
    {s32(game::exe::fn::weaponGroups::updateSight), "lanec_scene", "HudWeaponGroupScreen_UpdateGroupSight", enter_548300},
    {EXE_ROW(fn::other::STL_PartGroupRows_EraseChecked_00712b80), "lanec_scene", "STL_PartGroupRows_EraseChecked", GAME_MEMBER(STL_PartGroupRows_EraseChecked)},
    {EXE_ROW(fn::app::STL_PartGroupRows_UninitializedFillAdapter_00712), "lanec_scene", "STL_PartGroupRows_UninitializedFillAdapter", GAME_MEMBER(STL_PartGroupRows_UninitializedFillAdapter)},
    {EXE_ROW(fn::other::STL_PartGroupRows_BackwardTransferAdapter_00712f), "lanec_scene", "STL_PartGroupRows_BackwardTransferAdapter", GAME_CDECL(STL_PartGroupRows_BackwardTransferAdapter)},
    {EXE_ROW(fn::other::STL_PartGroupRows_InsertCount_00712ff0), "lanec_scene", "STL_PartGroupRows_InsertCount", GAME_MEMBER(STL_PartGroupRows_InsertCount)},
    {EXE_ROW(fn::other::STL_PartGroupRows_Resize_00713270), "lanec_scene", "STL_PartGroupRows_Resize", GAME_MEMBER(STL_PartGroupRows_Resize)},
    {EXE_ROW(fn::script::fn_923050), "lanec_scene", "function_923050", GAME_STDCALL(function_923050)},
    {EXE_ROW(fn::scene::fn_923860), "lanec_scene", "function_923860", GAME_STDCALL(function_923860)},
    {EXE_ROW(fn::other::BSP_EntityList_EraseNode), "lanec_scene", "EntityList_EraseNode", GAME_MEMBER(EntityList_EraseNode)},
    {EXE_ROW(fn::other::BSP_EntityList_EraseByEntity), "lanec_scene", "EntityList_EraseByEntity", GAME_MEMBER(EntityList_EraseByEntity)},
    {EXE_ROW(fn::other::BSP_Vector3f_RotateAboutPoint), "lanec_scene", "Vector3f_RotateAboutPoint", GAME_REGISTERS(Vector3f_RotateAboutPoint)},
    {EXE_ROW(fn::weapons::BSP_GunAimMessage79_Construct), "lanec_scene", "GunAimMessage79_Construct", GAME_MEMBER(GunAimMessage79_Construct)},
    {EXE_ROW(fn::render::BSP_NativeShaderConstantRecord_GetSourceSemantic), "lanec_scene", "NativeShaderConstantRecord_GetSourceSemantic_Provisional", GAME_MEMBER(NativeShaderConstantRecord_GetSourceSemantic_Provisional)},
};
extern "C" const x32::Fn k3a_00428D30 = GAME_MEMBER(BitCursor_ReadSignedDword); extern "C" void k3_00428D30(x32::Cpu& c) { k3a_00428D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429090 = GAME_MEMBER(BitCursor_WriteSignedDwordBits); extern "C" void k3_00429090(x32::Cpu& c) { k3a_00429090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00468FB0 = GAME_MEMBER(SceneClassMap_FindNode); extern "C" void k3_00468FB0(x32::Cpu& c) { k3a_00468FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048F290 = GAME_MEMBER(STL_CheckedBitVector_End); extern "C" void k3_0048F290(x32::Cpu& c) { k3a_0048F290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712B80 = GAME_MEMBER(STL_PartGroupRows_EraseChecked); extern "C" void k3_00712B80(x32::Cpu& c) { k3a_00712B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712F20 = GAME_MEMBER(STL_PartGroupRows_UninitializedFillAdapter); extern "C" void k3_00712F20(x32::Cpu& c) { k3a_00712F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712F90 = GAME_CDECL(STL_PartGroupRows_BackwardTransferAdapter); extern "C" void k3_00712F90(x32::Cpu& c) { k3a_00712F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00712FF0 = GAME_MEMBER(STL_PartGroupRows_InsertCount); extern "C" void k3_00712FF0(x32::Cpu& c) { k3a_00712FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00713270 = GAME_MEMBER(STL_PartGroupRows_Resize); extern "C" void k3_00713270(x32::Cpu& c) { k3a_00713270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00923050 = GAME_STDCALL(function_923050); extern "C" void k3_00923050(x32::Cpu& c) { k3a_00923050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00923860 = GAME_STDCALL(function_923860); extern "C" void k3_00923860(x32::Cpu& c) { k3a_00923860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00928030 = GAME_MEMBER(EntityList_EraseNode); extern "C" void k3_00928030(x32::Cpu& c) { k3a_00928030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00928300 = GAME_MEMBER(EntityList_EraseByEntity); extern "C" void k3_00928300(x32::Cpu& c) { k3a_00928300(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
