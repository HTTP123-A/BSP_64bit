// xshared8f7d00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared8f7d00e_types.h"

namespace game::xshared8f7d00e {
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegOpenKeyExA = 0xCE2010;   // import
constexpr u32 kImport_RegQueryValueExA = 0xCE200C;   // import
constexpr u32 kImport_SHGetSpecialFolderPathA = 0xCE22F0;   // import
constexpr u32 kTable_LuaObjectHolder = 0xD18784;   // table of functions
constexpr u32 kTable_PlayerProfile = 0xCE3784;   // table of functions
constexpr u32 kTable_WatchList = 0xD18C24;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Battlestations_Pacific = 0xD15AF0;   // "\Battlestations-Pacific"
constexpr u32 kText_Language = 0xD15F1C;   // "Language"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = 0xD15E24;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_english = 0xD15B14;   // "english"
constexpr u32 kText_french = 0xCE432C;   // "french"
constexpr u32 kText_german = 0xCE4308;   // "german"
constexpr u32 kText_italian = 0xCE4324;   // "italian"
constexpr u32 kText_language = 0xD15E18;   // "language"
constexpr u32 kText_options_txt = 0xD15AE0;   // "\options.txt"
constexpr u32 kText_rt = 0xD15F28;   // "rt"
constexpr u32 kText_spanish = 0xCE431C;   // "spanish"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_F899EC = global<s32>(0xF899EC);
inline s32& g_109CE90 = global<s32>(0x109CE90);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RandomThreads_UnregisterCurrent() { return callVia<s32>(k3_00BD3050, 0xBD3050, 0); }
inline Object_8* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_8*>(k3_00BEF6D0, 0xBEF6D0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(0xBF838E, 0, {a1, a2}); }
inline s32 unmatched(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB483, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB636(Word a1) { return call<s32>(0xBFB636, 0, {a1}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(0xBFB72B, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, 0x439000, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline Object_24* function_5827A0() { return call<Object_24*>(0x5827A0, 0); }
inline Object_19* function_5827F0() { return call<Object_19*>(0x5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58AD40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_58D4B0(Word self, Word a1) { return call<s32>(0x58D4B0, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x591A30, self, {a1, a2, a3, a4, a5}); }
inline s32 function_591D90(Word self, Word a1) { return call<s32>(0x591D90, self, {a1}); }
inline MemoryStream* MemoryBacking_Construct(Word self, Word a1) { return callVia<MemoryStream*>(k3_008D43C0, 0x8D43C0, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline s32 SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return call<s32>(0x8D99F0, self, {a1}); }
inline s32 SceneTokenizer_Destroy(Word self) { return callVia<s32>(k3_008D9C30, 0x8D9C30, self); }
inline s32 SceneTokenizer_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x8D9F20, self, {a1, a2}); }
inline Object_15* function_90DE80(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_15*>(0x90DE80, self, {a1, a2, a3, a4}); }
inline Object_20* function_9114E0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_20*>(0x9114E0, self, {a1, a2, a3, a4}); }
inline Object_25* function_915450(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_25*>(0x915450, self, {a1, a2, a3, a4}); }
}
}
