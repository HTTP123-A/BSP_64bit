// xsceneaedc80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneaedc80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneaedc80e {
namespace {
// AEDC80
TerrainBlock* function_AEDC80(TerrainBlock* self, u32 arg1) {
    self->field_0 = kTable_TerrainBlock;
    const s32 value_28 = self->field_28;
    if (value_28 != 0) {
        exe::free(value_28);
        self->field_28 = 0;
    }
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_0 = kTable_TerrainBlock_;
    exe::RefCounted_DestroyBase(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// AF0950
void FoliageGroupManager_RegisterWeakModel(FoliageGroupManager* self, s32 arg1) {
    const s32 lockedBuffer = self->lockedBuffer;
    auto* particleManagerPointers = &self->currentCamera;
    if (self->currentCamera.field_4 == lockedBuffer) {
        s32 value = lockedBuffer * 2;
        if (value <= 1) value = 1;
        exe::ParticleManagerPointers_Reserve(particleManagerPointers, value);
    }
    s32* p = pointer<s32>(particleManagerPointers->field_0 + particleManagerPointers->field_4 * 4);
    if (p) *p = arg1;
    ++particleManagerPointers->field_4;
}

// AF0AE0
void FoliageGroupManager_UnregisterWeakModel(FoliageGroupManager* self, s32 arg1) {
    s32 local{};
    local = arg1;
    exe::ParticleManagerPointers_RemoveSwapLast(&self->currentCamera, &local);
}

// AF0B10
FoliageGroupManager* FoliageGroupManager_Ctor(FoliageGroupManager* self) {
    exe::FoliageGroupManager_BaseCtor(self);
    self->frameCounter = kTable_FoliageGroupManager;
    self->currentCamera.field_0 = 0;
    self->currentCamera.field_4 = 0;
    self->lockedBuffer = 0;
    self->shaderTime.field_0 = 0;
    self->shaderTime.field_4 = 0;
    self->field_18 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 1.0f;
    self->field_30.address = addressOf(exe::CriticalSection_Create());
    return self;
}

// AF0B90
void FoliageGroupManager_Destroy(FoliageGroupManager* self) {
    self->frameCounter = kTable_FoliageGroupManager;
    auto* child_30 = self->field_30.get();
    if (child_30) {
        if (child_30->field_18 > 0) {
            const s32 global_CE2210 = g_CE2210;
            do {
                --child_30->field_18;
                call(u32(global_CE2210), 0, {child_30});
            } while (child_30->field_18 > 0);
        }
        call(imported(kImport_DeleteCriticalSection), 0, {child_30});
        exe::free_BF65AC(child_30);
    }
    auto* particleManagerPointers = &self->shaderTime;
    exe::ParticleManagerPointers_Resize(particleManagerPointers, 0);
    exe::free(particleManagerPointers->field_0);
    auto* particleManagerPointers2 = &self->currentCamera;
    exe::ParticleManagerPointers_Resize(particleManagerPointers2, 0);
    exe::free(particleManagerPointers2->field_0);
    exe::FoliageGroupManager_BaseDestroy(self);
}

// B01E20
s32 SmartAreaEmitter_ProduceChildTransform(SmartAreaEmissionDefinition* self, Object_6* object, s32 arg2, s32 arg3, Matrix* matrix) {
    callVirtual(self, 3 /* EmitVectors */, {object, arg2, arg3});
    if (object->field_A0->field_70 != 0) return exe::Matrix_Copy4x4X87(matrix, &object->field_60);
    auto* node_A4 = object->node_A4.get();
    if (node_A4->field_1B0 != 0) return exe::Matrix_Copy4x4X87(matrix, exe::Node_GetLocalMatrix(node_A4));
    if (!(node_A4->flags & 2)) exe::Transform_RefreshWorldMatrix(node_A4);
    return exe::Matrix_Copy4x4X87(matrix, &node_A4->world);
}

// B1A3C0
void NativeResourceRecordVector_Append(Object_10* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 64) value = 64;
        exe::NativeResourceRecordVector_Reserve(self, value);
    }
    StringAliasRecord* stringAliasRecord = pointer<StringAliasRecord>(self->field_4 * 44 + self->field_0);
    if (stringAliasRecord) exe::StringAliasRecord_CopyConstruct(stringAliasRecord, arg1);
    ++self->field_4;
}

// B1AD10
ResourceRegistry* ResourceRegistry_AllocateNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    auto* allocate2 = as<ResourceRegistry>(allocate(28u));
    if (allocate2) exe::ResourceRegistry_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// B1B400
s32 function_B1B400(s32 value, String* string, s32 arg2) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    String* resize{};
    char* characters{};
    if (&string2 == string) {
        resize = &string2;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string2, string->length, 1);
        characters = string2.characters.get();
        if (string->length != 0) resize = as<String>(std::memcpy(characters, string->characters.get(), u32(string2.length)));
    }
    exe::String_LowercaseAscii(&string2, resize);
    const s32 cache = exe::load_native_sampler_cache(value + 4, &string2, arg2, 1, 1);
    if (characters) {
        const s32 value2 = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    return cache;
}

