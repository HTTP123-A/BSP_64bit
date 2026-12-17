// xscript8bbe00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8bbe00e_types.h"

namespace game::xscript8bbe00e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding2;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_luaMW_GetCameraRelPosL_failed = game::exe::var::text::luaMW_GetCameraRelPosL_failed;   // "luaMW_GetCameraRelPosL failed:"
constexpr u32 kText_luaMW_GetInputOn_failed = game::exe::var::text::luaMW_GetInputOn_failed;   // "luaMW_GetInputOn failed:"
constexpr u32 kText_luaMW_InsertFishSchool_failed = game::exe::var::text::luaMW_InsertFishSchool_failed;   // "luaMW_InsertFishSchool failed:"
constexpr u32 kText_luaMW_Multi_GetPlayers_failed = game::exe::var::text::luaMW_Multi_GetPlayers_failed;   // "luaMW_Multi_GetPlayers failed:"
constexpr u32 kText_luaMW_Scoring_GetPlayerShotDown_failed = game::exe::var::text::luaMW_Scoring_GetPlayerShotDown_failed;   // "luaMW_Scoring_GetPlayerShotDown failed:"
constexpr u32 kText_luaMW_Scoring_SetConditionMessage_failed = game::exe::var::text::luaMW_Scoring_SetConditionMessage_failed;   // "luaMW_Scoring_SetConditionMessage failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(game::exe::var::theGame);
inline s32& g_F88528 = global<s32>(game::exe::var::data::data_F88528);
inline u8& g_F8852C = global<u8>(game::exe::var::data::data_F8852C);
inline s32& g_F88548 = global<s32>(game::exe::var::data::data_F88548);
inline u8& g_F8854C = global<u8>(game::exe::var::data::data_F8854C);
inline s32& g_F88550 = global<s32>(game::exe::var::data::data_F88550);
inline u8& g_F88554 = global<u8>(game::exe::var::data::data_F88554);
inline s32& g_F885D0 = global<s32>(game::exe::var::data::data_F885D0);
inline u8& g_F885D4 = global<u8>(game::exe::var::data::data_F885D4);
inline s32& g_F885E8 = global<s32>(game::exe::var::data::data_F885E8);
inline u8& g_F885EC = global<u8>(game::exe::var::data::data_F885EC);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63D50, game::exe::fn::math::invertAffine, self, edx_); }
inline EntityPose* LuaObject_GetInteger(Word self) { return callVia<EntityPose*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline EntityPose* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<EntityPose*>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline EntityPose* NativeTaggedB6_ReadDword0C(Word self) { return callVia<EntityPose*>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return callVia<EntityPose*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline EntityPose* LuaObject_PushBoolean(Word self, Word a1) { return callVia<EntityPose*>(k3_00B66450, game::exe::fn::planes::pushYesNo, self, {a1}); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return callVia<s32>(k3_00B664B0, game::exe::fn::planes::pushNumber, self, {a1}); }
inline s32 LuaObject_SetIntegerAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B665D0, game::exe::fn::luaObject::setIntegerAtIndex, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline u8 LuaObject_IsInteger(Word self) { return callVia<u8>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline MissionScoring* Transform_RefreshWorldMatrix(Word self) { return callVia<MissionScoring*>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline EntityPose* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<EntityPose*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline EntityPose* NativeString_Assign(Word self, Word a1) { return callVia<EntityPose*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline MissionScoreRecord* MissionScoring_GetCommitRecord(Word self) { return callVia<MissionScoreRecord*>(k3_004B4750, game::exe::fn::missionScoring::getCommitRecord, self); }
inline Object_21* InputManager_GetSingleton(Word self) { return callVia<Object_21*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 function_57F3C0(Word self) { return callVia<s32>(k3_0057F3C0, game::exe::fn::other::fn_57F3C0, self); }
inline s32 function_57F4A0(Word self) { return callVia<s32>(k3_0057F4A0, game::exe::fn::other::fn_57F4A0, self); }
inline s32 function_57F920(Word self) { return callVia<s32>(k3_0057F920, game::exe::fn::other::fn_57F920, self); }
inline s32 FishSchool_CreateFromDesc(Word self, Word edx_) { return callRegistersVia<s32>(k3_00709620, game::exe::fn::fishSchool::createFromDesc, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline EntityPose* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<EntityPose*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline EntityPose* LuaObject_SetVector3Fields(Word self, Word edx_) { return callRegistersVia<EntityPose*>(k3_0088BA30, game::exe::fn::script::BSP_LuaObject_SetVector3Fields, self, edx_); }
inline s32 MissionScoreRecord_SetConditionMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0090BDA0, game::exe::fn::missionScoreRecord::setConditionMessage, self, {a1, a2}); }
}
}
