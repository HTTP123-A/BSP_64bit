// xrenderadac90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderadac90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderadac90e {
namespace {
// ADAC90
s32 TerrainRenderObject_LoadFoliageDefault(TerrainRenderObject* self, s32 extra, u32) {
    auto* terrainRenderObject = g_F8C210.get();
    self->terrainRenderObject_5C.address = addressOf(terrainRenderObject);
    exe::TerrainRenderObject_SetField3C_Provisional(terrainRenderObject, self->field_C);
    exe::FoliageSystem_LoadLandscapeFoliage(self->terrainRenderObject_5C, extra, self);
    return 0;
}

// ADF6B0
TerrainRenderBlock* TerrainRenderBlock_Construct(TerrainRenderBlock* self, s32 a, s32 b, s32 c) {
    self->field_8 = a;
    self->field_C = b;
    self->field_10 = c;
    auto* object = &self->field_28;
    auto* object2 = &self->field_38;
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_TerrainRenderBlock;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    for (; object != object2; object = advance(object, 4)) object->field_0 = 0;
    return self;
}

// AE0710
void TerrainRenderObject_SetFlag40(TerrainRenderObject* self, s32 arg1) {
    self->field_40 = u8(arg1);
    auto* meshObject_2C = self->meshObject_2C.get();
    if (meshObject_2C) exe::MeshObject_ClearDrawSectionOwners(meshObject_2C);
}

// AE2C80
void TerrainRenderObject_SetFlag38(TerrainRenderObject* self, s32 arg1) {
    self->field_38 = u8(arg1);
    exe::MeshObject_ClearDrawSectionOwners(self->meshObject_28);
}

// B0CC10
void RenderFrameCounters_ClearBank(RenderFrameCounters* self) {
    self->field_0 = 0;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_4C = 0;
    self->field_44 = 0;
    self->field_48 = 0;
    self->field_50 = 0;
    self->field_54 = 0;
    self->field_58 = 0;
    self->field_60 = 0;
    self->field_64 = 0;
    self->field_68 = 0;
    self->field_6C = 0;
    self->field_5C = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->field_7C = 0;
    self->field_80 = 0;
    self->field_84 = 0;
    self->field_88 = 0;
    self->field_8C = 0;
    self->field_90 = 0;
    self->field_94 = 0;
    self->field_98 = 0;
    self->field_9C = 0;
}

// B0CCE0
RenderFrameCounters* RenderFrameCounters_Construct(RenderFrameCounters* self) {
    exe::RenderFrameCounters_ClearBank(self);
    exe::RenderFrameCounters_ClearBank(advance(self, 160));
    self->field_140 = 0;
    self->field_144 = 0;
    self->field_150 = 0;
    self->field_154 = 0;
    self->field_158 = 0;
    self->field_15C = 0;
    self->field_160 = 0;
    self->field_164 = 0;
    self->field_168 = 0;
    self->field_16C = 0;
    self->field_170 = 0;
    self->field_174 = 0;
    self->field_178 = 0;
    self->field_148 = 0;
    self->field_14C = 0;
    return self;
}

// B0CD80
RenderService* RenderService_InitializeParameters(RenderService* self) {
    self->field_0 = 24.0f;
    self->field_4 = 5.0f;
    self->field_18 = 0.11111111f;
    self->field_30 = 3.0f;
    self->field_8 = 2.0f;
    self->field_1C = 0.20833333f;
    self->field_34 = 0.2f;
    self->field_C = 0.4f;
    self->field_20 = 0.3f;
    self->field_38 = 0.011111111f;
    self->field_4C = 0.4f;
    self->field_24 = 0.0055555557f;
    self->field_3C = 0.008333334f;
    self->field_54 = 0.1f;
    self->field_58 = 0.1f;
    self->field_10 = 0.020833334f;
    self->field_28 = 0.083333336f;
    self->field_40 = 2e+01f;
    self->field_5C = 0.004166667f;
    self->field_14 = 1.5f;
    self->field_2C = 0.5f;
    self->field_44 = 1.0f;
    self->field_48 = 0.5f;
    self->field_50 = 1.5f;
    self->field_60 = 4.0f;
    self->field_64 = bitsOf(1.0f);
    return self;
}

// B0D130
s32 ShadowTextureOwner_GetTexture(ShadowTextureOwner* self) {
    return exe::ShadowTextureHolder_GetTexture(self->shadowTextureHolder_3C);
}

// B0D140
s32 NativeShadowTextureOwner_GetMapTexture(Object_8* self) {
    return exe::ShadowTextureHolder_GetTexture(exe::NativeShadowMap_GetTextureHolder(self->field_60));
}

// B0D3B0
s32 MaterialRecords_Allocate(MaterialRecords* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 300u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 300)));
}

