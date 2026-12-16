// xscene885350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene885350e_types.h"

namespace game::xscene885350e {
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_MemoryBacking = 0xD15AD8;   // table of functions
constexpr u32 kTable_MissionLuaHost = 0xD0E6EC;   // table of functions
constexpr u32 kText_d = 0xCE3A34;   // "%d"
inline s32& g_E0C940 = global<s32>(0xE0C940);
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(0xF88974);
inline s32& g_F88978 = global<s32>(0xF88978);
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
inline s32& g_109DB98 = global<s32>(0x109DB98);
inline s32& g_109DB9C = global<s32>(0x109DB9C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 VFS_LeaveFileBlock(Word self, Word a1) { return callVia<s32>(k3_00BDC9B0, 0xBDC9B0, self, {a1}); }
inline s32 VFS_EnumerateResources(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BDD990, 0xBDD990, self, {a1, a2, a3, a4}); }
inline s32 Path_NormalizeResourceName(Word self, Word edi_) { return callWith<s32>(0xBEE690, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
template <class... A> s32 FID_conflict__sscanf(A... a) { return call<s32>(0xBF7533, 0, {Word(a)...}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 function_BFB7B0(Word a1, Word a2, Word a3) { return call<s32>(0xBFB7B0, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 PooledStringList_AllocateSentinel() { return call<s32>(0x4C3020, 0); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, 0x4CDC20, self, {a1}); }
inline u8 SceneTokenizer_PeekByte(Word self) { return callVia<u8>(k3_008D8900, 0x8D8900, self); }
inline s32 SceneTokenizer_AdvanceByte(Word self) { return callVia<s32>(k3_008D8A50, 0x8D8A50, self); }
inline Object_13* SceneTokenizer_PeekToken(Word self) { return call<Object_13*>(0x8D8A70, self); }
}
}
