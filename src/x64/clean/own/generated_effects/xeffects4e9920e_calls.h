// xeffects4e9920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4e9920e_types.h"

namespace game::xeffects4e9920e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_FreeCameraEffectEntry = 0xCEDC60;   // table of functions
constexpr u32 kText_Ambient = 0xCE60DC;   // "Ambient"
constexpr u32 kText_Back = 0xCE92C0;   // "Back"
constexpr u32 kText_Bottom = 0xCE92D0;   // "Bottom"
constexpr u32 kText_CloudLights = 0xCE98F4;   // "CloudLights"
constexpr u32 kText_CloudType = 0xCE5FF4;   // "CloudType"
constexpr u32 kText_CloudsAffectedByWind = 0xCE9A64;   // "CloudsAffectedByWind"
constexpr u32 kText_DirFogColor = 0xCE9900;   // "DirFogColor"
constexpr u32 kText_Fog = 0xCE94BC;   // "Fog"
constexpr u32 kText_FogColor = 0xCE990C;   // "FogColor"
constexpr u32 kText_Front = 0xCE92C8;   // "Front"
constexpr u32 kText_IsRain = 0xCE9A54;   // "IsRain"
constexpr u32 kText_Left = 0xCE92E4;   // "Left"
constexpr u32 kText_LinFogDistDensity = 0xCE99E8;   // "LinFogDistDensity"
constexpr u32 kText_LinFogDistEnd = 0xCE99B4;   // "LinFogDistEnd"
constexpr u32 kText_LinFogDistStart = 0xCE99C4;   // "LinFogDistStart"
constexpr u32 kText_LinFogHeightDensity = 0xCE99D4;   // "LinFogHeightDensity"
constexpr u32 kText_LinFogHeightEnd = 0xCE99A4;   // "LinFogHeightEnd"
constexpr u32 kText_LinFogUWHeightEnd = 0xCE9990;   // "LinFogUWHeightEnd"
constexpr u32 kText_ObjectRenderClip = 0xCE997C;   // "ObjectRenderClip"
constexpr u32 kText_Rain = 0xCE9A5C;   // "Rain"
constexpr u32 kText_RainColor = 0xCE9A24;   // "RainColor"
constexpr u32 kText_RainDropLengthMax = 0xCE99FC;   // "RainDropLengthMax"
constexpr u32 kText_RainDropLengthMin = 0xCE9A10;   // "RainDropLengthMin"
constexpr u32 kText_RainDropNum = 0xCE9A48;   // "RainDropNum"
constexpr u32 kText_RainSpeed = 0xCE9A3C;   // "RainSpeed"
constexpr u32 kText_ReflectRenderClip = 0xCE9968;   // "ReflectRenderClip"
constexpr u32 kText_RefractRenderClip = 0xCE9940;   // "RefractRenderClip"
constexpr u32 kText_Right = 0xCE92DC;   // "Right"
constexpr u32 kText_ShadowRenderClip = 0xCE9954;   // "ShadowRenderClip"
constexpr u32 kText_Sun = 0xCE98F0;   // "Sun"
constexpr u32 kText_WreckType = 0xCEA038;   // "WreckType"
constexpr u32 kText__5InchBulletTracer = 0xCEDC64;   // "5InchBulletTracer"
constexpr u32 kText__5InchExplosionArmour = 0xCEDC78;   // "5InchExplosionArmour"
constexpr u32 kText_xFoliageLowResDist = 0xCE9918;   // "xFoliageLowResDist"
constexpr u32 kText_xFoliageRenderClip = 0xCE992C;   // "xFoliageRenderClip"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline u8& g_109FF08 = global<u8>(0x109FF08);
namespace exe {
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 ScenePropertyBag_FindByCString_A(Word self, Word a1) { return callVia<s32>(k3_004772C0, 0x4772C0, self, {a1}); }
inline Object_11* ScenePropertyBag_FindByCString_B(Word self, Word a1) { return callVia<Object_11*>(k3_004773A0, 0x4773A0, self, {a1}); }
inline s32 CloudClass_GetOrCreate(Word self) { return callVia<s32>(k3_00479970, 0x479970, self); }
inline SceneUnit* function_47BB70(Word a1, Word a2) { return callVia<SceneUnit*>(k3_0047BB70, 0x47BB70, 0, {a1, a2}); }
inline SceneEntity* function_47BBA0(Word a1) { return callVia<SceneEntity*>(k3_0047BBA0, 0x47BBA0, 0, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 SceneEntity_SetName(Word self, Word a1) { return callVia<s32>(k3_0048D6C0, 0x48D6C0, self, {a1}); }
inline s32 WreckClass_GetOrCreateActivated(Word self) { return callVia<s32>(k3_004B3F10, 0x4B3F10, self); }
inline Object_36* InputManager_GetSingleton(Word self) { return call<Object_36*>(0x4BEC00, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, 0x4E5C00, self); }
inline s32 SceneUnit_PlaceOrDefer(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004F04C0, 0x4F04C0, self, edx_, {a1, a2}); }
inline Object_15* function_53D300(Word self, Word a1) { return callVia<Object_15*>(k3_0053D300, 0x53D300, self, {a1}); }
inline FreeCameraEffectEntry* FreeCameraEffectEntry_Construct(Word self) { return callVia<FreeCameraEffectEntry*>(k3_0053DC70, 0x53DC70, self); }
inline s32 FreeCameraEffectEntry_Destruct(Word self) { return callVia<s32>(k3_0053DCE0, 0x53DCE0, self); }
inline FreeCameraEffectEntry* FreeCameraEffectEntry_CopyConstruct(Word self, Word a1) { return callVia<FreeCameraEffectEntry*>(k3_0053E030, 0x53E030, self, {a1}); }
inline Object_25* function_53E890(Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_0053E890, 0x53E890, 0, {a1, a2, a3}); }
inline s32 function_53E930(Word self, Word a1) { return call<s32>(0x53E930, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 Effect_UpdateChildren(Word self, Word a1, Word a2) { return call<s32>(0x867790, self, {a1, a2}); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline Ref<Object_21>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_21>*>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
inline s32 SceneProperty_GetStringValue(Word self) { return callVia<s32>(k3_008F0DF0, 0x8F0DF0, self); }
inline SceneProperty* ScenePropertyBag_Find(Word self, Word a1) { return callVia<SceneProperty*>(k3_008F2260, 0x8F2260, self, {a1}); }
}
}