// B0D580
void RenderService_SetMotionBlurAndSamples(RenderService* self, s32 blur, s32 samples) {
    self->field_219 = u8(blur);
    u32 local[2]{};
    callVirtual(g_F8D394.get(), 32, {local});
    const s32 value_44 = bitsOf(self->field_44);
    if (value_44 != 0) exe::PostEffectCapture_SetSurfaceIndex(value_44, samples);
    const s32 value_48 = bitsOf(self->field_48);
    if (value_48 != 0) exe::PostEffectCapture_SetSurfaceIndex(value_48, samples);
    const s32 value_64 = self->field_64;
    if (value_64 != 0 && exe::NativeShadowMap_GetTextureHolder(value_64)) {
        exe::PostEffectCapture_SetSurfaceIndex(exe::NativeShadowMap_GetTextureHolder(self->field_64), samples);
    }
    const s32 value_50 = bitsOf(self->field_50);
    if (value_50 != 0) exe::D3D9Surface_SetSampleCount(value_50, samples);
    const s32 value_58 = bitsOf(self->field_58);
    if (value_58 != 0) exe::D3D9Surface_SetSampleCount(value_58, samples);
}

// ---- functions whose arguments come in registers
void enter_ADAC90(Cpu& c) { enterPrivate(c, 1, [&] { return TerrainRenderObject_LoadFoliageDefault(incoming<TerrainRenderObject*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_TerrainRenderObject_LoadFoliageDefault), "auto_render", "TerrainRenderObject_LoadFoliageDefault", enter_ADAC90},
    {EXE_ROW(fn::render::BSP_TerrainRenderBlock_Construct), "auto_render", "TerrainRenderBlock_Construct", GAME_MEMBER(TerrainRenderBlock_Construct)},
    {EXE_ROW(fn::render::BSP_TerrainRenderObject_SetFlag40), "auto_render", "TerrainRenderObject_SetFlag40", GAME_MEMBER(TerrainRenderObject_SetFlag40)},
    {EXE_ROW(fn::render::BSP_TerrainRenderObject_SetFlag38), "auto_render", "TerrainRenderObject_SetFlag38", GAME_MEMBER(TerrainRenderObject_SetFlag38)},
    {EXE_ROW(fn::render::BSP_RenderFrameCounters_ClearBank), "auto_render", "RenderFrameCounters_ClearBank", GAME_MEMBER(RenderFrameCounters_ClearBank)},
    {EXE_ROW(fn::render::BSP_RenderFrameCounters_Construct), "auto_render", "RenderFrameCounters_Construct", GAME_MEMBER(RenderFrameCounters_Construct)},
    {EXE_ROW(fn::render::BSP_RenderService_InitializeParameters), "auto_render", "RenderService_InitializeParameters", GAME_MEMBER(RenderService_InitializeParameters)},
    {EXE_ROW(fn::effects::shipShadow), "auto_render", "ShadowTextureOwner_GetTexture", GAME_MEMBER(ShadowTextureOwner_GetTexture)},
    {EXE_ROW(fn::effects::mapShadow), "auto_render", "NativeShadowTextureOwner_GetMapTexture", GAME_MEMBER(NativeShadowTextureOwner_GetMapTexture)},
    {EXE_ROW(fn::render::BSP_MaterialRecords_Allocate), "auto_render", "MaterialRecords_Allocate", GAME_MEMBER(MaterialRecords_Allocate)},
    {EXE_ROW(fn::render::BSP_RenderService_SetMotionBlurAndSamples), "auto_render", "RenderService_SetMotionBlurAndSamples", GAME_MEMBER(RenderService_SetMotionBlurAndSamples)},
};
extern "C" const x32::Fn k3a_00B0CC10 = GAME_MEMBER(RenderFrameCounters_ClearBank); extern "C" void k3_00B0CC10(x32::Cpu& c) { k3a_00B0CC10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D580 = GAME_MEMBER(RenderService_SetMotionBlurAndSamples); extern "C" void k3_00B0D580(x32::Cpu& c) { k3a_00B0D580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE0710 = GAME_MEMBER(TerrainRenderObject_SetFlag40); extern "C" void k3_00AE0710(x32::Cpu& c) { k3a_00AE0710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AE2C80 = GAME_MEMBER(TerrainRenderObject_SetFlag38); extern "C" void k3_00AE2C80(x32::Cpu& c) { k3a_00AE2C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0CCE0 = GAME_MEMBER(RenderFrameCounters_Construct); extern "C" void k3_00B0CCE0(x32::Cpu& c) { k3a_00B0CCE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D130 = GAME_MEMBER(ShadowTextureOwner_GetTexture); extern "C" void k3_00B0D130(x32::Cpu& c) { k3a_00B0D130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D140 = GAME_MEMBER(NativeShadowTextureOwner_GetMapTexture); extern "C" void k3_00B0D140(x32::Cpu& c) { k3a_00B0D140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D3B0 = GAME_MEMBER(MaterialRecords_Allocate); extern "C" void k3_00B0D3B0(x32::Cpu& c) { k3a_00B0D3B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00ADF6B0 = GAME_MEMBER(TerrainRenderBlock_Construct); extern "C" void k3_00ADF6B0(x32::Cpu& c) { k3a_00ADF6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0CD80 = GAME_MEMBER(RenderService_InitializeParameters); extern "C" void k3_00B0CD80(x32::Cpu& c) { k3a_00B0CD80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00ADAC90 = &::game::xrenderadac90e::enter_ADAC90; extern "C" void k3_00ADAC90(x32::Cpu& c) { k3a_00ADAC90(c); }   // K3 direct target (batch 6: adapter of this module)
