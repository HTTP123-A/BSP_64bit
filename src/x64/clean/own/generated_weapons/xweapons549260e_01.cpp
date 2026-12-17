// xweapons549260e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons549260e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons549260e {
namespace {
// 549260
// to be polished: plain form, because: repe cmpsb
void enter_549260(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word4 = 0xFFFFFFFFu;
    eax = memory<u32>(x32::g_fs);
    word8 = game::exe::fn::eh::bind;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    word2C = ebp;
    ebp = ecx;
    ecx = memory<u32>(ebp + 0x40);
    word30 = esi;
    esi = ebp + 0x2C;
    word34 = edi;
    edi = arg2;
    if (ecx == edi) goto at5492A7;
    if (ecx == 0) goto at549297;
    edx = esi;
    enter(c, entry - 0x34, game::exe::fn::entity::watchEnds, game::exe::fn::weaponGroups::bind + 0x37);  // Observer_UnregisterPair
at549297:
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esi + 0x14) = edi;
    if (zero) goto at5492A7;
    edx = esi;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::entity::watch, game::exe::fn::weaponGroups::bind + 0x47);  // Observer_RegisterPair
at5492A7:
    esi = arg1;
    ebx = 0;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp + 0x54) = ebx;
    if (!zero) goto at5492D2;
    word38 = ebx;
    ecx = ebp + 0x20;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Resize, game::exe::fn::weaponGroups::bind + 0x5D);  // HudWeaponGroupArray_Resize
    edi = word34;
    esi = word30;
    ebp = word2C;
    ebx = word28;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
at5492D2:
    eax = memory<u32>(ebp + 0x24);
    if (eax == ebx) goto at5492E5;
    eax = memory<u32>(ebp + 0x20);
    { const u32 left = esi, right = memory<u32>(eax + 0x14), result = u32(left - right); zero = result == 0; }
    part<u8>(arg2, 0) = u8(u8(ebx));
    if (zero) goto at5492EA;
at5492E5:
    part<u8>(arg2, 0) = u8(1);
at5492EA:
    edi = ebp + 0x20;
    word38 = ebx;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Resize, game::exe::fn::weaponGroups::bind + 0x95);  // HudWeaponGroupArray_Resize
    word38 = esi;
    ecx = entry - 0x24;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupEntry_Construct, game::exe::fn::weaponGroups::bind + 0x9F);  // HudWeaponGroupEntry_Construct
    word24 = game::exe::vtable::WeaponGroupUnitWatcher;
    ecx = entry - 0x24;
    word38 = ecx;
    ecx = edi;
    word4 = ebx;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Append, game::exe::fn::weaponGroups::bind + 0xB7);  // HudWeaponGroupArray_Append
    ecx = entry - 0x24;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x34, game::exe::fn::weapons::BSP_HudWeaponGroupEntryB_Destruct, game::exe::fn::weaponGroups::bind + 0xC8);  // HudWeaponGroupEntryB_Destruct
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 0x1Cu;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0xD3);
    if (u8(eax) == 0) goto at549368;
    if (s32(memory<u32>(esi + 0x77C)) <= s32(ebx)) goto at549368;
    edi = 0;
at549341:
    ecx = memory<u32>(esi + 0x778);
    { const u32 left = memory<u32>(edi + ecx + 0x14), right = 0, result = u32(left - right); zero = result == 0; }
    eax = edi + ecx;
    if (zero) goto at54935A;
    word38 = eax;
    ecx = ebp + 0x20;
    enter(c, entry - 0x38, game::exe::fn::weapons::BSP_HudWeaponGroupArray_Append, game::exe::fn::weaponGroups::bind + 0xFA);  // HudWeaponGroupArray_Append
at54935A:
    ebx += 1;
    edi += 0x64u;
    if (s32(ebx) < s32(memory<u32>(esi + 0x77C))) goto at549341;
