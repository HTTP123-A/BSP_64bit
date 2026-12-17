// xmenu673a10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu673a10f_types.h"

namespace game::xmenu673a10f {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
constexpr u32 kText_pge = game::exe::var::text::pge;   // "pge"
constexpr u32 kText_spawned = game::exe::var::text::spawned;   // " spawned."
constexpr u32 kText_supportmanager = game::exe::var::text::supportmanager;   // "[supportmanager]"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F89B3C = global<s32>(game::exe::var::units::spawnManager);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, game::exe::fn::entity::isAliveAndVisible, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, game::exe::fn::menu::fn_5AAAF0, self, {a1}); }
inline Object_2* function_6534C0(Word self) { return callVia<Object_2*>(k3_006534C0, game::exe::fn::other::fn_6534C0, self); }
inline Object_27* function_6534E0(Word self, Word a1) { return callVia<Object_27*>(k3_006534E0, game::exe::fn::menu::fn_6534E0, self, {a1}); }
inline s32 function_654D50(Word self) { return callVia<s32>(k3_00654D50, game::exe::fn::other::fn_654D50, self); }
inline s32 function_654F20(Word self) { return callVia<s32>(k3_00654F20, game::exe::fn::other::fn_654F20, self); }
inline SessionMessage* SessionMessage130_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<SessionMessage*>(k3_00656280, game::exe::fn::network::BSP_SessionMessage130_Construct, self, {a1, a2, a3, a4, a5}); }
inline SessionMessage* SessionMessageA8_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00656570, game::exe::fn::network::BSP_SessionMessageA8_Construct, self, {a1, a2}); }
inline SessionMessage* SessionMessageA9_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00656670, game::exe::fn::network::BSP_SessionMessageA9_Construct, self, {a1, a2}); }
inline s32 function_6582D0(Word self) { return callVia<s32>(k3_006582D0, game::exe::fn::other::fn_6582D0, self); }
inline Ref<Session>* function_658A60(Word self) { return callVia<Ref<Session>*>(k3_00658A60, game::exe::fn::menu::fn_658A60, self); }
inline char* function_659B40() { return callVia<char*>(k3_00659B40, game::exe::fn::other::fn_659B40, 0); }
inline char* function_659DF0() { return callVia<char*>(k3_00659DF0, game::exe::fn::other::fn_659DF0, 0); }
inline Object_22* STL_Tree_Find_65B0F0(Word self, Word a1, Word a2) { return callVia<Object_22*>(k3_0065B0F0, game::exe::fn::other::STL_Tree_Find_0065B0F0, self, {a1, a2}); }
inline Object_18* STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<Object_18*>(k3_0065B160, game::exe::fn::other::STL_Tree_Find_0065B160, self, {a1, a2}); }
inline s32 AirOpsSlotRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0065CAF0, game::exe::fn::planes::copySlot, self, {a1}); }
inline s32 function_65CE20(Word self, Word a1) { return callVia<s32>(k3_0065CE20, game::exe::fn::other::fn_65CE20, self, {a1}); }
inline s32 function_65CFC0(Word self, Word a1) { return callVia<s32>(k3_0065CFC0, game::exe::fn::other::fn_65CFC0, self, {a1}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, game::exe::fn::sound::BSP_SupportManager_PlayUnavailableSound, self); }
inline s32 HudSupportManager_PlaySound(Word self) { return callVia<s32>(k3_0065F560, game::exe::fn::hud::BSP_HudSupportManager_PlaySound, self); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006641B0, game::exe::fn::other::fn_6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00664450, game::exe::fn::other::fn_664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665040(Word self, Word a1) { return callVia<s32>(k3_00665040, game::exe::fn::other::fn_665040, self, {a1}); }
inline s32 function_665340(Word self, Word a1) { return callVia<s32>(k3_00665340, game::exe::fn::other::fn_665340, self, {a1}); }
inline s32 function_665EB0(Word self) { return callVia<s32>(k3_00665EB0, game::exe::fn::other::fn_665EB0, self); }
inline s32 function_667C90(Word self, Word a1) { return callVia<s32>(k3_00667C90, game::exe::fn::menu::fn_667C90, self, {a1}); }
inline s32 function_667D30(Word self) { return callVia<s32>(k3_00667D30, game::exe::fn::menu::fn_667D30, self); }
inline s32* function_667D60(Word self, Word a1) { return callVia<s32*>(k3_00667D60, game::exe::fn::menu::fn_667D60, self, {a1}); }
inline s32* STL_Map_U16Int_Subscript(Word self, Word a1) { return callVia<s32*>(k3_00667EB0, game::exe::fn::script::STL_Map_U16Int_Subscript_00667eb0, self, {a1}); }
inline s32* function_667FB0(Word self, Word a1) { return callVia<s32*>(k3_00667FB0, game::exe::fn::menu::fn_667FB0, self, {a1}); }
inline s32 StringVectorHolder_Destruct(Word self) { return callVia<s32>(k3_006683D0, game::exe::fn::other::BSP_StringVectorHolder_Destruct_006683D0, self); }
inline s32 STL_Tree_Construct(Word self) { return callVia<s32>(k3_00668480, game::exe::fn::other::STL_Tree_Construct_00668480, self); }
inline s32 function_6684C0(Word self) { return callVia<s32>(k3_006684C0, game::exe::fn::menu::fn_6684C0, self); }
inline s32 IntMapRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00669350, game::exe::fn::other::BSP_IntMapRecord_Assign_00669350, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00669CF0, game::exe::fn::other::STL_Vector_Assign_00669CF0, self, {a1}); }
inline Object_2* STL_Map_U16Map_Subscript_66E610(Word self, Word a1) { return callVia<Object_2*>(k3_0066E610, game::exe::fn::script::STL_Map_U16Map_Subscript_0066e610, self, {a1}); }
inline IntMapRecord* STL_Map_U16Map_Subscript(Word self, Word a1) { return callVia<IntMapRecord*>(k3_0066FC30, game::exe::fn::script::STL_Map_U16Map_Subscript_0066fc30, self, {a1}); }
inline s32 function_66FDD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0066FDD0, game::exe::fn::other::fn_66FDD0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66FEA0(Word self, Word a1) { return callVia<s32>(k3_0066FEA0, game::exe::fn::other::fn_66FEA0, self, {a1}); }
inline s32 function_6724E0(Word self, Word a1) { return callVia<s32>(k3_006724E0, game::exe::fn::other::fn_6724E0, self, {a1}); }
inline s32 function_6BA4B0(Word self, Word a1) { return callVia<s32>(k3_006BA4B0, game::exe::fn::menu::fn_6BA4B0, self, {a1}); }
inline s32 AirOpsSlotRecord_Destruct(Word self) { return callVia<s32>(k3_006BC690, game::exe::fn::other::BSP_AirOpsSlotRecord_Destruct, self); }
inline s32 AirOps_StockCount(Word self, Word a1) { return callVia<s32>(k3_006BF310, game::exe::fn::other::BSP_AirOps_StockCount, self, {a1}); }
inline s32 thunk_BSP_AirOps_FillSlot(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C4780, game::exe::fn::script::fillSlotCall, self, {a1, a2, a3}); }
inline s32 AirOpsSlot_SetTarget(Word self, Word a1) { return callVia<s32>(k3_006C4F70, game::exe::fn::ai::BSP_AirOpsSlot_SetTarget, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline Object_28* Shipyard_CopyStockRecord(Word self, Word a1, Word a2) { return callVia<Object_28*>(k3_00848D70, game::exe::fn::ships::BSP_Shipyard_CopyStockRecord, self, {a1, a2}); }
inline s32 SupportSite_SquadSizeForClass(Word self, Word a1) { return callVia<s32>(k3_0084CF80, game::exe::fn::other::BSP_SupportSite_SquadSizeForClass, self, {a1}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
inline s32 MissionScoring_SpawnAwards(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_MissionScoring_SpawnAwards, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, game::exe::fn::mission::supportPoints, self); }
inline s32 spawn_manager_send_single(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0094C900, game::exe::fn::other::spawn_manager_send_single_0094c900, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
