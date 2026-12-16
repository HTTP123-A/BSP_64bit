// xships953f60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships953f60e_types.h"

namespace game::xships953f60e {
constexpr u32 kFunction_ObserverSlot_Construct = 0x4C2D40;
constexpr u32 kFunction_UnitGunneryCategoryHeader_Construct = 0x952640;
constexpr u32 kFunction_thunk_BSP_GunCategoryList_Clear = 0x957080;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = 0x4BD350;
constexpr u32 kTable_UnitGameObject = 0xD1A578;   // table of functions
constexpr u32 kTable_UnitGameObject_ = 0xD1A698;   // table of functions
constexpr u32 kTable_UnitGameObject__ = 0xD1A680;   // table of functions
constexpr u32 kTable_UnitGameObject___ = 0xD1A678;   // table of functions
constexpr u32 kTable_UnitGameObject____ = 0xD1A674;   // table of functions
constexpr u32 kTable_UnitGameObject_____ = 0xD1A66C;   // table of functions
constexpr u32 kTable_UnitGameObject______ = 0xD1A654;   // table of functions
constexpr u32 kTable_UnitGameObject_______ = 0xD1A650;   // table of functions
constexpr u32 kTable_VehicleClass = 0xD1A9DC;   // table of functions
constexpr u32 kTable_VehicleClass_ = 0xD1A9D8;   // table of functions
constexpr u32 kText_MShipyard = 0xD1AA08;   // "MShipyard"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 Gun_ReleasePlayerControl(Word self) { return callVia<s32>(k3_00729F70, 0x729F70, self); }
inline s32 VehicleClass_ConstructBase(Word self) { return callVia<s32>(k3_00749050, 0x749050, self); }
inline s32 UnitTickableEntity_Construct(Word self, Word a1) { return callVia<s32>(k3_0087B670, 0x87B670, self, {a1}); }
inline s32 device_list_first(Word self, Word a1, Word a2) { return callVia<s32>(k3_00952080, 0x952080, self, {a1, a2}); }
inline s32 device_list_next(Word self, Word a1, Word a2) { return callVia<s32>(k3_009520E0, 0x9520E0, self, {a1, a2}); }
}
}