// B1B810
s32 SamplerLoader_CreateFactoryResource(ParticleClock* self, s32 arg1, u32) {
    return exe::ResourceRegistry_CreateResource(exe::ResourceRegistry_GetSingleton(self), arg1);
}

// B1B830
void WorldParameterTable_SetString(WorldParameterTable* self, s32 arg1, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetStringField(exe::LuaStateOwner_GetGlobals(&self->field_4, &luaObject), arg1, arg2));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_AEDC80), "auto_scene", "function_AEDC80", GAME_MEMBER(function_AEDC80)},
    {EXE_ROW(fn::models::BSP_FoliageGroupManager_RegisterWeakModel), "auto_scene", "FoliageGroupManager_RegisterWeakModel", GAME_MEMBER(FoliageGroupManager_RegisterWeakModel)},
    {EXE_ROW(fn::effects::forgetModel), "auto_scene", "FoliageGroupManager_UnregisterWeakModel", GAME_MEMBER(FoliageGroupManager_UnregisterWeakModel)},
    {EXE_ROW(fn::ocean::BSP_FoliageGroupManager_Ctor), "auto_scene", "FoliageGroupManager_Ctor", GAME_MEMBER(FoliageGroupManager_Ctor)},
    {EXE_ROW(fn::scene::FoliageGroupManager_Destroy), "auto_scene", "FoliageGroupManager_Destroy", GAME_MEMBER(FoliageGroupManager_Destroy)},
    {EXE_ROW(fn::scene::SmartAreaEmitter_ProduceChildTransform), "auto_scene", "SmartAreaEmitter_ProduceChildTransform", GAME_MEMBER(SmartAreaEmitter_ProduceChildTransform)},
    {EXE_ROW(fn::scene::NativeResourceRecordVector_Append), "auto_scene", "NativeResourceRecordVector_Append", GAME_MEMBER(NativeResourceRecordVector_Append)},
    {EXE_ROW(fn::scene::ResourceRegistry_AllocateNode), "auto_scene", "ResourceRegistry_AllocateNode", GAME_STDCALL(ResourceRegistry_AllocateNode)},
    {EXE_ROW(fn::scene::function_B1B400), "auto_scene", "function_B1B400", GAME_MEMBER(function_B1B400)},
    {EXE_ROW(fn::scene::SamplerLoader_CreateFactoryResource), "auto_scene", "SamplerLoader_CreateFactoryResource", GAME_MEMBER(SamplerLoader_CreateFactoryResource)},
    {EXE_ROW(fn::other::BSP_WorldParameterTable_SetString), "auto_scene", "WorldParameterTable_SetString", GAME_MEMBER(WorldParameterTable_SetString)},
};
extern "C" const x32::Fn k3a_00AF0950 = GAME_MEMBER(FoliageGroupManager_RegisterWeakModel); extern "C" void k3_00AF0950(x32::Cpu& c) { k3a_00AF0950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF0B10 = GAME_MEMBER(FoliageGroupManager_Ctor); extern "C" void k3_00AF0B10(x32::Cpu& c) { k3a_00AF0B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1B830 = GAME_MEMBER(WorldParameterTable_SetString); extern "C" void k3_00B1B830(x32::Cpu& c) { k3a_00B1B830(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
