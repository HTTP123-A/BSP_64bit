// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "own/ships/role_state.h"   // the unit group of a unit lives in the owner of the role owner layer
#include "own/menu/formation_view.h"   // B20.11 deployzoom: the box from the circle, zoom / pan, one mapping for drag, pick, lines, camera
#include "own/menu/formation_members.h"
#include "h53a8e0_calls.h"

namespace game::h53a8e0 {
namespace {
// 53A8E0
// to polish: block left with break, long
// deployzoom (B20.11): every screen <-> formation mapping goes through formation_view (zoom, pan); was -x / +30h + 0.5, z / +34h + 0.5
void HudFormationScreen_Update(HudFormationScreen* self, float x1) {
    self->field_95 = 0;
    if (self->field_4 != 0) {
        if (exe::InputAction_WasPressedThisFrame(75) && g_E188A8->field_61F == 0) exe::HudFormationScreen_RestoreUnitInputContexts();
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        auto* copyActiveHintName = exe::AwardTracker_CopyActiveHintName(exe::AwardTracker_GetSingleton(0), &string);
        const s32 characters = string.characters.address;
        const bool yes = *copyActiveHintName == 0;
        if (characters != 0) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), characters, sizedStoragePool, 1);
        }
        if (yes) {
            exe::NativeString_Assign(&string, kText_MAPPERMANENT);
            exe::AwardTracker_TriggerHint(exe::AwardTracker_GetSingleton(0), &string, 0);
            string.destroy();
        }
        auto* object_17 = g_E188D8.get();
        if (object_17) {
            auto* unitGroup_284 = pointer<UnitGroup>(::units::roleOf(object_17).group);
            if (::menu::openFormationAnew(addressOf(self), addressOf(unitGroup_284))) return;   // memreview: a ship joined or left, or the formation has ended
            Object_5 local{};
            local.unitGroup_8.address = addressOf(unitGroup_284);
            Object_6 local2{};
            String string2{};
            Vec3 place{};
            Object_7 local3{};
            Object_8 local4{};
            struct { Object_9 part; u8 rest[8]; } local5_{};
            Object_9& local5 = local5_.part;
            Math math{};
            struct { CommandTarget part; u8 rest[60]; } commandTarget_{};
            CommandTarget& commandTarget = commandTarget_.part;
            if (unitGroup_284) {
                formation_view::frame(self, x1);                 // zoom / pan keys, box +30h / +34h from the circle +90h
                auto* singleton = exe::InputManager_GetSingleton(0);
                const float x_2994 = singleton->inputManager_4->field_2994;
                auto* singleton2 = exe::InputManager_GetSingleton(0);
                auto* inputManager_4 = singleton2->inputManager_4.get();
                float x = inputManager_4->field_29C4 + x_2994;
                if (!(x > 0.0f)) x = -0.0f - x;
                bool yes2 = x > 0.0001f;
                auto* singleton3 = exe::InputManager_GetSingleton(inputManager_4);
                const float x_29C4 = singleton3->inputManager_4->field_29C4;
                auto* singleton4 = exe::InputManager_GetSingleton(0);
                string.length = bitsOf(singleton4->inputManager_4->field_2994);
                local2.field_14 = floatOf(string.length) * 0.02f;
                local2.field_18 = 0.02f * x_29C4;
                exe::Hud_UnitOrderIcon(self);
                if (!yes2) {
                    if (self->field_7D != 0) {
                        self->field_7C = 0;
                        self->field_7D = 0;
                    }
                    self->field_80 = 1.0f;
                }
                else {
                    self->field_7C = 1;
                    self->field_7D = 1;
                    auto* memberRecordAt = exe::UnitGroup_MemberRecordAt(self->unitGroup_138, self->field_8C);
                    const s32 value_14 = self->unitGroup_138->field_14;
                    if (pointer<EntityPose>(value_14)->worldValid == 0) exe::EntityPose_RefreshWorld(value_14);
                    if (memberRecordAt->field_0 == self->unitGroup_138->field_14) {
                        local2.field_14 = 0.0f;
                        local2.field_18 = 0.0f;
                        self->field_7C = 0;
                        self->field_7D = 0;
                        yes2 = false;
                    }
                    auto* vec2f = &self->field_84;
                    float x2, x3;
                    formation_view::toScreen(self, memberRecordAt->field_10, memberRecordAt->field_20, x2, x3);
                    string.length = bitsOf(x2);
                    string.characters.address = bitsOf(x3);
                    if (!exe::Vec2f_Equal(vec2f, &string)) {
                        self->field_80 = 1.0f;
                    }
                    else {
                        self->field_80 = x1 * 16.0f + self->field_80;
                    }
                    if (self->field_80 > 4e+01f) self->field_80 = 4e+01f;
                    vec2f->x = x2;
                    vec2f->y = x3;
                    const float x_80 = self->field_80;
                    const float x4 = x_80 * local2.field_14 + x2;
                    const float x5 = x_80 * local2.field_18 + x3;
                    exe::GuiManager_SetCursorPosition(exe::GuiManager_GetOrCreate(vec2f), x4, x5);
                }
                const s32 value_8C = self->field_8C;
                if (value_8C >= 0) {
                    const s32 memberAt = exe::UnitGroup_MemberAt(unitGroup_284, value_8C);
                    if (exe::InputAction_WasPressedThisFrame(80)) {
                        const s32 value_142 = self->unitGroup_138->field_14;
                        if (memberAt != value_142) {
                            exe::Entity_IssueCommand(value_142, game::exe::var::data::data_E08FB0, exe::CommandTarget_FromEntity(&commandTarget, memberAt, 0), 1);
                            exe::Entity_IssueCommand(value_142, game::exe::var::data::data_E08F60, exe::CommandTarget_FromEntity(&commandTarget, memberAt, 0), 1);
                            exe::GuiListbox_GetSelectedIndex(self->guiListbox_AC);
                            const s32 indexOfMember = exe::UnitGroup_IndexOfMember(self->unitGroup_138, value_142);
                            auto* unitGroup_138 = self->unitGroup_138.get();
                            auto* memberRecordAt2 = exe::UnitGroup_MemberRecordAt(unitGroup_138, indexOfMember);
                            float x6, x7;
                            formation_view::toScreen(self, memberRecordAt2->field_10, memberRecordAt2->field_20, x6, x7);
                            exe::GuiManager_SetCursorPosition(exe::GuiManager_GetOrCreate(unitGroup_138), x6, x7);
                        }
                    }
                    unitGroup_284 = local.unitGroup_8.get();
                }
                bool leave{};
                s32 value_143{};
                do {
                    leave = false;
                    if (!exe::InputAction_WasPressedThisFrame(216)) {
                        if (self->field_7C == 0 && !yes2) {
                            if (self->field_94 == 0 || self->field_95 != 0) {
                                value_143 = unitGroup_284->field_14;
                                if (pointer<EntityPose>(value_143)->worldValid == 0) {
                                    exe::EntityPose_RefreshWorld(value_143);
                                    leave = true;
                                }
                                else {
                                    leave = true;
                                }
                            }
                        }
                        else if (!exe::InputAction_WasReleasedThisFrame(216)) {
                            auto* orCreate = exe::GuiManager_GetOrCreate(0);
                            const s32 value_8C2 = self->field_8C;
                            string.length = bitsOf(orCreate->pointer);
                            auto* unitGroup_1382 = self->unitGroup_138.get();
                            string.characters.address = bitsOf(orCreate->field_60);
                            auto* memberRecordAt3 = exe::UnitGroup_MemberRecordAt(unitGroup_1382, value_8C2);
                            const s32 memberCount = self->unitGroup_138->memberCount;
                            {   float fx, fz;                                   // the pointer's place in the formation; kept negated as before
                                formation_view::toFormation(self, floatOf(string.length), floatOf(string.characters.address), fx, fz);
                                at<float>(&string, 8) = -fx;
                                local.field_0 = bitsOf(-fz);
                            }
                            if (memberCount > 0) {
                                s32 value = 0;
                                bool leave2 = false;
                                for (;;) {
                                    if (value != self->field_8C) {
                                        auto* memberRecordAt4 = exe::UnitGroup_MemberRecordAt(self->unitGroup_138, value);
                                        const float x8 = at<float>(&string, 8);
                                        const float x_20 = memberRecordAt4->field_20;
                                        float x9 = 0.0f - x8 - memberRecordAt4->field_10;
                                        if (!(x9 > 0.0f)) x9 = -0.0f - x9;
                                        const bool yes3 = 2.2e+02f > x9;
                                        const float x_0 = floatOf(local.field_0);
                                        float x10 = 0.0f - x_0 - x_20;
                                        if (!(x10 > 0.0f)) x10 = -0.0f - x10;
                                        local.field_4 = bitsOf(x10);
                                        const bool yes4 = 4e+02f > floatOf(local.field_4);
                                        if ((yes3 && yes4) || std::sqrt(x_0 * x_0 + x8 * x8) > self->field_90) break;
                                    }
                                    ++value;
                                    if (value >= self->unitGroup_138->memberCount) {
                                        leave2 = true;
                                        break;
                                    }
                                }
                                if (!leave2) {
                                    if (self->field_94 != 0 && self->field_95 == 0) break;
                                    value_143 = unitGroup_284->field_14;
                                    if (pointer<EntityPose>(value_143)->worldValid != 0) {
                                        leave = true;
                                        break;
                                    }
                                    exe::EntityPose_RefreshWorld(value_143);
                                    leave = true;
                                    break;
                                }
                            }
                            const float x11 = -0.0f - floatOf(local.field_0);
                            memberRecordAt3->field_10 = -0.0f - at<float>(&string, 8);
                            memberRecordAt3->field_20 = x11;
                            self->field_95 = 1;
                            self->field_94 = 1;
                            if (self->field_94 == 0 || self->field_95 != 0) {
                                value_143 = unitGroup_284->field_14;
                                if (pointer<EntityPose>(value_143)->worldValid == 0) {
                                    exe::EntityPose_RefreshWorld(value_143);
                                    leave = true;
                                }
                                else {
                                    leave = true;
                                }
                            }
                        }
                        else {
                            self->field_7C = 0;
                            if (self->field_94 == 0 || self->field_95 != 0) {
                                value_143 = unitGroup_284->field_14;
                                if (pointer<EntityPose>(value_143)->worldValid == 0) {
                                    exe::EntityPose_RefreshWorld(value_143);
                                    leave = true;
                                }
                                else {
                                    leave = true;
                                }
                            }
                        }
                    }
                    else {
                        formation_view::pickNearest(self);      // 535F50 with the view's mapping
                        if (self->field_94 == 0 || self->field_95 != 0) {
                            value_143 = unitGroup_284->field_14;
                            if (pointer<EntityPose>(value_143)->worldValid == 0) {
                                exe::EntityPose_RefreshWorld(value_143);
                                leave = true;
                            }
                            else {
                                leave = true;
                            }
                        }
                    }
                } while (false);
                while (!leave) {
                    auto* unitGroup_1383 = self->unitGroup_138.get();
                    if (unitGroup_1383) {
                        const s32 construct = exe::SessionMessage_FORMATION_SET_Construct(&commandTarget, unitGroup_1383);
                        exe::UnitGroup_BroadcastFormation(self->unitGroup_138->field_14, construct);
                        exe::SessionMessageFormation_Destruct(&commandTarget);
                    }
                    self->field_94 = 0;
                    value_143 = unitGroup_284->field_14;
                    if (pointer<EntityPose>(value_143)->worldValid != 0) break;
                    exe::EntityPose_RefreshWorld(value_143);
                    leave = true;
                }
                auto* unitGroup_1384 = self->unitGroup_138.get();
                Object_23* object = pointer<Object_23>(value_143 + 204);
                const s32 memberCount2 = unitGroup_284->memberCount;
                local2.field_20 = exe::UnitGroup_IndexOfMember(unitGroup_1384, unitGroup_1384->field_14);
                if (memberCount2 > 0) {
                    at<s32>(&string, 8) = -1;
                    local.field_4 = 0;
                    s32 value_20{};
                    float x12{};
                    s32 value_54{};
                    s32 value2{};
                    Object_25* object2{};
                    s32 value_58{};
                    s32 value_5C{};
                    Object_14* object_14{};
                    Object_14* object_142{};
                    s32 value_0{};
                    Vec3* transformProjectPoint{};
                    s32 value_4{};
                    s32 value_42{};
                    s32 value_8{};
                    s32 value3{};
                    s32 value4{};
                    s32 value_144{};
                    s32 value_24{};
                    s32 value_2C{};
                    Object_26* memberRecord{};
                    s32 singleton5{};
                    s32 value_34{};
                    s32 value_43{};
                    do {
                        const s32 memberAt2 = exe::UnitGroup_MemberAt(local.unitGroup_8, local.field_4);
                        local.field_0 = memberAt2;
                        if (memberAt2 != 0) {
                            ++at<s32>(&string, 8);
                            auto* result = exe::function_538910(&self->field_11C, &local);
                            local2.field_10 = floatOf(*result);
                            auto* result2 = exe::function_538910(&self->field_110, &local);
                            const s32 value_02 = local.field_0;
                            const s32 result22 = *result2;
                            if (pointer<EntityPose>(value_02)->worldValid == 0) exe::EntityPose_RefreshWorld(value_02);
                            std::memcpy(&commandTarget.field_70, pointer<void>(value_02 + 204), 64u);
                            local3.field_4 = 0.0f;
                            local3.field_8 = 0.0f;
                            local3.field_C = 0.0f;
                            local3.field_10 = 0.0f;
                            local3.field_18 = 0.0f;
                            local3.field_1C = 0.0f;
                            local3.field_20 = 0.0f;
                            local3.field_24 = 0.0f;
                            local3.field_2C = 0.0f;
                            local3.field_30 = 0.0f;
                            local3.field_34 = 0.0f;
                            local3.field_38 = 0.0f;
                            local3.field_0 = 0.5f * formation_view::markerScale(self);   // markers keep a least size when zoomed out
                            local3.field_14 = local3.field_0;
                            local3.field_28 = local3.field_0;
                            local3.field_3C = 1.0f;
                            exe::Matrix_Copy4x4X87(&commandTarget.field_BC, &local3);
                            exe::Matrix_Copy4x4X87(&commandTarget.field_70, exe::Matrix_Multiply4x4(&commandTarget.field_70, &commandTarget.field_FC, &commandTarget.field_BC));
                            if (pointer<EntityPose>(value_02)->worldValid == 0) exe::EntityPose_RefreshWorld(value_02);
                            const float x13 = self->field_190 - 1e+02f;
                            Object_23* object3 = pointer<Object_23>(value_02 + 204);
                            commandTarget.field_A0 = pointer<EntityPose>(value_02)->world.field_30;
                            commandTarget.field_A4 = object3->field_34;
                            const float x_38 = object3->field_38;
                            commandTarget.field_A4 = x13;
                            commandTarget.field_A8 = x_38;
                            callVirtual(pointer<void>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(bitsOf(local2.field_10)), 12)), 12)), 13, {&commandTarget.field_70});
                            float x14{};
                            SceneNode* sceneNode_C{};
                            if (value_02 == local.unitGroup_8->field_14) {
                                sceneNode_C = pointer<Object_28>(result22)->field_C->sceneNode_C.get();
                                x14 = 0.0f;
                            }
                            else {
                                sceneNode_C = pointer<Object_28>(result22)->field_C->sceneNode_C.get();
                                x14 = 1.0f;
                            }
                            do {
                                exe::SceneNode_SetVisibilityFactor(sceneNode_C, x14, 0);
                                std::memcpy(&commandTarget.field_30, object, 64u);
                                memberRecord = exe::UnitGroup_FindMemberRecord(local.unitGroup_8, value_02);
                                x12 = -0.0f - memberRecord->field_20;
                                local4.field_0 = -0.0f - memberRecord->field_10;
                                local4.field_4 = 0.0f;
                                local4.field_8 = x12;
                                local3.field_4 = 0.0f;
                                local3.field_8 = 0.0f;
                                local3.field_C = 0.0f;
                                local3.field_10 = 0.0f;
                                local3.field_18 = 0.0f;
                                local3.field_1C = 0.0f;
                                local3.field_20 = 0.0f;
                                local3.field_24 = 0.0f;
                                local3.field_2C = 0.0f;
                                local3.field_30 = 0.0f;
                                local3.field_34 = 0.0f;
                                local3.field_38 = 0.0f;
                                local3.field_0 = 0.5f * formation_view::markerScale(self);
                                local3.field_14 = local3.field_0;
                                local3.field_28 = local3.field_0;
                                local3.field_3C = 1.0f;
                                exe::Matrix_Copy4x4X87(&commandTarget.field_BC, &local3);
                                exe::Matrix_Copy4x4X87(&commandTarget.field_30, exe::Matrix_Multiply4x4(&commandTarget.field_30, &commandTarget.field_FC, &commandTarget.field_BC));
                                transformProjectPoint = exe::Vector3f_TransformProjectPoint(&commandTarget.field_B0, &local4, object, 0);
                                commandTarget.field_60 = transformProjectPoint->x;
                                commandTarget.field_64 = transformProjectPoint->y;
                                commandTarget.field_68 = transformProjectPoint->z;
                                commandTarget.field_64 = self->field_190;
                                callVirtual(pointer<Object_28>(result22)->field_C->sceneNode_C.get(), 13, {&commandTarget.field_30});
                                singleton5 = exe::GlobalConfig_GetSingleton(0);
                                value_43 = local.field_4;
                                value_20 = local2.field_20;
                                object2 = pointer<Object_25>(singleton5 + 264);
                                if (self->field_8C == value_43 && value_20 != value_43) {
                                    value_54 = object2->field_54;
                                    local2.field_0 = object2->field_50;
                                    value_58 = object2->field_58;
                                    local2.field_4 = value_54;
                                    value_5C = object2->field_5C;
                                    local2.field_8 = value_58;
                                    object_142 = g_E188A8.get();
                                    local2.field_C = value_5C;
                                    value4 = at<s32>(pointer<u8>(at<s32>(object_142, object_142->field_18EC * 4 + 6348)), 40);
                                    if (value4 == 0) {
                                        value_0 = object2->field_0;
                                        value_4 = object2->field_4;
                                        value_8 = object2->field_8;
                                        local4.field_18 = object2->field_C;
                                        break;
                                    }
                                    value_0 = object2->field_20;
                                    value_4 = object2->field_24;
                                    value_8 = object2->field_28;
                                    value_2C = object2->field_2C;
                                }
                                else {
                                    object_14 = g_E188A8.get();
                                    value3 = at<s32>(pointer<u8>(at<s32>(object_14, object_14->field_18EC * 4 + 6348)), 40);
                                    if (value3 == 0) {
                                        if (value_20 == value_43) {
                                            value_144 = object2->field_14;
                                            value_0 = object2->field_10;
                                            value_4 = object2->field_14;
                                            local2.field_0 = object2->field_10;
                                            value_8 = object2->field_18;
                                            local2.field_4 = value_144;
                                            value_2C = object2->field_1C;
                                        }
                                        else {
                                            value_42 = object2->field_4;
                                            value_0 = object2->field_0;
                                            value_4 = object2->field_4;
                                            local2.field_0 = object2->field_0;
                                            value_8 = object2->field_8;
                                            local2.field_4 = value_42;
                                            value_2C = object2->field_C;
                                        }
                                    }
                                    else if (value_20 == value_43) {
                                        value_34 = object2->field_34;
                                        value_0 = object2->field_30;
                                        value_4 = object2->field_34;
                                        local2.field_0 = object2->field_30;
                                        value_8 = object2->field_38;
                                        local2.field_4 = value_34;
                                        value_2C = object2->field_3C;
                                    }
                                    else {
                                        value_24 = object2->field_24;
                                        value_0 = object2->field_20;
                                        value_4 = object2->field_24;
                                        local2.field_0 = object2->field_20;
                                        value_8 = object2->field_28;
                                        local2.field_4 = value_24;
                                        value_2C = object2->field_2C;
                                    }
                                    local2.field_C = value_2C;
                                    local2.field_8 = value_8;
                                }
                                local4.field_18 = value_2C;
                            } while (false);
                            auto* diffuseColor = exe::Material_GetDiffuseColor(at<s32>(pointer<u8>(bitsOf(local2.field_10)), 308), 0);
                            const s32 value_18 = local4.field_18;
                            diffuseColor->field_0 = value_0;
                            diffuseColor->field_4 = value_4;
                            diffuseColor->field_8 = value_8;
                            diffuseColor->field_C = value_18;
                            auto* diffuseColor2 = exe::Material_GetDiffuseColor(pointer<Object_28>(result22)->material_134, 0);
                            const s32 value_44 = local2.field_4;
                            diffuseColor2->field_0 = local2.field_0;
                            const s32 value_82 = local2.field_8;
                            diffuseColor2->field_4 = value_44;
                            const s32 value_C = local2.field_C;
                            diffuseColor2->field_8 = value_82;
                            auto* unitGroup_8 = local.unitGroup_8.get();
                            diffuseColor2->field_C = value_C;
                            if (local.field_0 == unitGroup_8->field_14) {
                                checked::checkIndex<4>(&self->field_128, at<s32>(&string, 8));
                                callVirtual((*advance(self->field_128.field_4, s32(u32(at<s32>(&string, 8)) << 2))).get(), 13 /* SetVisible */, {0});
                            }
                            else {
                                const s32 value5 = at<s32>(&string, 8);
                                auto* object4 = &self->field_128;
                                checked::checkIndex<4>(object4, value5);
                                exe::GuiCurve_ClearPoints((*advance(object4->field_4, s32(u32(value5) << 2))));
                                const s32 value_03 = local.field_0;
                                const s32 value_145 = local.unitGroup_8->field_14;
                                if (pointer<EntityPose>(value_03)->worldValid == 0) exe::EntityPose_RefreshWorld(value_03);
                                const s32 derivedAffineInverse = exe::EntityPose_GetDerivedAffineInverse(value_145);
                                exe::Vector3f_TransformAffinePoint(local.field_0 + 252, &place, derivedAffineInverse);
                                {   float sx, sy;                                   // the line from where the ship is (leader-local place) to its slot (-local4)
                                    formation_view::toScreen(self, -place.x, -place.z, sx, sy);
                                    string.length = bitsOf(sx);
                                    string.characters.address = bitsOf(sy);
                                    formation_view::toScreen(self, -local4.field_0, -local4.field_8, sx, sy);
                                    string2.length = bitsOf(sx);
                                    string2.characters.address = bitsOf(sy);
                                }
                                checked::checkIndex<4>(object4, value5);
                                callVirtual((*advance(object4->field_4, s32(u32(value5) << 2))).get(), 21 /* GetCurrentColor */, {&local5.field_10});
                                checked::checkIndex<4>(object4, value5);
                                callVirtual((*advance(object4->field_4, s32(u32(value5) << 2))).get(), 13 /* SetVisible */, {1});
                                checked::checkIndex<4>(object4, value5);
                                exe::GuiCurve_AddPoint((*advance(object4->field_4, s32(u32(value5) << 2))), &string, s32(floatBits(0.01f)));
                                checked::checkIndex<4>(object4, value5);
                                exe::GuiCurve_AddPoint((*advance(object4->field_4, s32(u32(value5) << 2))), &string2, s32(floatBits(0.01f)));
                                float x15 = floatOf(string.characters.address) - floatOf(string2.characters.address);
                                if (!(x15 > 0.0f)) x15 = -0.0f - x15;
                                local2.field_14 = x15;
                                float x16 = floatOf(string2.length) - floatOf(string.length);
                                if (!(x16 > 0.0f)) x16 = -0.0f - x16;
                                local2.field_1C = x16;
                                if (local2.field_1C > local2.field_14) x15 = x16;
                                const float x17 = !(0.02 > x15) ? 0.5f : 0.0f;
                                exe::Math_StepTowards(&math, x17, x1);
                                if (self->field_7C != 0 && self->field_8C == local.field_4) {
                                    auto* result3 = exe::function_533B80(object4, value5);
                                    auto* result32 = (*result3).get();
                                    local5.field_0 = 1.0f;
                                    local5.field_4 = 0.81f;
                                    local5.field_8 = 0.51f;
                                    local5.field_C = math.field_0;
                                    callVirtual(result32, 20, {&local5});
                                }
                                else {
                                    auto* result4 = exe::function_533B80(object4, value5);
                                    auto* result42 = (*result4).get();
                                    commandTarget.isUnit = 0.95f;
                                    commandTarget.unit = 0.6f;
                                    commandTarget.place = 0.02f;
                                    commandTarget.field_C = math.field_0;
                                    callVirtual(result42, 20, {&commandTarget});
                                }
                                checked::checkIndex<4>(object4, value5);
                                exe::GuiCurve_RebuildControlPoints((*advance(object4->field_4, s32(u32(value5) << 2))));
                            }
                        }
                        value2 = local.field_4 + 1;
                        local.field_4 = value2;
                    } while (value2 < memberCount2);
                }
                const s32 value_202 = object->field_20;
                const s32 value_242 = object->field_24;
                const s32 value_28 = object->field_28;
                float centre[3];                                             // the centre of the view (the leader unless panned)
                formation_view::centreWorld(self, reinterpret_cast<const float*>(object), centre);
                const Vec3 middle{centre[0], 0.0f, centre[2]};
                const Vec3 above{middle.x, 2e+04f, middle.z};
                const s32 buildLookAt = exe::Matrix_BuildLookAt(&commandTarget.field_13C, &above, &middle, value_202, value_242, value_28);
                exe::Camera_SetViewMatrix(self->camera_10, buildLookAt);
                if (exe::InputAction_WasPressedThisFrame(236) && self->field_170 == 296) {
                    self->field_16C = 0;
                    exe::HudFormationScreen_RefreshOrderWidgets(self);
                    self->field_170 = 236;
                    self->field_154 = 0.0f;
                    self->field_158 = 1;
                    self->field_15C = 0.0f;
                    self->field_160 = 1;
                }
                if (exe::InputAction_WasPressedThisFrame(239) && self->field_170 == 296) {
                    self->field_16C = 0;
                    exe::HudFormationScreen_ShowFormationWidgets(self);
                    self->field_170 = 239;
                    self->field_154 = 0.0f;
                    self->field_158 = 1;
                    self->field_15C = 0.0f;
                    self->field_160 = 1;
                }
                exe::HudFormationScreen_UpdateOrderLabels(self, x1);
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::HudFormationScreen_Update), "auto_ai", "HudFormationScreen_Update", GAME_MEMBER(HudFormationScreen_Update)},
};
const bool installed = install(rows);
}  // namespace
}
