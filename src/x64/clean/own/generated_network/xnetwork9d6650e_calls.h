// xnetwork9d6650e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork9d6650e_types.h"

namespace game::xnetwork9d6650e {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23BA4;   // table of functions
constexpr u32 kTable_NetworkConsoleBase = game::exe::var::rdata::rdata_D23B88;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03860;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0339C;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(game::exe::var::units::spawnManager);
inline u8& g_F8AB6A = global<u8>(game::exe::var::ai::slotsChanged);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline u32 Unit_LossCountingSlot(Word self) { return callVia<u32>(k3_009FFD20, game::exe::fn::mission::lossSlot, self); }
inline s32 function_9FFF60(Word self) { return callVia<s32>(k3_009FFF60, game::exe::fn::network::fn_9FFF60, self); }
inline NetworkConsoleBase* NetworkConsoleBase_Construct(Word self) { return callVia<NetworkConsoleBase*>(k3_00A390B0, game::exe::fn::network::BSP_NetworkConsoleBase_Construct, self); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00A3C1A0, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 NetworkConsoleSend_ReceivePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A3C3C0, game::exe::fn::network::BSP_NetworkConsoleSend_ReceivePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 function_A4D4CA() { return callVia<s32>(k3_00A4D4CA, game::exe::fn::network::fn_A4D4CA, 0); }
inline s32 function_A4D4D0(Word a1) { return callVia<s32>(k3_00A4D4D0, game::exe::fn::network::fn_A4D4D0, 0, {a1}); }
inline s32 function_A4D4D6(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D4D6, game::exe::fn::network::fn_A4D4D6, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D4DC(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D4DC, game::exe::fn::network::fn_A4D4DC, 0, {a1, a2, a3}); }
inline s32 function_A4D4E2(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D4E2, game::exe::fn::network::fn_A4D4E2, 0, {a1, a2, a3}); }
inline s32 XSocketWSAGetLastError() { return callVia<s32>(k3_00A4D4E8, game::exe::fn::other::XSocketWSAGetLastError, 0); }
inline s32 XSocketCreate(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D4EE, game::exe::fn::other::XSocketCreate, 0, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 function_4E8150(Word self) { return callVia<s32>(k3_004E8150, game::exe::fn::other::fn_4E8150, self); }
inline bool function_652A40(Word self, Word a1) { return callVia<bool>(k3_00652A40, game::exe::fn::network::fn_652A40, self, {a1}); }
inline s32 function_652A50(Word self, Word a1) { return callVia<s32>(k3_00652A50, game::exe::fn::menu::fn_652A50, self, {a1}); }
inline Ref<Object_11>* function_6599C0() { return callVia<Ref<Object_11>*>(k3_006599C0, game::exe::fn::other::fn_6599C0, 0); }
inline s32 STL_List_ClearNested(Word self) { return callVia<s32>(k3_006654C0, game::exe::fn::other::STL_List_ClearNested_006654C0, self); }
inline s32 SupportSites_CollectNonEmpty(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0066E590, game::exe::fn::supportSites::collectNonEmpty, self, edx_, {a1}); }
inline s32 InGameInterface_CollapseLevel3WhenSpectating(Word self, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_InGameInterface_CollapseLevel3WhenSpectating, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionTarget_Destroy(Word self) { return callVia<s32>(k3_00783B90, game::exe::fn::ai::BSP_SessionTarget_Destroy, self); }
inline s32 SupportSite_BuildSupplyClassList(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0084D560, game::exe::fn::supportSite::buildSupplyClassList, self, {a1, a2, a3}); }
inline float SpawnManager_SumRequestValue(Word self, Word a1) { return callFloatVia(k3_00946970, game::exe::fn::spawnManager::sumRequestValue, self, {a1}); }
inline s32 spawn_manager_send_single(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callVia<s32>(k3_0094C900, game::exe::fn::other::spawn_manager_send_single_0094c900, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline Object_2* VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<Object_2*>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
