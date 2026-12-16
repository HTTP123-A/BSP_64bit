// xmenu529a30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu529a30e_types.h"

namespace game::xmenu529a30e {
constexpr u32 kTable_HudCounters = 0xCED098;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = 0xCE75CC;   // table of functions
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(0xE198C4);
inline Ref<Object_8>& g_109CF04 = global<Ref<Object_8>>(0x109CF04);
namespace exe {
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<float*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_GetLocalPosition(Word self) { return call<s32>(0xAA67F0, self); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_11* operator_new(Word a1) { return call<Object_11*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, 0x523480, self, {a1}); }
inline s32 TMPL_PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_00529620, 0x529620, self, {a1}); }
inline s32 TMPL_PtrArray_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00529650, 0x529650, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return call<s32>(0x529700, self, {a1}); }
inline s32 HudCounters_UpdateOcclusion(Word self) { return call<s32>(0x529810, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, 0x529A30, self); }
inline s32 TMPL_Rec18Array_Reserve(Word self, Word a1) { return callVia<s32>(k3_00529C70, 0x529C70, self, {a1}); }
inline s32 HudCounter_LayoutCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052A860, 0x52A860, self, {a1, a2, a3}); }
inline s32 SessionMessage35_Destroy(Word self, Word ebx_) { return callWith<s32>(0x52AF50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u8 function_6529E0(Word self) { return callVia<u8>(k3_006529E0, 0x6529E0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SendToPlayerSlot(Word self, Word a1) { return call<s32>(0x772330, self, {a1}); }
}
}