at549368:
    if (part<u8>(arg2, 0) == 0) goto at5493B9;
    word38 = 1;
    word3C = 1;
    ecx = ebp;
    memory<u32>(ebp + 0x44) = 0;
    enter(c, entry - 0x3C, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::bind + 0x121);  // HudWeaponGroupScreen_StepGroup
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 6;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x12C);
    if (u8(eax) == 0) goto at5493DC;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 8;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x13B);
    if (u8(eax) != 0) goto at5493DC;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    word38 = 0xEu;
    ecx = esi;
    enter(c, entry - 0x38, eax, game::exe::fn::weaponGroups::bind + 0x14A);
    if (u8(eax) != 0) goto at5493DC;
    word38 = 3;
    ecx = ebp;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::selectGroup, game::exe::fn::weaponGroups::bind + 0x157);  // HudWeaponGroupScreen_SelectGroup
    goto at5493DC;
at5493B9:
    ecx = memory<u32>(ebp + 0x44);
    word38 = ecx;
    ecx = ebp;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::anyUnitHasGroup, game::exe::fn::weaponGroups::bind + 0x164);  // HudWeaponGroupScreen_AnyUnitHasGroup
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = ebp;
    if (!zero) goto at5493D5;
    word38 = 0;
    word3C = 1;
    enter(c, entry - 0x3C, game::exe::fn::weaponGroups::stepGroup, game::exe::fn::weaponGroups::bind + 0x173);  // HudWeaponGroupScreen_StepGroup
    goto at5493DC;
at5493D5:
    word38 = 1;
    enter(c, entry - 0x38, game::exe::fn::weaponGroups::setAllGroupRoles, game::exe::fn::weaponGroups::bind + 0x17C);  // HudWeaponGroupScreen_SetAllGroupRoles
at5493DC:
    ecx = ebp;
    enter(c, entry - 0x34, game::exe::fn::weaponGroups::showAaHint, game::exe::fn::weaponGroups::bind + 0x183);  // HudWeaponGroupScreen_TriggerAAHint
    memory<u8>(ebp + 0xD6) = u8(0);
    ecx = memory<u32>(game::exe::var::playerObject);
    if (ecx == 0) goto at549414;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, entry - 0x34, eax, game::exe::fn::weaponGroups::bind + 0x19B);
    edi = game::exe::var::text::LST_Rocket;  // "LST - Rocket"
    esi = eax;
    ecx = 0xDu;
    edx = 0;
    { u8 left = 0, right = 0; while (ecx) { --ecx; left = memory<u8>(esi); right = memory<u8>(edi); esi += 1; edi += 1; if (left != right) break; } zero = left == right; }
    if (!zero) goto at549414;
    memory<u8>(ebp + 0xD6) = u8(1);
at549414:
    ecx = wordC;
    edi = word34;
    esi = word30;
    ebp = word2C;
    ebx = word28;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

