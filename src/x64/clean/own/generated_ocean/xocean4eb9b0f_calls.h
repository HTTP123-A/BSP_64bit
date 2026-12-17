// xocean4eb9b0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean4eb9b0f_types.h"

namespace game::xocean4eb9b0f {
constexpr u32 kText_Beam = game::exe::var::text::Beam;   // "Beam"
constexpr u32 kText_Caustics = game::exe::var::text::Caustics;   // "Caustics"
constexpr u32 kText_CausticsColor = game::exe::var::text::CausticsColor;   // "CausticsColor"
constexpr u32 kText_CausticsScale = game::exe::var::text::CausticsScale;   // "CausticsScale"
constexpr u32 kText_CausticsType = game::exe::var::text::CausticsType;   // "CausticsType"
constexpr u32 kText_ChoppyWavesFactor = game::exe::var::text::ChoppyWavesFactor;   // "ChoppyWavesFactor"
constexpr u32 kText_FadeRange = game::exe::var::text::FadeRange;   // "FadeRange"
constexpr u32 kText_Falloff = game::exe::var::text::Falloff;   // "Falloff"
constexpr u32 kText_Foam = game::exe::var::text::Foam;   // "Foam"
constexpr u32 kText_Fog = game::exe::var::text::Fog;   // "Fog"
constexpr u32 kText_Height = game::exe::var::text::Height;   // "Height"
constexpr u32 kText_HeightScale = game::exe::var::text::HeightScale;   // "HeightScale"
constexpr u32 kText_LayerScale = game::exe::var::text::LayerScale;   // "LayerScale"
constexpr u32 kText_MaxDarken = game::exe::var::text::MaxDarken;   // "MaxDarken"
constexpr u32 kText_NoiseScale = game::exe::var::text::NoiseScale;   // "NoiseScale"
constexpr u32 kText_NoiseScrollSpeed = game::exe::var::text::NoiseScrollSpeed;   // "NoiseScrollSpeed"
constexpr u32 kText_NoiseTexture = game::exe::var::text::NoiseTexture;   // "NoiseTexture"
constexpr u32 kText_NormalMaps = game::exe::var::text::NormalMaps;   // "NormalMaps"
constexpr u32 kText_Optics = game::exe::var::text::Optics;   // "Optics"
constexpr u32 kText_RefrSpecularColor = game::exe::var::text::RefrSpecularColor;   // "RefrSpecularColor"
constexpr u32 kText_Scale = game::exe::var::text::Scale;   // "Scale"
constexpr u32 kText_ScrollSpeed = game::exe::var::text::ScrollSpeed;   // "ScrollSpeed"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_TimeScale = game::exe::var::text::TimeScale;   // "TimeScale"
constexpr u32 kText_UWExpDistMaxdist = game::exe::var::text::UWExpDistMaxdist;   // "UWExpDistMaxdist"
constexpr u32 kText_UWExpDistMinvalue = game::exe::var::text::UWExpDistMinvalue;   // "UWExpDistMinvalue"
constexpr u32 kText_UWExpHeightCutdepth = game::exe::var::text::UWExpHeightCutdepth;   // "UWExpHeightCutdepth"
constexpr u32 kText_UWExpHeightMaxdepth = game::exe::var::text::UWExpHeightMaxdepth;   // "UWExpHeightMaxdepth"
constexpr u32 kText_UWExpHeightMaxvalue = game::exe::var::text::UWExpHeightMaxvalue;   // "UWExpHeightMaxvalue"
constexpr u32 kText_UWFogColor = game::exe::var::text::UWFogColor;   // "UWFogColor"
constexpr u32 kText_UnderWaterRefrIndex = game::exe::var::text::UnderWaterRefrIndex;   // "UnderWaterRefrIndex"
constexpr u32 kText_UseFoam = game::exe::var::text::UseFoam;   // "UseFoam"
constexpr u32 kText_WaterParticle = game::exe::var::text::WaterParticle;   // "WaterParticle"
constexpr u32 kText_WaveHeight = game::exe::var::text::WaveHeight;   // "WaveHeight"
constexpr u32 kText_Waves = game::exe::var::text::Waves;   // "Waves"
constexpr u32 kText_WindDirection = game::exe::var::text::WindDirection;   // "WindDirection"
constexpr u32 kText_WindSpeed = game::exe::var::text::WindSpeed;   // "WindSpeed"
constexpr u32 kText__0_SimpleOcean = game::exe::var::text::n0_SimpleOcean;   // "0_SimpleOcean"
constexpr u32 kText__1LocalReflectionTint = game::exe::var::text::n1LocalReflectionTint;   // "1LocalReflectionTint"
constexpr u32 kText__1ReflectionTint = game::exe::var::text::n1ReflectionTint;   // "1ReflectionTint"
constexpr u32 kText__1RefractionTint = game::exe::var::text::n1RefractionTint;   // "1RefractionTint"
constexpr u32 kText__1SprayTintColor = game::exe::var::text::n1SprayTintColor;   // "1SprayTintColor"
constexpr u32 kText__1UWRefractionTint = game::exe::var::text::n1UWRefractionTint;   // "1UWRefractionTint"
constexpr u32 kText__1WaveDampModel = game::exe::var::text::n1WaveDampModel;   // "1WaveDampModel"
constexpr u32 kText__1WaveDampeningDepth = game::exe::var::text::n1WaveDampeningDepth;   // "1WaveDampeningDepth"
constexpr u32 kText__1WaveDampeningPower = game::exe::var::text::n1WaveDampeningPower;   // "1WaveDampeningPower"
constexpr u32 kText__1WaveDampeningScale = game::exe::var::text::n1WaveDampeningScale;   // "1WaveDampeningScale"
constexpr u32 kText__2DeepWaterRefractionExponent = game::exe::var::text::n2DeepWaterRefractionExponent;   // "2DeepWaterRefractionExponent"
constexpr u32 kText__2DeepWaterRefractionTintPower = game::exe::var::text::n2DeepWaterRefractionTintPower;   // "2DeepWaterRefractionTintPower"
constexpr u32 kText__2RefractionTintExponent = game::exe::var::text::n2RefractionTintExponent;   // "2RefractionTintExponent"
constexpr u32 kText__2RefractionTintPower = game::exe::var::text::n2RefractionTintPower;   // "2RefractionTintPower"
constexpr u32 kText__3RefractionDepthFadeRange = game::exe::var::text::n3RefractionDepthFadeRange;   // "3RefractionDepthFadeRange"
constexpr u32 kText__3RefractionMaxDepth = game::exe::var::text::n3RefractionMaxDepth;   // "3RefractionMaxDepth"
constexpr u32 kText__4FresnelExponent = game::exe::var::text::n4FresnelExponent;   // "4FresnelExponent"
constexpr u32 kText__4FresnelOffset = game::exe::var::text::n4FresnelOffset;   // "4FresnelOffset"
constexpr u32 kText__4FresnelScale = game::exe::var::text::n4FresnelScale;   // "4FresnelScale"
constexpr u32 kText__5ShoreFadeDepth = game::exe::var::text::n5ShoreFadeDepth;   // "5ShoreFadeDepth"
constexpr u32 kText__5ShoreFadePower = game::exe::var::text::n5ShoreFadePower;   // "5ShoreFadePower"
constexpr u32 kText__5ShoreFadeRange = game::exe::var::text::n5ShoreFadeRange;   // "5ShoreFadeRange"
constexpr u32 kText__6FinalMultiplier = game::exe::var::text::n6FinalMultiplier;   // "6FinalMultiplier"
constexpr u32 kText__6ReflectionMultiplier = game::exe::var::text::n6ReflectionMultiplier;   // "6ReflectionMultiplier"
constexpr u32 kText__7SkyReflBaseFact = game::exe::var::text::n7SkyReflBaseFact;   // "7SkyReflBaseFact"
constexpr u32 kText__7SkyReflDesatFact = game::exe::var::text::n7SkyReflDesatFact;   // "7SkyReflDesatFact"
constexpr u32 kText__7SkyReflPowDiv = game::exe::var::text::n7SkyReflPowDiv;   // "7SkyReflPowDiv"
constexpr u32 kText__7SkyReflPowExp = game::exe::var::text::n7SkyReflPowExp;   // "7SkyReflPowExp"
constexpr u32 kText__8UWBaseGlowStrength = game::exe::var::text::n8UWBaseGlowStrength;   // "8UWBaseGlowStrength"
constexpr u32 kText__8UWSkyGlowStrength = game::exe::var::text::n8UWSkyGlowStrength;   // "8UWSkyGlowStrength"
constexpr u32 kText__8UWSunSpotStrength = game::exe::var::text::n8UWSunSpotStrength;   // "8UWSunSpotStrength"
constexpr u32 kText__9ShadowStrength = game::exe::var::text::n9ShadowStrength;   // "9ShadowStrength"
constexpr u32 kText_layer0_Scale = game::exe::var::text::layer0_Scale;   // "layer0_Scale"
constexpr u32 kText_layer0_ScrollSpeed = game::exe::var::text::layer0_ScrollSpeed;   // "layer0_ScrollSpeed"
constexpr u32 kText_layer1_Scale = game::exe::var::text::layer1_Scale;   // "layer1_Scale"
constexpr u32 kText_layer1_ScrollSpeed = game::exe::var::text::layer1_ScrollSpeed;   // "layer1_ScrollSpeed"
constexpr u32 kText_layer2_Scale = game::exe::var::text::layer2_Scale;   // "layer2_Scale"
constexpr u32 kText_layer2_ScrollSpeed = game::exe::var::text::layer2_ScrollSpeed;   // "layer2_ScrollSpeed"
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline float& g_109FF00 = global<float>(game::exe::var::weather::waveHeight);
inline float& g_109FF04 = global<float>(game::exe::var::weather::choppiness);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline Object_6* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_6*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline s32 Color_ScaleRgbaByScalar(Word self, Word a1) { return callVia<s32>(k3_004E5D20, game::exe::fn::other::BSP_Color_ScaleRgbaByScalar, self, {a1}); }
inline s32 SceneRecord_ReadAnimatedTextureFrames(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EB180, game::exe::fn::render::BSP_SceneRecord_ReadAnimatedTextureFrames, self, edx_); }
inline s32 SceneRecord_ReadWaterBeamParticles(Word self, Word edx_) { return callRegistersVia<s32>(k3_004EB5A0, game::exe::fn::ocean::BSP_SceneRecord_ReadWaterBeamParticles, self, edx_); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
