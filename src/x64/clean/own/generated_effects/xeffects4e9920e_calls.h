// xeffects4e9920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4e9920e_types.h"

namespace game::xeffects4e9920e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_FreeCameraEffectEntry = game::exe::var::rdata::rdata_CEDC60;   // table of functions
constexpr u32 kText_Ambient = game::exe::var::text::Ambient;   // "Ambient"
constexpr u32 kText_Back = game::exe::var::text::Back;   // "Back"
constexpr u32 kText_Bottom = game::exe::var::text::Bottom;   // "Bottom"
constexpr u32 kText_CloudLights = game::exe::var::text::CloudLights;   // "CloudLights"
constexpr u32 kText_CloudType = game::exe::var::text::CloudType;   // "CloudType"
constexpr u32 kText_CloudsAffectedByWind = game::exe::var::text::CloudsAffectedByWind;   // "CloudsAffectedByWind"
constexpr u32 kText_DirFogColor = game::exe::var::text::DirFogColor;   // "DirFogColor"
constexpr u32 kText_Fog = game::exe::var::text::Fog;   // "Fog"
constexpr u32 kText_FogColor = game::exe::var::text::FogColor;   // "FogColor"
constexpr u32 kText_Front = game::exe::var::text::Front;   // "Front"
constexpr u32 kText_IsRain = game::exe::var::text::IsRain;   // "IsRain"
constexpr u32 kText_Left = game::exe::var::text::Left;   // "Left"
constexpr u32 kText_LinFogDistDensity = game::exe::var::text::LinFogDistDensity;   // "LinFogDistDensity"
constexpr u32 kText_LinFogDistEnd = game::exe::var::text::LinFogDistEnd;   // "LinFogDistEnd"
constexpr u32 kText_LinFogDistStart = game::exe::var::text::LinFogDistStart;   // "LinFogDistStart"
constexpr u32 kText_LinFogHeightDensity = game::exe::var::text::LinFogHeightDensity;   // "LinFogHeightDensity"
constexpr u32 kText_LinFogHeightEnd = game::exe::var::text::LinFogHeightEnd;   // "LinFogHeightEnd"
constexpr u32 kText_LinFogUWHeightEnd = game::exe::var::text::LinFogUWHeightEnd;   // "LinFogUWHeightEnd"
constexpr u32 kText_ObjectRenderClip = game::exe::var::text::ObjectRenderClip;   // "ObjectRenderClip"
constexpr u32 kText_Rain = game::exe::var::text::Rain;   // "Rain"
constexpr u32 kText_RainColor = game::exe::var::text::RainColor;   // "RainColor"
constexpr u32 kText_RainDropLengthMax = game::exe::var::text::RainDropLengthMax;   // "RainDropLengthMax"
constexpr u32 kText_RainDropLengthMin = game::exe::var::text::RainDropLengthMin;   // "RainDropLengthMin"
constexpr u32 kText_RainDropNum = game::exe::var::text::RainDropNum;   // "RainDropNum"
constexpr u32 kText_RainSpeed = game::exe::var::text::RainSpeed;   // "RainSpeed"
constexpr u32 kText_ReflectRenderClip = game::exe::var::text::ReflectRenderClip;   // "ReflectRenderClip"
constexpr u32 kText_RefractRenderClip = game::exe::var::text::RefractRenderClip;   // "RefractRenderClip"
constexpr u32 kText_Right = game::exe::var::text::Right;   // "Right"
constexpr u32 kText_ShadowRenderClip = game::exe::var::text::ShadowRenderClip;   // "ShadowRenderClip"
constexpr u32 kText_Sun = game::exe::var::text::Sun;   // "Sun"
constexpr u32 kText_WreckType = game::exe::var::text::WreckType;   // "WreckType"
constexpr u32 kText__5InchBulletTracer = game::exe::var::text::n5InchBulletTracer;   // "5InchBulletTracer"
constexpr u32 kText__5InchExplosionArmour = game::exe::var::text::n5InchExplosionArmour;   // "5InchExplosionArmour"
constexpr u32 kText_xFoliageLowResDist = game::exe::var::text::xFoliageLowResDist;   // "xFoliageLowResDist"
constexpr u32 kText_xFoliageRenderClip = game::exe::var::text::xFoliageRenderClip;   // "xFoliageRenderClip"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline u8& g_109FF08 = global<u8>(game::exe::var::weather::isRaining);
namespace exe {
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_A, self, {a1}); }
inline Object_11* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_11*>(k3_004773A0, game::exe::fn::other::BSP_ScenePropertyBag_FindByCString_B, self, {a1}); }
inline s32 CloudClass_GetOrCreate(Word self) { return callVia<s32>(k3_00479970, game::exe::fn::ocean::BSP_CloudClass_GetOrCreate, self); }
inline SceneUnit* function_47BB70(Word a1, Word a2) { return callVia<SceneUnit*>(k3_0047BB70, game::exe::fn::effects::fn_47BB70, 0, {a1, a2}); }
inline SceneEntity* function_47BBA0(Word a1) { return callVia<SceneEntity*>(k3_0047BBA0, game::exe::fn::effects::fn_47BBA0, 0, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return callVia<s32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline s32 SceneEntity_SetName(Word self, Word a1) { return callVia<s32>(k3_0048D6C0, game::exe::fn::other::BSP_SceneEntity_SetName, self, {a1}); }
inline s32 WreckClass_GetOrCreateActivated(Word self) { return callVia<s32>(k3_004B3F10, game::exe::fn::other::BSP_WreckClass_GetOrCreateActivated, self); }
inline Object_36* InputManager_GetSingleton(Word self) { return callVia<Object_36*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, game::exe::fn::other::BSP_SceneUnit_PlaceOrDefer, self, edx_, {a1, a2}); }
inline Object_15* function_53D300(Word self, Word a1) { return callVia<Object_15*>(k3_0053D300, game::exe::fn::effects::fn_53D300, self, {a1}); }
inline FreeCameraEffectEntry* FreeCameraEffectEntry_Construct(Word self) { return callVia<FreeCameraEffectEntry*>(k3_0053DC70, game::exe::fn::camera::BSP_FreeCameraEffectEntry_Construct, self); }
inline s32 FreeCameraEffectEntry_Destruct(Word self) { return callVia<s32>(k3_0053DCE0, game::exe::fn::camera::BSP_FreeCameraEffectEntry_Destruct, self); }
inline FreeCameraEffectEntry* FreeCameraEffectEntry_CopyConstruct(Word self, Word a1) { return callVia<FreeCameraEffectEntry*>(k3_0053E030, game::exe::fn::camera::BSP_FreeCameraEffectEntry_CopyConstruct, self, {a1}); }
inline Object_25* function_53E890(Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_0053E890, game::exe::fn::effects::fn_53E890, 0, {a1, a2, a3}); }
inline s32 function_53E930(Word self, Word a1) { return callVia<s32>(k3_0053E930, game::exe::fn::other::fn_53E930, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 Effect_UpdateChildren(Word self, Word a1, Word a2) { return callVia<s32>(k3_00867790, game::exe::fn::other::BSP_Effect_UpdateChildren, self, {a1, a2}); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00868420, game::exe::fn::effect::startAtMatrix, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Object_21>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_21>*>(k3_00871BA0, game::exe::fn::other::BSP_EffectHandle_AcquireByName, self, edx_, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, game::exe::fn::sceneProperty::getStringValue, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
