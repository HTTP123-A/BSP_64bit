// xmenu524000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu524000e_types.h"

namespace game::xmenu524000e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
constexpr u32 kTable_SessionMessage87 = 0xCECCB4;   // table of functions
constexpr u32 kTable_Unknown = 0xCECCF8;   // table of functions
constexpr u32 kText_MR = 0xCECCEC;   // " MR"
constexpr u32 kText__0MR = 0xCECCD4;   // "0MR"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<Entity>& g_E188D8 = global<Ref<Entity>>(0xE188D8);
inline Ref<Object_11>& g_E198C4 = global<Ref<Object_11>>(0xE198C4);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F876A4 = global<s32>(0xF876A4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameTuning_GetSingleton(Word self) { return call<Object_12*>(0x42E740, self); }
inline SessionMessage* CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00465080, 0x465080, self, {a1, a2}); }
inline Plane* Game_GetControlledVehicle() { return call<Plane*>(0x4B4B00, 0); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 TMPL_PtrFloatHeap_AdjustHeap(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00522D60, 0x522D60, self, edx_, {a1, a2, a3}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, 0x523480, self, {a1}); }
inline s32 TMPL_NodeList_Clear(Word self) { return call<s32>(0x5234F0, self); }
inline Object_2* TMPL_ObserverHandle_CopyRange(Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_00524000, 0x524000, 0, {a1, a2, a3}); }
inline Object_2* TMPL_ObserverHandle_CopyBackward(Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_005240E0, 0x5240E0, 0, {a1, a2, a3}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 ObserverEndpoint_Destruct(Word self) { return call<s32>(0x695760, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline s32 Plane_SetPilotCommandLastTime(Word self, Word a1, Word a2) { return callVia<s32>(k3_007BB170, 0x7BB170, self, {a1, a2}); }
}
}
