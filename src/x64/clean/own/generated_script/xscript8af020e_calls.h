// xscript8af020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8af020e_types.h"

namespace game::xscript8af020e {
constexpr u32 kFunction_end_scene_choice = game::exe::fn::script::answered;
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
constexpr u32 kText_globals_restartfromcheckpoint = game::exe::var::text::globals_restartfromcheckpoint;   // "globals.restartfromcheckpoint"
constexpr u32 kText_globals_restartmission_FE_xbox_ingame_qu = game::exe::var::rdata::rdata_CF4158;   // "globals.restartmission|.\n|FE_xbox.ingame_quitting|.\n|globals.areyousure"
constexpr u32 kText_luaMW_EndSCore_failed = game::exe::var::text::luaMW_EndSCore_failed;   // "luaMW_EndSCore failed:"
constexpr u32 kText_luaMW_EndScene_failed = game::exe::var::text::luaMW_EndScene_failed;   // "luaMW_EndScene failed:"
constexpr u32 kText_luaMW_IsInBorderZone_failed = game::exe::var::text::luaMW_IsInBorderZone_failed;   // "luaMW_IsInBorderZone failed:"
constexpr u32 kText_luaMW_MissionNarrativeUrgent_failed = game::exe::var::text::luaMW_MissionNarrativeUrgent_failed;   // "luaMW_MissionNarrativeUrgent failed:"
constexpr u32 kText_luaMW_TraingingGroundEndScene_failed = game::exe::var::text::luaMW_TraingingGroundEndScene_failed;   // "luaMW_TraingingGroundEndScene failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline s32& g_F88268 = global<s32>(game::exe::var::data::data_F88268);
inline u8& g_F8826C = global<u8>(game::exe::var::data::data_F8826C);
inline s32& g_F88298 = global<s32>(game::exe::var::data::data_F88298);
inline u8& g_F8829C = global<u8>(game::exe::var::data::data_F8829C);
inline s32& g_F882A0 = global<s32>(game::exe::var::data::data_F882A0);
inline u8& g_F882A4 = global<u8>(game::exe::var::data::data_F882A4);
inline s32& g_F882A8 = global<s32>(game::exe::var::data::data_F882A8);
inline u8& g_F882AC = global<u8>(game::exe::var::data::data_F882AC);
inline s32& g_F882D8 = global<s32>(game::exe::var::data::data_F882D8);
inline u8& g_F882DC = global<u8>(game::exe::var::data::data_F882DC);
inline Ref<Object_12>& g_F8A2FC = global<Ref<Object_12>>(game::exe::var::networkSession);
namespace exe {
inline EntityPose* LuaObject_ResultCount(Word self) { return callVia<EntityPose*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return callVia<s32>(k3_00B664B0, game::exe::fn::planes::pushNumber, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaValue* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaValue*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityPose* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<EntityPose*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline Object_10* function_489C40(Word self, Word a1) { return callVia<Object_10*>(k3_00489C40, game::exe::fn::border::exitAt, self, {a1}); }
inline s32 function_4C0FD0(Word self) { return callVia<s32>(k3_004C0FD0, game::exe::fn::network::fn_4C0FD0, self); }
inline s32 function_4C1F70(Word self) { return callVia<s32>(k3_004C1F70, game::exe::fn::other::fn_4C1F70, self); }
inline s32 SessionMessageE4_BuildSessionManager(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C9780, game::exe::fn::network::BSP_SessionMessageE4_BuildSessionManager, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 FrontEndPrompt_FocusFirstNavigation(Word self) { return callVia<s32>(k3_00530670, game::exe::fn::frontEndPrompt::focusFirstNavigation, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 LuaStateHolder_Construct(Word self, Word a1) { return callVia<s32>(k3_006B7E30, game::exe::fn::luaStateHolder::construct, self, {a1}); }
inline s32 LuaStateHolder_Destruct(Word self) { return callVia<s32>(k3_006B7E50, game::exe::fn::luaStateHolder::destruct, self); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline bool Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<bool>(k3_0071C4F0, game::exe::fn::planes::isOutsideMap, self, {a1}); }
inline s32 NarrativeList_PushFrontUnlessSame(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007349C0, game::exe::fn::narrativeList::pushFrontUnlessSame, self, {a1, a2, a3}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, game::exe::fn::mission::sendToAll, self, {a1, a2}); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, game::exe::fn::script::hasCheckpointCall, self, {a1}); }
inline s32 result_sink_collect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887120, game::exe::fn::ships::result_sink_collect_00887120, self, {a1, a2}); }
inline s32 LuaScriptOverrideList_Construct(Word self, Word a1) { return callVia<s32>(k3_008875F0, game::exe::fn::luaScriptOverrideList::construct, self, {a1}); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, game::exe::fn::luaVariantVector::tidy, self); }
inline EntityPose* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<EntityPose*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
