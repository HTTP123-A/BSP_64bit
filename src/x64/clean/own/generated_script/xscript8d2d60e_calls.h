// xscript8d2d60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8d2d60e_types.h"

namespace game::xscript8d2d60e {
constexpr u32 kFunction_NativeString_DestroyStorage = game::exe::fn::other::BSP_NativeString_DestroyStorage;
constexpr u32 kTable_LuaReader = game::exe::vtable::LuaReader;   // table of functions
constexpr u32 kTable_LuaReader_ = game::exe::var::rdata::rdata_CE374C;   // table of functions
constexpr u32 kText_A = game::exe::var::rdata::rdata_D16244;   // "A*"
constexpr u32 kText_JapPUMicon = game::exe::var::text::JapPUMicon;   // "JapPUMicon"
constexpr u32 kText_PUMicon = game::exe::var::text::PUMicon;   // "PUMicon"
constexpr u32 kText_PowerupClasses = game::exe::var::text::PowerupClasses;   // "PowerupClasses"
constexpr u32 kText_S = game::exe::var::rdata::rdata_D16240;   // "S*"
constexpr u32 kText_Scripts_datatables_PowerupClasses_lua = game::exe::var::text::Scripts_datatables_PowerupClasses_lua;   // "Scripts/datatables/PowerupClasses.lua"
constexpr u32 kText_T = game::exe::var::rdata::rdata_D1623C;   // "T*"
constexpr u32 kText_USPUMicon = game::exe::var::text::USPUMicon;   // "USPUMicon"
constexpr u32 kText_allied = game::exe::var::text::allied;   // "allied"
constexpr u32 kText_classID = game::exe::var::text::classID;   // "classID"
constexpr u32 kText_cooldown = game::exe::var::text::cooldown;   // "cooldown"
constexpr u32 kText_description = game::exe::var::text::description;   // "description"
constexpr u32 kText_duration = game::exe::var::text::duration;   // "duration"
constexpr u32 kText_equipmentIndex = game::exe::var::text::equipmentIndex;   // "equipmentIndex"
constexpr u32 kText_japanese = game::exe::var::text::japanese;   // "japanese"
constexpr u32 kText_luaMW_Scoring_ClearAllMissionsScore_fail = game::exe::var::text::luaMW_Scoring_ClearAllMissionsScore_fail;   // "luaMW_Scoring_ClearAllMissionsScore failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_mapIconPicture = game::exe::var::text::mapIconPicture;   // "mapIconPicture"
constexpr u32 kText_multipliers = game::exe::var::text::multipliers;   // "multipliers"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_random = game::exe::var::text::random;   // "random"
constexpr u32 kText_targetFilter = game::exe::var::text::targetFilter;   // "targetFilter"
constexpr u32 kText_targetType = game::exe::var::text::targetType;   // "targetType"
constexpr u32 kText_unitClassIndex = game::exe::var::text::unitClassIndex;   // "unitClassIndex"
constexpr u32 kText_useLimit = game::exe::var::text::useLimit;   // "useLimit"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D16238;   // "  "
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline s32& g_F88944 = global<s32>(game::exe::var::data::data_F88944);
inline u8& g_F88948 = global<u8>(game::exe::var::data::data_F88948);
inline Ref<PowerUpManager>& g_F88C30 = global<Ref<PowerUpManager>>(game::exe::var::modifiers);
namespace exe {
inline Object_18* LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<Object_18*>(game::exe::fn::script::BSP_LuaReader_Construct, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 GUI_ResolveTextureAndAtlasUV(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AA2660, game::exe::fn::gui::textureOf, 0, {a1, a2, a3, a4}); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 LuaReader_EnumerateKeys(Word self, Word a1) { return callVia<s32>(k3_00BD5F50, game::exe::fn::script::BSP_LuaReader_EnumerateKeys, self, {a1}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return callVia<s32>(k3_00BD7A20, game::exe::fn::saved::leaveKey, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD8E20, game::exe::fn::saved::enterKey, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return callVia<s32>(k3_00441210, game::exe::fn::script::BSP_LuaObjectVector_Tidy, self); }
inline Object_18* LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_18*>(k3_004425C0, game::exe::fn::script::BSP_LuaReader_Construct, self, {a1, a2, a3, a4, a5}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline s32 STL_inst(Word self, Word a1) { return callVia<s32>(k3_0044DA70, game::exe::fn::other::STL_inst_0044da70, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 SessionMessage67_Destroy(Word self) { return callVia<s32>(k3_007657D0, game::exe::fn::network::BSP_SessionMessage67_Destroy, self); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline s32 STL_MissionScoreMapNode_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_007FD510, game::exe::fn::stl::missionScoreMapNodeEraseSubtree, self, {a1}); }
inline s32 STL_List_BuyHeadNode() { return callVia<s32>(k3_008E58C0, game::exe::fn::other::STL_List_BuyHeadNode_008E58C0, 0); }
inline s32 STL_List_Clear(Word self) { return callVia<s32>(k3_008E58E0, game::exe::fn::other::STL_List_Clear_008E58E0, self); }
inline s32 PowerupFaction_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E6850, game::exe::fn::script::BSP_PowerupFaction_LoadLua, self, {a1}); }
inline s32 PowerUpManager_FindClassByName(Word self, Word a1) { return callVia<s32>(k3_008E6CB0, game::exe::fn::other::BSP_PowerUpManager_FindClassByName, self, {a1}); }
inline s32 SessionMessage67_ConstructFromClass(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_008E6E00, game::exe::fn::mission::messagePowerup, self, {a1, a2, a3, a4, a5}); }
inline s32 PowerupClass_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E7350, game::exe::fn::script::BSP_PowerupClass_LoadLua, self, {a1}); }
inline s32 PowerupItem_LoadLua(Word self, Word a1) { return callVia<s32>(k3_008E7820, game::exe::fn::script::BSP_PowerupItem_LoadLua, self, {a1}); }
inline String* PowerupClassMap_LookupOrInsert(Word self, Word a1) { return callVia<String*>(k3_008EB4A0, game::exe::fn::other::BSP_PowerupClassMap_LookupOrInsert, self, {a1}); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, game::exe::fn::mission::variantsOf, self, {a1}); }
inline s32 MissionPlayerRecords_Reset(Word self) { return callVia<s32>(k3_00916980, game::exe::fn::missionPlayerRecords::reset, self); }
}
}
