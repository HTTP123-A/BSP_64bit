// xmenu529a30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu529a30e_types.h"

namespace game::xmenu529a30e {
constexpr u32 kTable_HudCounters = game::exe::var::rdata::hudCountersSendDisplayUnitHPVtable;   // table of functions
constexpr u32 kTable_ObserverHandleDerived = game::exe::vtable::EntityWatcherB;   // table of functions
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_6>& g_E198C4 = global<Ref<Object_6>>(game::exe::var::view);
inline Ref<Object_8>& g_109CF04 = global<Ref<Object_8>>(game::exe::var::application);
namespace exe {
inline float* GuiWidget_GetSize(Word self) { return callVia<float*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<float*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_GetLocalPosition(Word self) { return callVia<s32>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_11* operator_new(Word a1) { return call<Object_11*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 ObserverHandle_Construct(Word self, Word a1) { return callVia<s32>(k3_00523480, game::exe::fn::other::BSP_ObserverHandle_Construct_00523480, self, {a1}); }
inline s32 TMPL_PtrArray_EraseAt(Word self, Word a1) { return callVia<s32>(k3_00529620, game::exe::fn::other::TMPL_PtrArray_EraseAt_00529620, self, {a1}); }
inline s32 TMPL_PtrArray_IndexOf(Word self, Word a1) { return callVia<s32>(k3_00529650, game::exe::fn::other::TMPL_PtrArray_IndexOf_00529650, self, {a1}); }
inline s32 TMPL_PtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00529700, game::exe::fn::other::TMPL_PtrArray_Reserve_00529700, self, {a1}); }
inline s32 HudCounters_UpdateOcclusion(Word self) { return callVia<s32>(k3_00529810, game::exe::fn::hud::BSP_HudCounters_UpdateOcclusion, self); }
inline s32 HudCounters_Relayout(Word self) { return callVia<s32>(k3_00529A30, game::exe::fn::hud::BSP_HudCounters_Relayout, self); }
inline s32 TMPL_Rec18Array_Reserve(Word self, Word a1) { return callVia<s32>(k3_00529C70, game::exe::fn::other::TMPL_Rec18Array_Reserve_00529c70, self, {a1}); }
inline s32 HudCounter_LayoutCountdown(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052A860, game::exe::fn::hud::BSP_HudCounter_LayoutCountdown, self, {a1, a2, a3}); }
inline s32 SessionMessage35_Destroy(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::network::BSP_SessionMessage35_Destroy, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline u8 function_6529E0(Word self) { return callVia<u8>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SendToPlayerSlot(Word self, Word a1) { return callVia<s32>(k3_00772330, game::exe::fn::network::BSP_Session_SendToPlayerSlot, self, {a1}); }
}
}
