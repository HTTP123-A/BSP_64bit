// xmission735b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission735b40e_types.h"

namespace game::xmission735b40e {
constexpr u32 kTable_GameEmbeddedState = game::exe::var::rdata::rdata_D039CC;   // table of functions
constexpr u32 kTable_MetricsStaticPool = game::exe::var::rdata::rdata_D0127C;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = game::exe::var::rdata::rdata_D24F84;   // table of functions
constexpr u32 kText__1frame = game::exe::var::text::n1frame;   // "1frame"
constexpr u32 kText_auto = game::exe::var::text::auto_;   // "auto"
constexpr u32 kText_cachedload = game::exe::var::text::cachedload;   // "cachedload"
constexpr u32 kText_classes = game::exe::var::text::classes;   // "classes"
constexpr u32 kText_connectport = game::exe::var::text::connectport;   // "connectport:"
constexpr u32 kText_debug = game::exe::var::text::debug;   // "debug:"
constexpr u32 kText_filelog = game::exe::var::text::filelog;   // "filelog"
constexpr u32 kText_fixfps = game::exe::var::text::fixfps;   // "fixfps"
constexpr u32 kText_freecam = game::exe::var::text::freecam;   // "freecam"
constexpr u32 kText_ip = game::exe::var::text::ip;   // "ip:"
constexpr u32 kText_localport = game::exe::var::text::localport;   // "localport:"
constexpr u32 kText_memlimit = game::exe::var::text::memlimit;   // "memlimit"
constexpr u32 kText_mpak = game::exe::var::text::mpak_CFEC0C;   // "mpak"
constexpr u32 kText_nomemlimit = game::exe::var::text::nomemlimit;   // "nomemlimit"
constexpr u32 kText_nozip = game::exe::var::text::nozip;   // "nozip"
constexpr u32 kText_scenes = game::exe::var::text::scenes;   // "scenes"
constexpr u32 kText_test = game::exe::var::text::test;   // "test"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CFF164;   // " \n\r"
inline u8& g_E0A538 = global<u8>(game::exe::var::data::data_E0A538);
inline u8& g_E0AF14 = global<u8>(game::exe::var::data::data_E0AF14);
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline Ref<Object_22>& g_E19A70 = global<Ref<Object_22>>(game::exe::var::data::data_E19A70);
inline u8& g_E1AE75 = global<u8>(game::exe::var::menu::quitAnswerValue);
inline u8& g_E1AE76 = global<u8>(game::exe::var::data::data_E1AE76);
inline u8& g_E1AE77 = global<u8>(game::exe::var::data::data_E1AE77);
inline s32& g_E1AE78 = global<s32>(game::exe::var::data::data_E1AE78);
inline u8& g_E1AE80 = global<u8>(game::exe::var::data::data_E1AE80);
inline u8& g_E1AE81 = global<u8>(game::exe::var::data::data_E1AE81);
inline s32& g_F1AF30 = global<s32>(game::exe::var::data::data_F1AF30);
inline s32& g_F1AF34 = global<s32>(game::exe::var::data::data_F1AF34);
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(game::exe::fn::other::fn_A51E70, 0, {a1}); }
inline s32 function_A54040(Word self) { return call<s32>(game::exe::fn::other::fn_A54040, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, game::exe::fn::other::BSP_LegacySboString_Destroy, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 LegacySboString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004116A0, game::exe::fn::other::BSP_LegacySboString_CopyConstruct, self, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 AutoTest_SelectMpakClasses(Word self) { return callVia<s32>(k3_00425560, game::exe::fn::files::BSP_AutoTest_SelectMpakClasses, self); }
inline s32 AutoTest_SelectMpakScenes(Word self) { return callVia<s32>(k3_00425570, game::exe::fn::files::BSP_AutoTest_SelectMpakScenes, self); }
inline s32 AutoTest_ParseTestName(Word self, Word a1) { return callVia<s32>(k3_004278A0, game::exe::fn::other::BSP_AutoTest_ParseTestName, self, {a1}); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return callVia<u32>(k3_004B3FC0, game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {a1, a2, a3}); }
inline bool function_4B5970(Word self, Word a1) { return callVia<bool>(k3_004B5970, game::exe::fn::other::fn_4B5970, self, {a1}); }
inline s32 function_4BCDF0(Word self) { return callVia<s32>(k3_004BCDF0, game::exe::fn::menu::fn_4BCDF0, self); }
inline Object_9* function_4BCE20(Word self) { return call<Object_9*>(game::exe::fn::other::fn_4BCE20, self); }
inline s32 function_4BCE50(Word self) { return callVia<s32>(k3_004BCE50, game::exe::fn::mission::fn_4BCE50, self); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004BEB60, game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, self, {a1, a2, a3, a4}); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool CommandLine_MatchesToken(Word a1, Word a2) { return callVia<bool>(k3_004C2DF0, game::exe::fn::other::BSP_CommandLine_MatchesToken, 0, {a1, a2}); }
inline s32 function_4C44D0(Word self, Word a1) { return callVia<s32>(k3_004C44D0, game::exe::fn::menu::fn_4C44D0, self, {a1}); }
inline LegacySboString* STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<LegacySboString*>(k3_004CDBE0, game::exe::fn::other::STL_LegacySboString_ConstructSubstring_004cdbe0, self, {a1, a2, a3}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 GameEmbedded_ClearEntries(Word self) { return callVia<s32>(k3_0076DB20, game::exe::fn::other::BSP_GameEmbedded_ClearEntries, self); }
inline s32 GamePeerPairs_Construct(Word self) { return callVia<s32>(k3_00778610, game::exe::fn::network::BSP_GamePeerPairs_Construct_00778610, self); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return callVia<s32>(k3_007849C0, game::exe::fn::network::BSP_GamePeer_FlushMatchingRecords, self); }
inline s32 GamePeerRows_Construct(Word self) { return callVia<s32>(k3_00786A80, game::exe::fn::network::BSP_GamePeerRows_Construct_00786A80, self); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, game::exe::fn::other::split_command_line_0094ec70, self, edx_, {a1}); }
}
}
