// xplanes7cd520e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xplanes7cd520e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7cd520e {
namespace {
// 7CD520
PlaneFxComponent* PlaneFxComponent_Construct(PlaneFxComponent* self) {
    self->field_0 = kTable_PlaneFxComponent;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    exe::Vector3_FillOne(&self->field_18);
    exe::PlaneSubRecord_InitDefaults(&self->field_24);
    exe::EffectVector_Construct(&self->field_48);
    exe::EffectVector_Construct(&self->field_74);
    exe::EffectVector_Construct(&self->field_A0);
    exe::EffectVector_Construct(&self->field_CC);
    self->field_F8 = 0;
    self->field_FC = 0;
    self->field_100 = 0;
    return self;
}

// 7CD5E0
void Plane_ScanModelPartRecords(Plane* self) {
    auto* child_360 = self->field_360.get();
    if (child_360) {
        auto* model_160 = child_360->model_160.get();
        if (model_160) {
            auto* child_4 = model_160->field_7C.field_4.get();
            auto* object = &model_160->field_7C;
            Object_10 local{};
            LegacySboString legacySboString{};
            checked::checkIteratorRange(addressOf(child_4), object->field_8.address);
            for (;;) {
                auto* child_8 = object->field_8.get();
                checked::checkIteratorRange(object->field_4.address, addressOf(child_8));
                checked::checkIterator(addressOf(object) == addressOf(object));
                if (child_4 == child_8) break;
                legacySboString.field_18 = 15u;
                legacySboString.field_14 = 0;
                legacySboString.field_4 = 0;
                checked::checkIterator(addressOf(child_4) < object->field_8.address);
                const s32 value_4 = child_4->field_4;
                checked::checkIterator(addressOf(child_4) < object->field_8.address);
                exe::LegacySboString_AssignSubstring(&legacySboString, exe::PartNamedRecord_CopyLegacyName(child_4->partNamedRecord_0, &legacySboString.field_1C), 0, -1);
                if (legacySboString.field_34 >= 16u) exe::free(legacySboString.field_20);
                const s32 firstOf = exe::STL_LegacySboString_FindFirstOf(&legacySboString, s32(game::exe::var::rdata::rdata_CE3A90), 0, 1);
                exe::STL_LegacySboString_ConstructSubstring(&legacySboString, &local, 0, firstOf);
                auto* child_0 = local.field_4.field_0.get();
                if (local.field_18 < 16u) child_0 = &local.field_4;
                legacySboString.field_34 = 15u;
                legacySboString.field_30 = 0;
                part<u8>(legacySboString.field_20, 0) = 0;
                exe::CharacterString_AssignCounted(&legacySboString.field_1C, child_0, s32(std::strlen(as<char>(child_0))));
                const s32 indexFromName = exe::PlaneControlSurface_IndexFromName(&legacySboString.field_1C, 0);
                if (legacySboString.field_34 >= 16u) exe::free(legacySboString.field_20);
                if (indexFromName != 5) {
                    float x = indexFromName != 2 && indexFromName != 3 ? 0.5235988f : 0.2617994f;
                    if (firstOf != -1) {
                        Object_18* constructSubstring = pointer<Object_18>(exe::STL_LegacySboString_ConstructSubstring(&legacySboString, &legacySboString.field_1C, firstOf + 1, -1));
                        auto* object2 = constructSubstring->field_18 < 16u ? &constructSubstring->field_4 : constructSubstring->field_4.field_0.get();
                        x = exe::function_BFA66C(object2) * 3.1415927f / 1.8e+02f;
                        if (legacySboString.field_34 >= 16u) exe::free(legacySboString.field_20);
                    }
                    auto* allocate2 = as<PartRecordRef>(allocate(80u));
                    s32 construct{};
                    if (!allocate2) {
                        construct = 0;
                    }
                    else {
                        construct = exe::PartRecordRef_Construct(allocate2, indexFromName, value_4, x);
                    }
                    auto* count = advance(&self->items_DDC[0], s32(u32(indexFromName) << 2));
                    const s32 value = s32(u32(*count) + (u32(indexFromName) << 2));
                    *advance(&self->items_D9C[0], s32(u32(value) << 2)) = construct;
                    ++*count;
                }
                if (local.field_18 >= 16u) exe::free(local.field_4.field_0);
                local.field_18 = 15u;
                local.field_14 = 0;
                part<u8>(local.field_4.field_0, 0) = 0;
                if (legacySboString.field_18 >= 16u) exe::free(at<s32>(&legacySboString, 4));
                checked::checkIterator(addressOf(child_4) < object->field_8.address);
                child_4 = advance(child_4, 8);
            }
        }
    }
}

// 7CDE40
s32 function_7CDE40(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitFillN(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg2 * 16 + arg1;
}

// 7CF280
Object_22* function_7CF280(Object_21* self, Object_22* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 result = exe::function_7C93B0(arg5, self->field_8, arg3);
        exe::STL_DestroyRange(result, self->field_8, self, object);
        self->field_8 = result;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 7CFA30
// to polish: 6 places without a name
void PlaneClassBase_Destruct(PlaneClassBase* self) {
    self->field_0 = kTable_PlaneClassBase;
    self->field_6C = kTable_PlaneClassBase_;
    const s32 value_5BC = self->field_5BC;
    if (value_5BC != 0) exe::free(value_5BC);
    const s32 global_CE2220 = g_CE2220;
    self->field_5BC = 0;
    self->field_5C0 = 0;
    self->field_5C4 = 0;
    auto* child_5A4 = self->field_5A4.get();
    if (child_5A4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_5A4, 4)}) == 0) callVirtual(child_5A4, 0);
        self->field_5A4.address = 0;
    }
    const s32 value_4 = self->field_560.field_4;
    auto* object = &self->field_560;
    if (value_4 != 0) {
        exe::STL_DestroyRange_7CD3F0(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_550.field_4;
    auto* object2 = &self->field_550;
    if (value_42 != 0) {
        exe::STL_DestroyRange_7CD3F0(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
    exe::PlaneEngineEffectVector_DestroyRecords(&self->field_540);
    auto* planeEngineEffectVector = &self->field_250;
    exe::PlaneEngineEffectVector_Resize(planeEngineEffectVector, 0);
    exe::free_BF6989(planeEngineEffectVector->field_0);
    auto* podArray64 = &self->field_238;
    if (podArray64->field_8 < 0) exe::PodArray64_Reserve(podArray64, 0);
    while (podArray64->field_4 > 0) --podArray64->field_4;
    podArray64->field_4 = 0;
    exe::free_BF6989(podArray64->field_0);
    auto* child_234 = self->field_234.get();
    if (child_234) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_234, 4)}) == 0) callVirtual(child_234, 0);
        self->field_234.address = 0;
    }
    auto* referencePointerRange_4 = self->field_224.referencePointerRange_4.get();
    auto* object3 = &self->field_224;
    if (referencePointerRange_4) {
        exe::ReferencePointerRange_Release(referencePointerRange_4, object3->field_8, object3, self);
        exe::free(object3->referencePointerRange_4);
    }
    object3->referencePointerRange_4.address = 0;
    object3->field_8 = 0;
    object3->field_C = 0;
    auto* child_220 = self->field_220.get();
    if (child_220) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_220, 4)}) == 0) callVirtual(child_220, 0);
        self->field_220.address = 0;
    }
    auto* child_218 = self->field_218.get();
    if (child_218) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_218, 4)}) == 0) callVirtual(child_218, 0);
        self->field_218.address = 0;
    }
    auto* child_214 = self->field_214.get();
    if (child_214) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_214, 4)}) == 0) callVirtual(child_214, 0);
        self->field_214.address = 0;
    }
    auto* child_210 = self->field_210.get();
    if (child_210) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_210, 4)}) == 0) callVirtual(child_210, 0);
        self->field_210.address = 0;
    }
    const s32 value_14C = self->field_14C;
    if (value_14C != 0) exe::free(value_14C);
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_138.destroy();
    exe::VehicleClass_DestructBase(self);
}

