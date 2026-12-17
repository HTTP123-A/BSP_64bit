// xshared8f7d00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared8f7d00e_types.h"

namespace game::xshared8f7d00e {
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegOpenKeyExA = game::exe::var::mission::importRegOpenKeyExA;   // import
constexpr u32 kImport_RegQueryValueExA = game::exe::var::mission::importRegQueryValueExA;   // import
constexpr u32 kImport_SHGetSpecialFolderPathA = game::exe::var::imports::specialFolder;   // import
constexpr u32 kTable_LuaObjectHolder = game::exe::vtable::ScriptHolder;   // table of functions
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kTable_WatchList = game::exe::var::rdata::rdata_D18C24;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Battlestations_Pacific = game::exe::var::text::Battlestations_Pacific;   // "\Battlestations-Pacific"
constexpr u32 kText_Language = game::exe::var::text::Language;   // "Language"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = game::exe::var::text::SOFTWARE_Eidos_Battlestations_Pacific;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_english = game::exe::var::text::english;   // "english"
constexpr u32 kText_french = game::exe::var::text::french;   // "french"
constexpr u32 kText_german = game::exe::var::text::german;   // "german"
constexpr u32 kText_italian = game::exe::var::text::italian;   // "italian"
constexpr u32 kText_language = game::exe::var::text::language;   // "language"
constexpr u32 kText_options_txt = game::exe::var::text::options_txt_D15AE0;   // "\options.txt"
constexpr u32 kText_rt = game::exe::var::text::rt;   // "rt"
constexpr u32 kText_spanish = game::exe::var::text::spanish;   // "spanish"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline s32& g_F899EC = global<s32>(game::exe::var::singleton::keptAt4);
inline s32& g_109CE90 = global<s32>(game::exe::var::singleton::keptAt3);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RandomThreads_UnregisterCurrent() { return callVia<s32>(k3_00BD3050, game::exe::fn::shared::threadEnds, 0); }
inline Object_8* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_8*>(k3_00BEF6D0, game::exe::fn::files::BSP_MemoryStream_CreateFromBacking, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline s32 fopen(Word a1, Word a2) { return call<s32>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 unmatched(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::readFromFile, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB636(Word a1) { return call<s32>(game::exe::fn::mission::placeInFile, 0, {a1}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::mission::seekFile, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline s32 destroy_cstring_key(Word self) { return callVia<s32>(k3_00439000, game::exe::fn::other::destroy_cstring_key_00439000, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline Object_24* function_5827A0() { return callVia<Object_24*>(k3_005827A0, game::exe::fn::other::fn_5827A0, 0); }
inline Object_19* function_5827F0() { return callVia<Object_19*>(k3_005827F0, game::exe::fn::other::fn_5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AD40, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_58D4B0(Word self, Word a1) { return callVia<s32>(k3_0058D4B0, game::exe::fn::other::fn_58D4B0, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00591A30, game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591a30, self, {a1, a2, a3, a4, a5}); }
inline s32 function_591D90(Word self, Word a1) { return callVia<s32>(k3_00591D90, game::exe::fn::other::fn_591D90, self, {a1}); }
inline MemoryStream* MemoryBacking_Construct(Word self, Word a1) { return callVia<MemoryStream*>(k3_008D43C0, game::exe::fn::other::BSP_MemoryBacking_Construct, self, {a1}); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline s32 SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return callVia<s32>(k3_008D99F0, game::exe::fn::other::BSP_SceneTokenizer_ReadNonemptyString, self, {a1}); }
inline s32 SceneTokenizer_Destroy(Word self) { return callVia<s32>(k3_008D9C30, game::exe::fn::other::BSP_SceneTokenizer_Destroy, self); }
inline s32 SceneTokenizer_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D9F20, game::exe::fn::files::BSP_SceneTokenizer_ConstructFromStream, self, {a1, a2}); }
inline Object_15* function_90DE80(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_0090DE80, game::exe::fn::other::fn_90DE80, self, {a1, a2, a3, a4}); }
inline Object_20* function_9114E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_20*>(k3_009114E0, game::exe::fn::other::fn_9114E0, self, {a1, a2, a3, a4}); }
inline Object_25* function_915450(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_25*>(k3_00915450, game::exe::fn::other::fn_915450, self, {a1, a2, a3, a4}); }
}
}
