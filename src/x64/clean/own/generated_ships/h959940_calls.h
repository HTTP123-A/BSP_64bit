#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h959940_types.h"

namespace game::h959940 {
constexpr u32 kFunction_thunk_BSP_GunCategoryList_Clear = game::exe::fn::weapons::thunk_BSP_GunCategoryList_Clear;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = game::exe::fn::other::thunk_BSP_ObserverLink_DestroyBase_004bd350;
constexpr u32 kTable_UnitGameObject = game::exe::var::rdata::rdata_D1A698;   // table of functions
constexpr u32 kTable_UnitGameObject_ = game::exe::var::rdata::rdata_D1A680;   // table of functions
constexpr u32 kTable_UnitGameObject__ = game::exe::var::rdata::rdata_D1A678;   // table of functions
constexpr u32 kTable_UnitGameObject___ = game::exe::var::rdata::rdata_D1A674;   // table of functions
constexpr u32 kTable_UnitGameObject____ = game::exe::var::rdata::rdata_D1A66C;   // table of functions
constexpr u32 kTable_UnitGameObject_____ = game::exe::var::rdata::rdata_D1A654;   // table of functions
constexpr u32 kTable_UnitGameObject______ = game::exe::var::rdata::rdata_D1A650;   // table of functions
inline Ref<CountedObject>& g_E188DC = global<Ref<CountedObject>>(game::exe::var::shipUnit::controlledUnit);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { return call<bool>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, game::exe::fn::other::BSP_UnitTickableEntity_Destruct, self); }
inline s32 GunCategoryList_Clear(Word self) { return callVia<s32>(k3_00955EB0, game::exe::fn::weapons::BSP_GunCategoryList_Clear, self); }
}
}
