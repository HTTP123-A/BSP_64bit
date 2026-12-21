// xai536800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "xai536800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai536800e {
namespace {
// 537E10
void function_537E10() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 538910
Ref<Object_9>* function_538910(Object_4* self, Object_14* object) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        auto* observer_0 = object->observer_0.get();
        do {
            if (child_42->field_C >= addressOf(observer_0)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_15 part; u8 rest[4]; } local_{};
    Object_15& local = local_.part;
    if (child_4 == self->field_4.get() || object->observer_0.address < child_4->field_C) {
        local.observer_0.address = object->observer_0.address;
        local.field_4 = 0;
        auto* result = exe::function_538680(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 538CD0
s32 HudFormationScreen_GetScreenId() {
    return 42;
}

// 538D60
void HudFormationScreen_AddMemberMarker(HudFormationScreen* self, Object_4* object, Observer* observer, s32 arg3) {
    Object_14& local = argumentObject<Object_14>(2);
    auto* result = exe::function_538910(object, &local);
    auto* allocate2 = as<HudMap>(allocate(416u));
    Object_9* unitMarkerModel{};
    if (!allocate2) {
        unitMarkerModel = nullptr;
    }
    else {
        unitMarkerModel = exe::HudMap_CreateUnitMarkerModel(allocate2, local.observer_0, self->field_C, &self->field_20);
    }
    (*result).address = addressOf(unitMarkerModel);
    auto* sceneNode_128 = unitMarkerModel->sceneNode_128.get();
    if (sceneNode_128) exe::SceneNode_SetVisibilityFactor(sceneNode_128, 0, 0);
}

// 53A4D0
void HudFormationScreen_Enter(HudFormationScreen* self) {
    auto* object_26 = g_E188D8.get();
    if (object_26) {
        auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(object_26).group);
        self->unitGroup_138.address = addressOf(unitGroup_284);
        if (!unitGroup_284) {
            exe::InGameInterface_CollapseOverlays(g_E198C4, 1, 1);
            return;
        }
        auto* entityPose_14 = unitGroup_284->entityPose_14.get();
        if (entityPose_14->worldValid == 0) unitGroup_284 = exe::EntityPose_RefreshWorld(entityPose_14, unitGroup_284);
        auto* object = &entityPose_14->world;
        self->field_17C = entityPose_14->world.field_30;
        if (entityPose_14->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14, unitGroup_284);
        const float x_38 = object->field_38;
        const float x_18C = self->field_18C;
        auto* child_178 = self->field_178.get();
        self->field_180 = x_38;
        struct { Object_24 part; u8 rest[4]; } local_{};
        Object_24& local = local_.part;
        local.field_1C.length = bitsOf(self->field_17C);
        local.field_1C.characters.address = bitsOf(x_18C);
        local.field_24 = x_38;
        callVirtual(child_178, 12, {&local.field_1C});
        const float x_188 = self->field_188;
        const float x_180 = self->field_180;
        auto* child_174 = self->field_174.get();
        local.field_1C.length = bitsOf(self->field_17C);
        local.field_1C.characters.address = bitsOf(x_188);
        local.field_24 = x_180;
        callVirtual(child_174, 12, {&local.field_1C});
        if (self->unitGroup_138) {
            exe::AwardTracker_FinishActiveHint(exe::AwardTracker_GetSingleton(0));
            exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
            exe::NativeString_Assign(&local.field_4, kText_FORMATIONPERMANENT);
            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(&local.field_4), &local.field_4, 0);
            local.field_4.destroy();
            s32 memberCount = self->unitGroup_138->memberCount;
            local.field_4.length = memberCount;
            for (s32 i = 0; i < memberCount; ++i) {
                auto* memberAt = exe::UnitGroup_MemberAt(self->unitGroup_138, i);
                if (memberAt) {
                    exe::Observer_RegisterPair(memberAt, &self->field_64);
                    exe::HudFormationScreen_AddMemberMarker(self, &self->field_110, memberAt, 1.0f);
                    exe::HudFormationScreen_AddMemberMarker(self, &self->field_11C, memberAt, 1.0f);
                    auto* cloneSubtree = exe::GuiWidget_CloneSubtree(self->guiWidget_B0, 0);
                    exe::NativeString_Assign(&local.field_C, kText_icon_Icon);
                    auto* childByName = exe::GuiWidget_FindChildByName(cloneSubtree, &local.field_C, 1);
                    local.field_C.destroy();
                    callVirtual(childByName, 34, {exe::Hud_PayloadIconFrame(memberAt->field_538), 0, 1.0f});
                    callVirtual(childByName, 13, {1});
                    exe::GuiListbox_InsertRow(self->guiListbox_AC, cloneSubtree, 0, 0);
                    if (addressOf(memberAt) == addressOf(entityPose_14)) exe::GuiListbox_SelectRow(self->guiListbox_AC, childByName);
                    exe::NativeString_Assign(&local.field_14, s32(game::exe::var::strings::empty));
                    auto* withSceneNode = exe::GuiWidget_CreateWithSceneNode(13, &local.field_14, 0);
                    const s32 characters = local.field_14.characters.address;
                    local.guiWidget_0.address = addressOf(withSceneNode);
                    if (characters != 0) {
                        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_14.length + 1);
                        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
                    }
                    exe::GuiWidget_SetLocalZAndBounds(withSceneNode, -1e+03f);
                    callVirtual(withSceneNode, 13 /* SetVisible */, {1});
                    exe::NativeString_Assign(&local.field_1C, g_E08694);
                    exe::GuiCurve_SetTexture(withSceneNode, &local.field_1C);
                    local.field_1C.destroy();
                    local.field_28 = 0.5f;
                    local.field_2C = 1.0f;
                    local.field_30 = 0.5f;
                    local.field_34 = 0.5f;
                    callVirtual(withSceneNode, 20 /* SetColor */, {&local.field_28});
                    exe::GuiWidget_AttachChild(self->guiWidget_98, withSceneNode, 0);
                    exe::function_5389D0(&self->field_128, &local);
                    memberCount = local.field_4.length;
                }
            }
        }
    }
    self->field_13C = callVirtual<s32>(self->unitGroup_138->entityPose_14->field_738.get(), 20);
    self->field_7C = 0;
    self->field_7D = 0;
    exe::HudFormationScreen_HideAllWidgets(self);
}

// 545410
void HudWeaponGroupScreen_SetUnitGroupRoles(HudWeaponGroupScreen* self, Unit* unit2, s32 arg2) {
    if (exe::Unit_HasWeaponGroup(unit2, self->field_44) || arg2 != 1) {
        const s32 value = self->field_44 - 1;
        switch (value) {
        case 0: {
            exe::UnitInstance_SendRoleTransfer(unit2, 4, arg2);
            return;
        }
        case 1: {
            exe::UnitInstance_SendRoleTransfer(unit2, 12, arg2);
            return;
        }
        case 2: {
            exe::UnitInstance_SendRoleTransfer(unit2, 16, arg2);
            return;
        }
        case 3: {
            exe::UnitInstance_SendRoleTransfer(unit2, 32, arg2);
            return;
        }
        case 4: {
            exe::UnitInstance_SendRoleTransfer(unit2, 128, arg2);
            return;
        }
        }
    }
}

// 5A3830
void HudMapArrowWidget_SetAiArrow(HudMapArrowWidget* self, Object_40* object, Vec3* to, Vec3* to2, s32 arg4, s32 arg5) {
    callVirtual(self->curve.get(), 13, {0});
    auto* object2 = &self->segments;
    auto* object3 = object2;
    s32 value = 8;
    for (;;) {
        callVirtual(object3->guiCurve_0.get(), 13 /* SetVisible */, {0});
        object3 = advance(object3, 4);
        const s32 value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    auto* guiCurve_0 = object2->guiCurve_0.get();
    const float x = to->x;
    Object_41 local2{};
    local2.field_0 = float(g_E188A8->field_61F != 0 ? 1000 : 0);
    Object_41 local{};
    local.field_8 = x;
    const float x_54C = object->field_54C;
    local.field_10 = to->z;
    const float x_30 = object->field_30;
    local2.field_8 = to2->x;
    local2.field_10 = to2->z;
    const float global_E08890 = g_E08890;
    local.field_0 = (local.field_8 - x_54C) / x_30 + global_E08890;
    const float x_550 = object->field_550;
    const float x_34 = object->field_34;
    const float global_E08894 = g_E08894;
    local.field_4 = (x_550 - local.field_10) / x_34 + global_E08894;
    local.field_8 = global_E08890 + (local2.field_8 - x_54C) / x_30;
    local.field_C = global_E08894 + (x_550 - local2.field_10) / x_34;
    exe::GuiCurve_ClearPoints(guiCurve_0);
    local.field_0 = local2.field_0 + local.field_0;
    local.field_4 += 0.0f;
    exe::GuiCurve_AddPoint(object2->guiCurve_0, &local, object->field_5CC * 0.02f);
    auto* guiCurve_02 = object2->guiCurve_0.get();
    local2.field_0 += local.field_8;
    local2.field_4 = local.field_C + 0.0f;
    exe::GuiCurve_AddPoint(guiCurve_02, &local2, object->field_5CC * 0.02f);
    callVirtual(object2->guiCurve_0.get(), 20 /* SetColor */, {arg4});
    String string{};
    exe::NativeString_Assign(&string, table_E08884[arg5]);
    exe::GuiCurve_SetTexture(object2->guiCurve_0, &string);
    string.destroy();
    exe::GuiCurve_RebuildControlPoints(object2->guiCurve_0);
    callVirtual(object2->guiCurve_0.get(), 13 /* SetVisible */, {1});
    auto* object4 = as<Object_44>(&self->segments.field_4);
    s32 value3 = 7;
    for (;;) {
        callVirtual(object4->field_0.get(), 13, {0});
        object4 = advance(object4, 4);
        const s32 value4 = value3 - 1;
        if (value3 == 1) return;
        value3 = value4;
    }
}

// 64A610
void ObservedOwnerBase_Destroy(ObservedOwnerBase* self) {
    self->field_0 = kTable_ObservedOwnerBase;
    auto* observer_14 = self->observer_14.get();
    if (observer_14) exe::Observer_UnregisterPair(observer_14, self);
    exe::CallbackOwner_Destroy(self);
}

// 66E590
void SupportSites_CollectNonEmpty(SupportSites* self, Object_47* list, s32 filter) {
    exe::SupportSites_Collect(self, list, filter);
    auto* child_0 = list->field_4->field_0.get();
    for (;;) {
        if (child_0 == list->field_4.get()) return;
        if (child_0->field_14 == 0) {
            checked::checkIterator(child_0 != list->field_4.get());
            auto* child_02 = child_0->field_0.get();
            checked::checkIteratorNode(addressOf(list), addressOf(child_0));
            if (child_0 == list->field_4.get()) {
                child_0 = child_02;
            }
            else {
                (*child_0->field_4.get()).address = child_0->field_0.address;
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::function_5A0B80(&child_0->field_C);
                exe::free(child_0);
                --list->field_8;
                child_0 = child_02;
            }
        }
        else {
            checked::checkIterator(child_0 != list->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 6AC5D0
// to polish: long
Vec3* ShipAi_LandPadApproachPoint(ShipAi* self, Vec3* to, Vec3* to2, s32 arg3, float x4) {
    Object_50 local3{};
    auto* forwardXZNormalized = exe::Entity_ForwardXZNormalized(self, &local3.field_1C);
    const s32 value_208 = self->field_208;
    Object_52 local2{};
    local2.field_8 = forwardXZNormalized->field_0;
    float x_8 = local2.field_8;
    local2.field_C = forwardXZNormalized->field_8;
    Object_50 local{};
    if (value_208 != arg3) {
        self->field_208 = arg3;
        if (self->flagA90 == 0) exe::EntityPose_RefreshWorld(self, forwardXZNormalized);
        self->field_20C = self->lookAhead340;
        self->field_210 = self->shoulderAngle1b4;
        self->field_214 = self->shoulderOffset1b8;
        self->field_218 = 1e+03f;
        self->field_21C = 8e+02f;
        auto* groupForLayerOrBelow = exe::AvoidZoneManager_GroupForLayerOrBelow(exe::AvoidZoneManager_GetSingleton(0), arg3);
        if (groupForLayerOrBelow) {
            if (self->flagA90 == 0) exe::EntityPose_RefreshWorld(self, groupForLayerOrBelow);
            local.field_0 = self->lookAhead340;
            local.field_4 = self->shoulderOffset1b8;
            auto* zoneContainingPoint = exe::AvoidZoneGroup_ZoneContainingPoint(groupForLayerOrBelow, &local);
            const float x_82 = local2.field_8;
            s32 segmentHitThunk{};
            if (!zoneContainingPoint) {
                local3.field_10.field_0 = x_82 * 1e+05f;
                local3.field_14 = 1e+05f * local2.field_C;
                local2.field_0 = local3.field_10.field_0 + local.field_0;
                local2.field_4 = local3.field_14 + local.field_4;
                local3.field_0 = local2.field_0;
                local3.field_4 = local2.field_4;
                segmentHitThunk = exe::AvoidZoneGroup_SegmentHitThunk(groupForLayerOrBelow, &local, &local3, &local3.field_8);
            }
            else {
                local2.field_0 = x_82 * -1e+05f;
                local2.field_4 = -1e+05f * local2.field_C;
                local3.field_10.field_0 = local2.field_0 + local.field_0;
                local3.field_14 = local2.field_4 + local.field_4;
                local3.field_0 = local3.field_10.field_0;
                local3.field_4 = local3.field_14;
                segmentHitThunk = exe::AvoidZone_SegmentHit(zoneContainingPoint, &local, &local3, &local3.field_8, &local2);
            }
            if (u8(segmentHitThunk) != 0) {
                local3.field_10.field_0 = local3.field_8 - local2.field_8;
                local3.field_14 = local3.field_C - local2.field_C;
                local.field_0 = local3.field_10.field_0;
                local.field_4 = local3.field_14;
            }
            self->field_20C = local.field_0;
            self->field_210 = 0.0f;
            self->field_214 = local.field_4;
            local2.field_0 = self->field_218;
            const float x_0 = local2.field_0;
            local3.field_10.field_0 = x_0 * local2.field_8;
            local3.field_14 = x_0 * local2.field_C;
            local2.field_0 = local.field_0 - local3.field_10.field_0;
            local2.field_4 = local.field_4 - local3.field_14;
            local3.field_8 = local2.field_0;
            local3.field_C = local2.field_4;
            const bool segmentHitThunk2 = exe::AvoidZoneGroup_SegmentHitThunk(groupForLayerOrBelow, &local, &local3.field_8, &local3);
            float x_4 = local.field_4;
            float x_02 = local.field_0;
            if (segmentHitThunk2) {
                local3.field_10.field_0 = x_02 - local3.field_0;
                local3.field_14 = x_4 - local3.field_4;
                self->field_218 = exe::Vector2f_LengthWithCutoff(&local3.field_10);
                x_4 = local.field_4;
                x_02 = local.field_0;
            }
            const float x_83 = local2.field_8;
            local3.field_10.field_0 = x_83 * 5.0f;
            const float x_C = local2.field_C;
            local3.field_14 = 5.0f * x_C;
            local2.field_0 = local3.field_10.field_0 + x_02;
            local2.field_4 = local3.field_14 + x_4;
            local3.field_8 = local2.field_0;
            local3.field_C = local2.field_4;
            local2.field_0 = self->field_21C;
            const float x_03 = local2.field_0;
            local3.field_10.field_0 = x_83 * x_03;
            local3.field_14 = x_03 * x_C;
            local2.field_0 = x_02 + local3.field_10.field_0;
            local2.field_4 = x_4 + local3.field_14;
            local3.field_0 = local2.field_0;
            local3.field_4 = local2.field_4;
            if (exe::AvoidZoneGroup_SegmentHitThunk(groupForLayerOrBelow, &local3.field_8, &local3, &local3.field_1C) != 0) {
                local3.field_10.field_0 = local.field_0 - local3.field_1C;
                local3.field_14 = local.field_4 - local3.field_20;
                self->field_21C = exe::Vector2f_LengthWithCutoff(&local3.field_10) * 0.9f;
            }
        }
        x_8 = local2.field_8;
    }
    const float x = self->field_20C - to2->x;
    local3.field_1C = -0.0f - local2.field_C;
    local3.field_10.field_0 = x;
    local3.field_18 = self->field_214 - to2->z;
    const float x_18 = local3.field_18;
    const float x_C2 = local2.field_C;
    const float x_04 = local3.field_10.field_0;
    local.field_0 = x_18 * x_C2 + x_04 * x_8;
    local2.field_0 = x_18 * x_8 + x_04 * local3.field_1C;
    local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
    const float x_05 = local2.field_0;
    float x_06{};
    float x2{};
    if (x_05 > x4) {
        local.field_0 = self->field_218;
        if (local.field_0 > x4) {
            local.field_0 = x4;
            x_06 = local.field_0;
        }
        else {
            local.field_0 = local.field_0;
            x_06 = local.field_0;
        }
    }
    else {
        const float x_07 = local.field_0;
        if (!(x_07 > x4) && !(-x_07 > self->field_21C)) {
            local2.field_0 = x_05 / x4;
            const float interpolateClamped = exe::Math_InterpolateClamped(0.5f, 1.0f, 1.0f, 0, local2.field_0);
            local2.field_0 = interpolateClamped * x4 - local.field_0;
            local.field_0 = -self->field_218;
            const float x3 = !(local.field_0 > local2.field_0) ? local2.field_0 : local.field_0;
            local2.field_0 = x3;
            const float x_08 = local2.field_0;
            local3.field_10.field_0 = local2.field_8 * x_08;
            local3.field_14 = x_08 * local2.field_C;
            local3.field_1C = self->field_20C + local3.field_10.field_0;
            local3.field_20 = self->field_210 + 0.0f;
            x2 = self->field_214 + local3.field_14;
            local3.field_24 = x2;
            to->x = local3.field_1C;
            to->y = local3.field_20;
            to->z = local3.field_24;
            return to;
        }
        local2.field_0 = self->field_218;
        if (!(local2.field_0 > x4)) x4 = local2.field_0;
        local2.field_0 = x4;
        x_06 = local2.field_0;
    }
    local3.field_10.field_0 = x_8 * x_06;
    local3.field_14 = x_06 * x_C2;
    local3.field_1C = self->field_20C - local3.field_10.field_0;
    local3.field_20 = self->field_210 - 0.0f;
    x2 = self->field_214 - local3.field_14;
    local3.field_24 = x2;
    to->x = local3.field_1C;
    to->y = local3.field_20;
    to->z = local3.field_24;
    return to;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_537E10), "auto_ai", "function_537E10", GAME_STDCALL(function_537E10)},
    {EXE_ROW(fn::AI::fn_538910), "auto_ai", "function_538910", GAME_MEMBER(function_538910)},
    {EXE_ROW(fn::ai::HudFormationScreen_GetScreenId), "auto_ai", "HudFormationScreen_GetScreenId", GAME_STDCALL(HudFormationScreen_GetScreenId)},
    {EXE_ROW(fn::ai::BSP_HudFormationScreen_AddMemberMarker), "auto_ai", "HudFormationScreen_AddMemberMarker", GAME_MEMBER(HudFormationScreen_AddMemberMarker)},
    {EXE_ROW(fn::ai::HudFormationScreen_Enter), "auto_ai", "HudFormationScreen_Enter", GAME_MEMBER(HudFormationScreen_Enter)},
    // 545410 moved to weapons/parts/weapon_groups.cpp (setUnitRoles, the group table; it keeps the auto_ai switch through rep_came_from)
    {EXE_ROW(fn::hud::BSP_HudMapArrowWidget_SetAiArrow), "auto_ai", "HudMapArrowWidget_SetAiArrow", GAME_MEMBER(HudMapArrowWidget_SetAiArrow)},
    {EXE_ROW(fn::other::BSP_ObservedOwnerBase_Destroy), "auto_ai", "ObservedOwnerBase_Destroy", GAME_MEMBER(ObservedOwnerBase_Destroy)},
    {EXE_ROW(fn::supportSites::collectNonEmpty), "auto_ai", "SupportSites_CollectNonEmpty", GAME_REGISTERS(SupportSites_CollectNonEmpty)},
    {EXE_ROW(fn::shipAi::landPadApproachPoint), "auto_ai", "ShipAi_LandPadApproachPoint", GAME_MEMBER(ShipAi_LandPadApproachPoint)},
};
extern "C" const x32::Fn k3a_00538910 = GAME_MEMBER(function_538910); extern "C" void k3_00538910(x32::Cpu& c) { k3a_00538910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00538D60 = GAME_MEMBER(HudFormationScreen_AddMemberMarker); extern "C" void k3_00538D60(x32::Cpu& c) { k3a_00538D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A3830 = GAME_MEMBER(HudMapArrowWidget_SetAiArrow); extern "C" void k3_005A3830(x32::Cpu& c) { k3a_005A3830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A610 = GAME_MEMBER(ObservedOwnerBase_Destroy); extern "C" void k3_0064A610(x32::Cpu& c) { k3a_0064A610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066E590 = GAME_REGISTERS(SupportSites_CollectNonEmpty); extern "C" void k3_0066E590(x32::Cpu& c) { k3a_0066E590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
