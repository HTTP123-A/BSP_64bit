// xships748b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships748b30e_types.h"

namespace game::xships748b30e {
constexpr u32 kTable_VehicleClassCFF790 = game::exe::var::rdata::rdata_CFF790;   // table of functions
constexpr u32 kTable_VehicleClassCFF790_ = game::exe::var::rdata::rdata_CFF78C;   // table of functions
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_gameUnit = game::exe::var::text::gameUnit;   // "gameUnit"
constexpr u32 kText_gazdi = game::exe::var::text::gazdi;   // "gazdi"
constexpr u32 kText_landFort = game::exe::var::text::landFort;   // "_landFort"
constexpr u32 kText_section = game::exe::var::text::section;   // "section"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD6830, game::exe::fn::saved::readField, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_43F8E0(Word self, Word a1) { return callVia<s32>(k3_0043F8E0, game::exe::fn::script::fn_43F8E0, self, {a1}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, game::exe::fn::saved::endReader, self); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 SaveReader_ReadObserverRef(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007453C0, game::exe::fn::other::BSP_SaveReader_ReadObserverRef_007453c0, self, {a1, a2, a3}); }
inline s32 StationaryProp_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_StationaryProp_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 UnitRepairZoneSlot_Load(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00809BC0, game::exe::fn::other::BSP_UnitRepairZoneSlot_Load, self, {a1, a2, a3}); }
inline s32 WeaponDirector_VisitEnables(Word self, Word a1) { return callVia<s32>(k3_00836510, game::exe::fn::weapons::BSP_WeaponDirector_VisitEnables, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, game::exe::fn::saved::data, self, {a1}); }
inline s32 Unit_ReadCommonLuaProperties(Word self) { return callVia<s32>(k3_0095E5B0, game::exe::fn::planes::readUnitProperties, self); }
inline s32 VehicleClass_DestructBase(Word self) { return callVia<s32>(k3_0095F1C0, game::exe::fn::other::BSP_VehicleClass_DestructBase, self); }
}
}
