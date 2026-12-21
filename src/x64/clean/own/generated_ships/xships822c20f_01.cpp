#include "own/scene/world_state.h"
// xships822c20f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "own/auto/checked_iterators.h"
#include "xships822c20f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships822c20f {
namespace {
// 822C20
// to polish: 245 places without a name, block left with break, long
void UnitInstance_SEntityInit(UnitInstance* self) {
    const double value_500 = self->weaponDirectorStateMessage_538->field_500;
    self->field_BC4 = float(0.0);
    self->field_9C0 = float(value_500);
    Object_12 local{};
    local.field_0 = float(0.5);
    local.field_4 = float(0.5);
    const s32 value_4 = bitsOf(local.field_4);
    local.field_8 = float(0.5);
    const s32 value_8 = bitsOf(local.field_8);
    self->field_1160 = local.field_0;
    self->field_1164 = floatOf(value_4);
    local.field_C = float(1.0);
    const s32 value_C = bitsOf(local.field_C);
    self->field_1168 = floatOf(value_8);
    self->field_9C4 = 1;
    self->field_116C = floatOf(value_C);
    exe::UnitInstance_ResetNavigatorParams(self, 1);
    callVirtual(self, 4 /* NamePointerOrFallback */);
    exe::UnitInstance_InitializeSceneBindings(self);
    auto* weaponDirectorStateMessage_538 = self->weaponDirectorStateMessage_538.get();
    const s32 global_CE2220 = g_CE2220;
    WeaponDirectorStateMessage* weaponDirectorStateMessage = pointer<WeaponDirectorStateMessage>(weaponDirectorStateMessage_538->weaponDirectorStateMessage_E8 ? -1 : 0);
    EntityPath entityPath{};
    EntityPath entityPath2{};
    PointEffect pointEffect{};
    struct { String part; u8 rest[84]; } string_{};
    String& string = string_.part;
    if (addressOf(weaponDirectorStateMessage) & 0xE17BF8u) {
        const s32 value_4A4 = self->field_4A4;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        const double value_A0 = weaponDirectorStateMessage_538->field_A0;
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        pointEffect.field_0 = float(-value_A0 * 0.5);
        entityPath2.table = addressOf(advance(&string, 24));
        entityPath.table = addressOf(weaponDirectorStateMessage);
        at<float>(&string, 80) = pointEffect.field_0;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_E8 = weaponDirectorStateMessage_538->weaponDirectorStateMessage_E8.get();
        string.length = addressOf(&entityPath);
        if (weaponDirectorStateMessage_E8) {
            entityPath.table = addressOf(weaponDirectorStateMessage_E8);
            hold(weaponDirectorStateMessage_E8);
        }
        auto* withParentMatrix = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A4, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        auto* withParentMatrix2 = (*withParentMatrix).get();
        auto* pointEffect_BAC = self->pointEffect_BAC.get();
        if (pointEffect_BAC != withParentMatrix2) {
            self->pointEffect_BAC.address = addressOf(withParentMatrix2);
            hold(withParentMatrix2);
            if (pointEffect_BAC && call<s32>(u32(global_CE2220), 0, {&pointEffect_BAC->field_4}) == 0) callVirtual(pointEffect_BAC, 0);
        }
        const s32 value_0 = bitsOf(pointEffect.field_0);
        if (value_0 != 0 && call<s32>(u32(global_CE2220), 0, {value_0 + 4}) == 0) callVirtual(pointer<void>(value_0), 0);
        if (self->pointEffect_BAC) {
            exe::NativeString_Assign(&string, kText_Sound);
            exe::RetainedReference_AssignFromSlot(&self->field_BBC, exe::PointEffect_FindOrCreateNamedChild(self->pointEffect_BAC, &pointEffect, &string));
            const s32 value_02 = bitsOf(pointEffect.field_0);
            if (value_02 != 0) {
                if (call<s32>(u32(global_CE2220), 0, {value_02 + 4}) == 0) callVirtual(pointer<void>(value_02), 0);
                pointEffect.field_0 = 0.0f;
            }
            string.destroy();
        }
    }
    auto* weaponDirectorStateMessage_5382 = self->weaponDirectorStateMessage_538.get();
    WeaponDirectorStateMessage* weaponDirectorStateMessage2 = pointer<WeaponDirectorStateMessage>(weaponDirectorStateMessage_5382->weaponDirectorStateMessage_108 ? -1 : 0);
    if (addressOf(weaponDirectorStateMessage2) & 0xE17BF8u) {
        const s32 value_4A42 = self->field_4A4;
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        entityPath2.table = addressOf(advance(&string, 24));
        entityPath.table = addressOf(weaponDirectorStateMessage2);
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_108 = weaponDirectorStateMessage_5382->weaponDirectorStateMessage_108.get();
        string.length = addressOf(&entityPath);
        if (weaponDirectorStateMessage_108) {
            entityPath.table = addressOf(weaponDirectorStateMessage_108);
            hold(weaponDirectorStateMessage_108);
        }
        auto* withParentMatrix3 = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A42, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        auto* withParentMatrix32 = (*withParentMatrix3).get();
        auto* pointEffect_BB0 = self->pointEffect_BB0.get();
        if (pointEffect_BB0 != withParentMatrix32) {
            self->pointEffect_BB0.address = addressOf(withParentMatrix32);
            hold(withParentMatrix32);
            if (pointEffect_BB0 && call<s32>(u32(global_CE2220), 0, {&pointEffect_BB0->field_4}) == 0) callVirtual(pointEffect_BB0, 0);
        }
        const s32 value_03 = bitsOf(pointEffect.field_0);
        if (value_03 != 0 && call<s32>(u32(global_CE2220), 0, {value_03 + 4}) == 0) callVirtual(pointer<void>(value_03), 0);
        if (self->pointEffect_BB0) {
            exe::NativeString_Assign(&string, kText_Sound);
            exe::RetainedReference_AssignFromSlot(&self->field_BC0, exe::PointEffect_FindOrCreateNamedChild(self->pointEffect_BB0, &pointEffect, &string));
            const s32 value_04 = bitsOf(pointEffect.field_0);
            if (value_04 != 0) {
                if (call<s32>(u32(global_CE2220), 0, {value_04 + 4}) == 0) callVirtual(pointer<void>(value_04), 0);
                pointEffect.field_0 = 0.0f;
            }
            string.destroy();
        }
    }
    auto* weaponDirectorStateMessage_5383 = self->weaponDirectorStateMessage_538.get();
    WeaponDirectorStateMessage* weaponDirectorStateMessage3 = pointer<WeaponDirectorStateMessage>(weaponDirectorStateMessage_5383->weaponDirectorStateMessage_100 ? -1 : 0);
    if (addressOf(weaponDirectorStateMessage3) & 0xE17BF8u) {
        const s32 value_4A43 = self->field_4A4;
        entityPath2.field_C = 0;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        const double value = weaponDirectorStateMessage_5383->field_A0 * 0.5;
        entityPath2.field_8 = 0;
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        pointEffect.field_0 = float(value);
        entityPath2.table = addressOf(advance(&string, 24));
        entityPath.table = addressOf(weaponDirectorStateMessage3);
        at<float>(&string, 80) = pointEffect.field_0;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_100 = weaponDirectorStateMessage_5383->weaponDirectorStateMessage_100.get();
        string.length = addressOf(&entityPath);
        if (weaponDirectorStateMessage_100) {
            entityPath.table = addressOf(weaponDirectorStateMessage_100);
            hold(weaponDirectorStateMessage_100);
        }
        auto* withParentMatrix4 = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A43, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        auto* withParentMatrix42 = (*withParentMatrix4).get();
        auto* pointEffect_BA4 = self->pointEffect_BA4.get();
        if (pointEffect_BA4 != withParentMatrix42) {
            self->pointEffect_BA4.address = addressOf(withParentMatrix42);
            hold(withParentMatrix42);
            if (pointEffect_BA4 && call<s32>(u32(global_CE2220), 0, {&pointEffect_BA4->field_4}) == 0) callVirtual(pointEffect_BA4, 0);
        }
        const s32 value_05 = bitsOf(pointEffect.field_0);
        if (value_05 != 0 && call<s32>(u32(global_CE2220), 0, {value_05 + 4}) == 0) callVirtual(pointer<void>(value_05), 0);
        if (self->pointEffect_BA4) {
            exe::NativeString_Assign(&string, kText_Sound);
            exe::RetainedReference_AssignFromSlot(&self->field_BB4, exe::PointEffect_FindOrCreateNamedChild(self->pointEffect_BA4, &pointEffect, &string));
            const s32 value_06 = bitsOf(pointEffect.field_0);
            if (value_06 != 0) {
                if (call<s32>(u32(global_CE2220), 0, {value_06 + 4}) == 0) callVirtual(pointer<void>(value_06), 0);
                pointEffect.field_0 = 0.0f;
            }
            string.destroy();
        }
    }
    auto* weaponDirectorStateMessage_5384 = self->weaponDirectorStateMessage_538.get();
    WeaponDirectorStateMessage* weaponDirectorStateMessage4 = pointer<WeaponDirectorStateMessage>(weaponDirectorStateMessage_5384->weaponDirectorStateMessage_FC ? -1 : 0);
    if (addressOf(weaponDirectorStateMessage4) & 0xE17BF8u) {
        const s32 value_4A44 = self->field_4A4;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        const double value_A02 = weaponDirectorStateMessage_5384->field_A0;
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        pointEffect.field_0 = float(-value_A02 * 0.5);
        entityPath2.table = addressOf(advance(&string, 24));
        entityPath.table = addressOf(weaponDirectorStateMessage4);
        at<float>(&string, 80) = pointEffect.field_0;
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_FC = weaponDirectorStateMessage_5384->weaponDirectorStateMessage_FC.get();
        string.length = addressOf(&entityPath);
        if (weaponDirectorStateMessage_FC) {
            entityPath.table = addressOf(weaponDirectorStateMessage_FC);
            hold(weaponDirectorStateMessage_FC);
        }
        auto* withParentMatrix5 = exe::PointEffect_CreateWithParentMatrix(&pointEffect, value_4A44, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        auto* withParentMatrix52 = (*withParentMatrix5).get();
        auto* pointEffect_BA8 = self->pointEffect_BA8.get();
        if (pointEffect_BA8 != withParentMatrix52) {
            self->pointEffect_BA8.address = addressOf(withParentMatrix52);
            hold(withParentMatrix52);
            if (pointEffect_BA8 && call<s32>(u32(global_CE2220), 0, {&pointEffect_BA8->field_4}) == 0) callVirtual(pointEffect_BA8, 0);
        }
        const s32 value_07 = bitsOf(pointEffect.field_0);
        if (value_07 != 0 && call<s32>(u32(global_CE2220), 0, {value_07 + 4}) == 0) callVirtual(pointer<void>(value_07), 0);
        const u32 value2 = self->pointEffect_BA8 ? -1 : 0;
        if (value2 & 0xE186ECu) {
            exe::NativeString_Assign(&string, kText_Sound);
            exe::RetainedReference_AssignFromSlot(&self->field_BB8, exe::PointEffect_FindOrCreateNamedChild(self->pointEffect_BA8, &pointEffect, &string));
            const s32 value_08 = bitsOf(pointEffect.field_0);
            if (value_08 != 0) {
                if (call<s32>(u32(global_CE2220), 0, {value_08 + 4}) == 0) callVirtual(pointer<void>(value_08), 0);
                pointEffect.field_0 = 0.0f;
            }
            string.destroy();
        }
    }
    auto* modelClass = self->modelClass.get();
    const s32 value_42 = modelClass->field_18.field_4;
    auto* object = &modelClass->field_18;
    s32 value3{};
    if (value_42 == 0) {
        value3 = 0;
    }
    else {
        const s32 value4 = object->field_8 - value_42;
        const s32 value5 = value4 / 48;
        value3 = value5;
    }
    string.length = addressOf(&entityPath2.field_C);
    exe::function_822460(&self->field_1114, value3, 0);
    exe::UnitInstance_ResetPoseDependentState(self);
    self->field_104C = -1;
    self->field_1130 = 0;
    callVirtual(self, 140);
    auto* child_4C = self->field_74.field_4C.get();
    self->field_1174 = 0;
    const s32 value_43 = child_4C->field_4;
    const s32 value6 = value_43 - 1;
    s32 value_11C{};
    if (value_43 == 1) {
        auto* find = exe::ScenePropertyBag_Find(child_4C->field_8, kText_ShipYardLaunch);
        value_11C = !find ? 0 : part<u8>(find->field_C, 0);
        auto* find2 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_StartSpeed);
        if (find2) {
            const double value7 = find2->field_4 != 0 ? floatOf(find2->field_C) : double(find2->field_C);
            pointEffect.field_0 = float(value7);
            at<double>(&string, 0) = pointEffect.field_0;
            const double referenceSpeed = exe::UnitInstance_GetReferenceSpeed(self);
            pointEffect.field_0 = float(at<double>(&string, 0) / referenceSpeed);
            entityPath2.field_C = bitsOf(pointEffect.field_0);
            exe::UnitOrderRing_SetThrottleImmediate(&self->field_838, entityPath2.field_C);
            const double referenceSpeed2 = exe::UnitInstance_GetReferenceSpeed(self);
            auto* unitController_1018 = self->unitController_1018.get();
            pointEffect.field_0 = float(referenceSpeed2 * pointEffect.field_0);
            entityPath2.field_C = bitsOf(pointEffect.field_0);
            exe::UnitController_SetAxialSpeed(unitController_1018, entityPath2.field_C);
        }
        auto* find3 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_CamoColor);
        if (!find3) {
            self->field_115C = 0;
        }
        else {
            self->field_115C = find3->field_C;
        }
        auto* find4 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_CamoColorGun);
        double value8{};
        if (!find4) {
            self->field_1160 = float(0.5);
            self->field_1164 = float(0.5);
            self->field_1168 = float(0.5);
            value8 = 1.0;
        }
        else {
            const s32 value_C2 = find4->field_C;
            auto* find5 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60EC));
            const double value9 = find5->field_4 != 0 ? floatOf(find5->field_C) : double(find5->field_C);
            self->field_1160 = float(value9);
            auto* find6 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E8));
            const double value10 = find6->field_4 != 0 ? floatOf(find6->field_C) : double(find6->field_C);
            self->field_1164 = float(value10);
            auto* find7 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE60E4));
            const double value11 = find7->field_4 != 0 ? floatOf(find7->field_C) : double(find7->field_C);
            self->field_1168 = float(value11);
            auto* find8 = exe::ScenePropertyBag_Find(value_C2, s32(game::exe::var::rdata::rdata_CE608C));
            value8 = find8->field_4 != 0 ? floatOf(find8->field_C) : double(find8->field_C);
        }
        self->field_116C = float(value8);
    }
    else if (value6 == 1) {
        const s32 value_82 = child_4C->field_8;
        self->field_58 = pointer<ScenePropertyBag>(value_82)->field_C4;
        value_11C = pointer<ScenePropertyBag>(value_82)->field_11C;
        self->field_115C = pointer<ScenePropertyBag>(value_82)->field_128;
    }
    else {
        value_11C = 0;
    }
    auto* weaponDirectorStateMessage_5385 = self->weaponDirectorStateMessage_538.get();
    self->field_9D8 = float(1.0);
    self->field_9DC = float(1.0);
    self->field_9E5 = 0;
    self->field_9E4 = 0;
    self->field_9E0 = float(0.0);
    self->field_1130 = u8(value_11C) != 0 ? 5 : 0;
    self->field_10CC = weaponDirectorStateMessage_5385->field_660;
    self->unitInstance_10C8.address = addressOf(self);
    exe::STL_RefPtrVector_Assign(&self->field_10B8, &weaponDirectorStateMessage_5385->field_664);
    auto* singleton = exe::GameSettings_GetSingleton(0);
    exe::LeakManager_Init(&self->field_10D4, self, s32(singleton->field_408));
    if (self->field_74.field_4C) {
        auto* groups = self->groups.get();
        if (groups) {
            auto* child_160 = groups->field_160.get();
            s32 value_44 = bitsOf(child_160->field_7C.field_4);
            const s32 value12 = addressOf(&child_160->field_7C);
            checked::checkIteratorRange(value_44, at<u32>(u32(value12), 8));
            pointEffect.field_4 = floatOf(value12);
            for (;;) {
                auto* child_1602 = self->groups->field_160.get();
                const s32 value_83 = bitsOf(child_1602->field_7C.field_8);
                checked::checkIteratorRange(bitsOf(child_1602->field_7C.field_4), value_83);
                checked::checkIterator(u32(value12) == addressOf(&child_1602->field_7C));
                if (value_44 == value_83) break;
                checked::checkIterator(u32(value_44) < at<u32>(u32(value12), 8));
                exe::PartNamedRecord_CopyLegacyName(pointer<Object_28>(value_44)->partNamedRecord_0, &local);
                if (exe::STL_String_Find(&local, kText_waterclip, 0, 9) == 0) {
                    checked::checkIterator(u32(value_44) < at<u32>(u32(value12), 8));
                    self->field_1170 = pointer<Object_28>(value_44)->field_4;
                }
                if (local.field_18 >= 16u) exe::free(local.field_4);
                checked::checkIterator(u32(value_44) < at<u32>(u32(value12), 8));
                value_44 = s32(u32(value_44) + 8);
            }
        }
        auto* child_4C2 = self->field_74.field_4C.get();
        const s32 value_45 = child_4C2->field_4;
        const s32 value13 = value_45 - 1;
        if (value_45 == 1) {
            if (child_4C2->field_4 == 1) {
                s32* p = pointer<s32>(self->table + 296);
                const s32 skill = exe::PropertyBag_GetSkill(self);
                call(u32(*p), self, {skill});
            }
            if (self->field_740) {
                auto* find9 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_Navigator);
                if (find9 && part<u8>(find9->field_C, 0) == 0) self->field_740->field_11 = 0;
            }
            do {
                auto* find10 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_ArtilleryDirector);
                if (find10) {
                    const s32 value14 = part<u8>(find10->field_C, 0);
                    at<u8>(&string, 20) = 0;
                    if (value14 == 0) break;
                }
                at<u8>(&string, 20) = 1;
            } while (false);
            do {
                auto* find11 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_TorpedoDirector);
                if (find11 && part<u8>(find11->field_C, 0) == 0) {
                    const bool result = callVirtual<bool>(self, 23 /* IsKindOf */, {8});
                    at<u8>(&string, 22) = 0;
                    if (!result) break;
                }
                at<u8>(&string, 22) = 1;
            } while (false);
            do {
                auto* find12 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_AADirector);
                if (find12) {
                    const s32 value15 = part<u8>(find12->field_C, 0);
                    at<u8>(&string, 21) = 0;
                    if (value15 == 0) break;
                }
                at<u8>(&string, 21) = 1;
            } while (false);
            do {
                auto* find13 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_DCDirector);
                if (find13) {
                    const s32 value16 = part<u8>(find13->field_C, 0);
                    at<u8>(&string, 23) = 0;
                    if (value16 == 0) break;
                }
                at<u8>(&string, 23) = 1;
            } while (false);
            s32 value_C3{};
            do {
                auto* find14 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_FireStance);
                if (find14) {
                    value_C3 = find14->field_C;
                    if (value_C3 >= 0) break;
                }
                value_C3 = 1;
            } while (false);
            auto* find15 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_PlayerCommandsEnabled);
            const bool yes = !find15 || part<u8>(find15->field_C, 0) != 0;
            do {
                auto* find16 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_TorpedoEvasion);
                if (find16) {
                    const s32 value17 = part<u8>(find16->field_C, 0);
                    at<u8>(&string, 18) = 0;
                    if (value17 == 0) break;
                }
                at<u8>(&string, 18) = 1;
            } while (false);
            do {
                auto* find17 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_ShipCollAvoid);
                if (find17) {
                    const s32 value18 = part<u8>(find17->field_C, 0);
                    at<u8>(&string, 19) = 0;
                    if (value18 == 0) break;
                }
                at<u8>(&string, 19) = 1;
            } while (false);
            do {
                auto* find18 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_LandCollAvoid);
                if (find18) {
                    const s32 value19 = part<u8>(find18->field_C, 0);
                    pointEffect.field_B = 0;
                    if (value19 == 0) break;
                }
                pointEffect.field_B = 1;
            } while (false);
            auto* find19 = exe::ScenePropertyBag_Find(self->field_74.field_4C->field_8, kText_NavigatorAllowMaxDepth);
            const bool yes2 = !find19 || part<u8>(find19->field_C, 0) != 0;
            self->field_73C->field_20 = yes2;
            exe::WeaponDirectorStateMessage_BuildEnables(&local.field_1C.field_40, self->field_738);
            const s32 result2 = callVirtual<s32>(self->field_738.get(), 9, {value_C3});
            auto* child_738 = self->field_738.get();
            local.field_1C.field_44 = u8(result2);
            const s32 result3 = callVirtual<s32>(child_738, 10, {value_C3});
            const double value_980 = ::ships::controlsOf(self).throttle;
            local.field_1C.field_45 = u8(result3);
            at<u8>(&local.field_1C, 128) = at<u8>(&string, 20);
            at<u8>(&local.field_1C, 129) = at<u8>(&string, 21);
            at<u8>(&local.field_1C, 130) = at<u8>(&string, 22);
            at<u8>(&local.field_1C, 131) = at<u8>(&string, 23);
            at<u8>(&local.field_1C, 132) = at<u8>(&string, 18);
            auto* child_7382 = self->field_738.get();
            at<u8>(&local.field_1C, 133) = at<u8>(&string, 19);
            at<u8>(&local.field_1C, 134) = pointEffect.field_B;
            local.field_1C.field_48 = yes ? 7.16e-43f : 0.0f;
            at<u8>(&local.field_1C, 135) = 0;
            at<float>(&local.field_1C, 136) = float(0.0);
            at<float>(&local.field_1C, 140) = float(value_980);
            callVirtual(child_7382, 15, {&local.field_1C.field_40});
        }
        else if (value13 == 1) {
            const s32 value_84 = child_4C2->field_8;
            callVirtual(self, 74, {pointer<ScenePropertyBag>(value_84)->field_B8});
            callVirtual(self->field_738.get(), 15, {pointer<ScenePropertyBag>(value_84)->field_110});
        }
    }
    auto* child_30 = self->field_30.get();
    if (::world::stateOf(child_30).chainMode == 0) {
        exe::function_834690(child_30);
    }
    else {
        auto* weaponDirectorStateMessage_5386 = self->weaponDirectorStateMessage_538.get();
        self->field_1054 = weaponDirectorStateMessage_5386->field_594;
        self->field_1058 = weaponDirectorStateMessage_5386->field_598;
        self->field_105C = weaponDirectorStateMessage_5386->field_59C;
        auto* weaponDirectorStateMessage_5387 = self->weaponDirectorStateMessage_538.get();
        self->field_1060 = weaponDirectorStateMessage_5387->field_5A0;
        self->field_1064 = weaponDirectorStateMessage_5387->field_5A4;
        self->field_1068 = weaponDirectorStateMessage_5387->field_5A8;
        exe::ShipUnit_BindScrewAndRudderNodes(self);
        call(u32(self->field_310->field_C), &self->field_310);
    }
    self->field_1134 = 0;
    self->field_1138 = 0;
    self->field_113C = 0;
    self->field_1140 = 0;
    self->field_1144 = 0;
    self->field_1148 = 0;
    auto* singleton2 = exe::GameSettings_GetSingleton(0);
    self->field_1134 = s32(singleton2->field_46C);
    self->field_114C = float(0.0);
    self->field_1158 = float(0.0);
    at<s32>(&string, 12) = 0;
    s32 value21{};
    Object_35* object3{};
    WeaponDirectorStateMessage* weaponDirectorStateMessage_5388{};
    s32 value_46{};
    Object_16* object4{};
    u32 value22{};
    WeaponDirectorStateMessage* weaponDirectorStateMessage_5389{};
    Object_16* object2{};
    Object_34* child_42{};
    Object_35* object5{};
    Object_34* child_4{};
    for (;;) {
        auto* weaponDirectorStateMessage_53810 = self->weaponDirectorStateMessage_538.get();
        auto* child_43 = weaponDirectorStateMessage_53810->field_6CC.field_4.get();
        if (!child_43 || u32(at<s32>(&string, 12)) >= u32(weaponDirectorStateMessage_53810->field_6D4 - s32(addressOf(child_43)) >> 4)) {
            break;
        }
        const s32 new_ = exe::operator_new(412);
        std::memset(pointer<void>(new_), 0, 412u);
        string.length = new_;
        if (new_ == 0) {
            pointEffect.field_4 = 0.0f;
        }
        else {
            pointEffect.field_4 = floatOf(exe::EntityPath_Construct(new_));
        }
        const s32 value_47 = bitsOf(pointEffect.field_4);
        auto* child_302 = self->field_30.get();
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        at<s32>(&string, 8) = value_47;
        callVirtual(pointer<void>(value_47), 38, {self, child_302, advance(&string, 24)});
        const u32 rowIndex = at<u32>(&string, 12);
        const s32 value20 = s32(rowIndex << 4);
        pointEffect.field_0 = 0.0f;
        u32 value24 = 0u;
        for (;;) {
            weaponDirectorStateMessage_5389 = self->weaponDirectorStateMessage_538.get();
            object2 = &weaponDirectorStateMessage_5389->field_6CC;
            checked::checkIndexShift<4>(object2, rowIndex);
            child_4 = object2->field_4.get();
            value21 = at<s32>(child_4, s32(u32(value20) + 4));
            object3 = as<Object_35>(advance(child_4, value20));
            if (value21 == 0) break;
            value22 = (object3->field_8 - value21) / 12;
            if (value24 >= value22) break;
            weaponDirectorStateMessage_5388 = self->weaponDirectorStateMessage_538.get();
            object4 = &weaponDirectorStateMessage_5388->field_6CC;
            checked::checkIndexShift<4>(object4, rowIndex);
            child_42 = object4->field_4.get();
            checked::checkIndex<12>(advance(child_42, value20), value24);
            object5 = as<Object_35>(advance(child_42, value20));
            value_46 = bitsOf(pointEffect.field_4);
            call(u32(pointer<Object_27>(value_46)->field_170->field_8), value_46 + 368, {s32(u32(object5->field_4) + bitsOf(pointEffect.field_0))});
            ++value24;
            pointEffect.field_0 = floatOf(s32(bitsOf(pointEffect.field_0)) + 12);
        }
        const s32 value_48 = self->field_1178.field_4;
        auto* object6 = &self->field_1178;
        const u32 value25 = value_48 != 0 ? u32(s32(object6->field_8.address) - value_48 >> 2) : 0u;
        s32 value_49{};
        if (value_48 != 0 && value25 < u32(object6->field_C - value_48 >> 2)) {
            auto* child_8 = object6->field_8.get();
            value_49 = bitsOf(pointEffect.field_4);
            child_8->field_0 = value_49;
            object6->field_8.address = addressOf(&child_8->field_4);
        }
        else {
            auto* child_82 = object6->field_8.get();
            checked::checkIteratorRange(value_48, addressOf(child_82));
            exe::function_81DA30(object6, &local, object6, child_82, advance(&string, 8));
            value_49 = bitsOf(pointEffect.field_4);
        }
        callVirtual(pointer<void>(value_49), 40);
        ++at<s32>(&string, 12);
    }
    do {
        if (self->field_5D == 0) {
            auto* weaponDirectorStateMessage_53811 = self->weaponDirectorStateMessage_538.get();
            const s32 value_6E0 = weaponDirectorStateMessage_53811->field_6E0;
            if (value_6E0 != 0) {
                const s32 value26 = (weaponDirectorStateMessage_53811->field_6E4 - value_6E0) / 80;
                if (value26 != 0) {
                    exe::UnitTraffic_Create(g_E188A8->unitTraffic_21D0, self);
                    break;
                }
            }
            const s32 value_700 = weaponDirectorStateMessage_53811->field_700;
            if (value_700 != 0) {
                const s32 value27 = weaponDirectorStateMessage_53811->field_704 - value_700;
                const s32 value28 = value27 / 28;
                if (value28 != 0) exe::UnitTraffic_Create(g_E188A8->unitTraffic_21D0, self);
            }
        }
    } while (false);
    auto* weaponDirectorStateMessage_53812 = self->weaponDirectorStateMessage_538.get();
    s32 global_CE221C{};
    s32 global_CE22202{};
    if (weaponDirectorStateMessage_53812->weaponDirectorStateMessage_5AC && (weaponDirectorStateMessage_53812->field_5E0 != 0.0 || weaponDirectorStateMessage_53812->field_5E4 != 0.0 || weaponDirectorStateMessage_53812->field_5E8 != 0.0)) {
        const s32 value_4A45 = self->field_4A4;
        global_CE221C = g_CE221C;
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        entityPath2.table = addressOf(advance(weaponDirectorStateMessage_53812, 1456));
        entityPath.table = addressOf(weaponDirectorStateMessage_53812);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_5AC = weaponDirectorStateMessage_53812->weaponDirectorStateMessage_5AC.get();
        if (weaponDirectorStateMessage_5AC) {
            entityPath.table = addressOf(weaponDirectorStateMessage_5AC);
            call(u32(global_CE221C), 0, {&weaponDirectorStateMessage_5AC->field_4});
        }
        do {
            auto* withParentMatrix6 = exe::PointEffect_CreateWithParentMatrix(advance(&string, 8), value_4A45, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
            auto* withParentMatrix62 = (*withParentMatrix6).get();
            auto* pointEffect_9F0 = self->pointEffect_9F0.get();
            if (pointEffect_9F0 != withParentMatrix62) {
                self->pointEffect_9F0.address = addressOf(withParentMatrix62);
                if (withParentMatrix62) call(u32(global_CE221C), 0, {&withParentMatrix62->field_4});
                if (pointEffect_9F0) {
                    global_CE22202 = g_CE2220;
                    if (call<s32>(u32(global_CE22202), 0, {&pointEffect_9F0->field_4}) != 0) break;
                    callVirtual(pointEffect_9F0, 0);
                    break;
                }
            }
            global_CE22202 = g_CE2220;
        } while (false);
        const s32 value29 = at<s32>(&string, 8);
        if (value29 != 0 && call<s32>(u32(global_CE22202), 0, {value29 + 4}) == 0) callVirtual(pointer<void>(value29), 0);
        auto* weaponDirectorStateMessage_53813 = self->weaponDirectorStateMessage_538.get();
        const s32 value_4A46 = self->field_4A4;
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        auto* weaponDirectorStateMessage5 = advance(weaponDirectorStateMessage_53813, 1520);
        entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
        entityPath2.table = addressOf(weaponDirectorStateMessage5);
        entityPath.table = addressOf(weaponDirectorStateMessage5);
        entityPath.table = 0u;
        auto* weaponDirectorStateMessage_5AC2 = weaponDirectorStateMessage_53813->weaponDirectorStateMessage_5AC.get();
        if (weaponDirectorStateMessage_5AC2) {
            entityPath.table = addressOf(weaponDirectorStateMessage_5AC2);
            call(u32(global_CE221C), 0, {&weaponDirectorStateMessage_5AC2->field_4});
        }
        auto* withParentMatrix7 = exe::PointEffect_CreateWithParentMatrix(advance(&string, 8), value_4A46, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        auto* withParentMatrix72 = (*withParentMatrix7).get();
        auto* pointEffect_9F4 = self->pointEffect_9F4.get();
        if (pointEffect_9F4 != withParentMatrix72) {
            self->pointEffect_9F4.address = addressOf(withParentMatrix72);
            if (withParentMatrix72) call(u32(global_CE221C), 0, {&withParentMatrix72->field_4});
            if (pointEffect_9F4 && call<s32>(u32(global_CE22202), 0, {&pointEffect_9F4->field_4}) == 0) callVirtual(pointEffect_9F4, 0);
        }
        const s32 value30 = at<s32>(&string, 8);
        if (value30 != 0 && call<s32>(u32(global_CE22202), 0, {value30 + 4}) == 0) callVirtual(pointer<void>(value30), 0);
    }
    else {
        global_CE22202 = g_CE2220;
        global_CE221C = g_CE221C;
    }
    auto* weaponDirectorStateMessage_53814 = self->weaponDirectorStateMessage_538.get();
    if (weaponDirectorStateMessage_53814->weaponDirectorStateMessage_630) {
        auto* weaponDirectorStateMessage6 = g_E188A8.get();
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        const s32 value_19EC = weaponDirectorStateMessage6->field_19EC;
        entityPath2.field_4.address = addressOf(advance(&string, 24));
        entityPath2.table = addressOf(weaponDirectorStateMessage6);
        entityPath2.table = 0u;
        auto* weaponDirectorStateMessage_630 = weaponDirectorStateMessage_53814->weaponDirectorStateMessage_630.get();
        if (weaponDirectorStateMessage_630) {
            entityPath2.table = addressOf(weaponDirectorStateMessage_630);
            call(u32(global_CE221C), &entityPath2, {&weaponDirectorStateMessage_630->field_4});
        }
        auto* fromMatrix = exe::PointEffect_CreateFromMatrix(advance(&string, 8), value_19EC, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        const s32 fromMatrix2 = *fromMatrix;
        const s32 value_9E8 = self->field_9E8;
        if (value_9E8 != fromMatrix2) {
            self->field_9E8 = fromMatrix2;
            if (fromMatrix2 != 0) call(u32(global_CE221C), 0, {fromMatrix2 + 4});
            if (value_9E8 != 0 && call<s32>(u32(global_CE22202), 0, {value_9E8 + 4}) == 0) callVirtual(pointer<void>(value_9E8), 0);
        }
        const s32 value31 = at<s32>(&string, 8);
        if (value31 != 0 && call<s32>(u32(global_CE22202), 0, {value31 + 4}) == 0) callVirtual(pointer<void>(value31), 0);
        if (self->field_9E8 != 0) {
            pointEffect.field_4 = exe::UnitController_GetBodyAxisSpeed(self->unitController_1018);
            if (pointEffect.field_4 > 0.0) {
                do {
                    at<float>(pointer<u8>(self->field_9E8), 84) = pointEffect.field_4;
                    if (g_E0C978 != 0) {
                        auto* gameplayModifiers = g_F88C30.get();
                        if (gameplayModifiers->field_B8 != 0) {
                            pointEffect.field_0 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers, 4, self);
                            break;
                        }
                    }
                    pointEffect.field_0 = float(1.0);
                } while (false);
                const s32 value_9E82 = self->field_9E8;
                at<float>(&string, 8) = float(double(pointEffect.field_0) * self->field_9C0);
                pointer<Matrix>(value_9E82)->field_50 = float(1.0 / at<float>(&string, 8));
                s32 value32{};
                if (self->field_74.field_54 == 0) {
                    auto* entityPose_3C = self->entityPose_3C.get();
                    if (entityPose_3C) exe::EntityPose_RefreshWorld(entityPose_3C, value_9E82);
                    auto* entityPose_3C2 = self->entityPose_3C.get();
                    Matrix* multiply4x4{};
                    if (!entityPose_3C2) {
                        multiply4x4 = &self->field_74;
                    }
                    else {
                        multiply4x4 = exe::Matrix_Multiply4x4(&self->field_74, advance(&string, 24), &entityPose_3C2->world);
                    }
                    value32 = addressOf(&self->field_CC);
                    exe::Matrix_Copy4x4X87(value32, multiply4x4);
                    self->field_74.field_54 = 1;
                    at<u8>(&self->field_CC, 64) = 0;
                }
                else {
                    value32 = addressOf(&self->field_CC);
                }
                const s32 value_54 = self->field_74.field_54;
                at<float>(&string, 8) = float(pointEffect.field_4 * 10.0);
                const double value33 = at<float>(&string, 8);
                at<float>(&string, 8) = float(value33 * pointer<Matrix>(value32)->forward);
                pointEffect.field_0 = float(pointer<Matrix>(value32)->field_24 * value33);
                at<float>(&string, 12) = float(value33 * pointer<Matrix>(value32)->field_28);
                if (value_54 == 0) {
                    auto* entityPose_3C3 = self->entityPose_3C.get();
                    if (entityPose_3C3) exe::EntityPose_RefreshWorld(entityPose_3C3, value32);
                    auto* entityPose_3C4 = self->entityPose_3C.get();
                    Matrix* multiply4x42{};
                    if (!entityPose_3C4) {
                        multiply4x42 = &self->field_74;
                    }
                    else {
                        multiply4x42 = exe::Matrix_Multiply4x4(&self->field_74, &local.field_1C.field_40, &entityPose_3C4->world);
                    }
                    exe::Matrix_Copy4x4X87(value32, multiply4x42);
                    self->field_74.field_54 = 1;
                    at<u8>(&self->field_CC, 64) = 0;
                }
                auto* object7 = as<Object_12>(advance(&self->field_CC, 48));
                const s32 value_9E83 = self->field_9E8;
                at<float>(&string, 8) = float(double(at<float>(&self->field_CC, 48)) - at<float>(&string, 8));
                pointEffect.field_0 = float(double(object7->field_4) - pointEffect.field_0);
                string.length = bitsOf(float(double(object7->field_8) - at<float>(&string, 12)));
                local.field_0 = at<float>(&string, 8);
                local.field_4 = pointEffect.field_0;
                local.field_8 = floatOf(string.length);
                exe::PointEffect_SetWorldPoint(value_9E83, &local);
                const s32 value_19FC = g_E188A8->field_19FC;
                const s32 value_9E84 = self->field_9E8;
                entityPath2.field_8 = value_9E84;
                entityPath2.field_8 = bitsOf(float(0.10000000149011612));
                const s32 updateChildren = exe::Effect_UpdateChildren(value_9E84, entityPath2.field_8, value_19FC);
                if (self->field_74.field_54 == 0) {
                    auto* entityPose_3C5 = self->entityPose_3C.get();
                    if (entityPose_3C5) exe::EntityPose_RefreshWorld(entityPose_3C5, updateChildren);
                    auto* entityPose_3C6 = self->entityPose_3C.get();
                    Matrix* multiply4x43{};
                    if (!entityPose_3C6) {
                        multiply4x43 = &self->field_74;
                    }
                    else {
                        multiply4x43 = exe::Matrix_Multiply4x4(&self->field_74, &local.field_1C.field_40, &entityPose_3C6->world);
                    }
                    exe::Matrix_Copy4x4X87(value32, multiply4x43);
                    self->field_74.field_54 = 1;
                    at<u8>(&self->field_CC, 64) = 0;
                }
                const s32 value_542 = self->field_74.field_54;
                string.length = bitsOf(float(pointEffect.field_4 * 9.0));
                const double length2 = floatOf(string.length);
                string.length = bitsOf(float(length2 * pointer<Matrix>(value32)->forward));
                at<float>(&string, 8) = float(pointer<Matrix>(value32)->field_24 * length2);
                pointEffect.field_0 = float(length2 * pointer<Matrix>(value32)->field_28);
                if (value_542 == 0) {
                    auto* entityPose_3C7 = self->entityPose_3C.get();
                    if (entityPose_3C7) exe::EntityPose_RefreshWorld(entityPose_3C7, value32);
                    auto* entityPose_3C8 = self->entityPose_3C.get();
                    Matrix* multiply4x44{};
                    if (!entityPose_3C8) {
                        multiply4x44 = &self->field_74;
                    }
                    else {
                        multiply4x44 = exe::Matrix_Multiply4x4(&self->field_74, advance(&string, 24), &entityPose_3C8->world);
                    }
                    exe::Matrix_Copy4x4X87(value32, multiply4x44);
                    self->field_74.field_54 = 1;
                    at<u8>(&self->field_CC, 64) = 0;
                }
                do {
                    const s32 value_9E85 = self->field_9E8;
                    string.length = bitsOf(float(object7->field_0 - floatOf(string.length)));
                    at<float>(&string, 8) = float(double(object7->field_4) - at<float>(&string, 8));
                    pointEffect.field_0 = float(double(object7->field_8) - pointEffect.field_0);
                    local.field_0 = floatOf(string.length);
                    local.field_4 = at<float>(&string, 8);
                    local.field_8 = pointEffect.field_0;
                    exe::PointEffect_SetWorldPoint(value_9E85, &local);
                    const s32 value_19FC2 = g_E188A8->field_19FC;
                    const s32 value_9E86 = self->field_9E8;
                    entityPath2.field_8 = value_9E86;
                    entityPath2.field_8 = bitsOf(float(1.0));
                    exe::Effect_UpdateChildren(value_9E86, entityPath2.field_8, value_19FC2);
                    at<float>(pointer<u8>(self->field_9E8), 84) = pointEffect.field_4;
                    if (g_E0C978 != 0) {
                        auto* gameplayModifiers2 = g_F88C30.get();
                        if (gameplayModifiers2->field_B8 != 0) {
                            pointEffect.field_0 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers2, 4, self);
                            break;
                        }
                    }
                    pointEffect.field_0 = float(1.0);
                } while (false);
                const s32 value_9E87 = self->field_9E8;
                string.length = bitsOf(float(double(pointEffect.field_0) * self->field_9C0));
                pointer<Matrix>(value_9E87)->field_50 = float(1.0 / floatOf(string.length));
                if (self->field_74.field_54 == 0) {
                    auto* entityPose_3C9 = self->entityPose_3C.get();
                    if (entityPose_3C9) exe::EntityPose_RefreshWorld(entityPose_3C9, value_9E87);
                    auto* entityPose_3C10 = self->entityPose_3C.get();
                    Matrix* multiply4x45{};
                    if (!entityPose_3C10) {
                        multiply4x45 = &self->field_74;
                    }
                    else {
                        multiply4x45 = exe::Matrix_Multiply4x4(&self->field_74, &local.field_1C.field_40, &entityPose_3C10->world);
                    }
                    exe::Matrix_Copy4x4X87(value32, multiply4x45);
                    self->field_74.field_54 = 1;
                    at<u8>(&self->field_CC, 64) = 0;
                }
                exe::PointEffect_SetWorldPoint(self->field_9E8, object7);
                const s32 value_19FC3 = g_E188A8->field_19FC;
                const s32 value_9E88 = self->field_9E8;
                entityPath2.field_8 = value_9E88;
                entityPath2.field_8 = bitsOf(float(9.0));
                exe::Effect_UpdateChildren(value_9E88, entityPath2.field_8, value_19FC3);
                global_CE221C = g_CE221C;
            }
        }
    }
    auto* weaponDirectorStateMessage_53815 = self->weaponDirectorStateMessage_538.get();
    if (weaponDirectorStateMessage_53815->weaponDirectorStateMessage_634) {
        auto* weaponDirectorStateMessage7 = g_E188A8.get();
        entityPath2.field_C = 0;
        entityPath2.field_8 = 0;
        at<float>(&string, 24) = float(1.0);
        at<float>(&string, 28) = float(0.0);
        at<float>(&string, 32) = float(0.0);
        at<float>(&string, 36) = float(0.0);
        at<float>(&string, 40) = float(0.0);
        at<float>(&string, 44) = float(1.0);
        at<float>(&string, 48) = float(0.0);
        at<float>(&string, 52) = float(0.0);
        at<float>(&string, 56) = float(0.0);
        at<float>(&string, 60) = float(0.0);
        at<float>(&string, 64) = float(1.0);
        at<float>(&string, 68) = float(0.0);
        at<float>(&string, 72) = float(0.0);
        at<float>(&string, 76) = float(0.0);
        at<float>(&string, 80) = float(0.0);
        at<float>(&string, 84) = float(1.0);
        const s32 value_19EC2 = weaponDirectorStateMessage7->field_19EC;
        entityPath2.field_4.address = addressOf(advance(&string, 24));
        entityPath2.table = addressOf(weaponDirectorStateMessage7);
        string.length = addressOf(&entityPath2);
        entityPath2.table = 0u;
        auto* weaponDirectorStateMessage_634 = weaponDirectorStateMessage_53815->weaponDirectorStateMessage_634.get();
        if (weaponDirectorStateMessage_634) {
            entityPath2.table = addressOf(weaponDirectorStateMessage_634);
            call(u32(global_CE221C), &entityPath2, {&weaponDirectorStateMessage_634->field_4});
        }
        auto* fromMatrix3 = exe::PointEffect_CreateFromMatrix(&string, value_19EC2, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
        const s32 fromMatrix32 = *fromMatrix3;
        const s32 value_9EC = self->field_9EC;
        if (value_9EC != fromMatrix32) {
            self->field_9EC = fromMatrix32;
            if (fromMatrix32 != 0) call(u32(global_CE221C), 0, {fromMatrix32 + 4});
            if (value_9EC != 0 && call<s32>(u32(global_CE22202), 0, {value_9EC + 4}) == 0) callVirtual(pointer<void>(value_9EC), 0);
        }
        const s32 length3 = string.length;
        if (length3 != 0 && call<s32>(u32(global_CE22202), 0, {length3 + 4}) == 0) callVirtual(pointer<void>(length3), 0);
        do {
            if (g_E0C978 != 0) {
                auto* gameplayModifiers3 = g_F88C30.get();
                if (gameplayModifiers3->field_B8 != 0) {
                    pointEffect.field_0 = exe::GameplayModifiers_ProductForUnit(gameplayModifiers3, 4, self);
                    break;
                }
            }
            pointEffect.field_0 = float(1.0);
        } while (false);
        const s32 value_9EC2 = self->field_9EC;
        string.length = bitsOf(float(double(pointEffect.field_0) * self->field_9C0));
        pointer<Matrix>(value_9EC2)->field_50 = float(1.0 / floatOf(string.length));
        if (exe::UnitController_GetBodyAxisSpeed(self->unitController_1018) > 0.0) {
            const s32 value_9EC3 = self->field_9EC;
            if (value_9EC3 != 0) {
                const s32 value_19FC4 = g_E188A8->field_19FC;
                entityPath2.field_8 = value_9EC3;
                entityPath2.field_8 = bitsOf(float(10.0));
                exe::Effect_UpdateChildren(value_9EC3, entityPath2.field_8, value_19FC4);
            }
        }
    }
    const u32 value34 = self->weaponDirectorStateMessage_538->weaponDirectorStateMessage_65C ? -1 : 0;
    if (value34 & 0xE17BF8u) {
        auto* object8 = &self->field_A00;
        pointEffect.field_4 = 6e-45f;
        s32 value_410{};
        do {
            entityPath2.field_C = 0;
            entityPath2.field_8 = 0;
            entityPath2.field_4.address = addressOf(advance(&string, 24));
            at<float>(&string, 24) = float(1.0);
            at<float>(&string, 28) = float(0.0);
            at<float>(&string, 32) = float(0.0);
            at<float>(&string, 36) = float(0.0);
            at<float>(&string, 40) = float(0.0);
            at<float>(&string, 44) = float(1.0);
            at<float>(&string, 48) = float(0.0);
            at<float>(&string, 52) = float(0.0);
            at<float>(&string, 56) = float(0.0);
            at<float>(&string, 60) = float(0.0);
            at<float>(&string, 64) = float(1.0);
            at<float>(&string, 68) = float(0.0);
            at<float>(&string, 72) = float(0.0);
            at<float>(&string, 76) = float(0.0);
            at<float>(&string, 80) = float(0.0);
            at<float>(&string, 84) = float(1.0);
            const s32 value_19EC3 = g_E188A8->field_19EC;
            auto* weaponDirectorStateMessage_53816 = self->weaponDirectorStateMessage_538.get();
            entityPath2.table = 0u;
            auto* weaponDirectorStateMessage_65C = weaponDirectorStateMessage_53816->weaponDirectorStateMessage_65C.get();
            if (weaponDirectorStateMessage_65C) {
                entityPath2.table = addressOf(weaponDirectorStateMessage_65C);
                hold(weaponDirectorStateMessage_65C);
            }
            auto* fromMatrix4 = exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC3, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
            const s32 fromMatrix42 = *fromMatrix4;
            const s32 value_09 = object8->field_0;
            if (value_09 != fromMatrix42) {
                object8->field_0 = fromMatrix42;
                hold(pointer<void>(fromMatrix42));
                if (value_09 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_09 + 4}) == 0) {
                    callVirtual(pointer<void>(value_09), 0);
                }
            }
            const s32 value_010 = bitsOf(pointEffect.field_0);
            if (value_010 != 0) {
                letGo(pointer<void>(value_010));
                pointEffect.field_0 = 0.0f;
            }
            object8 = advance(object8, 4);
            value_410 = bitsOf(pointEffect.field_4);
            pointEffect.field_4 = floatOf(value_410 - 1);
        } while (value_410 != 1);
    }
    auto* weaponDirectorStateMessage_53817 = self->weaponDirectorStateMessage_538.get();
    if (weaponDirectorStateMessage_53817->weaponDirectorStateMessage_674) {
        s32 value_678 = weaponDirectorStateMessage_53817->field_678;
        const s32 value35 = weaponDirectorStateMessage_53817->field_67C * 16 + value_678;
        pointEffect.field_4 = floatOf(value_678);
        at<s32>(&string, 8) = value35;
        if (value_678 != value35) {
            bool leave{};
            u32 value36{};
            s32* child_44{};
            s32 value37{};
            do {
                auto* weaponDirectorStateMessage_53818 = self->weaponDirectorStateMessage_538.get();
                const s32 value_4A47 = self->field_4A4;
                entityPath2.field_C = 0;
                entityPath2.field_8 = 0;
                local.field_1C.field_4.field_0 = bitsOf(float(0.0));
                local.field_1C.field_8 = float(0.0);
                local.field_1C.field_C = float(0.0);
                local.field_1C.field_10 = float(0.0);
                local.field_1C.field_18 = float(0.0);
                local.field_1C.field_1C = float(0.0);
                local.field_1C.field_20 = float(0.0);
                local.field_1C.field_24 = float(0.0);
                local.field_1C.field_2C = float(0.0);
                const double value38 = at<float>(pointer<Object_27>(value_678), 0);
                entityPath2.field_4.address = addressOf(pointer<WeaponDirectorStateMessage>(0x1));
                local.field_1C.field_30 = float(value38);
                const double value_411 = pointer<Object_27>(value_678)->field_4;
                entityPath2.table = addressOf(&local.field_1C);
                local.field_1C.field_34 = float(value_411);
                const double value_85 = pointer<Object_27>(value_678)->field_8;
                local.field_1C.field_0 = float(1.0);
                local.field_1C.field_14 = float(1.0);
                local.field_1C.field_28 = float(1.0);
                local.field_1C.field_3C = float(1.0);
                local.field_1C.field_38 = float(value_85);
                entityPath.table = 0u;
                auto* weaponDirectorStateMessage_674 = weaponDirectorStateMessage_53818->weaponDirectorStateMessage_674.get();
                string.length = addressOf(&entityPath);
                if (weaponDirectorStateMessage_674) {
                    entityPath.table = addressOf(weaponDirectorStateMessage_674);
                    hold(weaponDirectorStateMessage_674);
                }
                exe::PointEffect_CreateWithParentMatrix(advance(&string, 12), value_4A47, entityPath.table, entityPath2.table, entityPath2.field_4, entityPath2.field_8, entityPath2.field_C);
                if (at<s32>(&string, 12) != 0) exe::LiveEffectReferences_Append(&self->field_A14, advance(&string, 12));
                auto* unitController_10182 = self->unitController_1018.get();
                auto* weaponDirectorStateMessage_53819 = self->weaponDirectorStateMessage_538.get();
                pointEffect.field_B = 0;
                pointEffect.field_0 = 0.0f;
                auto* object10 = &unitController_10182->field_9C;
                auto* object9 = &weaponDirectorStateMessage_53819->field_148;
                while (pointEffect.field_B == 0) {
                    value36 = 0u;
                    leave = false;
                    for (;;) {
                        child_44 = object9->field_4.get();
                        if (!child_44 || value36 >= u32(object9->field_8 - s32(addressOf(child_44)) >> 2)) {
                            leave = true;
                            break;
                        }
                        if (child_44[s32(value36)] == at<s32>(pointer<u8>(bitsOf(pointEffect.field_4)), 12)) break;
                        ++value36;
                    }
                    if (!leave) {
                        string.length = self->partCount - 1;
                        exe::function_442190(object10, &string);
                        pointEffect.field_B = 1;
                    }
                    value_678 = bitsOf(pointEffect.field_4);
                    value37 = s32(bitsOf(pointEffect.field_0)) + 1;
                    object9 = advance(object9, 48);
                    object10 = advance(object10, 32);
                    pointEffect.field_0 = floatOf(value37);
                    if (value37 >= 20) break;
                }
                Object_40* object11 = pointer<Object_40>(at<s32>(&string, 12));
                if (object11) {
                    letGo(object11);
                    at<s32>(&string, 12) = 0;
                }
                value_678 += 16;
                pointEffect.field_4 = floatOf(value_678);
            } while (value_678 != at<s32>(&string, 8));
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::init), "auto_ships", "UnitInstance_SEntityInit", GAME_MEMBER(UnitInstance_SEntityInit)},
};
extern "C" const x32::Fn k3a_00822C20 = GAME_MEMBER(UnitInstance_SEntityInit); extern "C" void k3_00822C20(x32::Cpu& c) { k3a_00822C20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
