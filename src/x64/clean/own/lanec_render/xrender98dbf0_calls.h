// xrender98dbf0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender98dbf0_types.h"

namespace game::xrender98dbf0 {
constexpr u32 kTable_SystemOptions = game::exe::var::rdata::rdata_D1D208;   // table of functions
constexpr u32 kTable_facet_locale_std = game::exe::var::rdata::rdata_D692B8;   // table of functions
constexpr u32 kTable_vtable_D1D46C = game::exe::var::rdata::rdata_D1D46C;   // table of functions
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, game::exe::fn::other::std_ios_base_clear_00991000, self, {a1, a2}); }
inline s32 function_991150(Word self) { return callVia<s32>(k3_00991150, game::exe::fn::scene::fn_991150, self); }
inline bool function_991610(Word self, Word a1) { return callVia<bool>(k3_00991610, game::exe::fn::scene::fn_991610, self, {a1}); }
inline s32 ContentPackageRecord_Destruct(Word self) { return callVia<s32>(k3_009946D0, game::exe::fn::other::BSP_ContentPackageRecord_Destruct, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D3F8, game::exe::fn::mission::fn_A4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4A6(Word a1) { return callVia<s32>(k3_00A4D4A6, game::exe::fn::network::fn_A4D4A6, 0, {a1}); }
inline s32 function_A4D4AC(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D4AC, game::exe::fn::save::fn_A4D4AC, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4B2(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D4B2, game::exe::fn::shared::fn_A4D4B2, 0, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5E73(Word a1) { return call<s32>(game::exe::fn::other::fn_BF5E73, 0, {a1}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(game::exe::fn::other::fn_BF5EC3, 0, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return callVia<s32>(k3_00436630, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, game::exe::fn::other::BSP_NativeString_MatchesAtOffset, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
}
}
