// xscript8cc850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8cc850e_types.h"

namespace game::xscript8cc850e {
constexpr u32 kText_Ptr = 0xCFAD08;   // "Ptr"
constexpr u32 kText_luaMW_Blackout_failed = 0xD15830;   // "luaMW_Blackout failed:"
constexpr u32 kText_luaMW_DisplayMessage_failed = 0xD157F0;   // "luaMW_DisplayMessage failed:"
constexpr u32 kText_luaMW_Loading_Start_failed = 0xD15648;   // "luaMW_Loading_Start failed:"
constexpr u32 kText_luaMW_Objectives_AddUnit_failed = 0xD156A4;   // "luaMW_Objectives_AddUnit failed:"
constexpr u32 kText_luaMW_Objectives_Add_failed = 0xD15684;   // "luaMW_Objectives_Add failed:"
constexpr u32 kText_luaMW_Objectives_RemoveUnit_failed = 0xD156C8;   // "luaMW_Objectives_RemoveUnit failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<PleaseWaitScreen>& g_E19698 = global<Ref<PleaseWaitScreen>>(0xE19698);
inline Ref<Interface>& g_E198C4 = global<Ref<Interface>>(0xE198C4);
inline s32& g_F88884 = global<s32>(0xF88884);
inline u8& g_F88888 = global<u8>(0xF88888);
inline s32& g_F88894 = global<s32>(0xF88894);
inline u8& g_F88898 = global<u8>(0xF88898);
inline s32& g_F8889C = global<s32>(0xF8889C);
inline u8& g_F888A0 = global<u8>(0xF888A0);
inline s32& g_F888A4 = global<s32>(0xF888A4);
inline u8& g_F888A8 = global<u8>(0xF888A8);
inline s32& g_F888EC = global<s32>(0xF888EC);
inline u8& g_F888F0 = global<u8>(0xF888F0);
inline s32& g_F888FC = global<s32>(0xF888FC);
inline u8& g_F88900 = global<u8>(0xF88900);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
inline Ref<Object_19>& g_F8BBD8 = global<Ref<Object_19>>(0xF8BBD8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsBoolean(Word self) { return call<u8>(0xB66000, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline char* LuaObject_GetInteger(Word self) { return call<char*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline char* LuaObject_ToUserdata(Word self) { return call<char*>(0xB662D0, self); }
inline char* NativeTaggedB6_ReadDword0C(Word self) { return call<char*>(0xB663F0, self); }
inline char* LuaObject_ResultCount(Word self) { return call<char*>(0xB66400, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline char* LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline char* LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<char*>(0xB67190, self, {a1, a2}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* free(Word a1) { return call<char*>(0xBF65AC, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline char* GlobalConfig_GetSingleton(Word self) { return call<char*>(0x432650, self); }
inline char* LuaObjectVector_PushBack(Word self, Word a1) { return call<char*>(0x442220, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return call<s32>(0x450540, self, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, 0x4CD0F0, self, {a1, a2, a3}); }
inline EffectManager* EffectManager_GetSingleton(Word self) { return call<EffectManager*>(0x4D1100, self); }
inline s32 HudNarrativeScreen_ArmBlackoutFade(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x5B9BA0, self, {a1, a2, a3}); }
inline s32 PleaseWaitScreen_ShowWithWorker(Word self, Word a1) { return call<s32>(0x60D6E0, self, {a1}); }
inline s32 Interface_GetSoundListener(Word self, Word a1, Word a2) { return call<s32>(0x68A670, self, {a1, a2}); }
inline s32 SessionMessage_VOICEOVER_Destruct(Word self) { return callVia<s32>(k3_007656E0, 0x7656E0, self); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, 0x770B50, self, {a1, a2}); }
inline s32 EffectManager_Update(Word self, Word a1, Word a2) { return call<s32>(0x867EE0, self, {a1, a2}); }
inline s32 LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<s32>(k3_00888760, 0x888760, self, edx_); }
inline u8 LuaValue_IsEntityHandle(Word self) { return callVia<u8>(k3_008889C0, 0x8889C0, self); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, 0x888AA0, self); }
inline s32 named_message_e7_construct(Word self, Word a1) { return callVia<s32>(k3_0088B7B0, 0x88B7B0, self, {a1}); }
inline u8 LuaObject_IsVector3Table(Word self) { return callVia<u8>(k3_0088B840, 0x88B840, self); }
inline LuaBinding* ObjectiveKind_FromName(Word a1, Word a2) { return call<LuaBinding*>(0x8DBF40, 0, {a1, a2}); }
inline s32 ObjectiveSet_RemovePositionFromNamedObjective(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8DDD30, self, {a1, a2, a3, a4}); }
inline s32 ObjectiveSet_AddPositionToNamedObjective(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_008DF5D0, 0x8DF5D0, self, {a1, a2, a3, a4}); }
inline s32 ObjectiveSet_AddUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DF9B0, 0x8DF9B0, self, {a1, a2}); }
inline s32 ObjectiveSet_RemoveUnitExpandingGroups(Word self, Word a1, Word a2) { return callVia<s32>(k3_008DFC00, 0x8DFC00, self, {a1, a2}); }
inline s32 ObjectiveSet_Add(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x8E1F80, self, {a1, a2, a3, a4}); }
inline s32 WarningManager_ClearWaitingQueue(Word self) { return call<s32>(0x96BF70, self); }
inline s32 WarningManager_ReportFirstString(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00976CB0, 0x976CB0, self, {a1, a2, a3}); }
}
}
