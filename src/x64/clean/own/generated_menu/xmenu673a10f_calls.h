// xmenu673a10f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu673a10f_types.h"

namespace game::xmenu673a10f {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_ShipyardStockRecord = 0xCF69A8;   // table of functions
constexpr u32 kText_pge = 0xCF64D8;   // "pge"
constexpr u32 kText_spawned = 0xCF6B6C;   // " spawned."
constexpr u32 kText_supportmanager = 0xCF6B78;   // "[supportmanager]"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_F89B3C = global<s32>(0xF89B3C);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool UnitInstance_IsAliveAndVisible(Word self) { return callVia<bool>(k3_0043F080, 0x43F080, self); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE520, self, edx_, {a1, a2}); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline s32 function_5AAAF0(Word self, Word a1) { return callVia<s32>(k3_005AAAF0, 0x5AAAF0, self, {a1}); }
inline Object_2* function_6534C0(Word self) { return call<Object_2*>(0x6534C0, self); }
inline Object_27* function_6534E0(Word self, Word a1) { return callVia<Object_27*>(k3_006534E0, 0x6534E0, self, {a1}); }
inline s32 function_654D50(Word self) { return call<s32>(0x654D50, self); }
inline s32 function_654F20(Word self) { return call<s32>(0x654F20, self); }
inline SessionMessage* SessionMessage130_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<SessionMessage*>(k3_00656280, 0x656280, self, {a1, a2, a3, a4, a5}); }
inline SessionMessage* SessionMessageA8_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00656570, 0x656570, self, {a1, a2}); }
inline SessionMessage* SessionMessageA9_Construct(Word self, Word a1, Word a2) { return callVia<SessionMessage*>(k3_00656670, 0x656670, self, {a1, a2}); }
inline s32 function_6582D0(Word self) { return call<s32>(0x6582D0, self); }
inline Ref<Session>* function_658A60(Word self) { return call<Ref<Session>*>(0x658A60, self); }
inline char* function_659B40() { return call<char*>(0x659B40, 0); }
inline char* function_659DF0() { return call<char*>(0x659DF0, 0); }
inline Object_22* STL_Tree_Find_65B0F0(Word self, Word a1, Word a2) { return call<Object_22*>(0x65B0F0, self, {a1, a2}); }
inline Object_18* STL_Tree_Find(Word self, Word a1, Word a2) { return call<Object_18*>(0x65B160, self, {a1, a2}); }
inline s32 AirOpsSlotRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_0065CAF0, 0x65CAF0, self, {a1}); }
inline s32 function_65CE20(Word self, Word a1) { return call<s32>(0x65CE20, self, {a1}); }
inline s32 function_65CFC0(Word self, Word a1) { return call<s32>(0x65CFC0, self, {a1}); }
inline s32 SupportManager_PlayUnavailableSound(Word self) { return callVia<s32>(k3_0065F170, 0x65F170, self); }
inline s32 HudSupportManager_PlaySound(Word self) { return callVia<s32>(k3_0065F560, 0x65F560, self); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_664450(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x664450, self, {a1, a2, a3, a4, a5}); }
inline s32 function_665040(Word self, Word a1) { return call<s32>(0x665040, self, {a1}); }
inline s32 function_665340(Word self, Word a1) { return call<s32>(0x665340, self, {a1}); }
inline s32 function_665EB0(Word self) { return call<s32>(0x665EB0, self); }
inline s32 function_667C90(Word self, Word a1) { return callVia<s32>(k3_00667C90, 0x667C90, self, {a1}); }
inline s32 function_667D30(Word self) { return callVia<s32>(k3_00667D30, 0x667D30, self); }
inline s32* function_667D60(Word self, Word a1) { return callVia<s32*>(k3_00667D60, 0x667D60, self, {a1}); }
inline s32* STL_Map_U16Int_Subscript(Word self, Word a1) { return call<s32*>(0x667EB0, self, {a1}); }
inline s32* function_667FB0(Word self, Word a1) { return callVia<s32*>(k3_00667FB0, 0x667FB0, self, {a1}); }
inline s32 StringVectorHolder_Destruct(Word self) { return callVia<s32>(k3_006683D0, 0x6683D0, self); }
inline s32 STL_Tree_Construct(Word self) { return call<s32>(0x668480, self); }
inline s32 function_6684C0(Word self) { return callVia<s32>(k3_006684C0, 0x6684C0, self); }
inline s32 IntMapRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00669350, 0x669350, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return call<s32>(0x669CF0, self, {a1}); }
inline Object_2* STL_Map_U16Map_Subscript_66E610(Word self, Word a1) { return call<Object_2*>(0x66E610, self, {a1}); }
inline IntMapRecord* STL_Map_U16Map_Subscript(Word self, Word a1) { return call<IntMapRecord*>(0x66FC30, self, {a1}); }
inline s32 function_66FDD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x66FDD0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66FEA0(Word self, Word a1) { return call<s32>(0x66FEA0, self, {a1}); }
inline s32 function_6724E0(Word self, Word a1) { return call<s32>(0x6724E0, self, {a1}); }
inline s32 function_6BA4B0(Word self, Word a1) { return callVia<s32>(k3_006BA4B0, 0x6BA4B0, self, {a1}); }
inline s32 AirOpsSlotRecord_Destruct(Word self) { return call<s32>(0x6BC690, self); }
inline s32 AirOps_StockCount(Word self, Word a1) { return callVia<s32>(k3_006BF310, 0x6BF310, self, {a1}); }
inline s32 thunk_BSP_AirOps_FillSlot(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C4780, 0x6C4780, self, {a1, a2, a3}); }
inline s32 AirOpsSlot_SetTarget(Word self, Word a1) { return callVia<s32>(k3_006C4F70, 0x6C4F70, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline Object_28* Shipyard_CopyStockRecord(Word self, Word a1, Word a2) { return call<Object_28*>(0x848D70, self, {a1, a2}); }
inline s32 SupportSite_SquadSizeForClass(Word self, Word a1) { return call<s32>(0x84CF80, self, {a1}); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x84D560, self, {a1, a2, a3}); }
inline s32 MissionScoring_SpawnAwards(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x913AB0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline float player_support_points(Word self) { return callFloatVia(k3_00946F00, 0x946F00, self); }
inline s32 spawn_manager_send_single(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0094C900, 0x94C900, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
}
}
