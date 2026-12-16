// xscript8d2d60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8d2d60e_types.h"

namespace game::xscript8d2d60e {
constexpr u32 kFunction_NativeString_DestroyStorage = 0x41DD20;
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kTable_LuaReader_ = 0xCE374C;   // table of functions
constexpr u32 kText_A = 0xD16244;   // "A*"
constexpr u32 kText_JapPUMicon = 0xD161D4;   // "JapPUMicon"
constexpr u32 kText_PUMicon = 0xD161EC;   // "PUMicon"
constexpr u32 kText_PowerupClasses = 0xCEBAE0;   // "PowerupClasses"
constexpr u32 kText_S = 0xD16240;   // "S*"
constexpr u32 kText_Scripts_datatables_PowerupClasses_lua = 0xD16248;   // "Scripts/datatables/PowerupClasses.lua"
constexpr u32 kText_T = 0xD1623C;   // "T*"
constexpr u32 kText_USPUMicon = 0xD161E0;   // "USPUMicon"
constexpr u32 kText_allied = 0xCE5618;   // "allied"
constexpr u32 kText_classID = 0xCF86E0;   // "classID"
constexpr u32 kText_cooldown = 0xCF7C5C;   // "cooldown"
constexpr u32 kText_description = 0xCEBAA4;   // "description"
constexpr u32 kText_duration = 0xCF7B2C;   // "duration"
constexpr u32 kText_equipmentIndex = 0xD161A8;   // "equipmentIndex"
constexpr u32 kText_japanese = 0xCE560C;   // "japanese"
constexpr u32 kText_luaMW_Scoring_ClearAllMissionsScore_fail = 0xD15974;   // "luaMW_Scoring_ClearAllMissionsScore failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_mapIconPicture = 0xD16198;   // "mapIconPicture"
constexpr u32 kText_multipliers = 0xD161C8;   // "multipliers"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_random = 0xD10FC8;   // "random"
constexpr u32 kText_targetFilter = 0xD161F4;   // "targetFilter"
constexpr u32 kText_targetType = 0xD16204;   // "targetType"
constexpr u32 kText_unitClassIndex = 0xD161B8;   // "unitClassIndex"
constexpr u32 kText_useLimit = 0xD16210;   // "useLimit"
constexpr u32 kText_x = 0xD16238;   // "  "
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline s32& g_F88944 = global<s32>(0xF88944);
inline u8& g_F88948 = global<u8>(0xF88948);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(0xF88C30);
namespace exe {
inline Object_18* LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<Object_18*>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xAA2660, 0, {a1, a2, a3, a4}); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_EnumerateKeys(Word self, Word a1) { return call<s32>(0xBD5F50, self, {a1}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline Object_18* LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_18*>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return call<s32>(0x44DA70, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, 0x7657D0, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 STL_MissionScoreMapNode_EraseSubtree(Word self, Word a1) { return call<s32>(0x7FD510, self, {a1}); }
inline s32 STL_List_BuyHeadNode() { return call<s32>(0x8E58C0, 0); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x8E58E0, self); }
inline s32 PowerupFaction_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E6850, 0x8E6850, self, {a1}); }
inline s32 PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_008E6CB0, 0x8E6CB0, self, {a1}); }
inline s32 SessionMessage67_ConstructFromClass(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x8E6E00, self, {a1, a2, a3, a4, a5}); }
inline s32 PowerupClass_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E7350, 0x8E7350, self, {a1}); }
inline s32 PowerupItem_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E7820, 0x8E7820, self, {a1}); }
inline String* PowerupClassMap_LookupOrInsert(Word self, Word a1) { return callVia<String*>(k3_008EB4A0, 0x8EB4A0, self, {a1}); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, 0x8EC460, self, {a1}); }
inline s32 MissionPlayerRecords_Reset(Word self) { return callVia<s32>(k3_00916980, 0x916980, self); }
}
}
