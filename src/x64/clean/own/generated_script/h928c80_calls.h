#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h928c80_types.h"

namespace game::h928c80 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_Entity_u_killed_s_s = 0xD19438;   // "Entity %u killed: %s (%s)"
constexpr u32 kText_LastPosition = 0xD19454;   // "LastPosition"
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
constexpr u32 kText_x = 0xCEB488, kText_y = 0xD045F8, kText_z = 0xCFD718;
constexpr u32 kEmptyText = 0xF89AC8;
constexpr u32 kText_null_name = 0xCE3870;   // "<null name>"
inline s32* const table_E0CD80 = &global<s32>(0xE0CD80);
namespace exe {
inline s32 LuaObject_SetNumberField(Word self, Word a1, Word a2) { return call<s32>(0xB67400, self, {a1, a2}); }
inline s32 LuaObject_SetLightUserdata(Word self, Word a1, Word a2) { return call<s32>(0xB67530, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return call<s32>(0xB67580, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x4254B0, 0, {a1, a2, a3, a4}); }
inline LockHolder* MissionEntityLock_Get(Word self) { return call<LockHolder*>(0x4C1570, self); }
inline s32 function_923050() { return call<s32>(0x923050, 0); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return call<s32>(0x927B40, self, {a1}); }
}
}