// 7CFD00
s32 PlaneClass_IsKindOf(s32 arg1) {
    if (arg1 != 15 && arg1 != 5 && arg1 != 4) return 0;
    return 1;
}

// 7CFD20
// to polish: long
PlaneUnitInstance* PlaneUnitInstance_Construct(PlaneUnitInstance* self, s32 arg1, PlaneClassBase* planeClassBase) {
    exe::UnitGameObject_Construct(self, arg1, planeClassBase);
    auto* projectileShotBase = &self->field_72C;
    exe::ProjectileShotBase_Construct(projectileShotBase);
    projectileShotBase->field_0 = kTable_PlaneUnitInstance;
    self->field_0 = kTable_PlaneUnitInstance_;
    self->field_10 = kTable_PlaneUnitInstance__;
    self->field_24 = kTable_PlaneUnitInstance___;
    self->field_170 = kTable_PlaneUnitInstance____;
    self->field_1E4 = kTable_PlaneUnitInstance_____;
    self->field_310 = kTable_PlaneUnitInstance______;
    self->field_38C = kTable_PlaneUnitInstance_______;
    self->field_800 = -1;
    self->field_808 = 0;
    self->field_80C = 0;
    exe::PlaneWanderer_Construct(&self->field_810, self);
    exe::PlaneUnitInstance_InitControlBlock(advance(self, 2124), self);
    self->field_914 = -1.0f;
    self->field_8FC = 0;
    self->field_8FD = 0;
    self->field_911 = 0;
    self->field_964 = 0.0f;
    self->field_994 = 0;
    self->field_998 = 0;
    self->field_99C = 0;
    self->field_9A0 = 0;
    self->field_9A4 = 0;
    self->field_9A8 = 0;
    self->field_9AC = 0;
    self->field_9B0 = 0;
    self->field_9B8 = 0.0f;
    self->field_9C1 = 0;
    self->field_9C0 = 0;
    self->field_9C3 = 1;
    self->field_9C9 = 0;
    self->field_9C8 = 0;
    self->field_9CB = 1;
    self->field_9D4 = 0;
    self->field_9D8 = -1;
    self->field_9DC = 1.0f;
    self->field_9E0 = 0;
    self->field_9E1 = 0;
    self->field_9E2 = 0;
    self->field_9E4 = 0;
    self->field_9E8 = 0;
    self->field_9EC = 0;
    self->field_9F4 = 0;
    self->field_9F8 = 0;
    self->field_9F0 = 1.0f;
    self->field_9FC = 0;
    self->field_A00 = 0;
    self->field_A04 = 0;
    self->field_A0C = 0;
    self->field_A10 = 0;
    self->field_A08 = 1.0f;
    self->field_A14 = 0;
    self->field_A20 = 1.0f;
    self->field_A1C = 0.0f;
    self->field_A18 = 0.0f;
    self->field_A2C = 1.0f;
    self->field_A28 = 0.0f;
    self->field_A24 = 0.0f;
    self->field_A30 = 0;
    self->field_A34 = 0;
    self->field_A38 = 0;
    self->field_A40 = 0;
    self->field_A44 = 0;
    self->field_A48 = 0;
    self->field_A50 = 0;
    self->field_A54 = 0;
    self->field_A58 = 0;
    exe::function_BF7CD1(&self->field_A5C, 16, 4, kFunction_7C3670, kFunction_RefPtr_Release);
    self->field_A9D = 0;
    self->field_AA4 = 0;
    self->field_AA8 = 0;
    exe::PlaneFlightController_Construct(&self->field_AB0, self);
    self->field_BB0 = 0;
    self->field_BB4 = 0;
    self->field_BB8 = 0;
    self->field_BBC = 0;
    self->field_BC0 = 0;
    self->field_BC4 = 0.0f;
    self->field_BC8 = 0;
    self->field_BD4 = 1.0f;
    self->field_BD0 = 1.0f;
    self->field_BCC = 1.0f;
    self->field_BE4 = 1.0f;
    self->field_BE0 = 1.0f;
    self->field_BDC = 1.0f;
    self->field_BD8 = 1.0f;
    self->field_C04 = 0.0f;
    self->field_C18 = 5;
    self->field_C2C = 1.0f;
    self->field_C30 = 0;
    self->field_C41 = 0;
    self->field_C49 = 0;
    self->field_C50 = 0;
    self->field_C58 = 0;
    exe::PlaneFxComponent_Construct(&self->field_C98);
    self->field_969 = 1;
    self->field_324 = 2;
    self->field_C4C = 0;
    self->field_900 = 0;
    if (self->field_904 != 0) self->field_904 = 0;
    self->field_C10 = 9999.0f;
    self->field_C14 = -1.0f;
    self->field_910 = 0;
    self->field_908 = 0.0f;
    self->field_90C = 0.0f;
    self->field_DFC = 0;
    self->field_BC4 = 1.0f;
    self->field_C5C = -1e+02f;
    self->field_C60 = 0.0f;
    const u32 global_F87151 = g_F87151;
    self->field_968 = u8(global_F87151);
    const u32 value = (global_F87151 & 0xFFFFFF00u) | g_F87151;
    const s32 value2 = (value & 0xFFFFFF00u) | u8(u8(value) + 1);
    g_F87151 = u8(value2);
    if (s8(value2) >= 12) g_F87151 = 0;
    self->field_DDC = 0;
    self->field_DE0 = 0;
    self->field_DE4 = 0;
    self->field_DE8 = 0;
    self->field_C00 = 0;
    self->field_C01 = 0;
    self->field_AAC = 10;
    self->field_C4 = 15;
    self->field_C36 = 0;
    self->field_C3A = 0;
    self->planeUnitInstance_7F8.address = addressOf(self);
    self->field_770 = 1;
    self->field_9BC = 0.0f;
    self->field_C78 = 0.0f;
    self->field_C74 = 0.0f;
    self->field_C70 = 0.0f;
    self->field_C80 = 0.0f;
    self->field_C88 = 0.0f;
    self->field_C68 = 0.0f;
    self->field_C64 = 0.0f;
    self->field_C6C = 0.0f;
    self->field_C7C = 0.0f;
    self->field_C84 = 0.0f;
    self->field_C35 = 0;
    self->field_BF4 = 0;
    self->field_BF8 = 0;
    self->field_C02 = 0;
    self->field_DF8 = 1;
    self->field_9D0 = 0;
    self->field_970 = 0;
    self->field_96C = 0;
    self->field_E8C = 0.0f;
    self->field_E90 = -1;
    self->field_BFC = 1e+03f;
    self->field_E44 = 0.0f;
    self->field_E48 = 0.0f;
    self->field_E4C = 0.0f;
    self->field_E50 = 0.0f;
    self->field_E54 = 1.0f;
    self->field_E58 = 0.0f;
    self->field_E5C = 0.0f;
    self->field_E60 = 0.0f;
    self->field_E64 = 0.0f;
    self->field_E68 = 1.0f;
    self->field_E6C = 0.0f;
    self->field_E70 = 0.0f;
    self->field_E74 = 0.0f;
    self->field_E78 = 0.0f;
    self->field_E7C = 1.0f;
    self->field_E40 = 1.0f;
    self->field_E00 = 1.0f;
    self->field_E04 = self->field_E44;
    self->field_E08 = self->field_E48;
    self->field_E0C = self->field_E4C;
    self->field_E10 = self->field_E50;
    self->field_E14 = self->field_E54;
    self->field_E18 = self->field_E58;
    self->field_E1C = self->field_E5C;
    self->field_E20 = self->field_E60;
    self->field_E24 = self->field_E64;
    self->field_E28 = self->field_E68;
    self->field_E2C = self->field_E6C;
    self->field_E30 = self->field_E70;
    self->field_E34 = self->field_E74;
    self->field_E38 = self->field_E78;
    self->field_E3C = self->field_E7C;
    return self;
}

