// xeffectsb542d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsb542d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsb542d0e {
namespace {
// B542D0
// to polish: 7 places without a name
void ParticleBlendPass_Initialize(ParticleBlendPass* self, u32, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    auto* allocate2 = as<PostEffect20h>(allocate(32u));
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    string.length = addressOf(allocate2);
    RenderChild* construct{};
    u32 value{};
    if (!allocate2) {
        value = 0u;
        construct = nullptr;
    }
    else {
        exe::NativeString_Assign(advance(&string, 8), kText_blendparticles_mshd);
        construct = exe::PostEffect20h_Construct(allocate2, advance(&string, 8), 3, 0);
        value = 1u;
    }
    self->renderChild_8.address = addressOf(construct);
    if (value & 1) advance(&string, 8)->destroy();
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 0, arg2);
    exe::Material_SetTextureSlot(exe::RenderChild_GetMaterial14(self->renderChild_8), 1, arg3);
    float x = float(arg4);
    if (arg4 < 0) x += 4.2949673e+09f;
    at<float>(&string, 8) = 0.5f / x;
    float x2 = float(arg5);
    if (arg5 < 0) x2 += 4.2949673e+09f;
    auto* object = &self->field_10;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    string.length = 0;
    string.characters.address = 0;
    at<float>(&string, 12) = 0.5f / x2;
    object->field_0 = at<float>(&string, 8);
    object->field_4 = at<float>(&string, 12);
    exe::NativeString_Resize(&string, 14, 1);
    auto* characters = string.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_cSampleOffsets), u32(string.length + 1));
    exe::Material_RegisterFloat4ArrayParameter(exe::RenderChild_GetMaterial14(self->renderChild_8), &string, object, 1);
    string.destroy();
    auto* allocate3 = as<RenderTextureSurfaceOwner>(allocate(24u));
    RenderTextureSurfaceOwner* result{};
    if (!allocate3) {
        result = nullptr;
    }
    else {
        result = exe::RenderTextureSurfaceOwner_Construct_D61EB8(allocate3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    self->renderTextureSurfaceOwner_C.address = addressOf(result);
    const s32 primarySurface = exe::RenderTextureSurfaceOwner_GetPrimarySurface(result);
    exe::PostEffect_SetColor0Surface(self->renderChild_8, primarySurface);
}

// B84C40
void SystemFogOwner_SetColor08(SystemFogOwner* self, Object_9* rgba) {
    self->field_8 = rgba->field_0;
    self->field_C = rgba->field_4;
    self->field_10 = rgba->field_8;
    self->field_14 = rgba->field_C;
}

// B84CA0
float FogOwner_LoadScalar68_X87(FogOwner* self) {
    return self->field_68;
}

// B84CB0
float FogOwner_LoadScalar6C_X87(FogOwner* self) {
    return self->field_6C;
}

// B84CC0
float FogOwner_LoadScalar70_X87(FogOwner* self) {
    return self->field_70;
}

// B84CD0
float FogOwner_LoadScalar74_X87(FogOwner* self) {
    return self->field_74;
}

// B84CE0
float FogOwner_LoadScalar78_X87(FogOwner* self) {
    return self->field_78;
}

// B84CF0
float FogOwner_LoadScalar7C_X87(FogOwner* self) {
    return self->field_7C;
}

// B84D00
void SystemFogOwner_SetScalar68(SystemFogOwner* self, float value) {
    self->field_68 = value;
}

// B84D10
void SystemFogOwner_SetScalar6C(SystemFogOwner* self, float value) {
    self->field_6C = value;
}

// B84D20
void SystemFogOwner_SetScalar70(SystemFogOwner* self, float value) {
    self->field_70 = value;
}

// B84D30
void SystemFogOwner_SetScalar74(SystemFogOwner* self, float value) {
    self->field_74 = value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_ParticleBlendPass_Initialize), "auto_effects", "ParticleBlendPass_Initialize", GAME_MEMBER(ParticleBlendPass_Initialize)},
    {EXE_ROW(fn::ocean::fogColour), "auto_effects", "SystemFogOwner_SetColor08", GAME_MEMBER(SystemFogOwner_SetColor08)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar68_X87), "auto_effects", "FogOwner_LoadScalar68_X87", GAME_MEMBER(FogOwner_LoadScalar68_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar6C_X87), "auto_effects", "FogOwner_LoadScalar6C_X87", GAME_MEMBER(FogOwner_LoadScalar6C_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar70_X87), "auto_effects", "FogOwner_LoadScalar70_X87", GAME_MEMBER(FogOwner_LoadScalar70_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar74_X87), "auto_effects", "FogOwner_LoadScalar74_X87", GAME_MEMBER(FogOwner_LoadScalar74_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar78_X87), "auto_effects", "FogOwner_LoadScalar78_X87", GAME_MEMBER(FogOwner_LoadScalar78_X87)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar7C_X87), "auto_effects", "FogOwner_LoadScalar7C_X87", GAME_MEMBER(FogOwner_LoadScalar7C_X87)},
    {EXE_ROW(fn::ocean::fog68), "auto_effects", "SystemFogOwner_SetScalar68", GAME_MEMBER(SystemFogOwner_SetScalar68)},
    {EXE_ROW(fn::ocean::fog6C), "auto_effects", "SystemFogOwner_SetScalar6C", GAME_MEMBER(SystemFogOwner_SetScalar6C)},
    {EXE_ROW(fn::ocean::fog70), "auto_effects", "SystemFogOwner_SetScalar70", GAME_MEMBER(SystemFogOwner_SetScalar70)},
    {EXE_ROW(fn::ocean::fog74), "auto_effects", "SystemFogOwner_SetScalar74", GAME_MEMBER(SystemFogOwner_SetScalar74)},
};
extern "C" const x32::Fn k3a_00B84C40 = GAME_MEMBER(SystemFogOwner_SetColor08); extern "C" void k3_00B84C40(x32::Cpu& c) { k3a_00B84C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CF0 = GAME_MEMBER(FogOwner_LoadScalar7C_X87); extern "C" void k3_00B84CF0(x32::Cpu& c) { k3a_00B84CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CA0 = GAME_MEMBER(FogOwner_LoadScalar68_X87); extern "C" void k3_00B84CA0(x32::Cpu& c) { k3a_00B84CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CB0 = GAME_MEMBER(FogOwner_LoadScalar6C_X87); extern "C" void k3_00B84CB0(x32::Cpu& c) { k3a_00B84CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CC0 = GAME_MEMBER(FogOwner_LoadScalar70_X87); extern "C" void k3_00B84CC0(x32::Cpu& c) { k3a_00B84CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CD0 = GAME_MEMBER(FogOwner_LoadScalar74_X87); extern "C" void k3_00B84CD0(x32::Cpu& c) { k3a_00B84CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84CE0 = GAME_MEMBER(FogOwner_LoadScalar78_X87); extern "C" void k3_00B84CE0(x32::Cpu& c) { k3a_00B84CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D00 = GAME_MEMBER(SystemFogOwner_SetScalar68); extern "C" void k3_00B84D00(x32::Cpu& c) { k3a_00B84D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D10 = GAME_MEMBER(SystemFogOwner_SetScalar6C); extern "C" void k3_00B84D10(x32::Cpu& c) { k3a_00B84D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D20 = GAME_MEMBER(SystemFogOwner_SetScalar70); extern "C" void k3_00B84D20(x32::Cpu& c) { k3a_00B84D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84D30 = GAME_MEMBER(SystemFogOwner_SetScalar74); extern "C" void k3_00B84D30(x32::Cpu& c) { k3a_00B84D30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
