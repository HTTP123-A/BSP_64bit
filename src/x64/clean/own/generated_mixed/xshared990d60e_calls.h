// xshared990d60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared990d60e_types.h"

namespace game::xshared990d60e {
constexpr u32 kTable_BotApproachLand = game::exe::var::rdata::rdata_D1FDB8;   // table of functions
constexpr u32 kTable_BotCondition = game::exe::var::rdata::rdata_D05840;   // table of functions
constexpr u32 kTable_ContentPackageList = game::exe::var::rdata::rdata_D1D75C;   // table of functions
constexpr u32 kTable_SystemOptions = game::exe::var::rdata::rdata_D1D208;   // table of functions
constexpr u32 kText_LAND = game::exe::var::text::LAND;   // "LAND"
namespace exe {
inline s32 function_98E250(Word self) { return callVia<s32>(k3_0098E250, game::exe::fn::scene::fn_98E250, self); }
inline s32 std_basic_ifstream_dtor(Word self) { return callVia<s32>(k3_00991310, game::exe::fn::files::std_basic_ifstream_dtor_00991310, self); }
inline Object_5* std_use_facet(Word a1) { return callVia<Object_5*>(k3_00991D60, game::exe::fn::other::std_use_facet_00991d60, 0, {a1}); }
inline s32 DownloadManagerBase_Destruct(Word self) { return callVia<s32>(k3_009945E0, game::exe::fn::other::BSP_DownloadManagerBase_Destruct, self); }
inline s32 ContentPackageArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00994920, game::exe::fn::other::BSP_ContentPackageArray_Reserve, self, {a1}); }
inline s32 ContentPackageArray_PushBack(Word self, Word a1) { return callVia<s32>(k3_00994A00, game::exe::fn::other::BSP_ContentPackageArray_PushBack, self, {a1}); }
inline s32 ContentPackageArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00994A80, game::exe::fn::other::BSP_ContentPackageArray_Resize, self, {a1}); }
inline s32 function_BF5EC3(Word a1) { return call<s32>(game::exe::fn::other::fn_BF5EC3, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
}
}
