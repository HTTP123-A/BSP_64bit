// xeffectsbbd770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsbbd770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsbbd770e {
namespace {
// BBD770
s32 CloudManager_CreateInstance(CloudManager* self, s32 arg1) {
    const s32 result = callVirtual<s32>(g_10909B0.get(), 1, {self->node_30, arg1});
    if (result == 0) return result;
    const s32 value_20 = self->field_20;
    auto* cloudInstanceVector = &self->field_18;
    if (cloudInstanceVector->field_4 == value_20) {
        s32 value = value_20 * 2;
        if (value <= 1) value = 1;
        exe::CloudInstanceVector_Reserve(cloudInstanceVector, value);
    }
    s32* p = pointer<s32>(cloudInstanceVector->field_0 + cloudInstanceVector->field_4 * 4);
    if (p) *p = result;
    ++cloudInstanceVector->field_4;
    return result;
}

// BBD910
void CloudManager_ReleaseInstance(CloudManager* self, Node* node) {
    Ref<Node> local{};
    local.address = addressOf(node);
    exe::Node_UnlinkAndRelease(local);
    exe::PointerVector_RemoveSwapLast(&self->field_18, &local);
}

// BBD950
void CloudManager_DestructBody(CloudManager* self) {
    self->refcount04 = kTable_CloudManager;
    for (s32 i = 0; i < self->field_10; ++i) {
        auto* child_0 = self->field_C.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            letGo(child_02);
            *p = 0;
        }
    }
    const s32 value_9C = self->field_9C;
    if (value_9C != 0) exe::free(value_9C);
    auto* p2 = &self->field_24;
    exe::TMPL_PointerArray_Resize(p2, 0);
    exe::free(*p2);
    auto* cloudInstanceVector = &self->field_18;
    exe::CloudInstanceVector_Resize(cloudInstanceVector, 0);
    exe::free(cloudInstanceVector->field_0);
    auto* cloudClassVector = &self->field_C;
    exe::CloudClassVector_Resize(cloudClassVector, 0);
    exe::free(cloudClassVector->field_0);
    exe::RefCounted_DestroyBase(self);
}

// BBDA50
// to polish: 12 places without a name
CloudManager* CloudManager_Construct(CloudManager* self, Atmosphere* atmosphere) {
    self->refcount04 = kTable_LogicalTextureBase;
    self->owner08 = 1;
    self->refcount04 = kTable_CloudManager;
    self->atmosphere_8.address = addressOf(atmosphere);
    self->field_C.field_0.address = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18.field_0 = 0;
    self->field_18.field_4 = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_9C = 0;
    self->field_A0 = 0;
    self->field_A4 = 0;
    self->field_94 = 0;
    self->field_98 = 1;
    self->field_99 = 1;
    auto* allocateStaticRawSlot = exe::GroupPool_AllocateStaticRawSlot();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    Node* construct{};
    u32 value{};
    if (!allocateStaticRawSlot) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(&string, kText_cloud_group);
        construct = exe::Group_Construct(allocateStaticRawSlot, &string);
        value = 1u;
    }
    self->node_30.address = addressOf(construct);
    if (value & 1) string.destroy();
    const s32 source = exe::Atmosphere_GetSource(atmosphere);
    exe::Node_PropagateRootRegistration(self->node_30, source, source);
    string.length = bitsOf(0.2f);
    self->field_70 = string.length;
    string.length = bitsOf(0.8f);
    string.characters.address = bitsOf(0.2f);
    self->field_74 = string.characters.address;
    self->field_80 = string.length;
    string.characters.address = bitsOf(0.8f);
    at<float>(&string, 8) = 0.2f;
    self->field_78 = at<s32>(&string, 8);
    self->field_84 = string.characters.address;
    at<float>(&string, 8) = 0.8f;
    string.length = bitsOf(0.02745098f);
    self->field_60 = string.length;
    at<float>(&string, 12) = 0.0f;
    self->field_7C = at<s32>(&string, 12);
    self->field_88 = at<s32>(&string, 8);
    string.characters.address = bitsOf(0.16470589f);
    self->field_64 = string.characters.address;
    at<float>(&string, 12) = 0.0f;
    self->field_8C = at<s32>(&string, 12);
    at<float>(&string, 8) = 0.38431373f;
    self->field_68 = at<s32>(&string, 8);
    at<float>(&string, 12) = 0.0f;
    self->field_6C = at<s32>(&string, 12);
    self->field_38 = -99999.0f;
    self->field_3C = -99999.0f;
    self->field_40 = -99999.0f;
    self->field_34 = 2e+03f;
    self->field_50 = 0.0f;
    self->field_54 = 1.0f;
    self->field_58 = 0.0f;
    self->field_44 = 1.0f;
    self->field_48 = 0.0f;
    self->field_4C = 0.0f;
    return self;
}

