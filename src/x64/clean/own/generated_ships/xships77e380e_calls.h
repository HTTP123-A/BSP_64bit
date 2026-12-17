// xships77e380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships77e380e_types.h"

namespace game::xships77e380e {
constexpr u32 kFunction_ReconDetectionRecord_Destruct = game::exe::fn::other::BSP_ReconDetectionRecord_Destruct;
constexpr u32 kTable_ShipyardCamera = game::exe::var::rdata::rdata_D044B8;   // table of functions
constexpr u32 kTable_ShipyardCamera_ = game::exe::var::rdata::rdata_D0449C;   // table of functions
constexpr u32 kTable_ShipyardCamera__ = game::exe::var::rdata::rdata_D04494;   // table of functions
constexpr u32 kTable_ShipyardCamera___ = game::exe::var::rdata::rdata_D0447C;   // table of functions
constexpr u32 kTable_UnitOwnerEntity = game::exe::var::rdata::rdata_D03E80;   // table of functions
constexpr u32 kTable_UnitOwnerEntity_ = game::exe::var::rdata::rdata_D03E68;   // table of functions
constexpr u32 kTable_UnitOwnerEntity__ = game::exe::var::rdata::rdata_D03E60;   // table of functions
constexpr u32 kTable_UnitOwnerEntity___ = game::exe::var::rdata::rdata_D03E5C;   // table of functions
constexpr u32 kTable_UnitOwnerEntity____ = game::exe::var::rdata::rdata_D03E54;   // table of functions
constexpr u32 kText_Invincible = game::exe::var::planes::nameInvincible;   // "Invincible"
constexpr u32 kText_OwnerPlayer = game::exe::var::planes::nameOwnerPlayer;   // "OwnerPlayer"
inline u8& g_E0AF20 = global<u8>(game::exe::var::unitLife::deathsAreSent);
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline Ref<Object_9>& g_F87198 = global<Ref<Object_9>>(game::exe::var::data::data_F87198);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 CameraMover_ConstructBase(Word self) { return callVia<s32>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_10* function_4C2220(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_004C2220, game::exe::fn::shared::makeUnitNode, 0, {a1, a2, a3}); }
inline s32 NativeUnitRegistry_GrowCount(Word self, Word a1) { return callVia<s32>(k3_004CEE30, game::exe::fn::other::BSP_NativeUnitRegistry_GrowCount, self, {a1}); }
inline s32 ObserverMember9348_Destruct(Word self) { return callVia<s32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline s32 SessionMessage_ConstructEntityRelease(Word self, Word a1) { return callVia<s32>(k3_00779780, game::exe::fn::network::BSP_SessionMessage_ConstructEntityRelease, self, {a1}); }
inline s32 STL_List_Tidy(Word self) { return callVia<s32>(k3_0077B980, game::exe::fn::other::STL_List_Tidy_0077b980, self); }
inline s32 STL_List_Remove(Word self, Word a1) { return callVia<s32>(k3_0077BEA0, game::exe::fn::other::STL_List_Remove_0077bea0, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 List_Clear(Word self) { return callVia<s32>(k3_0077D930, game::exe::fn::other::BSP_List_Clear_0077d930, self); }
inline Object_13* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_13*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 Entity_InheritRaceAndActivateThunk(Word self) { return callVia<s32>(k3_009277E0, game::exe::fn::units::activateEntity, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
