#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5caaf0_types.h"

namespace game::h5caaf0 {
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReaderBase = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kText_MissionTree = game::exe::var::text::MissionTree;   // "MissionTree"
constexpr u32 kText_Scripts_datatables_MissionTree_lua = game::exe::var::text::Scripts_datatables_MissionTree_lua;   // "Scripts/datatables/MissionTree.lua"
constexpr u32 kText_missionGroups = game::exe::var::text::missionGroups;   // "missionGroups"
constexpr u32 kText_multiMissionInfos = game::exe::var::text::multiMissionInfos;   // "multiMissionInfos"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline LuaReader* LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<LuaReader*>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_00BD5EB0, game::exe::fn::script::BSP_LuaReader_HasKey, self, {a1, a2}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SizedStoragePool_GetSingleton(Word self) { return callVia<s32>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_0044DA70, game::exe::fn::other::STL_inst_0044da70, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, game::exe::fn::other::BSP_LoadingScreen_ReportProgress, 0, {a1}); }
inline s32 PlayerProfile_CopyMissionId68(Word self, Word a1) { return callVia<s32>(k3_00586150, game::exe::fn::script::BSP_PlayerProfile_CopyMissionId68, self, {a1}); }
inline MissionPlace* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<MissionPlace*>(k3_005C3470, game::exe::fn::missionTreeScreen::findMissionByName, self, {a1, a2}); }
inline s32 MissionTree_ReadMissionFromLua(Word self, Word a1) { return callVia<s32>(k3_005C6A70, game::exe::fn::script::BSP_MissionTree_ReadMissionFromLua, self, {a1}); }
inline s32 MissionRecord_Construct_Provisional(Word self) { return callVia<s32>(k3_005C89B0, game::exe::fn::script::BSP_MissionRecord_Construct_Provisional, self); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return callVia<s32>(k3_005C8AE0, game::exe::fn::script::BSP_MissionRecord_Destroy_Provisional, self); }
inline s32 MissionTree_DestroyGroup(Word self) { return callVia<s32>(k3_005C9B60, game::exe::fn::script::BSP_MissionTree_DestroyGroup, self); }
inline s32 MissionTree_PushBackMission(Word self, Word a1) { return callVia<s32>(k3_005C9E30, game::exe::fn::script::BSP_MissionTree_PushBackMission, self, {a1}); }
inline s32 MissionTree_ReadGroupFromLua(Word self, Word a1) { return callVia<s32>(k3_005C9F70, game::exe::fn::script::BSP_MissionTree_ReadGroupFromLua, self, {a1}); }
inline s32 MissionTree_PushBackGroup(Word self, Word a1) { return callVia<s32>(k3_005CAA40, game::exe::fn::script::BSP_MissionTree_PushBackGroup, self, {a1}); }
}
}
