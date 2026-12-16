// xscript8bbe00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8bbe00e_types.h"

namespace game::xscript8bbe00e {
constexpr u32 kTable_LuaBinding = 0xD035B8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_luaMW_GetCameraRelPosL_failed = 0xD14968;   // "luaMW_GetCameraRelPosL failed:"
constexpr u32 kText_luaMW_GetInputOn_failed = 0xD149D4;   // "luaMW_GetInputOn failed:"
constexpr u32 kText_luaMW_InsertFishSchool_failed = 0xD14CF8;   // "luaMW_InsertFishSchool failed:"
constexpr u32 kText_luaMW_Multi_GetPlayers_failed = 0xD14704;   // "luaMW_Multi_GetPlayers failed:"
constexpr u32 kText_luaMW_Scoring_GetPlayerShotDown_failed = 0xD146DC;   // "luaMW_Scoring_GetPlayerShotDown failed:"
constexpr u32 kText_luaMW_Scoring_SetConditionMessage_failed = 0xD14640;   // "luaMW_Scoring_SetConditionMessage failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<MissionScoring>& g_E188A8 = global<Ref<MissionScoring>>(0xE188A8);
inline s32& g_F88528 = global<s32>(0xF88528);
inline u8& g_F8852C = global<u8>(0xF8852C);
inline s32& g_F88548 = global<s32>(0xF88548);
inline u8& g_F8854C = global<u8>(0xF8854C);
inline s32& g_F88550 = global<s32>(0xF88550);
inline u8& g_F88554 = global<u8>(0xF88554);
inline s32& g_F885D0 = global<s32>(0xF885D0);
inline u8& g_F885D4 = global<u8>(0xF885D4);
inline s32& g_F885E8 = global<s32>(0xF885E8);
inline u8& g_F885EC = global<u8>(0xF885EC);
namespace exe {
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline EntityPose* LuaObject_GetInteger(Word self) { return call<EntityPose*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline EntityPose* LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<EntityPose*>(k3_00B66380, 0xB66380, self, {a1}); }
inline EntityPose* NativeTaggedB6_ReadDword0C(Word self) { return call<EntityPose*>(0xB663F0, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return call<EntityPose*>(0xB66400, self); }
inline EntityPose* LuaObject_PushBoolean(Word self, Word a1) { return call<EntityPose*>(0xB66450, self, {a1}); }
inline s32 LuaObject_PushInteger(Word self, Word a1) { return call<s32>(0xB664B0, self, {a1}); }
inline s32 LuaObject_SetIntegerAtIndex(Word self, Word a1, Word a2) { return call<s32>(0xB665D0, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline u8 LuaObject_IsInteger(Word self) { return call<u8>(0xB66A60, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline MissionScoring* Transform_RefreshWorldMatrix(Word self) { return call<MissionScoring*>(0xB6DB70, self); }
inline EntityPose* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<EntityPose*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline EntityPose* NativeString_Assign(Word self, Word a1) { return callVia<EntityPose*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline MissionScoreRecord* MissionScoring_GetCommitRecord(Word self) { return callVia<MissionScoreRecord*>(k3_004B4750, 0x4B4750, self); }
inline Object_21* InputManager_GetSingleton(Word self) { return call<Object_21*>(0x4BEC00, self); }
inline s32 function_57F3C0(Word self) { return call<s32>(0x57F3C0, self); }
inline s32 function_57F4A0(Word self) { return call<s32>(0x57F4A0, self); }
inline s32 function_57F920(Word self) { return call<s32>(0x57F920, self); }
inline s32 FishSchool_CreateFromDesc(Word self, Word edx_) { return callRegisters<s32>(0x709620, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline EntityPose* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<EntityPose*>(k3_00888760, 0x888760, self, edx_); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, 0x888AA0, self); }
inline EntityPose* LuaObject_SetVector3Fields(Word self, Word edx_) { return callRegisters<EntityPose*>(0x88BA30, self, edx_); }
inline s32 MissionScoreRecord_SetConditionMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0090BDA0, 0x90BDA0, self, {a1, a2}); }
}
}
