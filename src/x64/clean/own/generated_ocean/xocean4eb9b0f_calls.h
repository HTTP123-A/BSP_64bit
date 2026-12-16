// xocean4eb9b0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean4eb9b0f_types.h"

namespace game::xocean4eb9b0f {
constexpr u32 kText_Beam = 0xCE9428;   // "Beam"
constexpr u32 kText_Caustics = 0xCE94F0;   // "Caustics"
constexpr u32 kText_CausticsColor = 0xCE94E0;   // "CausticsColor"
constexpr u32 kText_CausticsScale = 0xCE94D0;   // "CausticsScale"
constexpr u32 kText_CausticsType = 0xCE94C0;   // "CausticsType"
constexpr u32 kText_ChoppyWavesFactor = 0xCE964C;   // "ChoppyWavesFactor"
constexpr u32 kText_FadeRange = 0xCE9518;   // "FadeRange"
constexpr u32 kText_Falloff = 0xCE9638;   // "Falloff"
constexpr u32 kText_Foam = 0xCE9554;   // "Foam"
constexpr u32 kText_Fog = 0xCE94BC;   // "Fog"
constexpr u32 kText_Height = 0xCE9524;   // "Height"
constexpr u32 kText_HeightScale = 0xCE9640;   // "HeightScale"
constexpr u32 kText_LayerScale = 0xCE962C;   // "LayerScale"
constexpr u32 kText_MaxDarken = 0xCE9440;   // "MaxDarken"
constexpr u32 kText_NoiseScale = 0xCE950C;   // "NoiseScale"
constexpr u32 kText_NoiseScrollSpeed = 0xCE952C;   // "NoiseScrollSpeed"
constexpr u32 kText_NoiseTexture = 0xCE94FC;   // "NoiseTexture"
constexpr u32 kText_NormalMaps = 0xCE95C8;   // "NormalMaps"
constexpr u32 kText_Optics = 0xCE98D8;   // "Optics"
constexpr u32 kText_RefrSpecularColor = 0xCE9734;   // "RefrSpecularColor"
constexpr u32 kText_Scale = 0xCE60AC;   // "Scale"
constexpr u32 kText_ScrollSpeed = 0xCE9540;   // "ScrollSpeed"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_TimeScale = 0xCE9620;   // "TimeScale"
constexpr u32 kText_UWExpDistMaxdist = 0xCE94A8;   // "UWExpDistMaxdist"
constexpr u32 kText_UWExpDistMinvalue = 0xCE9494;   // "UWExpDistMinvalue"
constexpr u32 kText_UWExpHeightCutdepth = 0xCE9480;   // "UWExpHeightCutdepth"
constexpr u32 kText_UWExpHeightMaxdepth = 0xCE946C;   // "UWExpHeightMaxdepth"
constexpr u32 kText_UWExpHeightMaxvalue = 0xCE9458;   // "UWExpHeightMaxvalue"
constexpr u32 kText_UWFogColor = 0xCE944C;   // "UWFogColor"
constexpr u32 kText_UnderWaterRefrIndex = 0xCE96BC;   // "UnderWaterRefrIndex"
constexpr u32 kText_UseFoam = 0xCE954C;   // "UseFoam"
constexpr u32 kText_WaterParticle = 0xCE9430;   // "WaterParticle"
constexpr u32 kText_WaveHeight = 0xCE9660;   // "WaveHeight"
constexpr u32 kText_Waves = 0xCE9688;   // "Waves"
constexpr u32 kText_WindDirection = 0xCE9678;   // "WindDirection"
constexpr u32 kText_WindSpeed = 0xCE966C;   // "WindSpeed"
constexpr u32 kText__0_SimpleOcean = 0xCE98E0;   // "0_SimpleOcean"
constexpr u32 kText__1LocalReflectionTint = 0xCE98C0;   // "1LocalReflectionTint"
constexpr u32 kText__1ReflectionTint = 0xCE981C;   // "1ReflectionTint"
constexpr u32 kText__1RefractionTint = 0xCE980C;   // "1RefractionTint"
constexpr u32 kText__1SprayTintColor = 0xCE98B0;   // "1SprayTintColor"
constexpr u32 kText__1UWRefractionTint = 0xCE97F8;   // "1UWRefractionTint"
constexpr u32 kText__1WaveDampModel = 0xCE95D4;   // "1WaveDampModel"
constexpr u32 kText__1WaveDampeningDepth = 0xCE960C;   // "1WaveDampeningDepth"
constexpr u32 kText__1WaveDampeningPower = 0xCE95F8;   // "1WaveDampeningPower"
constexpr u32 kText__1WaveDampeningScale = 0xCE95E4;   // "1WaveDampeningScale"
constexpr u32 kText__2DeepWaterRefractionExponent = 0xCE97A8;   // "2DeepWaterRefractionExponent"
constexpr u32 kText__2DeepWaterRefractionTintPower = 0xCE9788;   // "2DeepWaterRefractionTintPower"
constexpr u32 kText__2RefractionTintExponent = 0xCE97E0;   // "2RefractionTintExponent"
constexpr u32 kText__2RefractionTintPower = 0xCE97C8;   // "2RefractionTintPower"
constexpr u32 kText__3RefractionDepthFadeRange = 0xCE9748;   // "3RefractionDepthFadeRange"
constexpr u32 kText__3RefractionMaxDepth = 0xCE9764;   // "3RefractionMaxDepth"
constexpr u32 kText__4FresnelExponent = 0xCE9720;   // "4FresnelExponent"
constexpr u32 kText__4FresnelOffset = 0xCE9700;   // "4FresnelOffset"
constexpr u32 kText__4FresnelScale = 0xCE9710;   // "4FresnelScale"
constexpr u32 kText__5ShoreFadeDepth = 0xCE96F0;   // "5ShoreFadeDepth"
constexpr u32 kText__5ShoreFadePower = 0xCE96D0;   // "5ShoreFadePower"
constexpr u32 kText__5ShoreFadeRange = 0xCE96E0;   // "5ShoreFadeRange"
constexpr u32 kText__6FinalMultiplier = 0xCE9690;   // "6FinalMultiplier"
constexpr u32 kText__6ReflectionMultiplier = 0xCE96A4;   // "6ReflectionMultiplier"
constexpr u32 kText__7SkyReflBaseFact = 0xCE989C;   // "7SkyReflBaseFact"
constexpr u32 kText__7SkyReflDesatFact = 0xCE9868;   // "7SkyReflDesatFact"
constexpr u32 kText__7SkyReflPowDiv = 0xCE987C;   // "7SkyReflPowDiv"
constexpr u32 kText__7SkyReflPowExp = 0xCE988C;   // "7SkyReflPowExp"
constexpr u32 kText__8UWBaseGlowStrength = 0xCE9854;   // "8UWBaseGlowStrength"
constexpr u32 kText__8UWSkyGlowStrength = 0xCE9840;   // "8UWSkyGlowStrength"
constexpr u32 kText__8UWSunSpotStrength = 0xCE982C;   // "8UWSunSpotStrength"
constexpr u32 kText__9ShadowStrength = 0xCE9778;   // "9ShadowStrength"
constexpr u32 kText_layer0_Scale = 0xCE95B8;   // "layer0_Scale"
constexpr u32 kText_layer0_ScrollSpeed = 0xCE95A4;   // "layer0_ScrollSpeed"
constexpr u32 kText_layer1_Scale = 0xCE9594;   // "layer1_Scale"
constexpr u32 kText_layer1_ScrollSpeed = 0xCE9580;   // "layer1_ScrollSpeed"
constexpr u32 kText_layer2_Scale = 0xCE9570;   // "layer2_Scale"
constexpr u32 kText_layer2_ScrollSpeed = 0xCE955C;   // "layer2_ScrollSpeed"
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline float& g_109FF00 = global<float>(0x109FF00);
inline float& g_109FF04 = global<float>(0x109FF04);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, 0x4772C0, self, {a1}); }
inline Object_6* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_6*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, 0x4E5C00, self); }
inline s32 Color_ScaleRgbaByScalar(Word self, Word a1) { return call<s32>(0x4E5D20, self, {a1}); }
inline s32 SceneRecord_ReadAnimatedTextureFrames(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EB180, 0x4EB180, self, edx_); }
inline s32 SceneRecord_ReadWaterBeamParticles(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EB5A0, 0x4EB5A0, self, edx_); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
