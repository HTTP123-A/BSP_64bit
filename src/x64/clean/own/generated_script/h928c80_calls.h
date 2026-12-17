#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h928c80_types.h"

namespace game::h928c80 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_Entity_u_killed_s_s = game::exe::var::text::Entity_u_killed_s_s;   // "Entity %u killed: %s (%s)"
constexpr u32 kText_LastPosition = game::exe::var::text::LastPosition;   // "LastPosition"
constexpr u32 kText_Ptr = game::exe::var::text::Ptr;   // "Ptr"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEB488, kText_y = game::exe::var::rdata::rdata_D045F8, kText_z = game::exe::var::rdata::rdata_CFD718;
constexpr u32 kEmptyText = game::exe::var::data::data_F89AC8;
constexpr u32 kText_null_name = game::exe::var::text::null_name;   // "<null name>"
inline s32* const table_E0CD80 = &global<s32>(game::exe::var::data::data_E0CD80);
namespace exe {
inline s32 LuaObject_SetNumberField(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67400, game::exe::fn::mission::setNumberAtName, self, {a1, a2}); }
inline s32 LuaObject_SetLightUserdata(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67530, game::exe::fn::mission::setUserdataAtName, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return callVia<s32>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_4254B0(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::planes::complain, 0, {a1, a2, a3, a4}); }
inline LockHolder* MissionEntityLock_Get(Word self) { return callVia<LockHolder*>(k3_004C1570, game::exe::fn::unitLife::unitsLock, self); }
inline s32 function_923050() { return callVia<s32>(k3_00923050, game::exe::fn::script::fn_923050, 0); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<s32>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
}
}
