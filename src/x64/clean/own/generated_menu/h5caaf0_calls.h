#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5caaf0_types.h"

namespace game::h5caaf0 {
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReaderBase = 0xCE374C;   // table of functions
constexpr u32 kText_MissionTree = 0xCF1760;   // "MissionTree"
constexpr u32 kText_Scripts_datatables_MissionTree_lua = 0xCF176C;   // "Scripts/datatables/MissionTree.lua"
constexpr u32 kText_missionGroups = 0xCF1750;   // "missionGroups"
constexpr u32 kText_multiMissionInfos = 0xCF1734;   // "multiMissionInfos"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline LuaReader* LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<LuaReader*>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline bool LuaReader_HasKey(Word self, Word a1, Word a2) { return call<bool>(0xBD5EB0, self, {a1, a2}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 SizedStoragePool_GetSingleton(Word self) { return call<s32>(0x419CC0, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0x44DA70, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 LoadingScreen_ReportProgress(Word a1) { return callVia<s32>(k3_0057BEC0, 0x57BEC0, 0, {a1}); }
inline s32 PlayerProfile_CopyMissionId68(Word self, Word a1) { return callVia<s32>(k3_00586150, 0x586150, self, {a1}); }
inline MissionPlace* MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<MissionPlace*>(k3_005C3470, 0x5C3470, self, {a1, a2}); }
inline s32 MissionTree_ReadMissionFromLua(Word self, Word a1) { return call<s32>(0x5C6A70, self, {a1}); }
inline s32 MissionRecord_Construct_Provisional(Word self) { return callVia<s32>(k3_005C89B0, 0x5C89B0, self); }
inline s32 MissionRecord_Destroy_Provisional(Word self) { return call<s32>(0x5C8AE0, self); }
inline s32 MissionTree_DestroyGroup(Word self) { return call<s32>(0x5C9B60, self); }
inline s32 MissionTree_PushBackMission(Word self, Word a1) { return call<s32>(0x5C9E30, self, {a1}); }
inline s32 MissionTree_ReadGroupFromLua(Word self, Word a1) { return call<s32>(0x5C9F70, self, {a1}); }
inline s32 MissionTree_PushBackGroup(Word self, Word a1) { return call<s32>(0x5CAA40, self, {a1}); }
}
}
