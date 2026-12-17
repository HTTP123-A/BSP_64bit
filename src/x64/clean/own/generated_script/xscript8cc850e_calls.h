// xscript8cc850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8cc850e_types.h"

namespace game::xscript8cc850e {
constexpr u32 kText_Ptr = game::exe::var::text::Ptr;   // "Ptr"
constexpr u32 kText_luaMW_Blackout_failed = game::exe::var::text::luaMW_Blackout_failed;   // "luaMW_Blackout failed:"
constexpr u32 kText_luaMW_DisplayMessage_failed = game::exe::var::text::luaMW_DisplayMessage_failed;   // "luaMW_DisplayMessage failed:"
constexpr u32 kText_luaMW_Loading_Start_failed = game::exe::var::text::luaMW_Loading_Start_failed;   // "luaMW_Loading_Start failed:"
constexpr u32 kText_luaMW_Objectives_AddUnit_failed = game::exe::var::text::luaMW_Objectives_AddUnit_failed;   // "luaMW_Objectives_AddUnit failed:"
constexpr u32 kText_luaMW_Objectives_Add_failed = game::exe::var::text::luaMW_Objectives_Add_failed;   // "luaMW_Objectives_Add failed:"
constexpr u32 kText_luaMW_Objectives_RemoveUnit_failed = game::exe::var::text::luaMW_Objectives_RemoveUnit_failed;   // "luaMW_Objectives_RemoveUnit failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<PleaseWaitScreen>& g_E19698 = global<Ref<PleaseWaitScreen>>(game::exe::var::menu::pleaseWait);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(game::exe::var::view);
inline s32& g_F88884 = global<s32>(game::exe::var::data::data_F88884);
inline u8& g_F88888 = global<u8>(game::exe::var::data::data_F88888);
inline s32& g_F88894 = global<s32>(game::exe::var::data::data_F88894);
inline u8& g_F88898 = global<u8>(game::exe::var::data::data_F88898);
inline s32& g_F8889C = global<s32>(game::exe::var::data::data_F8889C);
inline u8& g_F888A0 = global<u8>(game::exe::var::data::data_F888A0);
inline s32& g_F888A4 = global<s32>(game::exe::var::data::data_F888A4);
inline u8& g_F888A8 = global<u8>(game::exe::var::data::data_F888A8);
inline s32& g_F888EC = global<s32>(game::exe::var::data::data_F888EC);
inline u8& g_F888F0 = global<u8>(game::exe::var::data::data_F888F0);
inline s32& g_F888FC = global<s32>(game::exe::var::data::data_F888FC);
inline u8& g_F88900 = global<u8>(game::exe::var::data::data_F88900);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
inline Ref<Object_19>& g_F8BBD8 = global<Ref<Object_19>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsBoolean(Word self) { return callVia<u8>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline char* LuaObject_GetInteger(Word self) { return callVia<char*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline char* LuaObject_ToUserdata(Word self) { return callVia<char*>(k3_00B662D0, game::exe::fn::mission::asUserdata, self); }
inline char* NativeTaggedB6_ReadDword0C(Word self) { return callVia<char*>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline char* LuaObject_ResultCount(Word self) { return callVia<char*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline char* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline char* LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* free(Word a1) { return call<char*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline char* GlobalConfig_GetSingleton(Word self) { return callVia<char*>(k3_00432650, game::exe::fn::score::settings, self); }
inline char* LuaObjectVector_PushBack(Word self, Word a1) { return callVia<char*>(k3_00442220, game::exe::fn::saved::appendLua, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline EffectManager* EffectManager_GetSingleton(Word self) { return callVia<EffectManager*>(k3_004D1100, game::exe::fn::effects::allEffects, self); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9BA0, game::exe::fn::hudNarrativeScreen::armBlackoutFade, self, {a1, a2, a3}); }
inline s32 PleaseWaitScreen_ShowWithWorker(Word self, Word a1) { return callVia<s32>(k3_0060D6E0, game::exe::fn::pleaseWaitScreen::showWithWorker, self, {a1}); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068A670, game::exe::fn::gameInterface::getSoundListener, self, {a1, a2}); }
inline s32 SessionMessage_VOICEOVER_Destruct(Word self) { return callVia<s32>(k3_007656E0, game::exe::fn::sound::BSP_SessionMessage_VOICEOVER_Destruct, self); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 EffectManager_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_00867EE0, game::exe::fn::effectManager::update, self, {a1, a2}); }
inline s32 LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<s32>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline u8 LuaValue_IsEntityHandle(Word self) { return callVia<u8>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 named_message_e7_construct(Word self, Word a1) { return callVia<s32>(k3_0088B7B0, game::exe::fn::other::named_message_e7_construct_0088b7b0, self, {a1}); }
inline u8 LuaObject_IsVector3Table(Word self) { return callVia<u8>(k3_0088B840, game::exe::fn::luaObject::isVector3Table, self); }
inline LuaBinding* ObjectiveKind_FromName(Word a1, Word a2) { return callVia<LuaBinding*>(k3_008DBF40, game::exe::fn::objectiveKind::fromName, 0, {a1, a2}); }
inline s32 ObjectiveSet_RemovePositionFromNamedObjective(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008DDD30, game::exe::fn::objectiveSet::removePositionFromNamedObjective, self, {a1, a2, a3, a4}); }
inline s32 ObjectiveSet_AddPositionToNamedObjective(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008DF5D0, game::exe::fn::objectiveSet::addPositionToNamedObjective, self, {a1, a2, a3, a4}); }
inline s32 ObjectiveSet_AddUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF9B0, game::exe::fn::mission::addUnitOrGroup, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DFC00, game::exe::fn::mission::removeUnitOrGroup, self, {a1, a2}); }
inline s32 ObjectiveSet_Add(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008E1F80, game::exe::fn::objectiveSet::add, self, {a1, a2, a3, a4}); }
inline s32 WarningManager_ClearWaitingQueue(Word self) { return callVia<s32>(k3_0096BF70, game::exe::fn::warningManager::clearWaitingQueue, self); }
inline s32 WarningManager_ReportFirstString(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00976CB0, game::exe::fn::warningManager::reportFirstString, self, {a1, a2, a3}); }
}
}
