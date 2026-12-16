// xships953f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships953f60e_types.h"

namespace game::xships953f60e {
constexpr u32 kFunction_ObserverSlot_Construct = game::exe::fn::other::BSP_ObserverSlot_Construct_004c2d40;
constexpr u32 kFunction_UnitGunneryCategoryHeader_Construct = game::exe::fn::weapons::BSP_UnitGunneryCategoryHeader_Construct;
constexpr u32 kFunction_thunk_BSP_GunCategoryList_Clear = game::exe::fn::weapons::thunk_BSP_GunCategoryList_Clear;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = game::exe::fn::other::thunk_BSP_ObserverLink_DestroyBase_004bd350;
constexpr u32 kTable_UnitGameObject = game::exe::var::rdata::rdata_D1A578;   // table of functions
constexpr u32 kTable_UnitGameObject_ = game::exe::var::rdata::rdata_D1A698;   // table of functions
constexpr u32 kTable_UnitGameObject__ = game::exe::var::rdata::rdata_D1A680;   // table of functions
constexpr u32 kTable_UnitGameObject___ = game::exe::var::rdata::rdata_D1A678;   // table of functions
constexpr u32 kTable_UnitGameObject____ = game::exe::var::rdata::rdata_D1A674;   // table of functions
constexpr u32 kTable_UnitGameObject_____ = game::exe::var::rdata::rdata_D1A66C;   // table of functions
constexpr u32 kTable_UnitGameObject______ = game::exe::var::rdata::rdata_D1A654;   // table of functions
constexpr u32 kTable_UnitGameObject_______ = game::exe::var::rdata::rdata_D1A650;   // table of functions
constexpr u32 kTable_VehicleClass = game::exe::var::rdata::rdata_D1A9DC;   // table of functions
constexpr u32 kTable_VehicleClass_ = game::exe::var::rdata::rdata_D1A9D8;   // table of functions
constexpr u32 kText_MShipyard = game::exe::var::text::MShipyard;   // "MShipyard"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 Gun_ReleasePlayerControl(Word self) { return callVia<s32>(k3_00729F70, game::exe::fn::weapons::BSP_Gun_ReleasePlayerControl, self); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, game::exe::fn::other::BSP_VehicleClass_ConstructBase, self); }
inline s32 UnitTickableEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0087B670, game::exe::fn::weaponPart::construct, self, {a1}); }
inline s32 device_list_first(Word self, Word a1, Word a2) { return callVia<s32>(k3_00952080, game::exe::fn::gunGroups::first, self, {a1, a2}); }
inline s32 device_list_next(Word self, Word a1, Word a2) { return callVia<s32>(k3_009520E0, game::exe::fn::gunGroups::next, self, {a1, a2}); }
}
}