// 7D0350
s32 Plane_GetField93C(PlaneUnitInstance* self) {
    return self->field_93C;
}

// 7D0820
// to polish: 32 places without a name, block left with break
void Plane_HideOtherMeshHolders(Plane* self) {
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 32) = 0;
    at<s32>(&string, 36) = 0;
    at<s32>(&string, 40) = 0;
    auto* child_360 = self->field_360.get();
    auto* model = !child_360 ? nullptr : child_360->model_160.get();
    const s32 noteNode = exe::Model_FindNoteNode(model, kText_engine);
    string.length = noteNode;
    if (noteNode != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    const s32 noteNode2 = exe::Model_FindNoteNode(model, kText_rotor);
    string.length = noteNode2;
    if (noteNode2 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    exe::Model_CollectNumberedNoteNodes(model, kText_rotor, advance(&string, 28));
    const s32 noteNode3 = exe::Model_FindNoteNode(model, kText_rotor_still);
    string.length = noteNode3;
    if (noteNode3 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    exe::Model_CollectNumberedNoteNodes(model, kText_rotor, advance(&string, 28));
    const s32 noteNode4 = exe::Model_FindNoteNode(model, kText_rotor_still_dam);
    string.length = noteNode4;
    if (noteNode4 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    exe::Model_CollectNumberedNoteNodes(model, kText_rotor_still_dam, advance(&string, 28));
    exe::Node_AppendChildrenByNamePrefix(model, kText_fuselage, advance(&string, 28));
    exe::Node_AppendChildrenByNamePrefix(model, kText_lwing, advance(&string, 28));
    exe::Node_AppendChildrenByNamePrefix(model, kText_rwing, advance(&string, 28));
    const s32 noteNode5 = exe::Model_FindNoteNode(model, kText_aileron_l);
    string.length = noteNode5;
    if (noteNode5 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    const s32 noteNode6 = exe::Model_FindNoteNode(model, kText_aileron_r);
    string.length = noteNode6;
    if (noteNode6 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    exe::Node_AppendChildrenByNamePrefix(model, kText_elevator, advance(&string, 28));
    exe::Node_AppendChildrenByNamePrefix(model, kText_rudder, advance(&string, 28));
    const s32 noteNode7 = exe::Model_FindNoteNode(model, kText_kulsocockpit);
    string.length = noteNode7;
    if (noteNode7 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    const s32 noteNode8 = exe::Model_FindNoteNode(model, kText_belsocockpit);
    string.length = noteNode8;
    if (noteNode8 != 0) exe::STL_CheckedDwordVector_Append(advance(&string, 28), &string);
    auto* child_4A4 = self->field_4A4.get();
    auto* node_34 = child_4A4->node_34.get();
    u32 value = 0u;
    char* characters{};
    Object_42* nameHeader{};
    s32 stricmp{};
    s32 length2{};
    s32 value2{};
    while (node_34) {
        Object_43* object = pointer<Object_43>(at<s32>(&string, 36));
        checked::checkIteratorRange(at<u32>(&string, 32), addressOf(object));
        Object_43* object2 = pointer<Object_43>(at<s32>(&string, 36));
        checked::checkIteratorRange(at<u32>(&string, 32), addressOf(object2));
        Object_43* object3 = pointer<Object_43>(at<s32>(&string, 32));
        checked::checkIteratorRange(addressOf(object3), at<u32>(&string, 36));
        at<s32>(&string, 12) = addressOf(object3);
        if (object3 != object2) {
            while (object3->node_0.get() != node_34) {
                object3 = advance(object3, 4);
                if (object3 == object2) break;
            }
        }
        checked::checkIteratorOwner(addressOf(advance(&string, 28)), addressOf(advance(&string, 28)));
        do {
            if (object3 == object) {
                string.length = 0;
                string.characters.address = 0;
                exe::NativeString_Resize(&string, 10, 1);
                characters = string.characters.get();
                length2 = string.length;
                if (characters) std::memcpy(characters, pointer<void>(kText_MeshHolder), u32(length2 + 1));
                value = u8(value | 1);
                nameHeader = exe::Node_GetNameHeader(node_34);
                if (nameHeader->field_0 == 0) {
                    stricmp = length2 != 0 ? -1 : 0;
                }
                else {
                    if (length2 == 0) {
                        value2 = 1;
                        break;
                    }
                    stricmp = exe::stricmp(nameHeader->field_4, characters);
                }
                if (stricmp != 0) {
                    value2 = 1;
                    break;
                }
            }
            else {
                length2 = string.length;
                characters = string.characters.get();
            }
            value2 = 0;
        } while (false);
        if (value & 1) {
            value &= 0xFEu;
            if (characters) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
            }
        }
        if (u8(value2) != 0) {
            exe::SceneNode_SetVisibilityFactor(node_34, 0, 0);
            at<float>(&string, 16) = 1e+05f;
            at<float>(&string, 20) = 1e+05f;
            at<float>(&string, 24) = 1e+05f;
            callVirtual(node_34, 11 /* SetLocalPosition */, {advance(&string, 16)});
        }
        node_34 = node_34->next.get();
    }
    Object_43* object4 = pointer<Object_43>(at<s32>(&string, 32));
    if (object4) exe::free(object4);
}

// 7D1360
// to polish: block left with break, long
void Plane_ApplyControlStateMessage(Plane* self, PlaneStateRecord* planeStateRecord) {
    auto* object_49 = g_E188A8.get();
    const bool yes = object_49 && object_49->field_1FE4 == 1;
    const s32 value_900 = self->field_900;
    s32 value{};
    u32 value2{};
    if (value_900 != 7 && value_900 != 6 && value_900 != 4 && value_900 != 5) {
        value = 0;
        value2 = 0u;
    }
    else {
        value = 1;
        value2 = 0x1000000u;
    }
    struct { Object_46 part; u8 rest[8]; } local_{};
    Object_46& local = local_.part;
    bool leave{};
    u32 value3{};
    do {
        leave = false;
        if (!yes) {
            if (u8(value) != 0 && exe::UnitInstance_IsLocalPlayerRole(self, 1) && self->field_6E8 == 0) {
                value3 = (value2 & 0xFF00FFFFu) | 0x10000u;
                if (self->field_9E1 == 0) {
                    self->field_9E1 = 1;
                    value3 &= 0xFF00FFFFu;
                    break;
                }
                if (yes) {
                    leave = true;
                    break;
                }
                local.field_0 = floatOf(self->networkId);
                exe::function_7CF380(game::exe::var::data::data_F87284, &local);
                leave = true;
                break;
            }
        }
        else if (u8(value) == 0 || planeStateRecord->field_8C != value_900) return;
        value3 = value2 & 0xFF00FFFFu;
        self->field_9E1 = 0;
    } while (false);
    while (!leave) {
        if (self->field_9E1 == 0 && planeStateRecord->field_9D != 0) return;
        if (yes) break;
        local.field_0 = floatOf(self->networkId);
        exe::function_7CF380(game::exe::var::data::data_F87284, &local);
        leave = true;
    }
    local.field_14 = floatOf(planeStateRecord->field_C - g_F876B0);
    s32 serialize = exe::PlaneStateRecord_Serialize(planeStateRecord, self, exe::function_77C6B0(self, planeStateRecord->field_14));
    if (!yes && planeStateRecord->field_9F != yes) serialize = exe::PlaneFlightController_SetGravityTerm94(&self->field_AB0, 1);
    auto* parts = self->parts.get();
    self->poseIsFresh = 0;
    self->inverseIsFresh = 0;
    while (parts) {
        exe::SceneNode_InvalidateSubtreePose(parts);
        parts = parts->sceneNode_44.get();
    }
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, serialize);
    local.field_18 = self->worldPosition;
    local.field_1C = self->field_100;
    local.field_20 = self->field_104;
    const s32 result = callVirtual<s32>(self, 13, {&local.field_3C});
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, result);
    exe::Matrix_ExtractNormalizedBasisAngles(&self->axisX, &local.field_30, &local.field_34, &local.field_38);
    local.field_4 = self->field_4C0;
    local.field_8 = self->field_4C4;
    local.field_C = self->field_4C8;
    local.field_24 = self->field_4CC;
    local.field_28 = self->field_4D0;
    local.field_2C = self->field_4D4;
    float x_4DC = self->field_4DC;
    self->field_4CC = g_F87574;
    self->field_4D0 = g_F87578;
    self->field_4D4 = g_F8757C;
    self->field_4B4 = self->field_4CC;
    auto* vector3f = &self->field_4A8;
    self->field_4B8 = self->field_4D0;
    local.field_0 = x_4DC;
    self->field_4BC = self->field_4D4;
    self->field_4C0 = g_F87574;
    self->field_4C4 = g_F87578;
    self->field_4C8 = g_F8757C;
    vector3f->field_0 = self->field_4C0;
    vector3f->field_4 = self->field_4C4;
    vector3f->field_8 = self->field_4C8;
    self->field_4DC = 0.0f;
    struct { PlaneControlState part; u8 rest[60]; } planeControlState_{};
    PlaneControlState& planeControlState = planeControlState_.part;
    if (!yes) {
        exe::Plane_SetFlightStateUnguarded(self, planeStateRecord, planeStateRecord->field_8C, planeStateRecord->field_9E);
        const s32 value_9002 = self->field_900;
        if (value_9002 != 7 && value_9002 != 6 && value_9002 != 4 && value_9002 != 5) {
            self->field_9E1 = yes;
            auto* matrix = &self->field_674;
            exe::Matrix_Copy4x4X87(&self->field_4E0, exe::Matrix_Copy4x4X87(matrix, exe::PlaneControlState_InitIdentity(planeStateRecord, &planeControlState)));
            self->field_9E4 = planeStateRecord->field_38;
            self->field_9E8 = planeStateRecord->field_3C;
            self->field_9EC = planeStateRecord->field_40;
            self->field_9F0 = planeStateRecord->field_44;
            self->field_9F4 = planeStateRecord->field_48;
            self->field_9F8 = planeStateRecord->field_4C;
            self->field_9FC = planeStateRecord->field_38;
            self->field_A00 = planeStateRecord->field_3C;
            self->field_A04 = planeStateRecord->field_40;
            self->field_A08 = planeStateRecord->field_44;
            self->field_A0C = planeStateRecord->field_48;
            self->field_A10 = planeStateRecord->field_4C;
            exe::Matrix_Copy4x4X87(&self->local, matrix);
            return;
        }
        x_4DC = local.field_0;
    }
    self->field_C49 = 1;
    if (u8(value3 >> 16) != 0) {
        if (x_4DC > 0.0f) {
            self->field_4C0 = local.field_4;
            self->field_4C4 = local.field_8;
            self->field_4C8 = local.field_C;
            self->field_4CC = local.field_24;
            self->field_4D0 = local.field_28;
            self->field_4D4 = local.field_2C;
            self->field_4DC = x_4DC;
            callVirtual(self, 119, {0});
        }
        self->field_C49 = 0;
        return;
    }
    self->field_9E0 = 1;
    self->field_9E4 = planeStateRecord->field_38;
    self->field_9E8 = planeStateRecord->field_3C;
    self->field_9EC = planeStateRecord->field_40;
    self->field_9F0 = planeStateRecord->field_44;
    self->field_9F4 = planeStateRecord->field_48;
    self->field_9F8 = planeStateRecord->field_4C;
    self->field_9FC = planeStateRecord->field_38;
    self->field_A00 = planeStateRecord->field_3C;
    self->field_A04 = planeStateRecord->field_40;
    self->field_A08 = planeStateRecord->field_44;
    self->field_A0C = planeStateRecord->field_48;
    self->field_A10 = planeStateRecord->field_4C;
    auto* matrix2 = &self->field_674;
    exe::Matrix_Copy4x4X87(&self->field_4E0, exe::Matrix_Copy4x4X87(matrix2, exe::PlaneControlState_InitIdentity(planeStateRecord, &planeControlState)));
    if (value3 >> 24 == 0u) exe::Matrix_Copy4x4X87(&self->local, matrix2);
    exe::PlaneControlState_Copy(&planeControlState, &planeStateRecord->field_50);
    exe::PlaneFlightController_ApplyStateRecord(&self->field_AB0, &planeControlState);
    exe::SceneNode_InvalidateSubtreePose(self);
    exe::Plane_UpdatePoseDerivedState(self, 0);
    const s32 value_14 = bitsOf(local.field_14);
    auto* simObject = &self->field_310;
    if (value_14 == 0) {
        callVirtual(simObject, 1, {0});
    }
    else {
        exe::SimObject_RunFixedSteps_Provisional(simObject, -value_14);
    }
    if (call<bool>(u32(self->wheels->field_38), &self->wheels)) {
        const float x = self->flightTime - 2.0f;
        local.field_14 = 1.0f;
        local.field_10.field_0 = x;
        local.field_0 = 0.0f;
        local.field_10.field_0 = exe::Math_ClampFloatByRef(&local.field_10, &local, &local.field_14);
        const float x_0 = local.field_10.field_0;
        self->field_4DC = x_0;
        if (x_0 > 0.0f) {
            local.field_4 = local.field_18 - self->field_6A4;
            local.field_8 = local.field_1C - self->field_6A8;
            local.field_C = local.field_20 - self->field_6AC;
            vector3f->field_0 = local.field_4;
            vector3f->field_4 = local.field_8;
            vector3f->field_8 = local.field_C;
            if (exe::Vector3f_LengthSquared(vector3f) > 1e+04f || planeStateRecord->field_90 > 5) {
                vector3f->field_0 = g_F87574;
                vector3f->field_4 = g_F87578;
                vector3f->field_8 = g_F8757C;
            }
            self->field_4C0 = vector3f->field_0;
            self->field_4C4 = vector3f->field_4;
            self->field_4C8 = vector3f->field_8;
            exe::Matrix_ExtractNormalizedBasisAngles(exe::EntityPose_GetWorldMatrix(self), &local.field_4, &local.field_8, &local.field_C);
            self->field_4B4 = exe::Math_SubtractWrappedAngle(local.field_30, local.field_4);
            self->field_4B8 = exe::Math_SubtractWrappedAngle(local.field_34, local.field_8);
            self->field_4BC = exe::Math_SubtractWrappedAngle(local.field_38, local.field_C);
            self->field_4CC = self->field_4B4;
            self->field_4D0 = self->field_4B8;
            self->field_4D4 = self->field_4BC;
        }
    }
    exe::Plane_UpdatePoseDerivedState(self, 0);
    if (self->field_6E8 != 0) {
        self->field_4C0 = g_F87574;
        self->field_4C4 = g_F87578;
        self->field_4C8 = g_F8757C;
        vector3f->field_0 = self->field_4C0;
        vector3f->field_4 = self->field_4C4;
        vector3f->field_8 = self->field_4C8;
        self->field_4CC = vector3f->field_0;
        self->field_4D0 = vector3f->field_4;
        self->field_4D4 = vector3f->field_8;
        self->field_4B4 = self->field_4CC;
        self->field_4B8 = self->field_4D0;
        self->field_4BC = self->field_4D4;
        self->field_4DC = 0.0f;
        self->field_6E8 = 0;
    }
    self->field_9E0 = 0;
    self->field_C49 = 0;
}

// 7D1C90
PlaneUnitInstance* PlaneUnitInstance_Create(PlaneClassBase* self, s32 arg1) {
    auto* new_ = exe::operator_new(3732);
    std::memset(new_, 0, 3732u);
    if (!new_) return nullptr;
    return exe::PlaneUnitInstance_Construct(new_, arg1, self);
}

// 7D1E50
PlaneClassBase* plane_class_construct_base(PlaneClassBase* self) {
    exe::VehicleClass_ConstructBase(self);
    self->field_0 = kTable_PlaneClassBase;
    self->field_6C = kTable_PlaneClassBase_;
    self->field_138.length = 0;
    self->field_138.characters.address = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_1F8 = 0;
    self->field_210.address = 0;
    self->field_214.address = 0;
    self->field_218.address = 0;
    self->field_220.address = 0;
    self->field_224.referencePointerRange_4.address = 0;
    self->field_224.field_8 = 0;
    self->field_224.field_C = 0;
    self->field_234.address = 0;
    self->field_238.field_0 = 0;
    self->field_238.field_4 = 0;
    self->field_238.field_8 = 0;
    self->field_250.field_0 = 0;
    self->field_254 = 0;
    self->field_258 = 0;
    self->field_544 = 0;
    self->field_548 = 0;
    self->field_54C = 0;
    self->field_550.field_4 = 0;
    self->field_550.field_8 = 0;
    self->field_550.field_C = 0;
    self->field_560.field_4 = 0;
    self->field_560.field_8 = 0;
    self->field_560.field_C = 0;
    self->field_5A4.address = 0;
    self->field_5BC = 0;
    self->field_5C0 = 0;
    self->field_5C4 = 0;
    self->field_5D4 = 0;
    self->field_5E4 = 0;
    self->field_5F4 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneFxComponent_Construct), "auto_planes", "PlaneFxComponent_Construct", GAME_MEMBER(PlaneFxComponent_Construct)},
    {EXE_ROW(fn::models::BSP_Plane_ScanModelPartRecords), "auto_planes", "Plane_ScanModelPartRecords", GAME_MEMBER(Plane_ScanModelPartRecords)},
    {EXE_ROW(fn::planes::fn_7CDE40), "auto_planes", "function_7CDE40", GAME_MEMBER(function_7CDE40)},
    {EXE_ROW(fn::planes::function_7CF280), "auto_planes", "function_7CF280", GAME_MEMBER(function_7CF280)},
    {EXE_ROW(fn::planes::PlaneClassBase_Destruct), "auto_planes", "PlaneClassBase_Destruct", GAME_MEMBER(PlaneClassBase_Destruct)},
    {EXE_ROW(fn::planes::PlaneClass_IsKindOf), "auto_planes", "PlaneClass_IsKindOf", GAME_STDCALL(PlaneClass_IsKindOf)},
    {EXE_ROW(fn::plane::construct), "auto_planes", "PlaneUnitInstance_Construct", GAME_MEMBER(PlaneUnitInstance_Construct)},
    {EXE_ROW(fn::planes::Plane_GetField93C), "auto_planes", "Plane_GetField93C", GAME_MEMBER(Plane_GetField93C)},
    {EXE_ROW(fn::models::BSP_Plane_HideOtherMeshHolders), "auto_planes", "Plane_HideOtherMeshHolders", GAME_MEMBER(Plane_HideOtherMeshHolders)},
    {EXE_ROW(fn::planes::Plane_ApplyControlStateMessage), "auto_planes", "Plane_ApplyControlStateMessage", GAME_MEMBER(Plane_ApplyControlStateMessage)},
    {EXE_ROW(fn::planes::PlaneUnitInstance_Create), "auto_planes", "PlaneUnitInstance_Create", GAME_MEMBER(PlaneUnitInstance_Create)},
    {EXE_ROW(fn::planeClass::construct), "auto_planes", "plane_class_construct_base", GAME_MEMBER(plane_class_construct_base)},
};
extern "C" const x32::Fn k3a_007CFD20 = GAME_MEMBER(PlaneUnitInstance_Construct); extern "C" void k3_007CFD20(x32::Cpu& c) { k3a_007CFD20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CD520 = GAME_MEMBER(PlaneFxComponent_Construct); extern "C" void k3_007CD520(x32::Cpu& c) { k3a_007CD520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CDE40 = GAME_MEMBER(function_7CDE40); extern "C" void k3_007CDE40(x32::Cpu& c) { k3a_007CDE40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D0820 = GAME_MEMBER(Plane_HideOtherMeshHolders); extern "C" void k3_007D0820(x32::Cpu& c) { k3a_007D0820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007D1E50 = GAME_MEMBER(plane_class_construct_base); extern "C" void k3_007D1E50(x32::Cpu& c) { k3a_007D1E50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