// BBDD30
float Atmosphere_GetTimeOfDay(Atmosphere* self) {
    return self->windDirection2c;
}

// BBDD60
void* Atmosphere_GetWindDirection(Atmosphere* self) {
    return &self->windSpeed38;
}

// BBDDD0
void Atmosphere_UpdateClouds(Atmosphere* self, s32 arg1, float x2) {
    auto* cloudManager_3C = self->cloudManager_3C.get();
    if (cloudManager_3C) exe::CloudManager_UpdateFrameAndInstances(cloudManager_3C, arg1, x2);
}

// BBDF20
void FogReceiver_SetSystemFogOwner(FogReceiver* self, Object_10* newOwner) {
    auto* child_10 = self->field_10.get();
    if (child_10 != newOwner) {
        self->field_10.address = addressOf(newOwner);
        hold(newOwner);
        if (child_10 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_10->field_4}) == 0) callVirtual(child_10, 0);
    }
}

// BBE2C0
s32 CloudInstance_GetRuntimeTypeNameAddress() {
    return g_1090920.field_0;
}

// BBE2D0
void function_BBE2D0(CloudInstance* self) {
    self->cloudClass184 = kTable_CloudInstance;
    exe::Model_Destroy(self);
}

// BBE2E0
bool CloudInstance_AcceptsRuntimeTypeToken(s32 arg1) {
    auto* object = pointer<Object_11>(game::exe::var::data::data_1090910);
    for (;;) {
        if (object->field_0 == arg1) return true;
        object = advance(object, 4);
        if (object == pointer<Object_11>(game::exe::var::data::data_1090920)) return false;
    }
}

// BBE470
void CloudInstance_SetScale(CloudInstance* self, float v) {
    self->field_1C8 = v;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_CloudManager_CreateInstance), "auto_effects", "CloudManager_CreateInstance", GAME_MEMBER(CloudManager_CreateInstance)},
    {EXE_ROW(fn::ocean::BSP_CloudManager_ReleaseInstance), "auto_effects", "CloudManager_ReleaseInstance", GAME_MEMBER(CloudManager_ReleaseInstance)},
    {EXE_ROW(fn::effects::CloudManager_DestructBody), "auto_effects", "CloudManager_DestructBody", GAME_MEMBER(CloudManager_DestructBody)},
    {EXE_ROW(fn::effects::CloudManager_Construct), "auto_effects", "CloudManager_Construct", GAME_MEMBER(CloudManager_Construct)},
    {EXE_ROW(fn::other::BSP_Atmosphere_GetTimeOfDay), "auto_effects", "Atmosphere_GetTimeOfDay", GAME_MEMBER(Atmosphere_GetTimeOfDay)},
    {EXE_ROW(fn::effects::Atmosphere_GetWindDirection), "auto_effects", "Atmosphere_GetWindDirection", GAME_MEMBER(Atmosphere_GetWindDirection)},
    {EXE_ROW(fn::effects::Atmosphere_UpdateClouds), "auto_effects", "Atmosphere_UpdateClouds", GAME_MEMBER(Atmosphere_UpdateClouds)},
    {EXE_ROW(fn::effects::FogReceiver_SetSystemFogOwner), "auto_effects", "FogReceiver_SetSystemFogOwner", GAME_MEMBER(FogReceiver_SetSystemFogOwner)},
    {EXE_ROW(fn::effects::CloudInstance_GetRuntimeTypeNameAddress), "auto_effects", "CloudInstance_GetRuntimeTypeNameAddress", GAME_STDCALL(CloudInstance_GetRuntimeTypeNameAddress)},
    {EXE_ROW(fn::effects::fn_BBE2D0), "auto_effects", "function_BBE2D0", GAME_MEMBER(function_BBE2D0)},
    {EXE_ROW(fn::effects::CloudInstance_AcceptsRuntimeTypeToken), "auto_effects", "CloudInstance_AcceptsRuntimeTypeToken", GAME_STDCALL(CloudInstance_AcceptsRuntimeTypeToken)},
    {EXE_ROW(fn::ocean::BSP_CloudInstance_SetScale), "auto_effects", "CloudInstance_SetScale", GAME_MEMBER(CloudInstance_SetScale)},
};
extern "C" const x32::Fn k3a_00BBD770 = GAME_MEMBER(CloudManager_CreateInstance); extern "C" void k3_00BBD770(x32::Cpu& c) { k3a_00BBD770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE2D0 = GAME_MEMBER(function_BBE2D0); extern "C" void k3_00BBE2D0(x32::Cpu& c) { k3a_00BBE2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBDD30 = GAME_MEMBER(Atmosphere_GetTimeOfDay); extern "C" void k3_00BBDD30(x32::Cpu& c) { k3a_00BBDD30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBE470 = GAME_MEMBER(CloudInstance_SetScale); extern "C" void k3_00BBE470(x32::Cpu& c) { k3a_00BBE470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
