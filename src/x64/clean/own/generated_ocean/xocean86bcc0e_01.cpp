// xocean86bcc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean86bcc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xocean86bcc0e {
namespace {
// 86BCC0
EffectWaterTracer* EffectWaterTracer_Construct(EffectWaterTracer* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_8 = 0;
    self->field_C.field_0 = 0;
    part<u8>(self->field_C.field_4, 0) = 0;
    self->field_C.field_8 = 0;
    self->field_18.field_0 = bitsOf(0.0f);
    self->field_0 = kTable_EffectWaterTracer;
    self->field_48.length = 0;
    self->field_48.characters.address = 0;
    self->field_50.length = 0;
    self->field_50.characters.address = 0;
    self->field_64.address = 0;
    self->field_68.address = 0;
    self->field_6C.address = 0;
    self->field_70.address = 0;
    self->field_8C.address = 0;
    return self;
}

// 86BF10
// to polish: 9 places without a name
void EffectWaterTracer_Destruct(EffectWaterTracer* self) {
    self->field_0 = kTable_EffectWaterTracer;
    auto* child_98 = self->field_98.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_98) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_98, 4)}) == 0) callVirtual(child_98, 0);
        self->field_98.address = 0;
    }
    auto* child_9C = self->field_9C.get();
    if (child_9C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_9C, 4)}) == 0) callVirtual(child_9C, 0);
        self->field_9C.address = 0;
    }
    auto* child_A4 = self->field_A4.get();
    if (child_A4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_A4, 4)}) == 0) callVirtual(child_A4, 0);
        self->field_A4.address = 0;
    }
    auto* child_C0 = self->field_C0.get();
    if (child_C0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C0, 4)}) == 0) callVirtual(child_C0, 0);
        self->field_C0.address = 0;
    }
    auto* child_8C = self->field_8C.get();
    if (child_8C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8C, 4)}) == 0) callVirtual(child_8C, 0);
        self->field_8C.address = 0;
    }
    auto* child_70 = self->field_70.get();
    if (child_70) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_70, 4)}) == 0) callVirtual(child_70, 0);
        self->field_70.address = 0;
    }
    auto* child_6C = self->field_6C.get();
    if (child_6C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_6C, 4)}) == 0) callVirtual(child_6C, 0);
        self->field_6C.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_68, 4)}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    auto* child_64 = self->field_64.get();
    if (child_64) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_64, 4)}) == 0) callVirtual(child_64, 0);
        self->field_64.address = 0;
    }
    self->field_50.destroy();
    self->field_48.destroy();
    exe::EffectComponent_Destruct(self);
}

// 86C120
void EffectWaterTracer_DestroyCurves(EffectWaterTracer* self) {
    auto* p = &self->field_3C;
    exe::NativeDwordVector_Resize(p, 0);
    exe::free(*p);
    auto* floatArray = &self->field_30;
    exe::FloatArray_Resize(floatArray, 0);
    exe::free(floatArray->field_0);
    auto* floatArray2 = &self->field_24;
    exe::FloatArray_Resize(floatArray2, 0);
    exe::free(floatArray2->field_0);
    auto* floatArray3 = &self->field_18;
    exe::FloatArray_Resize(floatArray3, 0);
    exe::free(floatArray3->field_0);
    auto* object = &self->field_C;
    if (object->field_8 < 0) exe::NativeQwordVector_Reserve(object, 0);
    while (object->field_4 > 0) --object->field_4;
    object->field_4 = 0;
    exe::free(object->field_0);
    if (self->field_8 < 0) exe::NativeQwordVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// 874FE0
s32 StepJobWave3_Run(Object_14* object) {
    const s32 result = callVirtual<s32>(object, 2, {s32(floatBits(0.05f))});
    return exe::EntityPose_RefreshWorld(object->entityPose_28, result);
}

// 875070
Object_16* function_875070(StepJobWave1* self, u32 arg1) {
    auto* object = as<Object_16>(advance(self, -4));
    auto* p = !object ? nullptr : &object->field_4;
    g_F878D4 = 0;
    *p = kText_A;
    if (arg1 & 1) exe::free_BF65AC(object);
    return object;
}

// 875B90
void StepJobWave2_Run(TickElement* tickElement) {
    exe::TickElement_RunSubNodes(tickElement, s32(floatBits(0.05f)));
}

// 882420
void Landscape_ApplyOceanWaveDamp(Landscape* self) {
    s32* p = pointer<s32>(self->vptr00 + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType}) && exe::GeneratedModel_HasGeometry(self) != 0u) {
        u32 value = 0u;
        String string{};
        String string2{};
        s32 reverseFindAnyByte{};
        s32 strstr{};
        u32 i{};
        String* name{};
        SizedStoragePool* singleton{};
        char* characters{};
        Object_20* element{};
        String* substring{};
        s32 value2{};
        do {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, value);
            for (i = 0u; i < exe::MeshObject_GetCount58(geometry); ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                name = exe::Effect_GetName(element->field_20->effect_7C);
                string.length = 0;
                string.characters.address = 0;
                if (&string == name) {
                    characters = nullptr;
                }
                else {
                    exe::NativeString_Resize(&string, name->length, 1);
                    characters = string.characters.get();
                    if (name->length != 0) std::memcpy(characters, name->characters.get(), u32(string.length));
                }
                reverseFindAnyByte = exe::NativeString_ReverseFindAnyByte(&string, s32(game::exe::var::rdata::rdata_CE7898), 0x7fffffff);
                if (reverseFindAnyByte != -1) {
                    substring = exe::NativeString_Substring(&string, &string2, reverseFindAnyByte + 1, string.length);
                    if (&string != substring) {
                        exe::NativeString_Resize(&string, substring->length, 1);
                        characters = string.characters.get();
                        if (substring->length != 0) std::memcpy(characters, substring->characters.get(), u32(string.length));
                    }
                    string2.destroy();
                }
                if (characters) {
                    strstr = exe::strstr(characters, kText_oceanwavedamp);
                    if (strstr != 0 && strstr - s32(addressOf(characters)) != -1) exe::SceneNode_SetVisibilityFactor(self, 0, 0);
                }
                if (characters) {
                    value2 = string.length + 1;
                    singleton = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
                }
            }
            ++value;
        } while (value < exe::GeneratedModel_HasGeometry(self));
    }
    auto* landscape_34 = self->landscape_34.get();
    while (landscape_34) {
        exe::Landscape_ApplyOceanWaveDamp(landscape_34);
        landscape_34 = landscape_34->landscape_3C.get();
    }
}

