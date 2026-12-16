// xshared9b34b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared9b34b0e_types.h"

namespace game::xshared9b34b0e {
constexpr u32 kTable_AutoTargetBase = game::exe::var::rdata::rdata_D21B40;   // table of functions
constexpr u32 kTable_BotApproachMoveOnPath = game::exe::var::rdata::rdata_D20838;   // table of functions
constexpr u32 kTable_BotApproachMoveTo = game::exe::var::rdata::rdata_D209CC;   // table of functions
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_D21B50;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_F8AAFC = global<s32>(game::exe::var::data::data_F8AAFC);
inline s32& g_F8BFD8 = global<s32>(game::exe::var::data::data_F8BFD8);
inline s32& g_F8BFE4 = global<s32>(game::exe::var::data::data_F8BFE4);
inline s32& g_F8C278 = global<s32>(game::exe::var::data::data_F8C278);
namespace exe {
inline s32 BotTaskLand_DestructBody(Word self) { return callVia<s32>(k3_009B3F50, game::exe::fn::ai::BSP_BotTaskLand_DestructBody, self); }
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, game::exe::fn::shared::fn_AA85B0, self, {a1}); }
inline s32 NamedPointerList_Destroy(Word self) { return callVia<s32>(k3_00AFEE90, game::exe::fn::other::BSP_NamedPointerList_Destroy, self); }
inline s32 NamedPointerListArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AFF0B0, game::exe::fn::other::BSP_NamedPointerListArray_Reserve, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
}
}
