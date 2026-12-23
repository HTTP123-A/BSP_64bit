// xscript945a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript945a20e_types.h"

namespace game::xscript945a20e {
constexpr u32 kText_CamoColor = game::exe::var::text::CamoColor;   // "CamoColor"
constexpr u32 kText_angleRange = game::exe::var::text::angleRange;   // "angleRange"
constexpr u32 kText_area = game::exe::var::text::area;   // "area"
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_distRange = game::exe::var::text::distRange;   // "distRange"
constexpr u32 kText_excludeRadiusOverride = game::exe::var::text::excludeRadiusOverride;   // "excludeRadiusOverride"
constexpr u32 kText_groupMembers = game::exe::var::text::groupMembers;   // "groupMembers"
constexpr u32 kText_id = game::exe::var::text::id;   // "id"
constexpr u32 kText_lookAt = game::exe::var::text::lookAt;   // "lookAt"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_party = game::exe::var::text::party;   // "party"
constexpr u32 kText_player = game::exe::var::text::player;   // "player"
constexpr u32 kText_refPos = game::exe::var::text::refPos;   // "refPos"
inline u32& g_E0CF74 = global<u32>(game::exe::var::script::nextRequestNumberValue);
inline Ref<SpawnManager>& g_F89B3C = global<Ref<SpawnManager>>(game::exe::var::units::spawnManager);
inline s32& g_F89B64 = global<s32>(game::exe::var::data::data_F89B64);
inline u8& g_F89B68 = global<u8>(game::exe::var::data::data_F89B68);
inline s32& g_F89B6C = global<s32>(game::exe::var::data::data_F89B6C);
inline u8& g_F89B70 = global<u8>(game::exe::var::data::data_F89B70);
namespace exe {
inline s32 SpawnRequest_ReadExcludeRadius_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::other::BSP_SpawnRequest_ReadExcludeRadius, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 LuaObject_ConstructStringOrDefault(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_LuaObject_ConstructStringOrDefault, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline Vec3* LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<Vec3*>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline bool LuaValue_IsEntityHandle(Word self) { return callVia<bool>(k3_008889C0, game::exe::fn::script::BSP_LuaValue_IsEntityHandle, self); }
inline s32 ObjectHandle_FromLuaTable(Word self) { return callVia<s32>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 ScenePropertyBag_AddIntProperty(Word self, Word a1, Word a2) { return callVia<s32>(k3_008F3710, game::exe::fn::bag::addInt, self, {a1, a2}); }
inline s32 ScenePropertyBag_Construct(Word self, Word a1) { return callVia<s32>(k3_008F41A0, game::exe::fn::bag::make, self, {a1}); }
inline s32 SpawnRefFrame_Assign(Word self, Word a1) { return callVia<s32>(k3_008F84A0, game::exe::fn::spawnRefFrame::assign, self, {a1}); }
inline s32 SpawnRefFrame_ConstructFromMatrix(Word self, Word a1) { return callVia<s32>(k3_008F84D0, game::exe::fn::spawnRefFrame::constructFromMatrix, self, {a1}); }
inline s32 SpawnRefFrame_ConstructFromEntity(Word self, Word a1) { return callVia<s32>(k3_008F8530, game::exe::fn::spawnRefFrame::constructFromEntity, self, {a1}); }
inline s32 SpawnRefFrame_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_008F8610, game::exe::fn::app::BSP_SpawnRefFrame_CopyConstruct, self, {a1}); }
inline s32 SpawnRefFrame_GetMatrix(Word self) { return callVia<s32>(k3_008F8680, game::exe::fn::spawnRefFrame::getMatrix, self); }
inline s32 SpawnMember_SeedPropertyBag(Word self, Word a1) { return callVia<s32>(k3_009420A0, game::exe::fn::other::BSP_SpawnMember_SeedPropertyBag, self, {a1}); }
inline s32 SpawnMember_ReadLuaTable(Word self, Word a1) { return callVia<s32>(k3_00944210, game::exe::fn::script::BSP_SpawnMember_ReadLuaTable, self, {a1}); }
inline s32 function_9442A0(Word self) { return callVia<s32>(k3_009442A0, game::exe::fn::script::fn_9442A0, self); }
inline s32 SpawnManager_LuaIsIDRequested(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::BSP_SpawnManager_LuaIsIDRequested, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SpawnManager_LuaRemoveByID(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::BSP_SpawnManager_LuaRemoveByID, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline SpawnMember* SpawnMember_Construct(Word self, Word a1, Word a2) { return callVia<SpawnMember*>(k3_00945C30, game::exe::fn::other::BSP_SpawnMember_Construct, self, {a1, a2}); }
inline s32 function_946D70(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00946D70, game::exe::fn::mission::fn_946D70, self, edx_, {a1, a2}); }
inline s32 SpawnRequest_ReadExcludeRadius(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009481A0, game::exe::fn::other::BSP_SpawnRequest_ReadExcludeRadius, self, {a1, a2, a3, a4, a5}); }
inline s32 SpawnManager_EnqueueRequest(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14) { return callVia<s32>(k3_00949530, game::exe::fn::spawnManager::enqueueRequest, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14}); }
inline s32 function_949610(Word self, Word a1) { return callVia<s32>(k3_00949610, game::exe::fn::other::fn_949610, self, {a1}); }
inline s32 SpawnManager_LuaSpawnNew(Word self, Word a1) { return callVia<s32>(k3_00949750, game::exe::fn::script::BSP_SpawnManager_LuaSpawnNew, self, {a1}); }
}
}
