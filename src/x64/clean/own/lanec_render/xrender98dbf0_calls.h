// xrender98dbf0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender98dbf0_types.h"

namespace game::xrender98dbf0 {
constexpr u32 kTable_SystemOptions = 0xD1D208;   // table of functions
constexpr u32 kTable_facet_locale_std = 0xD692B8;   // table of functions
constexpr u32 kTable_vtable_D1D46C = 0xD1D46C;   // table of functions
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, 0x991000, self, {a1, a2}); }
inline s32 function_991150(Word self) { return callVia<s32>(k3_00991150, 0x991150, self); }
inline bool function_991610(Word self, Word a1) { return callVia<bool>(k3_00991610, 0x991610, self, {a1}); }
inline s32 ContentPackageRecord_Destruct(Word self) { return call<s32>(0x9946D0, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 function_A4D3F8(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D3F8, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4A6(Word a1) { return call<s32>(0xA4D4A6, 0, {a1}); }
inline s32 function_A4D4AC(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D4AC, 0, {a1, a2, a3, a4}); }
inline s32 function_A4D4B2(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D4B2, 0, {a1, a2, a3, a4}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5E73(Word a1) { return call<s32>(0xBF5E73, 0, {a1}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(0xBF5EC3, 0, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline bool NativeString_MatchesAtOffset(Word self, Word a1, Word a2) { return callVia<bool>(k3_0043E9A0, 0x43E9A0, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
}
}
