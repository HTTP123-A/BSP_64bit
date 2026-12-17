// xnetwork781430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork781430e_types.h"

namespace game::xnetwork781430e {
constexpr u32 kText_MultiScore = game::exe::var::text::MultiScore;   // "MultiScore"
constexpr u32 kText_MultiScore_save = game::exe::var::text::MultiScore_save;   // "MultiScore_save"
constexpr u32 kText_P1x = game::exe::var::text::P1x;   // "P1x"
constexpr u32 kText_copy_table = game::exe::var::text::copy_table;   // "]=copy_table("
constexpr u32 kText_x = game::exe::var::rdata::rdata_D04260;   // "])"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(game::exe::var::theGame);
inline u16& g_F871B0 = global<u16>(game::exe::var::data::data_F871B0);
namespace exe {
inline char* LuaStateOwner_DoBuffer(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B65EC0, game::exe::fn::script::BSP_LuaStateOwner_DoBuffer, self, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaObject_GetType(Word self) { return callVia<s32>(k3_00B65F80, game::exe::fn::mission::valueType, self); }
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline char* LuaObject_GetString(Word self) { return callVia<char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline char* LuaObject_Assign(Word self, Word a1) { return callVia<char*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(game::exe::fn::other::BSP_StringBuilder_AppendCString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendInt(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1BB0, game::exe::fn::other::BSP_StringBuilder_AppendInt, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, game::exe::fn::other::BSP_StringBuilder_Destroy, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, game::exe::fn::other::BSP_StringBuilder_Construct, self); }
inline char* BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<char*>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, game::exe::fn::other::BSP_BitCursor_WriteOwnedString, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return callVia<s32>(k3_006EDA20, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, self); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return callVia<s32>(k3_006EE040, game::exe::fn::script::BSP_MissionLuaVariantMap_DestroyNode, self); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return callVia<s32>(k3_006EE4E0, game::exe::fn::script::BSP_LuaVariantMap_InsertUnique, self, {a1, a2}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006EE960, game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return callVia<s32>(k3_006EEAF0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeHeader, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline char* SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct(Word self) { return callVia<char*>(k3_00768470, game::exe::fn::network::BSP_SessionMessage_MNETTABLESYNCENTITY_SYNC_Dest, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 MultiScoreHolder_Destruct(Word self) { return callVia<s32>(k3_00780C50, game::exe::fn::other::BSP_MultiScoreHolder_Destruct, self); }
inline s32 TMPL_LuaVariantPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00780CC0, game::exe::fn::script::TMPL_LuaVariantPair_Construct_00780cc0, self, {a1, a2}); }
inline s32 TMPL_LuaVariantPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00780D10, game::exe::fn::script::TMPL_LuaVariantPair_CopyConstruct_00780d10, self, {a1}); }
inline s32 NetTableKey_SetString(Word self, Word a1) { return callVia<s32>(k3_00781430, game::exe::fn::other::BSP_NetTableKey_SetString, self, {a1}); }
inline s32 NetTableKey_SetInteger(Word self, Word a1) { return callVia<s32>(k3_007814E0, game::exe::fn::other::BSP_NetTableKey_SetInteger, self, {a1}); }
inline String* NetTableSyncEntity_CopyName(Word self, Word a1) { return callVia<String*>(k3_00781540, game::exe::fn::other::BSP_NetTableSyncEntity_CopyName, self, {a1}); }
inline s32 NetTableSyncMessage_Construct(Word self, Word a1) { return callVia<s32>(k3_00781F60, game::exe::fn::other::BSP_NetTableSyncMessage_Construct, self, {a1}); }
inline s32 clear_four_dwords(Word self) { return callVia<s32>(k3_008849A0, game::exe::fn::other::clear_four_dwords_008849a0, self); }
inline s32 MissionLuaVariant_InitializeRaw20(Word self) { return callVia<s32>(k3_008849B0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeRaw20, self); }
inline char* variant_destruct(Word self) { return callVia<char*>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_set_int(Word self, Word a1) { return callVia<s32>(k3_008869F0, game::exe::fn::other::variant_set_int_008869f0, self, {a1}); }
inline s32 variant_set_string(Word self, Word a1) { return callVia<s32>(k3_00886A10, game::exe::fn::other::variant_set_string_00886a10, self, {a1}); }
}
}
