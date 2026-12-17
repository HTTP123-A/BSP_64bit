// xscene8dfc00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene8dfc00e_types.h"

namespace game::xscene8dfc00e {
constexpr u32 kTable_CommandBuildingPowerupBinding = game::exe::var::rdata::rdata_D16194;   // table of functions
constexpr u32 kTable_MapPingList = game::exe::var::rdata::rdata_D16168;   // table of functions
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_13>& g_F89A54 = global<Ref<Object_13>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_13>& g_F89AA8 = global<Ref<Object_13>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_22* SoundRequestQueue_GetSingleton(Word self) { return callVia<Object_22*>(k3_004C1B90, game::exe::fn::sound::requests, self); }
inline s32 MarkerGroupVector_Clear(Word self, Word a1) { return callVia<s32>(k3_006D6010, game::exe::fn::other::BSP_MarkerGroupVector_Clear, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 Shipyard_CollectLiveHangarObjects(Word self, Word a1) { return callVia<s32>(k3_00848410, game::exe::fn::ships::BSP_Shipyard_CollectLiveHangarObjects, self, {a1}); }
inline s32 SessionMessage58_Destroy(Word self) { return callVia<s32>(k3_008DCB40, game::exe::fn::network::BSP_SessionMessage58_Destroy, self); }
inline s32 SessionMessage58_ConstructObjRemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DD820, game::exe::fn::network::BSP_SessionMessage58_ConstructObjRemoveEntity, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitFromNamedObjective(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF400, game::exe::fn::script::BSP_ObjectiveSet_RemoveUnitFromNamedObjective, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DFC00, game::exe::fn::mission::removeUnitOrGroup, self, {a1, a2}); }
inline s32 function_8E28F0() { return callVia<s32>(k3_008E28F0, game::exe::fn::other::fn_8E28F0, 0); }
inline s32 function_8E2910(Word self) { return callVia<s32>(k3_008E2910, game::exe::fn::other::fn_8E2910, self); }
inline Object_14* function_8E2B40(Word a1, Word a2, Word a3) { return callVia<Object_14*>(k3_008E2B40, game::exe::fn::scene::fn_8E2B40, 0, {a1, a2, a3}); }
inline s32 function_8E2C80(Word self, Word a1) { return callVia<s32>(k3_008E2C80, game::exe::fn::other::fn_8E2C80, self, {a1}); }
inline s32 function_8E2D60(Word self, Word a1) { return callVia<s32>(k3_008E2D60, game::exe::fn::scene::fn_8E2D60, self, {a1}); }
}
}
