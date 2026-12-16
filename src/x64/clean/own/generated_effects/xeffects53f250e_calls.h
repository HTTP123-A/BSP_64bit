// xeffects53f250e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects53f250e_types.h"

namespace game::xeffects53f250e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_Planewindsmoke = 0xCF4838;   // "Planewindsmoke"
constexpr u32 kText_Turbo_Effect = 0xCF4810;   // "Turbo_Effect"
constexpr u32 kText_b = 0xCF43AC;   // " b`"
constexpr u32 kText_b_ = 0xCF4394;   // "@b`"
constexpr u32 kText_warning_heartbeat_only = 0xCF4820;   // "warning heartbeat only"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_E19810 = global<float>(0xE19810);
inline float& g_E19814 = global<float>(0xE19814);
inline float& g_E19818 = global<float>(0xE19818);
inline float& g_E1981C = global<float>(0xE1981C);
inline float& g_E19820 = global<float>(0xE19820);
inline u8& g_E19830 = global<u8>(0xE19830);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline s32 RenderService_SetLensEffect(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D020, 0xB0D020, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 RenderService_SetTransition(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00B0D6A0, 0xB0D6A0, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_10* Effect_GetName(Word self) { return callVia<Object_10*>(k3_00B172D0, 0xB172D0, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_8* MeshObject_GetElement(Word self, Word a1) { return call<Object_8*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline Object_33* GameSettings_GetSingleton(Word self) { return call<Object_33*>(0x424C40, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline Object_22* GameTuning_GetSingleton(Word self) { return call<Object_22*>(0x42E740, self); }
inline s32 LensFlare_PowResponse(Word self, Word a1) { return callVia<s32>(k3_00452B00, 0x452B00, self, {a1}); }
inline s32 LensFlare_SetEnabled(Word self, Word a1) { return callVia<s32>(k3_00452B80, 0x452B80, self, {a1}); }
inline s32 LensFlare_UpdateFromCamera(Word self, Word a1, Word a2) { return call<s32>(0x452BD0, self, {a1, a2}); }
inline u8 function_48F230(Word self) { return call<u8>(0x48F230, self); }
inline s32 function_48F930(Word self, Word a1, Word a2) { return callVia<s32>(k3_0048F930, 0x48F930, self, {a1, a2}); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, 0x4B4940, self, {a1}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, 0x4DC940, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudBinoculars_TurnMover(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x51F050, self, edx_, {a1, a2}); }
inline s32 function_53DA70() { return call<s32>(0x53DA70, 0); }
inline s32 FreeCameraEffectRecord_Destroy(Word self) { return call<s32>(0x53DF40, self); }
inline s32 TMPL_List_Clear(Word self) { return callVia<s32>(k3_0053E850, 0x53E850, self); }
inline s32 function_53F250(Word self) { return callVia<s32>(k3_0053F250, 0x53F250, self); }
inline s32 PlaneHudScreen_ReleasePlaneView(Word self) { return callVia<s32>(k3_00604DF0, 0x604DF0, self); }
inline float ResponseCurve_Evaluate(Word self, Word a1) { return callFloatVia(k3_006057E0, 0x6057E0, self, {a1}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_18>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_18>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline Ref<Object_19>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_19>*>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
}
}
