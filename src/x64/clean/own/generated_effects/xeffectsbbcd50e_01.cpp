// xeffectsbbcd50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbcd50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbbcd50e {
namespace {
// BBCD50
void CloudManager_SetColour60(CloudManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->field_60 = arg1;
    self->field_64 = arg2;
    self->field_68 = arg3;
    self->field_6C = arg4;
}

// BBCD70
Object_3* CloudManager_GetColour70(CloudManager* self, Object_3* object) {
    object->field_0 = self->field_70;
    object->field_4 = self->field_74;
    const s32 value_7C = self->field_7C;
    object->field_8 = self->field_78;
    object->field_C = value_7C;
    return object;
}

// BBCD90
void CloudManager_SetColour70(CloudManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->field_70 = arg1;
    self->field_74 = arg2;
    self->field_78 = arg3;
    self->field_7C = arg4;
}

// BBCDB0
Object_4* CloudManager_GetColour80(CloudManager* self, Object_4* object) {
    object->field_0 = self->field_80;
    object->field_4 = self->field_84;
    const s32 value_8C = self->field_8C;
    object->field_8 = self->field_88;
    object->field_C = value_8C;
    return object;
}

// BBCDE0
void CloudManager_SetColour80(CloudManager* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    self->field_80 = arg1;
    self->field_84 = arg2;
    self->field_88 = arg3;
    self->field_8C = arg4;
}

// BBCE30
void CloudManager_Set94(CloudManager* self, s32 light) {
    self->field_94 = light;
}

// BBCE40
s32 TaggedLeaf_ReadDword0094(TaggedLeaf* self) {
    return self->field_94;
}

// BBCE60
void CloudManager_SetWindEnabled(CloudManager* self, s32 enabled) {
    self->field_99 = u8(enabled);
}

// BBCE70
u8 TaggedLeaf_ReadByte0099(TaggedLeaf* self) {
    return self->field_99;
}

// BBCFE0
// to polish: 2 places without a name
void CloudManager_SetEnabled(CloudManager* self, s32 enabled) {
    const s32 value = u8(enabled);
    self->field_98 = u8(value);
    exe::SceneNode_SetVisibilityFactor(self->sceneNode_30, float(u8(value) == 1), 0);
    auto* child_9C = self->field_9C.get();
    if (child_9C < advance(child_9C, s32(self->field_A0) * 4)) {
        const float x = float(u8(value));
        do {
            exe::SceneNode_SetVisibilityFactor(child_9C->items_0[0], x, 0);
            child_9C = advance(child_9C, 4);
        } while (child_9C < advance(self->field_9C.get(), s32(self->field_A0) * 4));
    }
}

// BBD470
// to polish: 2 places without a name
void CloudManager_RegisterNode(CloudManager* self, s32 node) {
    const u32 value_A4 = self->field_A4;
    if (self->field_A0 == value_A4) {
        const u32 value = value_A4 * 2 + 2;
        self->field_A4 = value;
        auto* new_ = exe::operator_new(value * 4);
        auto* object = new_;
        for (u32 i = 0u; i < self->field_A0; ++i) {
            if (object) object->items_0[i] = self->field_9C->items_0[i];
        }
        auto* child_9C = self->field_9C.get();
        if (child_9C) exe::free(child_9C);
        self->field_9C.address = addressOf(new_);
    }
    auto* p = as<s32>(advance(self->field_9C.get(), s32(self->field_A0) * 4));
    if (p) *p = node;
    ++self->field_A0;
}

// BBD6C0
s32 CloudManager_CreateCloudClass(CloudManager* self, s32 arg1, s32 arg2, float x3) {
    auto* allocate2 = as<CloudClass>(allocate(144u));
    s32 construct{};
    if (!allocate2) {
        construct = 0;
    }
    else {
        construct = exe::CloudClass_Construct(allocate2, exe::Atmosphere_GetSource(self->atmosphere_8), self, arg1, arg2, x3);
    }
    const s32 value_14 = self->field_14;
    auto* cloudClassVector = &self->field_C;
    if (cloudClassVector->field_4 == value_14) {
        s32 value = value_14 * 2;
        if (value <= 1) value = 1;
        exe::CloudClassVector_Reserve(cloudClassVector, value);
    }
    s32* p = pointer<s32>(cloudClassVector->field_0 + cloudClassVector->field_4 * 4);
    if (p) *p = construct;
    ++cloudClassVector->field_4;
    return construct;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::CloudManager_SetColour60), "auto_effects", "CloudManager_SetColour60", GAME_MEMBER(CloudManager_SetColour60)},
    {EXE_ROW(fn::effects::CloudManager_GetColour70), "auto_effects", "CloudManager_GetColour70", GAME_MEMBER(CloudManager_GetColour70)},
    {EXE_ROW(fn::effects::CloudManager_SetColour70), "auto_effects", "CloudManager_SetColour70", GAME_MEMBER(CloudManager_SetColour70)},
    {EXE_ROW(fn::effects::CloudManager_GetColour80), "auto_effects", "CloudManager_GetColour80", GAME_MEMBER(CloudManager_GetColour80)},
    {EXE_ROW(fn::effects::CloudManager_SetColour80), "auto_effects", "CloudManager_SetColour80", GAME_MEMBER(CloudManager_SetColour80)},
    {EXE_ROW(fn::effects::CloudManager_Set94), "auto_effects", "CloudManager_Set94", GAME_MEMBER(CloudManager_Set94)},
    {EXE_ROW(fn::effects::TaggedLeaf_ReadDword0094), "auto_effects", "TaggedLeaf_ReadDword0094", GAME_MEMBER(TaggedLeaf_ReadDword0094)},
    {EXE_ROW(fn::ocean::BSP_CloudManager_SetWindEnabled), "auto_effects", "CloudManager_SetWindEnabled", GAME_MEMBER(CloudManager_SetWindEnabled)},
    {EXE_ROW(fn::effects::TaggedLeaf_ReadByte0099), "auto_effects", "TaggedLeaf_ReadByte0099", GAME_MEMBER(TaggedLeaf_ReadByte0099)},
    {EXE_ROW(fn::ocean::BSP_CloudManager_SetEnabled), "auto_effects", "CloudManager_SetEnabled", GAME_MEMBER(CloudManager_SetEnabled)},
    {EXE_ROW(fn::ocean::BSP_CloudManager_RegisterNode), "auto_effects", "CloudManager_RegisterNode", GAME_MEMBER(CloudManager_RegisterNode)},
    {EXE_ROW(fn::ocean::BSP_CloudManager_CreateCloudClass), "auto_effects", "CloudManager_CreateCloudClass", GAME_MEMBER(CloudManager_CreateCloudClass)},
};
extern "C" const x32::Fn k3a_00BBCFE0 = GAME_MEMBER(CloudManager_SetEnabled); extern "C" void k3_00BBCFE0(x32::Cpu& c) { k3a_00BBCFE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBD470 = GAME_MEMBER(CloudManager_RegisterNode); extern "C" void k3_00BBD470(x32::Cpu& c) { k3a_00BBD470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBD6C0 = GAME_MEMBER(CloudManager_CreateCloudClass); extern "C" void k3_00BBD6C0(x32::Cpu& c) { k3a_00BBD6C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBCE60 = GAME_MEMBER(CloudManager_SetWindEnabled); extern "C" void k3_00BBCE60(x32::Cpu& c) { k3a_00BBCE60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