// 6082D0
// to polish: block left with break, long
void PlaneHudScreen_UpdateBombFire(PlaneHudScreen* self, Object_3* block) {
    s32 value{};
    if (exe::Unit_CanDropOrdnance(self->unit_B8, 0) && !callVirtual<bool>(self->unit_B8.get(), 23, {23})) {
        value = 1;
    }
    else {
        value = 0;
    }
    s32 value2{};
    do {
        if (self->field_BD != 0 || u8(value) != 0) {
            auto* unit_B8 = self->unit_B8.get();
            if (call<bool>(u32(unit_B8->field_72C->field_38), &unit_B8->field_72C)) {
                const bool result = callVirtual<bool>(self->unit_B8.get(), 23, {16});
                auto* unit_B82 = self->unit_B8.get();
                s32 diveDropAttitudeGate{};
                if (!result) {
                    diveDropAttitudeGate = exe::Plane_DiveDropAttitudeGate(unit_B82, 0);
                }
                else {
                    diveDropAttitudeGate = exe::Plane_LevelBombAttitudeGate(unit_B82, 0);
                }
                if (u8(diveDropAttitudeGate) != 0) {
                    value2 = 1;
                    break;
                }
            }
        }
        value2 = 0;
    } while (false);
    s32 value3{};
    do {
        if ((!exe::WeaponController_HasParatrooperOrdnance(self->unit_B8, 0) || exe::Plane_InParatrooperDropAltitude(self->unit_B8)) && u8(value2) != 0) {
            auto* singleton = exe::InputManager_GetSingleton(0);
            Object_10* object = pointer<Object_10>(singleton->field_4 + 8016);
            if (object->field_28 != 0 && object->field_24 > 0.0f) {
                value3 = 1;
                break;
            }
        }
        value3 = 0;
    } while (false);
    if (u8(value3) != self->field_BD) {
        self->field_BC = 1;
        self->field_BD = u8(value3);
        if (u8(value3) != 0) self->field_9C = 0;
    }
    Vec3 place{};
    Vector3f vector3f{};
    Math math{};
    Math math2{};
    u32 local[3]{};
    do {
        float x_0{};
        Object_11* child_94{};
        if (self->field_BD == 0) {
            if (self->field_9C == 0) {
                auto* child_942 = self->field_94.get();
                if (child_942) {
                    if (self->field_104 == 0) {
                        child_942->field_3F0 = 0;
                        child_94 = self->field_94.get();
                        child_94->field_3E8 = 0.0f;
                        x_0 = 0.0f;
                        child_94->field_3E4 = x_0;
                    }
                    else {
                        self->field_FC = 1;
                        exe::PlaneHudScreen_ApplyViewMode(self);
                        self->field_104 = 0;
                    }
                }
            }
        }
        else {
            if (!self->field_94 && self->field_FC == 1 && self->unit_B8->field_970 != 18) {
                self->field_FC = 0;
                exe::PlaneHudScreen_ApplyViewMode(self);
                self->field_104 = 1;
            }
            if (self->field_9C == 0 && self->field_94) {
                s32 result2{};
                if (!exe::WeaponController_HasGeneralBombOrdnance(self->unit_B8, 0) && !exe::WeaponController_HasDepthChargeOrdnance(self->unit_B8, 0)) {
                    const bool hasParatrooperOrdnance = exe::WeaponController_HasParatrooperOrdnance(self->unit_B8, 0);
                    auto* unit_B83 = self->unit_B8.get();
                    if (hasParatrooperOrdnance) {
                        const s32 derivedAffineInverse = exe::EntityPose_GetDerivedAffineInverse(unit_B83);
                        exe::Vector3f_TransformAffinePointViaScratch(&vector3f, exe::Plane_OrdnanceReleasePointWorld(self->unit_B8, local), derivedAffineInverse);
                        place.x = g_E0B698;
                        place.y = g_E0B69C;
                        math2.field_0 = floatOf(addressOf(&place));
                        place.z = g_E0B6A0;
                        exe::Math_DirectionAngleDeltas(&math2, &math, place.x, place.y, place.z, vector3f.field_0, vector3f.field_4, vector3f.field_8);
                        const float x_02 = math.field_0;
                        self->field_94->field_3F0 = 1;
                        child_94 = self->field_94.get();
                        child_94->field_3E8 = x_02;
                        x_0 = math2.field_0;
                        child_94->field_3E4 = x_0;
                        break;
                    }
                    const bool hasRocketKind33 = exe::WeaponController_HasRocketKind33(unit_B83, 0);
                    auto* unit_B84 = self->unit_B8.get();
                    if (!hasRocketKind33) {
                        if (!exe::WeaponController_HasTorpedoOrdnance(unit_B84, 0)) break;
                        const s32 derivedAffineInverse2 = exe::EntityPose_GetDerivedAffineInverse(self->unit_B8);
                        exe::Vector3f_TransformAffinePointViaScratch(&vector3f, exe::Plane_PredictRocketImpactPoint(self->unit_B8, local), derivedAffineInverse2);
                        place.x = g_E0B698;
                        place.y = g_E0B69C;
                        math2.field_0 = floatOf(addressOf(&place));
                        place.z = g_E0B6A0;
                        exe::Math_DirectionAngleDeltas(&math, &math2, place.x, place.y, place.z, vector3f.field_0, vector3f.field_4, vector3f.field_8);
                        const float x_03 = math2.field_0;
                        self->field_94->field_3F0 = 1;
                        child_94 = self->field_94.get();
                        child_94->field_3E8 = x_03;
                        x_0 = math.field_0;
                        child_94->field_3E4 = x_0;
                        break;
                    }
                    const s32 derivedAffineInverse3 = exe::EntityPose_GetDerivedAffineInverse(unit_B84);
                    auto* unit_B85 = self->unit_B8.get();
                    place.z = floatOf(derivedAffineInverse3);
                    result2 = exe::Plane_PredictRocketImpactPoint(unit_B85, local);
                }
                else {
                    place.z = floatOf(exe::EntityPose_GetDerivedAffineInverse(self->unit_B8));
                    result2 = exe::Plane_PredictBombImpactPoint(self->unit_B8, local);
                }
                exe::Vector3f_TransformAffinePointViaScratch(&vector3f, result2, place.z);
                place.x = g_E0B698;
                place.y = g_E0B69C;
                math2.field_0 = floatOf(addressOf(&place));
                place.z = g_E0B6A0;
                exe::Math_DirectionAngleDeltas(&math, &math2, place.x, place.y, place.z, vector3f.field_0, vector3f.field_4, vector3f.field_8);
                const float x_04 = math2.field_0;
                self->field_94->field_3F0 = 1;
                child_94 = self->field_94.get();
                child_94->field_3E8 = x_04;
                x_0 = math.field_0;
                child_94->field_3E4 = x_0;
            }
        }
    } while (false);
    auto* singleton2 = exe::InputManager_GetSingleton(0);
    Object_12* object2 = pointer<Object_12>(singleton2->field_4 + 8112);
    if (object2->field_28 == 0 || !(object2->field_24 > 0.0f)) self->field_BC = 0;
    auto* singleton3 = exe::InputManager_GetSingleton(0);
    Object_13* object3 = pointer<Object_13>(singleton3->field_4 + 8064);
    if (object3->field_28 == 0 || !(object3->field_24 > 0.0f)) self->field_CC = 0.0f;
    block->field_16 = 0;
    if (self->field_BC != 0) {
        exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
        return;
    }
    if (self->field_BD == 0) {
        auto* singleton4 = exe::InputManager_GetSingleton(0);
        Object_14* object4 = pointer<Object_14>(singleton4->field_4 + 8112);
        const bool yes = object4->field_28 != 0 && object4->field_24 > 0.0f;
        block->field_16 = yes;
        exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
        return;
    }
    if (!exe::Plane_BombReleaseAttitudeGate(self->unit_B8)) {
        exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
        return;
    }
    const s32 value4 = exe::InputAction_WasPressedThisFrame(168);
    if (u8(value4) != 0 && 0.0f >= self->field_CC) {
        self->field_CC = 0.01f;
        exe::ObserverRef_Set(&self->field_D0, exe::WeaponController_FirstBombClass(self->unit_B8));
    }
    struct { PlaneBombFireMessageC4 part; u8 rest[25]; } planeBombFireMessageC4_{};
    PlaneBombFireMessageC4& planeBombFireMessageC4 = planeBombFireMessageC4_.part;
    s32 construct{};
    if (!exe::WeaponController_HasParatrooperOrdnance(self->unit_B8, 0)) {
        if (u8(value4) == 0 || !exe::Unit_CanReleaseOrdnance(self->unit_B8)) {
            exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
            return;
        }
        construct = exe::PlaneBombFireMessageC4_Construct(&planeBombFireMessageC4);
    }
    else {
        if (u8(value4) == 0 || !exe::Plane_InParatrooperDropAltitude(self->unit_B8)) {
            exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
            return;
        }
        construct = exe::PlaneBombFireMessageC4_Construct(&planeBombFireMessageC4);
    }
    exe::Session_RouteMessage(self->unit_B8, construct, 0, 0);
    self->field_BC = 1;
    exe::Plane_PublishSlotByteDF0(self->unit_B8, self->field_BD);
}

