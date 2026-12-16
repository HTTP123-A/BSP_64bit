// xmission735b40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission735b40e_types.h"

namespace game::xmission735b40e {
constexpr u32 kTable_GameEmbeddedState = 0xD039CC;   // table of functions
constexpr u32 kTable_MetricsStaticPool = 0xD0127C;   // table of functions
constexpr u32 kTable_ZMemoryPooledObject_iostdnet = 0xD24F84;   // table of functions
constexpr u32 kText__1frame = 0xCE8158;   // "1frame"
constexpr u32 kText_auto = 0xCE80B4;   // "auto"
constexpr u32 kText_cachedload = 0xCE8168;   // "cachedload"
constexpr u32 kText_classes = 0xCFF15C;   // "classes"
constexpr u32 kText_connectport = 0xCE8100;   // "connectport:"
constexpr u32 kText_debug = 0xCE80F8;   // "debug:"
constexpr u32 kText_filelog = 0xCE8160;   // "filelog"
constexpr u32 kText_fixfps = 0xCE80E0;   // "fixfps"
constexpr u32 kText_freecam = 0xCE80E8;   // "freecam"
constexpr u32 kText_ip = 0xCE811C;   // "ip:"
constexpr u32 kText_localport = 0xCE8110;   // "localport:"
constexpr u32 kText_memlimit = 0xCE80BC;   // "memlimit"
constexpr u32 kText_mpak = 0xCFEC0C;   // "mpak"
constexpr u32 kText_nomemlimit = 0xCE80C8;   // "nomemlimit"
constexpr u32 kText_nozip = 0xCE80F0;   // "nozip"
constexpr u32 kText_scenes = 0xCE7F3C;   // "scenes"
constexpr u32 kText_test = 0xCFF154;   // "test"
constexpr u32 kText_x = 0xCFF164;   // " \n\r"
inline u8& g_E0A538 = global<u8>(0xE0A538);
inline u8& g_E0AF14 = global<u8>(0xE0AF14);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<Object_22>& g_E19A70 = global<Ref<Object_22>>(0xE19A70);
inline u8& g_E1AE75 = global<u8>(0xE1AE75);
inline u8& g_E1AE76 = global<u8>(0xE1AE76);
inline u8& g_E1AE77 = global<u8>(0xE1AE77);
inline s32& g_E1AE78 = global<s32>(0xE1AE78);
inline u8& g_E1AE80 = global<u8>(0xE1AE80);
inline u8& g_E1AE81 = global<u8>(0xE1AE81);
inline s32& g_F1AF30 = global<s32>(0xF1AF30);
inline s32& g_F1AF34 = global<s32>(0xF1AF34);
namespace exe {
inline s32 function_A51E70(Word a1) { return call<s32>(0xA51E70, 0, {a1}); }
inline s32 function_A54040(Word self) { return call<s32>(0xA54040, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline s32 LegacySboString_Destroy(Word self) { return callVia<s32>(k3_004072D0, 0x4072D0, self); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 LegacySboString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004116A0, 0x4116A0, self, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 AutoTest_SelectMpakClasses(Word self) { return callVia<s32>(k3_00425560, 0x425560, self); }
inline s32 AutoTest_SelectMpakScenes(Word self) { return callVia<s32>(k3_00425570, 0x425570, self); }
inline s32 AutoTest_ParseTestName(Word self, Word a1) { return callVia<s32>(k3_004278A0, 0x4278A0, self, {a1}); }
inline u32 STL_UnsignedByteSequence_Compare(Word a1, Word a2, Word a3) { return call<u32>(0x4B3FC0, 0, {a1, a2, a3}); }
inline bool function_4B5970(Word self, Word a1) { return call<bool>(0x4B5970, self, {a1}); }
inline s32 function_4BCDF0(Word self) { return callVia<s32>(k3_004BCDF0, 0x4BCDF0, self); }
inline Object_9* function_4BCE20(Word self) { return call<Object_9*>(0x4BCE20, self); }
inline s32 function_4BCE50(Word self) { return callVia<s32>(k3_004BCE50, 0x4BCE50, self); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4BEB60, self, {a1, a2, a3, a4}); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline bool CommandLine_MatchesToken(Word a1, Word a2) { return callVia<bool>(k3_004C2DF0, 0x4C2DF0, 0, {a1, a2}); }
inline s32 function_4C44D0(Word self, Word a1) { return call<s32>(0x4C44D0, self, {a1}); }
inline LegacySboString* STL_LegacySboString_ConstructSubstring(Word self, Word a1, Word a2, Word a3) { return call<LegacySboString*>(0x4CDBE0, self, {a1, a2, a3}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 GameEmbedded_ClearEntries(Word self) { return callVia<s32>(k3_0076DB20, 0x76DB20, self); }
inline s32 GamePeerPairs_Construct(Word self) { return callVia<s32>(k3_00778610, 0x778610, self); }
inline s32 GamePeer_FlushMatchingRecords(Word self) { return call<s32>(0x7849C0, self); }
inline s32 GamePeerRows_Construct(Word self) { return callVia<s32>(k3_00786A80, 0x786A80, self); }
inline s32 split_command_line(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0094EC70, 0x94EC70, self, edx_, {a1}); }
}
}
