// xscene8f4f60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f4f60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f4f60e {
namespace {
// 8F4F60
Object_4* SceneProperty_Clone(SceneProperty* self) {
    const s32 type = self->type;
    switch (type) {
    case 0: {
        auto* allocate2 = as<ScenePropertyRecord>(allocate(56u));
        if (allocate2) {
            auto* constructType0 = exe::ScenePropertyRecord_ConstructType0(allocate2, self->field_C.scenePropertyBag_0);
            constructType0->field_34 = self->field_34;
            return constructType0;
        }
        break;
    }
    case 1: {
        auto* allocate3 = as<SceneFloatProperty>(allocate(56u));
        if (allocate3) {
            auto* construct = exe::SceneFloatProperty_Construct(allocate3, self->field_C.scenePropertyBag_0);
            construct->field_34 = self->field_34;
            return construct;
        }
        break;
    }
    case 2: {
        auto* allocate4 = as<SceneProperty>(allocate(56u));
        if (allocate4) {
            auto* result = exe::SceneProperty_ConstructType2StringRawStorage(allocate4, self->field_C.scenePropertyBag_0);
            result->field_34 = self->field_34;
            return result;
        }
        break;
    }
    case 3: {
        auto* allocate5 = as<ScenePropertyRecord>(allocate(56u));
        if (allocate5) {
            auto* constructType3Byte = exe::ScenePropertyRecord_ConstructType3Byte(allocate5, part<u8>(self->field_C.scenePropertyBag_0, 0));
            constructType3Byte->field_34 = self->field_34;
            return constructType3Byte;
        }
        break;
    }
    case 4: {
        auto* allocate6 = as<SceneProperty>(allocate(56u));
        if (allocate6) {
            auto* result2 = exe::SceneProperty_ConstructType4RawStorage(allocate6, self->field_28, self->field_C.scenePropertyBag_0);
            result2->field_34 = self->field_34;
            return result2;
        }
        break;
    }
    case 5: {
        auto* allocate7 = as<SceneProperty>(allocate(56u));
        if (allocate7) {
            auto* result3 = exe::SceneProperty_ConstructType5RawStorage(allocate7, self->enumDeclaration, self->bytes, self->field_8);
            result3->field_34 = self->field_34;
            return result3;
        }
        break;
    }
    case 6: {
        auto* allocate8 = as<ScenePropertyRecord>(allocate(56u));
        if (allocate8) {
            auto* result4 = exe::ScenePropertyRecord_Type6ConstructRawStorage(allocate8, exe::ScenePropertyBag_Clone(self->field_C.scenePropertyBag_0));
            result4->field_34 = self->field_34;
            return result4;
        }
        break;
    }
    case 7: {
        auto* allocate9 = as<SceneProperty>(allocate(56u));
        if (allocate9) {
            auto* result5 = exe::SceneProperty_ConstructType7RawStorage(allocate9, &self->field_C);
            result5->field_34 = self->field_34;
            return result5;
        }
        break;
    }
    case 8: {
        auto* allocate10 = as<SceneProperty>(allocate(56u));
        if (allocate10) {
            auto* result6 = exe::SceneProperty_ConstructType8RawStorage(allocate10, self->field_20, self->field_24, 1);
            result6->field_34 = self->field_34;
            return result6;
        }
        break;
    }
    case 9: {
        auto* allocate11 = as<SceneProperty>(allocate(56u));
        if (allocate11) {
            const s32 value_20 = self->field_20;
            auto* result7 = exe::SceneProperty_ConstructFourByteArrayRawStorage(allocate11, exe::SceneProperty_ArrayElementCount(self), value_20, 1);
            result7->field_34 = self->field_34;
            return result7;
        }
        break;
    }
    case 10: {
        auto* allocate12 = as<SceneProperty>(allocate(56u));
        if (allocate12) {
            const s32 value_202 = self->field_20;
            auto* result8 = exe::SceneProperty_ConstructType10RawStorage(allocate12, exe::SceneProperty_ArrayElementCount(self), value_202, 1);
            result8->field_34 = self->field_34;
            return result8;
        }
        break;
    }
    case 11: {
        auto* allocate13 = as<SceneProperty>(allocate(56u));
        if (allocate13) {
            const s32 value_203 = self->field_20;
            auto* result9 = exe::SceneProperty_ConstructType11RawStorage(allocate13, exe::SceneProperty_ArrayElementCount(self), value_203, 1);
            result9->field_34 = self->field_34;
            return result9;
        }
        break;
    }
    default: {
        return nullptr;
    }
    }
    g_34 = self->field_34;
    return nullptr;
}

// 8F5410
void ScenePropertyBag_DestroyOwnedRecords(ScenePropertyBag* self) {
    self->field_0 = kTable_ScenePropertyBag;
    auto* scenePropertyRecordMap = &self->field_4;
    exe::ScenePropertyRecordMap_ClearOwnedValues(scenePropertyRecordMap);
    scenePropertyRecordMap->field_0 = kTable_ScenePropertyBag_;
    exe::ScenePropertyRecordMap_ClearOwnedValues(scenePropertyRecordMap);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_SceneProperty_Clone), "auto_scene", "SceneProperty_Clone", GAME_MEMBER(SceneProperty_Clone)},
    {EXE_ROW(fn::bag::end), "auto_scene", "ScenePropertyBag_DestroyOwnedRecords", GAME_MEMBER(ScenePropertyBag_DestroyOwnedRecords)},
};
extern "C" const x32::Fn k3a_008F4F60 = GAME_MEMBER(SceneProperty_Clone); extern "C" void k3_008F4F60(x32::Cpu& c) { k3a_008F4F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F5410 = GAME_MEMBER(ScenePropertyBag_DestroyOwnedRecords); extern "C" void k3_008F5410(x32::Cpu& c) { k3a_008F5410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