// 6502C0
void function_6502C0(Object_15* self, s32 arg1) {
    self->field_74 = arg1;
}

// 669170
void HudSupportManagerScreen_SelectWeaponValue(HudSupportManagerScreen* self) {
    const s32 value_174 = self->selectedNode->field_8->field_174;
    auto* child_0 = self->field_40C->field_0.get();
    void* child_02 = &self->field_408;
    Object_17 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(child_02);
    u32 value = 0u;
    Object_18 local2{};
    u32 local3[2]{};
    Object_19 local4{};
    Object_24* child_4{};
    for (;;) {
        auto* child_40C = self->field_40C.get();
        if (child_0 == child_40C) break;
        if (value >> 24 != 0u) return;
        if (child_0->field_C == u16(value_174)) {
            auto* object = &child_0->field_10;
            exe::function_665340(&local4, object);
            auto* child_03 = object->field_4->field_0.get();
            local2.field_4.address = addressOf(child_03);
            local2.field_0.address = addressOf(object);
            for (;;) {
                child_4 = object->field_4.get();
                if (child_03 == child_4 || value >> 24 != 0u) break;
                if (child_03->field_C.get() == self->field_2A0.get()) {
                    self->field_334 = child_03->field_10;
                    value = (value & 0xFFFFFFu) | 0x1000000u;
                }
                exe::function_654EB0(&local2);
                child_03 = local2.field_4.get();
                child_02 = local.field_0.get();
            }
            auto* child_42 = local4.field_4.get();
            exe::function_664450(&local4, local3, &local4, *child_42, &local4, child_42);
            exe::free(local4.field_4);
            local4.field_4.address = 0;
            local4.field_8 = 0;
        }
        exe::function_6582D0(&local);
        child_02 = local.field_0.get();
        child_0 = local.field_4.get();
    }
    if (value >> 24 == 0u) self->field_334 = self->field_2A0->field_134;
}

