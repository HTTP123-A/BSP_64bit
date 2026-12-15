#pragma once
#include "h440e10_types.h"

namespace game::h440e10 {
constexpr u32 kText_Class = 0xCE44C8;   // "Class"
constexpr u32 kText_DeviceClass = 0xCE44BC;   // "DeviceClass"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return call<s32>(0xB675D0, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 UnitTickableEntity_SEntityInitSlotA4(Word self) { return call<s32>(0x87BF80, self); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return call<LuaObject*>(0x927B40, self, {a1}); }
}
}
