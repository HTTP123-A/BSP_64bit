// xplanes64a520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes64a520e_types.h"

namespace game::xplanes64a520e {
constexpr u32 kFunction_ObjectHandle_FromLuaTable = 0x888AA0;
constexpr u32 kFunction_ObjectHandle_FromObject = 0x6AD0C0;
constexpr u32 kFunction_ObjectHandle_Resolve = 0x6AD080;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_AirOps = 0xCF6564;   // table of functions
constexpr u32 kTable_AirOps_ = 0xCF6514;   // table of functions
constexpr u32 kTable_AirOps__ = 0xCF652C;   // table of functions
constexpr u32 kText__8e = 0xCF6494;   // " 8e"
constexpr u32 kText_circle_HL_Icon = 0xCF4DC0;   // "circle_HL_Icon"
constexpr u32 kText_launchairstrike = 0xCF85E0;   // "launchairstrike"
namespace exe {
inline Object_13* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_13*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 ObjectHandle_InstallResolvers(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00BD4FC0, 0xBD4FC0, self, edx_, {a1}); }
inline Object_19* operator_new(Word a1) { return call<Object_19*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline ObserverRef* ObserverRef_CopyConstruct(Word self, Word a1) { return callVia<ObserverRef*>(k3_00658710, 0x658710, self, {a1}); }
inline s32 ObserverRef_CopyConstruct_6587C0(Word self, Word a1) { return call<s32>(0x6587C0, self, {a1}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, 0x65F170, self); }
inline Object_15* ObserverLockOwner_Get(Word self) { return call<Object_15*>(0x694280, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_DetachAll(Word self) { return call<s32>(0x695530, self); }
inline s32 function_951F10(Word self) { return callVia<s32>(k3_00951F10, 0x951F10, self); }
}
}
