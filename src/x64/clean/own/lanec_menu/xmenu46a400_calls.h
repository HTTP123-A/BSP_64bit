// xmenu46a400_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu46a400_types.h"

namespace game::xmenu46a400 {
constexpr u32 kImport_xlive_5262 = 0xCE26C8;   // import
constexpr u32 kTable_PhysicalStream = 0xD5C104;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_108D6DC = global<u8>(0x108D6DC);
namespace exe {
inline Object_39* STL_xlen_throw(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_39*>(0xAA41B0, self, {a1, a2, a3, a4}); }
inline u8 Renderer_EnterOptionalGuard(Word self) { return callVia<u8>(k3_00B33AD0, 0xB33AD0, self); }
inline s32 Renderer_LeaveOptionalGuard(Word self, Word a1) { return call<s32>(0xB33B00, self, {a1}); }
inline s32 PostprocessItemPointers_Reserve(Word self, Word a1) { return call<s32>(0xB76830, self, {a1}); }
inline s32 PostprocessItemPointers_Resize(Word self, Word a1) { return call<s32>(0xB76C40, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline Object_15* operator_new(Word a1) { return call<Object_15*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 STL_InputDeviceRecord_Destroy(Word self) { return call<s32>(0x55B690, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 STL_InputDeviceTree_DestroySubtree(Word self, Word a1) { return call<s32>(0x6A7540, self, {a1}); }
inline s32 MessageRecordMap_LowerBound(Word self, Word a1) { return call<s32>(0x702300, self, {a1}); }
}
}
