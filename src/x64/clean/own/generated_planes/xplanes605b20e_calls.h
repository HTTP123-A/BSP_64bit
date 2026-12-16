// xplanes605b20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes605b20e_types.h"

namespace game::xplanes605b20e {
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kTable_HudPlaneScreen = 0xCF4544;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera = 0xCF4410;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera_ = 0xCF43F4;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera__ = 0xCF43EC;   // table of functions
constexpr u32 kTable_PlaneCockpitCamera___ = 0xCF43D4;   // table of functions
constexpr u32 kText_PlaneRumble = 0xCE7908;   // "PlaneRumble"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline Object_21* GuiWidget_GetLocalPosition(Word self) { return call<Object_21*>(0xAA67F0, self); }
inline PlaneChaseCamera* operator_new(Word a1) { return call<PlaneChaseCamera*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x42A830, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Camera_SetAngles(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042AA00, 0x42AA00, self, {a1, a2, a3}); }
inline s32 PlaneChaseCamera_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042AAF0, 0x42AAF0, self, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline Vec3* Camera_GetEyeOffset(Word self, Word a1) { return callVia<Vec3*>(k3_0042CD00, 0x42CD00, self, {a1}); }
inline s32 PlaneCockpitCamera_SetPlane(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0042E030, 0x42E030, self, {a1, a2, a3}); }
inline Object_14* GameTuning_GetSingleton(Word self) { return call<Object_14*>(0x42E740, self); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline s32 Game_SetCameraNearPlane(Word self, Word a1) { return callVia<s32>(k3_004B4940, 0x4B4940, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, 0x4DC940, self, {a1, a2}); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline BSP* PlaneChaseCamera_Construct(Word self) { return callVia<BSP*>(k3_00605130, 0x605130, self); }
inline PlaneCockpitCamera* PlaneCockpitCamera_Construct(Word self) { return callVia<PlaneCockpitCamera*>(k3_006065D0, 0x6065D0, self); }
inline s32 PlaneCockpitCamera_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x606880, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline Ref<Object_17>* EffectHandle_AcquireByName(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_17>*>(k3_00871BA0, 0x871BA0, self, edx_, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