// 67B4D0
void HudBombView_EnsureCamera(HudBombView* self, Observer* observer, s32 arg2) {
    if (!self->bsp_4C && !self->bsp_50) {
        Object_28 local{};
        BSP* bsp_4C{};
        if (observer && !callVirtual<bool>(observer, 23, {43})) {
            auto* new_ = exe::operator_new(1016);
            std::memset(new_, 0, 1016u);
            BSP* construct{};
            if (!new_) {
                construct = nullptr;
            }
            else {
                construct = exe::BombViewCamera_Construct(new_);
            }
            self->bsp_4C.address = addressOf(construct);
            local.field_0 = 1.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 1.0f;
            local.field_18 = 0.0f;
            local.field_1C = 0.0f;
            local.field_20 = 0.0f;
            local.field_24 = 0.0f;
            local.field_28 = 1.0f;
            local.field_2C = 0.0f;
            local.field_30 = 0.0f;
            local.field_34 = 0.0f;
            local.field_38 = 0.0f;
            local.field_3C = 1.0f;
            exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
            bsp_4C = self->bsp_4C.get();
        }
        else {
            auto* new_2 = as<TorpedoViewCamera>(exe::operator_new(972));
            std::memset(new_2, 0, 972u);
            BSP* construct2{};
            if (!new_2) {
                construct2 = nullptr;
            }
            else {
                construct2 = exe::TorpedoViewCamera_Construct(new_2);
            }
            self->bsp_50.address = addressOf(construct2);
            local.field_0 = 1.0f;
            local.field_4 = 0.0f;
            local.field_8 = 0.0f;
            local.field_C = 0.0f;
            local.field_10 = 0.0f;
            local.field_14 = 1.0f;
            local.field_18 = 0.0f;
            local.field_1C = 0.0f;
            local.field_20 = 0.0f;
            local.field_24 = 0.0f;
            local.field_28 = 1.0f;
            local.field_2C = 0.0f;
            local.field_30 = 0.0f;
            local.field_34 = 0.0f;
            local.field_38 = 0.0f;
            local.field_3C = 1.0f;
            exe::EntityPlaceAndCommit(construct2, 0, g_E188A8->world, &local);
            bsp_4C = self->bsp_50.get();
        }
        exe::Observer_RegisterPair(bsp_4C, &self->field_8);
    }
    auto* bsp_4C2 = self->bsp_4C.get();
    if (bsp_4C2) {
        exe::BombViewCamera_SetTarget(bsp_4C2, observer, arg2);
        const s32 setCameraMover = exe::Game_SetCameraMover(g_E188A8, self->bsp_4C);
        auto* bsp_4C3 = self->bsp_4C.get();
        if (bsp_4C3->field_C8 == 0) exe::EntityPose_RefreshWorld(bsp_4C3, setCameraMover);
        self->field_28 = bsp_4C3->field_FC;
        self->field_2C = bsp_4C3->field_100;
        self->field_30 = bsp_4C3->field_104;
    }
    auto* bsp_50 = self->bsp_50.get();
    if (bsp_50) {
        exe::TorpedoViewCamera_SetTarget(bsp_50, observer);
        const s32 setCameraMover2 = exe::Game_SetCameraMover(g_E188A8, self->bsp_50);
        auto* bsp_502 = self->bsp_50.get();
        if (bsp_502->field_C8 == 0) exe::EntityPose_RefreshWorld(bsp_502, setCameraMover2);
        self->field_28 = bsp_502->field_FC;
        self->field_2C = bsp_502->field_100;
        self->field_30 = bsp_502->field_104;
    }
    exe::Observer_RegisterPair(observer, &self->field_8);
}

