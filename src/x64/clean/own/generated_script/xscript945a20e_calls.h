// xscript945a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript945a20e_types.h"

namespace game::xscript945a20e {
constexpr u32 kText_CamoColor = 0xD09980;   // "CamoColor"
constexpr u32 kText_angleRange = 0xD1998C;   // "angleRange"
constexpr u32 kText_area = 0xD199A0;   // "area"
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_distRange = 0xD19980;   // "distRange"
constexpr u32 kText_excludeRadiusOverride = 0xD199B8;   // "excludeRadiusOverride"
constexpr u32 kText_groupMembers = 0xD199A8;   // "groupMembers"
constexpr u32 kText_id = 0xCF16BC;   // "id"
constexpr u32 kText_lookAt = 0xD19978;   // "lookAt"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_party = 0xD14754;   // "party"
constexpr u32 kText_player = 0xD199D0;   // "player"
constexpr u32 kText_refPos = 0xD19998;   // "refPos"
inline u32& g_E0CF74 = global<u32>(0xE0CF74);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(0xF89B3C);
inline s32& g_F89B64 = global<s32>(0xF89B64);
inline u8& g_F89B68 = global<u8>(0xF89B68);
inline s32& g_F89B6C = global<s32>(0xF89B6C);
inline u8& g_F89B70 = global<u8>(0xF89B70);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xB685C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, 0x888760, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, 0x8889C0, self); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, 0x888AA0, self); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return call<s32>(0x8F3710, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, 0x8F41A0, self, {a1}); }
inline s32 SpawnRefFrame_Assign(Word self, Word a1) { return callVia<s32>(k3_008F84A0, 0x8F84A0, self, {a1}); }
inline s32 SpawnRefFrame_ConstructFromMatrix(Word self, Word a1) { return callVia<s32>(k3_008F84D0, 0x8F84D0, self, {a1}); }
inline s32 SpawnRefFrame_ConstructFromEntity(Word self, Word a1) { return callVia<s32>(k3_008F8530, 0x8F8530, self, {a1}); }
inline s32 SpawnRefFrame_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008F8610, 0x8F8610, self, {a1}); }
inline s32 SpawnRefFrame_GetMatrix(Word self) { return call<s32>(0x8F8680, self); }
inline s32 SpawnMember_SeedPropertyBag(Word self, Word a1) { return call<s32>(0x9420A0, self, {a1}); }
inline s32 SpawnMember_ReadLuaTable(Word self, Word a1) { return call<s32>(0x944210, self, {a1}); }
inline s32 function_9442A0(Word self) { return callVia<s32>(k3_009442A0, 0x9442A0, self); }
inline s32 SpawnManager_LuaIsIDRequested(Word self, Word ebx_, Word a1) { return callWith<s32>(0x945850, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SpawnManager_LuaRemoveByID(Word self, Word ebx_, Word a1) { return callWith<s32>(0x945A20, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline SpawnMember* SpawnMember_Construct(Word self, Word a1, Word a2) { return callVia<SpawnMember*>(k3_00945C30, 0x945C30, self, {a1, a2}); }
inline s32 function_946D70(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x946D70, self, edx_, {a1, a2}); }
inline s32 SpawnRequest_ReadExcludeRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009481A0, 0x9481A0, self, {a1, a2, a3, a4, a5}); }
inline s32 SpawnManager_EnqueueRequest(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callVia<s32>(k3_00949530, 0x949530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 function_949610(Word self, Word a1) { return call<s32>(0x949610, self, {a1}); }
inline s32 SpawnManager_LuaSpawnNew(Word self, Word a1) { return call<s32>(0x949750, self, {a1}); }
}
}
