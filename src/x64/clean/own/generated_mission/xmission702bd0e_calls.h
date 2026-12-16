// xmission702bd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission702bd0e_types.h"

namespace game::xmission702bd0e {
constexpr u32 kFunction_5F9640 = 0x5F9640;
constexpr u32 kTable_CommandControllerBase = 0xCFDA40;   // table of functions
constexpr u32 kTable_CommandControllerBase_ = 0xCFDA28;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_Unloaded_message = 0xCFD2D0;   // " (Unloaded message!)"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E08F8C = global<s32>(0xE08F8C);
inline Ref<Object_16>& g_E188A8 = global<Ref<Object_16>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline Object_20* CommandTarget_ResolveObject(Word self) { return callVia<Object_20*>(k3_00521EA0, 0x521EA0, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 MessageTimedKey_Destroy(Word self) { return call<s32>(0x7029B0, self); }
inline MessageTimedKey* MessageTimedKey_Assign(Word self, Word a1) { return callVia<MessageTimedKey*>(k3_00703230, 0x703230, self, {a1}); }
inline s32 STL_MessageTimedKeys_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x703B10, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_MessageTimedKeys_FillInsert(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x703CE0, self, {a1, a2, a3, a4}); }
inline s32 WeaponDirector_RaiseCommandStage(Word self, Word a1) { return callVia<s32>(k3_0071D810, 0x71D810, self, {a1}); }
inline s32 WeaponDirector_RaiseOverrideStage(Word self, Word a1) { return callVia<s32>(k3_0071D9E0, 0x71D9E0, self, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
}
}
