// xeffects4ba870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4ba870e_types.h"

namespace game::xeffects4ba870e {
constexpr u32 kTable_EffectManager = game::exe::vtable::AllEffects;   // table of functions
constexpr u32 kTable_ParticleRecordContainer = game::exe::var::rdata::rdata_CE7D08;   // table of functions
constexpr u32 kText_AdaptationPercent = game::exe::var::text::AdaptationPercent;   // "AdaptationPercent"
constexpr u32 kText_AntiBandingON = game::exe::var::text::AntiBandingON;   // "AntiBandingON"
constexpr u32 kText_Area_02d = game::exe::var::text::Area_02d;   // "Area%02d"
constexpr u32 kText_BigWeight = game::exe::var::text::BigWeight;   // "BigWeight"
constexpr u32 kText_BloomScale = game::exe::var::text::BloomScale;   // "BloomScale"
constexpr u32 kText_BoxMaxX = game::exe::var::text::BoxMaxX;   // "BoxMaxX"
constexpr u32 kText_BoxMaxY = game::exe::var::text::BoxMaxY;   // "BoxMaxY"
constexpr u32 kText_BoxMaxZ = game::exe::var::text::BoxMaxZ;   // "BoxMaxZ"
constexpr u32 kText_BoxMinX = game::exe::var::text::BoxMinX;   // "BoxMinX"
constexpr u32 kText_BoxMinY = game::exe::var::text::BoxMinY;   // "BoxMinY"
constexpr u32 kText_BoxMinZ = game::exe::var::text::BoxMinZ;   // "BoxMinZ"
constexpr u32 kText_BrightPassOffset = game::exe::var::text::BrightPassOffset;   // "BrightPassOffset"
constexpr u32 kText_BrightPassTreshold = game::exe::var::text::BrightPassTreshold;   // "BrightPassTreshold"
constexpr u32 kText_Cloud = game::exe::var::text::Cloud;   // "Cloud"
constexpr u32 kText_CloudSmall = game::exe::var::text::CloudSmall;   // "CloudSmall"
constexpr u32 kText_Colorize = game::exe::var::text::Colorize;   // "Colorize"
constexpr u32 kText_Divider = game::exe::var::text::Divider;   // "Divider"
constexpr u32 kText_HDR = game::exe::var::text::HDR_CE90B4;   // "HDR"
constexpr u32 kText_HorizAmplitude = game::exe::var::text::HorizAmplitude;   // "HorizAmplitude"
constexpr u32 kText_HorizPhase = game::exe::var::text::HorizPhase;   // "HorizPhase"
constexpr u32 kText_HorizScale = game::exe::var::text::HorizScale;   // "HorizScale"
constexpr u32 kText_HorizSpeed = game::exe::var::text::HorizSpeed;   // "HorizSpeed"
constexpr u32 kText_MaxBlur = game::exe::var::text::MaxBlur;   // "MaxBlur"
constexpr u32 kText_MaxLuminance = game::exe::var::text::MaxLuminance;   // "MaxLuminance"
constexpr u32 kText_MaxVelocity = game::exe::var::text::MaxVelocity;   // "MaxVelocity"
constexpr u32 kText_MediumWeight = game::exe::var::text::MediumWeight;   // "MediumWeight"
constexpr u32 kText_MiddleGray = game::exe::var::text::MiddleGray;   // "MiddleGray"
constexpr u32 kText_MinLuminance = game::exe::var::text::MinLuminance;   // "MinLuminance"
constexpr u32 kText_MinSpeed = game::exe::var::text::MinSpeed;   // "MinSpeed"
constexpr u32 kText_MotionBlur = game::exe::var::text::MotionBlur;   // "MotionBlur"
constexpr u32 kText_NewHDRParam0 = game::exe::var::text::NewHDRParam0;   // "NewHDRParam0"
constexpr u32 kText_NewHDRParam1 = game::exe::var::text::NewHDRParam1;   // "NewHDRParam1"
constexpr u32 kText_Num = game::exe::var::text::Num;   // "Num"
constexpr u32 kText_ParticleLuminanceMul = game::exe::var::text::ParticleLuminanceMul;   // "ParticleLuminanceMul"
constexpr u32 kText_SmallWeight = game::exe::var::text::SmallWeight;   // "SmallWeight"
constexpr u32 kText_TextureName = game::exe::var::text::TextureName;   // "TextureName"
constexpr u32 kText_TextureNameOldFilm = game::exe::var::text::TextureNameOldFilm;   // "TextureNameOldFilm"
constexpr u32 kText_TextureNameOldFilmUW = game::exe::var::text::TextureNameOldFilmUW;   // "TextureNameOldFilmUW"
constexpr u32 kText_TextureNameUW = game::exe::var::text::TextureNameUW;   // "TextureNameUW"
constexpr u32 kText_UnderWaterWave = game::exe::var::text::UnderWaterWave;   // "UnderWaterWave"
constexpr u32 kText_VelocityScale = game::exe::var::text::VelocityScale;   // "VelocityScale"
constexpr u32 kText_VertAmplitude = game::exe::var::text::VertAmplitude;   // "VertAmplitude"
constexpr u32 kText_VertPhase = game::exe::var::text::VertPhase;   // "VertPhase"
constexpr u32 kText_VertScale = game::exe::var::text::VertScale;   // "VertScale"
constexpr u32 kText_VertSpeed = game::exe::var::text::VertSpeed;   // "VertSpeed"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, game::exe::fn::render::BSP_SceneRenderer_SetHdrParams, self, {a1}); }
inline s32 SceneRenderer_SetMotionBlurParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA20, game::exe::fn::sceneRenderer::setMotionBlurParams, self, {a1}); }
inline s32 SceneRenderer_SetUnderwaterWaveParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA70, game::exe::fn::render::BSP_SceneRenderer_SetUnderwaterWaveParams, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline Object_5* SceneDatabase_CreateEntityByName(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_5*>(game::exe::fn::other::BSP_SceneDatabase_CreateEntityByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SceneRecord_ScatterClouds(Word self) { return callVia<s32>(k3_004BA870, game::exe::fn::ocean::BSP_SceneRecord_ScatterClouds, self); }
inline s32 PooledStringList_AllocateSentinel() { return callVia<s32>(k3_004C3020, game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, 0); }
inline s32 EffectDeletionList_CreateSentinel() { return callVia<s32>(k3_004C3200, game::exe::fn::other::BSP_EffectDeletionList_CreateSentinel, 0); }
inline s32 LiveEffectReferences_Reserve(Word self, Word a1) { return callVia<s32>(k3_004C5CE0, game::exe::fn::other::BSP_LiveEffectReferences_Reserve, self, {a1}); }
inline s32 EffectHandleVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_004C8310, game::exe::fn::other::BSP_EffectHandleVector_Reserve, self, {a1}); }
inline s32 StringAliasRecord_Destroy(Word self) { return callVia<s32>(k3_004D45A0, game::exe::fn::other::BSP_StringAliasRecord_Destroy, self); }
inline s32 NativeResourceRecordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_004DA180, game::exe::fn::files::BSP_NativeResourceRecordVector_Reserve, self, {a1}); }
inline s32 ParticleRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_004DC410, game::exe::fn::effects::BSP_ParticleRecordArray_Resize, self, {a1}); }
inline s32 ParticleRecordContainer_ReleaseAll(Word self) { return callVia<s32>(k3_004DDA40, game::exe::fn::effects::BSP_ParticleRecordContainer_ReleaseAll, self); }
template <class... A> s32 FormatString64(A... a) { return callVia<s32>(k3_004E60E0, game::exe::fn::other::BSP_FormatString64, 0, {Word(a)...}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
