// xscene419330_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene419330_types.h"

namespace game::xscene419330 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_GunBot = 0xD18238;   // table of functions
constexpr u32 kTable_GunBot_ = 0xD18220;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E1999C = global<s32>(0xE1999C);
inline Ref<Object_44>& g_F899AC = global<Ref<Object_44>>(0xF899AC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_32* operator_new(Word a1) { return call<Object_32*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return call<s32>(0x419330, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_CheckedVector12_InsertFill(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x41FA40, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedVector12_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4C82B0, self, {a1, a2, a3, a4, a5}); }
inline Object_27* Geometry_HeadingToDirection(Word self, Word a1) { return call<Object_27*>(0x6BC0C0, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return call<s32>(0x72BBD0, self, {a1}); }
inline s32 STL_UnitPartPointerVector_Allocate(Word self) { return call<s32>(0x876A80, self); }
inline s32 STL_UnitPartPointerVector_CopyConstructRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x8776B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UnitPartPointerVector_AssignRange(Word a1, Word a2, Word a3) { return call<s32>(0x8780F0, 0, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x8786C0, 0, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_FillConstructCount(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x878BB0, self, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_CopyConstructWrapper(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x8793C0, self, {a1, a2, a3}); }
inline s32 STL_xlen_throw() { return call<s32>(0x87A7E0, 0); }
inline Object_40* PendingEntityLock_Get(Word self) { return call<Object_40*>(0x9248D0, self); }
inline Object_45* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return call<Object_45*>(0x924B10, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw_9267F0(Word self, Word a1) { return call<s32>(0x9267F0, self, {a1}); }
}
}
