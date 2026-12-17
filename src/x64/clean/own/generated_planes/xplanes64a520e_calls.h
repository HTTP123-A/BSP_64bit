// xplanes64a520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes64a520e_types.h"

namespace game::xplanes64a520e {
constexpr u32 kFunction_ObjectHandle_FromLuaTable = game::exe::fn::script::BSP_ObjectHandle_FromLuaTable;
constexpr u32 kFunction_ObjectHandle_FromObject = game::exe::fn::other::BSP_ObjectHandle_FromObject;
constexpr u32 kFunction_ObjectHandle_Resolve = game::exe::fn::other::BSP_ObjectHandle_Resolve;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_AirOps = game::exe::vtable::PlanesSlot;   // table of functions
constexpr u32 kTable_AirOps_ = game::exe::vtable::SquadronWatcher;   // table of functions
constexpr u32 kTable_AirOps__ = game::exe::vtable::SlotTarget;   // table of functions
constexpr u32 kText__8e = game::exe::var::rdata::rdata_CF6494;   // " 8e"
constexpr u32 kText_circle_HL_Icon = game::exe::var::text::circle_HL_Icon;   // "circle_HL_Icon"
constexpr u32 kText_launchairstrike = game::exe::var::text::launchairstrike;   // "launchairstrike"
namespace exe {
inline Object_13* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_13*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ObjectHandle_InstallResolvers(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD4FC0, game::exe::fn::planes::BSP_ObjectHandle_InstallResolvers, self, edx_, {a1}); }
inline Object_19* operator_new(Word a1) { return call<Object_19*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline ObserverRef* ObserverRef_CopyConstruct(Word self, Word a1) { return callVia<ObserverRef*>(k3_00658710, game::exe::fn::other::BSP_ObserverRef_CopyConstruct_00658710, self, {a1}); }
inline s32 ObserverRef_CopyConstruct_6587C0(Word self, Word a1) { return callVia<s32>(k3_006587C0, game::exe::fn::other::BSP_ObserverRef_CopyConstruct_006587C0, self, {a1}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, self); }
inline Object_15* ObserverLockOwner_Get(Word self) { return callVia<Object_15*>(k3_00694280, game::exe::fn::shared::lockOfLinks, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_DetachAll(Word self) { return callVia<s32>(k3_00695530, game::exe::fn::other::BSP_CallbackOwner_DetachAll, self); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, game::exe::fn::shared::fn_951F10, self); }
}
}