// 922A90
bool ClassIdIsLandFamily(BSP* self) {
    const s32 value_C4 = self->field_C4;
    if (value_C4 != 25 && value_C4 != 26 && value_C4 != 27 && value_C4 != 54 && value_C4 != 69 && value_C4 != 70 && value_C4 != 28) {
        return false;
    }
    return true;
}

// 925540
void WeakOwner_Destroy(WeakOwner* self) {
    self->field_0 = kTable_WeakOwner;
    auto* mutex = exe::WeakOwner_GetMutex(self);
    auto* child_4 = mutex->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* child_8 = self->field_8.get();
    child_8->field_8 = 0;
    letGo(child_8);
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    exe::RefCounted_DestroyBase(self);
}

// AF3E10
void ParticleResource_SetUnderWater(ParticleResource* self, s32 value) {
    self->field_70 = u8(value);
}

// B0D0F0
s32 function_B0D0F0(Object_29* self) {
    return exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_40);
}

// B0D1C0
s32 function_B0D1C0(Object_30* self) {
    return self->field_1CC;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effectWaterTracer::construct), "auto_ocean", "EffectWaterTracer_Construct", GAME_MEMBER(EffectWaterTracer_Construct)},
    {EXE_ROW(fn::ocean::EffectWaterTracer_Destruct), "auto_ocean", "EffectWaterTracer_Destruct", GAME_MEMBER(EffectWaterTracer_Destruct)},
    {EXE_ROW(fn::ocean::BSP_EffectWaterTracer_DestroyCurves), "auto_ocean", "EffectWaterTracer_DestroyCurves", GAME_MEMBER(EffectWaterTracer_DestroyCurves)},
    {EXE_ROW(fn::ocean::StepJobWave3_Run), "auto_ocean", "StepJobWave3_Run", GAME_STDCALL(StepJobWave3_Run)},
    {EXE_ROW(fn::ocean::function_875070), "auto_ocean", "function_875070", GAME_MEMBER(function_875070)},
    {EXE_ROW(fn::ocean::StepJobWave2_Run), "auto_ocean", "StepJobWave2_Run", GAME_STDCALL(StepJobWave2_Run)},
    {EXE_ROW(fn::ocean::BSP_Landscape_ApplyOceanWaveDamp), "auto_ocean", "Landscape_ApplyOceanWaveDamp", GAME_MEMBER(Landscape_ApplyOceanWaveDamp)},
    {EXE_ROW(fn::ocean::ClassIdIsLandFamily), "auto_ocean", "ClassIdIsLandFamily", GAME_MEMBER(ClassIdIsLandFamily)},
    {EXE_ROW(fn::render::endLinked), "auto_ocean", "WeakOwner_Destroy", GAME_MEMBER(WeakOwner_Destroy)},
    {EXE_ROW(fn::files::ParticleResource_SetUnderWater_00AF3E10), "auto_ocean", "ParticleResource_SetUnderWater", GAME_MEMBER(ParticleResource_SetUnderWater)},
    {EXE_ROW(fn::ocean::fn_B0D0F0), "auto_ocean", "function_B0D0F0", GAME_MEMBER(function_B0D0F0)},
    {EXE_ROW(fn::ocean::fn_B0D1C0), "auto_ocean", "function_B0D1C0", GAME_MEMBER(function_B0D1C0)},
};
extern "C" const x32::Fn k3a_00882420 = GAME_MEMBER(Landscape_ApplyOceanWaveDamp); extern "C" void k3_00882420(x32::Cpu& c) { k3a_00882420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00925540 = GAME_MEMBER(WeakOwner_Destroy); extern "C" void k3_00925540(x32::Cpu& c) { k3a_00925540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D0F0 = GAME_MEMBER(function_B0D0F0); extern "C" void k3_00B0D0F0(x32::Cpu& c) { k3a_00B0D0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF3E10 = GAME_MEMBER(ParticleResource_SetUnderWater); extern "C" void k3_00AF3E10(x32::Cpu& c) { k3a_00AF3E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D1C0 = GAME_MEMBER(function_B0D1C0); extern "C" void k3_00B0D1C0(x32::Cpu& c) { k3a_00B0D1C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
