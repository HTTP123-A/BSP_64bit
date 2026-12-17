// xscriptbdef80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptbdef80e_types.h"

namespace game::xscriptbdef80e {
constexpr u32 kText_Content_file_name_for_s = game::exe::var::text::Content_file_name_for_s;   // "Content file name for %s"
constexpr u32 kText_cFile = game::exe::var::text::cFile;   // "cFile"
constexpr u32 kText_s = game::exe::var::rdata::rdata_D684D4;   // "              %s"
inline u8& g_109DB54 = global<u8>(game::exe::var::data::data_109DB54);
inline s32& g_109DB84 = global<s32>(game::exe::var::scene::rootTypeId);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 TypeInfo_InitializeRoot(Word self) { return callVia<s32>(k3_00BEA780, game::exe::fn::scene::rootType, self); }
inline s32 strcspn(Word a1, Word a2) { return callVia<s32>(k3_00BF9A50, game::exe::fn::other::strcspn, 0, {a1, a2}); }
inline s32 NativeString_DataOrEmpty(Word self) { return callVia<s32>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline Object_5* TypeId_GetCounterSingleton(Word self) { return callVia<Object_5*>(k3_006FAC20, game::exe::fn::scene::typeCounter, self); }
}
}
