// xmission702bd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission702bd0e_types.h"

namespace game::xmission702bd0e {
constexpr u32 kFunction_5F9640 = game::exe::fn::shared::fn_5F9640;
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFDA40;   // table of functions
constexpr u32 kTable_CommandControllerBase_ = game::exe::var::rdata::rdata_CFDA28;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_Unloaded_message = game::exe::var::text::Unloaded_message;   // " (Unloaded message!)"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_E08F8C = global<s32>(game::exe::var::data::data_E08F8C);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(game::exe::var::theGame);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline Object_20* CommandTarget_ResolveObject(Word self) { return callVia<Object_20*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 MessageTimedKey_Destroy(Word self) { return callVia<s32>(k3_007029B0, game::exe::fn::other::BSP_MessageTimedKey_Destroy, self); }
inline MessageTimedKey* MessageTimedKey_Assign(Word self, Word a1) { return callVia<MessageTimedKey*>(k3_00703230, game::exe::fn::other::BSP_MessageTimedKey_Assign, self, {a1}); }
inline s32 STL_MessageTimedKeys_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::STL_MessageTimedKeys_Erase_00703b10, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_MessageTimedKeys_FillInsert(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00703CE0, game::exe::fn::other::STL_MessageTimedKeys_FillInsert_00703ce0, self, {a1, a2, a3, a4}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, game::exe::fn::weapons::BSP_WeaponDirector_RaiseCommandStage, self, {a1}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, game::exe::fn::planes::raiseStage, self, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
}
}
