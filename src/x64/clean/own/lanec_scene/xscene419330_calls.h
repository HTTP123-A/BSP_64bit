// xscene419330_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene419330_types.h"

namespace game::xscene419330 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_GunBot = game::exe::var::rdata::rdata_D18238;   // table of functions
constexpr u32 kTable_GunBot_ = game::exe::var::rdata::rdata_D18220;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E1999C = global<s32>(game::exe::var::data::data_E1999C);
inline Ref<Object_44>& g_F899AC = global<Ref<Object_44>>(game::exe::var::data::data_F899AC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_32* operator_new(Word a1) { return call<Object_32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415510, game::exe::fn::other::BSP_Math_MinFloatByRef, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegistersVia(k3_00415550, game::exe::fn::other::BSP_Math_MaxFloatByRef, self, edx_); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00419330, game::exe::fn::other::STL_Vector12_MoveForward_00419330, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 STL_CheckedVector12_InsertFill(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0041FA40, game::exe::fn::other::STL_CheckedVector12_InsertFill_0041FA40, self, {a1, a2, a3, a4}); }
inline s32 STL_CheckedVector12_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004C82B0, game::exe::fn::other::STL_CheckedVector12_Erase_004C82B0, self, {a1, a2, a3, a4, a5}); }
inline Object_27* Geometry_HeadingToDirection(Word self, Word a1) { return callVia<Object_27*>(k3_006BC0C0, game::exe::fn::math::directionOf, self, {a1}); }
inline s32 GunBot_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0072BBD0, game::exe::fn::weapons::BSP_GunBot_ConstructBase, self, {a1}); }
inline s32 STL_UnitPartPointerVector_Allocate(Word self) { return callVia<s32>(k3_00876A80, game::exe::fn::other::STL_UnitPartPointerVector_Allocate, self); }
inline s32 STL_UnitPartPointerVector_CopyConstructRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008776B0, game::exe::fn::other::STL_UnitPartPointerVector_CopyConstructRange, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UnitPartPointerVector_AssignRange(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008780F0, game::exe::fn::other::STL_UnitPartPointerVector_AssignRange, 0, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008786C0, game::exe::fn::other::STL_UnitPartPointerVector_CopyBackward, 0, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_FillConstructCount(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00878BB0, game::exe::fn::other::STL_UnitPartPointerVector_FillConstructCount, self, {a1, a2, a3}); }
inline s32 STL_UnitPartPointerVector_CopyConstructWrapper(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_008793C0, game::exe::fn::other::STL_UnitPartPointerVector_CopyConstructWrapper, self, {a1, a2, a3}); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_0087A7E0, game::exe::fn::other::STL_xlen_throw_0087a7e0, 0); }
inline Object_40* PendingEntityLock_Get(Word self) { return callVia<Object_40*>(k3_009248D0, game::exe::fn::other::BSP_PendingEntityLock_Get, self); }
inline Object_45* STL_list_BuyNodeEntityPtr(Word a1, Word a2, Word a3) { return callVia<Object_45*>(k3_00924B10, game::exe::fn::other::STL_list_BuyNodeEntityPtr_00924b10, 0, {a1, a2, a3}); }
inline s32 STL_xlen_throw_9267F0(Word self, Word a1) { return callVia<s32>(k3_009267F0, game::exe::fn::other::STL_xlen_throw_009267f0, self, {a1}); }
}
}
