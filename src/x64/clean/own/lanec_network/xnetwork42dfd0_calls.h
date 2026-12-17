// xnetwork42dfd0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork42dfd0_types.h"

namespace game::xnetwork42dfd0 {
constexpr u32 kImport_xlive_71 = game::exe::var::import::xlive_ordinal_71;   // import
constexpr u32 kImport_xlive_78 = game::exe::var::import::xlive_ordinal_78;   // import
constexpr u32 kTable_BomberViewCamera = game::exe::var::rdata::rdata_CEC5F0;   // table of functions
constexpr u32 kTable_BomberViewCamera_ = game::exe::var::rdata::rdata_CEC5D8;   // table of functions
constexpr u32 kTable_BomberViewCamera__ = game::exe::var::rdata::rdata_CEC5D0;   // table of functions
constexpr u32 kTable_BomberViewCamera___ = game::exe::var::rdata::rdata_CEC5B8;   // table of functions
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_40>& g_E198C4 = global<Ref<Object_40>>(game::exe::var::view);
namespace exe {
inline ShipCamera* operator_new(Word a1) { return call<ShipCamera*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 ShipCamera_CopyState(Word self, Word a1) { return callVia<s32>(k3_0042DC20, game::exe::fn::ships::BSP_ShipCamera_CopyState, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, game::exe::fn::ai::BSP_CameraMover_SetTarget, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline s32 ShipCamera_ConstructBase(Word self) { return callVia<s32>(k3_00519290, game::exe::fn::ships::BSP_ShipCamera_ConstructBase, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return callVia<s32>(k3_0051E730, game::exe::fn::weaponGroups::aimBinoculars, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return callVia<s32>(k3_0051E8E0, game::exe::fn::binoculars::reset, self); }
inline s32 function_57F5F0(Word self) { return callVia<s32>(k3_0057F5F0, game::exe::fn::other::fn_57F5F0, self); }
inline Object_53* function_659B40() { return callVia<Object_53*>(k3_00659B40, game::exe::fn::other::fn_659B40, 0); }
inline Object_12* function_659BE0(Word a1, Word a2, Word a3) { return callVia<Object_12*>(k3_00659BE0, game::exe::fn::menu::fn_659BE0, 0, {a1, a2, a3}); }
inline Object_28* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_0065CD40, game::exe::fn::other::STL_Tree_Find_0065CD40, self, {a1, a2}); }
inline s32 function_662FB0(Word self, Word a1) { return callVia<s32>(k3_00662FB0, game::exe::fn::other::fn_662FB0, self, {a1}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665040(Word self, Word a1) { return callVia<s32>(k3_00665040, game::exe::fn::other::fn_665040, self, {a1}); }
inline Object_58* function_66E770(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_58*>(k3_0066E770, game::exe::fn::scene::fn_66E770, self, {a1, a2, a3, a4}); }
inline Object_1* function_6876D0(Word self) { return callVia<Object_1*>(k3_006876D0, game::exe::fn::other::fn_6876D0, self); }
inline Object_1* function_687BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_1*>(k3_00687BD0, game::exe::fn::network::fn_687BD0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_687D80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00687D80, game::exe::fn::other::fn_687D80, 0, {a1, a2, a3}); }
inline s32 function_687FA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00687FA0, game::exe::fn::network::fn_687FA0, 0, {a1, a2, a3}); }
inline Object_1* function_6880A0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_006880A0, game::exe::fn::other::fn_6880A0, self, {a1, a2, a3}); }
inline Object_1* function_688190(Word self, Word a1, Word a2, Word a3) { return callVia<Object_1*>(k3_00688190, game::exe::fn::other::fn_688190, self, {a1, a2, a3}); }
inline s32 function_688310() { return callVia<s32>(k3_00688310, game::exe::fn::network::fn_688310, 0); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, game::exe::fn::ships::fn_8484A0, self, {a1}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
}
}
