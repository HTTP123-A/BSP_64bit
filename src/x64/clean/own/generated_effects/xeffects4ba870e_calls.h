// xeffects4ba870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4ba870e_types.h"

namespace game::xeffects4ba870e {
constexpr u32 kTable_EffectManager = 0xCE789C;   // table of functions
constexpr u32 kTable_ParticleRecordContainer = 0xCE7D08;   // table of functions
constexpr u32 kText_AdaptationPercent = 0xCE906C;   // "AdaptationPercent"
constexpr u32 kText_AntiBandingON = 0xCE9010;   // "AntiBandingON"
constexpr u32 kText_Area_02d = 0xCE8B98;   // "Area%02d"
constexpr u32 kText_BigWeight = 0xCE8B3C;   // "BigWeight"
constexpr u32 kText_BloomScale = 0xCE9060;   // "BloomScale"
constexpr u32 kText_BoxMaxX = 0xCE8B74;   // "BoxMaxX"
constexpr u32 kText_BoxMaxY = 0xCE8B6C;   // "BoxMaxY"
constexpr u32 kText_BoxMaxZ = 0xCE8B64;   // "BoxMaxZ"
constexpr u32 kText_BoxMinX = 0xCE8B8C;   // "BoxMinX"
constexpr u32 kText_BoxMinY = 0xCE8B84;   // "BoxMinY"
constexpr u32 kText_BoxMinZ = 0xCE8B7C;   // "BoxMinZ"
constexpr u32 kText_BrightPassOffset = 0xCE908C;   // "BrightPassOffset"
constexpr u32 kText_BrightPassTreshold = 0xCE90A0;   // "BrightPassTreshold"
constexpr u32 kText_Cloud = 0xCE7524;   // "Cloud"
constexpr u32 kText_CloudSmall = 0xE081C8;   // "CloudSmall"
constexpr u32 kText_Colorize = 0xCE8F30;   // "Colorize"
constexpr u32 kText_Divider = 0xCE8FB4;   // "Divider"
constexpr u32 kText_HDR = 0xCE90B4;   // "HDR"
constexpr u32 kText_HorizAmplitude = 0xCE8F70;   // "HorizAmplitude"
constexpr u32 kText_HorizPhase = 0xCE8F80;   // "HorizPhase"
constexpr u32 kText_HorizScale = 0xCE8F8C;   // "HorizScale"
constexpr u32 kText_HorizSpeed = 0xCE8F98;   // "HorizSpeed"
constexpr u32 kText_MaxBlur = 0xCE8FBC;   // "MaxBlur"
constexpr u32 kText_MaxLuminance = 0xCE9040;   // "MaxLuminance"
constexpr u32 kText_MaxVelocity = 0xCE8FE0;   // "MaxVelocity"
constexpr u32 kText_MediumWeight = 0xCE8B48;   // "MediumWeight"
constexpr u32 kText_MiddleGray = 0xCE9080;   // "MiddleGray"
constexpr u32 kText_MinLuminance = 0xCE9050;   // "MinLuminance"
constexpr u32 kText_MinSpeed = 0xCE8FC4;   // "MinSpeed"
constexpr u32 kText_MotionBlur = 0xCE8FEC;   // "MotionBlur"
constexpr u32 kText_NewHDRParam0 = 0xCE9020;   // "NewHDRParam0"
constexpr u32 kText_NewHDRParam1 = 0xCE9030;   // "NewHDRParam1"
constexpr u32 kText_Num = 0xCE8B94;   // "Num"
constexpr u32 kText_ParticleLuminanceMul = 0xCE8FF8;   // "ParticleLuminanceMul"
constexpr u32 kText_SmallWeight = 0xCE8B58;   // "SmallWeight"
constexpr u32 kText_TextureName = 0xCE8F24;   // "TextureName"
constexpr u32 kText_TextureNameOldFilm = 0xCE8F00;   // "TextureNameOldFilm"
constexpr u32 kText_TextureNameOldFilmUW = 0xCE8EE8;   // "TextureNameOldFilmUW"
constexpr u32 kText_TextureNameUW = 0xCE8F14;   // "TextureNameUW"
constexpr u32 kText_UnderWaterWave = 0xCE8FA4;   // "UnderWaterWave"
constexpr u32 kText_VelocityScale = 0xCE8FD0;   // "VelocityScale"
constexpr u32 kText_VertAmplitude = 0xCE8F3C;   // "VertAmplitude"
constexpr u32 kText_VertPhase = 0xCE8F4C;   // "VertPhase"
constexpr u32 kText_VertScale = 0xCE8F58;   // "VertScale"
constexpr u32 kText_VertSpeed = 0xCE8F64;   // "VertSpeed"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<SceneRenderer>& g_F8D39C = global<Ref<SceneRenderer>>(0xF8D39C);
namespace exe {
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, 0xB0E9B0, self, {a1}); }
inline s32 SceneRenderer_SetMotionBlurParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA20, 0xB0EA20, self, {a1}); }
inline s32 SceneRenderer_SetUnderwaterWaveParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA70, 0xB0EA70, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline Object_5* SceneDatabase_CreateEntityByName(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_5*>(0x46D930, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SceneRecord_ScatterClouds(Word self) { return callVia<s32>(k3_004BA870, 0x4BA870, self); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 EffectDeletionList_CreateSentinel() { return call<s32>(0x4C3200, 0); }
inline s32 LiveEffectReferences_Reserve(Word self, Word a1) { return call<s32>(0x4C5CE0, self, {a1}); }
inline s32 EffectHandleVector_Reserve(Word self, Word a1) { return call<s32>(0x4C8310, self, {a1}); }
inline s32 StringAliasRecord_Destroy(Word self) { return callVia<s32>(k3_004D45A0, 0x4D45A0, self); }
inline s32 NativeResourceRecordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_004DA180, 0x4DA180, self, {a1}); }
inline s32 ParticleRecordArray_Resize(Word self, Word a1) { return callVia<s32>(k3_004DC410, 0x4DC410, self, {a1}); }
inline s32 ParticleRecordContainer_ReleaseAll(Word self) { return callVia<s32>(k3_004DDA40, 0x4DDA40, self); }
template <class... A> s32 FormatString64(A... a) { return call<s32>(0x4E60E0, 0, {Word(a)...}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
