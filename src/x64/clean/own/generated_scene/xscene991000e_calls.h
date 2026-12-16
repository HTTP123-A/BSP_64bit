// xscene991000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene991000e_types.h"

namespace game::xscene991000e {
constexpr u32 kTable_MoveToTarget = 0xD209C4;   // table of functions
constexpr u32 kTable_StdCodecvt = 0xD1D510;   // table of functions
constexpr u32 kTable_vtable_D1D474 = 0xD1D474;   // table of functions
constexpr u32 kText_ios_base_badbit_set = 0xD1D4E8;   // "ios_base::badbit set"
constexpr u32 kText_ios_base_eofbit_set = 0xD1D4B8;   // "ios_base::eofbit set"
constexpr u32 kText_ios_base_failbit_set = 0xD1D4D0;   // "ios_base::failbit set"
inline s32& g_F8A2E8 = global<s32>(0xF8A2E8);
namespace exe {
inline s32 function_98DAF0(Word self) { return callVia<s32>(k3_0098DAF0, 0x98DAF0, self); }
inline s32 function_98E210(Word self, Word a1) { return callVia<s32>(k3_0098E210, 0x98E210, self, {a1}); }
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, 0x98E250, self); }
inline s32 function_98FB50(Word self) { return callVia<s32>(k3_0098FB50, 0x98FB50, self); }
inline s32 std_runtime_error_ctor(Word self, Word a1) { return callVia<s32>(k3_00990910, 0x990910, self, {a1}); }
inline s32 std_Locinfo_ctor(Word self, Word a1) { return callVia<s32>(k3_00990B60, 0x990B60, self, {a1}); }
inline s32 std_runtime_error_copy_ctor(Word self, Word a1) { return callVia<s32>(k3_00990C20, 0x990C20, self, {a1}); }
inline s32 std_ios_base_clear(Word self, Word a1, Word a2) { return callVia<s32>(k3_00991000, 0x991000, self, {a1, a2}); }
inline StdCodecvt* std_facet_ctor(Word self, Word a1) { return callVia<StdCodecvt*>(k3_009916C0, 0x9916C0, self, {a1}); }
inline Object_8* std_use_facet(Word a1) { return callVia<Object_8*>(k3_00991D60, 0x991D60, 0, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_BF5993(Word self, Word a1) { return call<s32>(0xBF5993, self, {a1}); }
inline s32 function_BF59B4(Word self) { return call<s32>(0xBF59B4, self); }
inline Object_4* function_BF5ACC() { return call<Object_4*>(0xBF5ACC, 0); }
inline s32 function_BF5CC2() { return call<s32>(0xBF5CC2, 0); }
inline s32 function_BF622C(Word a1, Word a2, Word a3) { return call<s32>(0xBF622C, 0, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 LegacySboString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_00407290, 0x407290, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
}
}
