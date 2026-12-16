// xshared990d60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared990d60e_types.h"

namespace game::xshared990d60e {
constexpr u32 kTable_BotApproachLand = 0xD1FDB8;   // table of functions
constexpr u32 kTable_BotCondition = 0xD05840;   // table of functions
constexpr u32 kTable_ContentPackageList = 0xD1D75C;   // table of functions
constexpr u32 kTable_SystemOptions = 0xD1D208;   // table of functions
constexpr u32 kText_LAND = 0xD20008;   // "LAND"
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, 0x98E250, self); }
inline s32 std_basic_ifstream_dtor(Word self) { return call<s32>(0x991310, self); }
inline Object_5* std_use_facet(Word a1) { return callVia<Object_5*>(k3_00991D60, 0x991D60, 0, {a1}); }
inline s32 DownloadManagerBase_Destruct(Word self) { return call<s32>(0x9945E0, self); }
inline s32 ContentPackageArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00994920, 0x994920, self, {a1}); }
inline s32 ContentPackageArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_00994A00, 0x994A00, self, {a1}); }
inline s32 ContentPackageArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00994A80, 0x994A80, self, {a1}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(0xBF5EC3, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
}
}