// 67C1A0
// to polish: block left with break
void HudTorpedoBoatView_BindUnitCamera(HudTorpedoBoatView* self, UnitInstance* unitInstance) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* unitInstance_24 = self->unitInstance_24.get();
    if (unitInstance_24) exe::UnitInstance_SendRoleTransfer(unitInstance_24, 510, 0);
    auto* unitInstance_242 = self->unitInstance_24.get();
    if (unitInstance_242) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(unitInstance_242, p)) exe::Observer_UnregisterPair(self->unitInstance_24, p);
    }
    Object_28 local{};
    do {
        self->unitInstance_24.address = addressOf(unitInstance);
        if (self->bsp_2C) {
            exe::HudBinoculars_Reset(g_E198C4->hudBinoculars_4C);
            if (self->bsp_2C) break;
        }
        auto* new_ = as<ShipCaptainCamera>(exe::operator_new(1028));
        std::memset(new_, 0, 1028u);
        BSP* construct{};
        if (!new_) {
            construct = nullptr;
        }
        else {
            construct = exe::ShipCaptainCamera_Construct(new_);
        }
        self->bsp_2C.address = addressOf(construct);
        local.field_0 = 1.0f;
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_14 = 1.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_28 = 1.0f;
        local.field_2C = 0.0f;
        local.field_30 = 0.0f;
        local.field_34 = 0.0f;
        local.field_38 = 0.0f;
        local.field_3C = 1.0f;
        exe::EntityPlaceAndCommit(construct, 0, g_E188A8->world, &local);
        auto* bsp_2C = self->bsp_2C.get();
        bsp_2C->field_3EC = -1.553343f;
        bsp_2C->field_3F0 = 1.553343f;
        exe::Observer_RegisterPair(self->bsp_2C, &self->field_8);
    } while (false);
    auto* unitInstance_243 = self->unitInstance_24.get();
    auto* bsp_2C2 = self->bsp_2C.get();
    const bool yes = bsp_2C2->unitInstance_3AC.get() != unitInstance_243;
    exe::CameraMover_SetTargetAndMode(bsp_2C2, unitInstance_243, 0);
    if (yes) {
        auto* bsp_2C3 = self->bsp_2C.get();
        const float x = self->unitInstance_24->field_538->field_A0 * 0.75f;
        if (bsp_2C3->field_3E8 == 0) {
            bsp_2C3->field_384 = 0.0f;
            bsp_2C3->field_388 = 0.0f;
            bsp_2C3->field_38C = x;
            bsp_2C3->field_398 = x;
            bsp_2C3->field_394 = x;
            bsp_2C3->field_390 = x;
        }
        self->bsp_2C->field_A8 = self->unitInstance_24->field_A8 + 5.0f;
    }
    exe::Game_SetCameraMover(g_E188A8, self->bsp_2C);
    exe::HudBinoculars_BindUnit(g_E198C4->hudBinoculars_4C, self->bsp_2C);
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudWeaponGroupScreen_50, self->unitInstance_24, self->bsp_2C);
    auto* unitInstance_244 = self->unitInstance_24.get();
    if (unitInstance_244) {
        void* p2 = &self->field_8;
        if (!exe::Observer_IsPairRegistered(unitInstance_244, p2)) exe::Observer_RegisterPair(self->unitInstance_24, p2);
        self->field_1C = self->unitInstance_24->field_980;
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::weaponGroups::bind), "auto_weapons", "HudWeaponGroupScreen_BindUnit", enter_549260},
    {EXE_ROW(fn::weapons::BSP_PlaneHudScreen_UpdateBombFire), "auto_weapons", "PlaneHudScreen_UpdateBombFire", GAME_MEMBER(PlaneHudScreen_UpdateBombFire)},
    {EXE_ROW(fn::weapons::fn_6502C0), "auto_weapons", "function_6502C0", GAME_MEMBER(function_6502C0)},
    {EXE_ROW(fn::weapons::BSP_HudSupportManagerScreen_SelectWeaponValue), "auto_weapons", "HudSupportManagerScreen_SelectWeaponValue", GAME_MEMBER(HudSupportManagerScreen_SelectWeaponValue)},
    {EXE_ROW(fn::weapons::BSP_HudBombView_EnsureCamera), "auto_weapons", "HudBombView_EnsureCamera", GAME_MEMBER(HudBombView_EnsureCamera)},
    {EXE_ROW(fn::weapons::BSP_HudTorpedoBoatView_BindUnitCamera), "auto_weapons", "HudTorpedoBoatView_BindUnitCamera", GAME_MEMBER(HudTorpedoBoatView_BindUnitCamera)},
};
extern "C" const x32::Fn k3a_00669170 = GAME_MEMBER(HudSupportManagerScreen_SelectWeaponValue); extern "C" void k3_00669170(x32::Cpu& c) { k3a_00669170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067B4D0 = GAME_MEMBER(HudBombView_EnsureCamera); extern "C" void k3_0067B4D0(x32::Cpu& c) { k3a_0067B4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067C1A0 = GAME_MEMBER(HudTorpedoBoatView_BindUnitCamera); extern "C" void k3_0067C1A0(x32::Cpu& c) { k3a_0067C1A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00549260 = &::game::xweapons549260e::enter_549260; extern "C" void k3_00549260(x32::Cpu& c) { k3a_00549260(c); }   // K3 direct target (batch 6: adapter of this module)
