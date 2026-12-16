#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h959940_types.h"

namespace game::h959940 {
constexpr u32 kFunction_thunk_BSP_GunCategoryList_Clear = 0x957080;
constexpr u32 kFunction_thunk_BSP_ObserverLink_DestroyBase = 0x4BD350;
constexpr u32 kTable_UnitGameObject = 0xD1A698;   // table of functions
constexpr u32 kTable_UnitGameObject_ = 0xD1A680;   // table of functions
constexpr u32 kTable_UnitGameObject__ = 0xD1A678;   // table of functions
constexpr u32 kTable_UnitGameObject___ = 0xD1A674;   // table of functions
constexpr u32 kTable_UnitGameObject____ = 0xD1A66C;   // table of functions
constexpr u32 kTable_UnitGameObject_____ = 0xD1A654;   // table of functions
constexpr u32 kTable_UnitGameObject______ = 0xD1A650;   // table of functions
inline Ref<CountedObject>& g_E188DC = global<Ref<CountedObject>>(0xE188DC);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool function_BF7C6E(Word a1, Word a2, Word a3, Word a4) { return call<bool>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, 0x4BCA80, self); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, 0x87A410, self); }
inline s32 GunCategoryList_Clear(Word self) { return call<s32>(0x955EB0, self); }
}
}
