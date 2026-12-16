// xnetwork781430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork781430e_types.h"

namespace game::xnetwork781430e {
constexpr u32 kText_MultiScore = 0xD04080;   // "MultiScore"
constexpr u32 kText_MultiScore_save = 0xD04070;   // "MultiScore_save"
constexpr u32 kText_P1x = 0xD04264;   // "P1x"
constexpr u32 kText_copy_table = 0xD04250;   // "]=copy_table("
constexpr u32 kText_x = 0xD04260;   // "])"
inline Ref<Object_15>& g_E188A8 = global<Ref<Object_15>>(0xE188A8);
inline u16& g_F871B0 = global<u16>(0xF871B0);
namespace exe {
inline char* LuaStateOwner_DoBuffer(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B65EC0, 0xB65EC0, self, {a1, a2}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline s32 LuaObject_GetType(Word self) { return call<s32>(0xB65F80, self); }
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline char* LuaObject_GetString(Word self) { return call<char*>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline char* LuaObject_Assign(Word self, Word a1) { return call<char*>(0xB67690, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<char*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline StringBuilder* StringBuilder_AppendCString(Word self, Word ebx_, Word a1) { return callWith<StringBuilder*>(0xBD1A60, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline StringBuilder* StringBuilder_AppendInt(Word self, Word a1) { return callVia<StringBuilder*>(k3_00BD1BB0, 0xBD1BB0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 StringBuilder_Destroy(Word self) { return callVia<s32>(k3_00425F80, 0x425F80, self); }
inline StringBuilder* StringBuilder_Construct(Word self) { return callVia<StringBuilder*>(k3_00426500, 0x426500, self); }
inline char* BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<char*>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return call<s32>(0x6EDA20, self); }
inline s32 MissionLuaVariantMap_DestroyNode(Word self) { return callVia<s32>(k3_006EE040, 0x6EE040, self); }
inline s32 LuaVariantMap_InsertUnique(Word self, Word a1, Word a2) { return call<s32>(0x6EE4E0, self, {a1, a2}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 MissionLuaVariant_InitializeHeader(Word self) { return callVia<s32>(k3_006EEAF0, 0x6EEAF0, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline char* SessionMessage_MNETTABLESYNCENTITY_SYNC_Destruct(Word self) { return callVia<char*>(k3_00768470, 0x768470, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 MultiScoreHolder_Destruct(Word self) { return callVia<s32>(k3_00780C50, 0x780C50, self); }
inline s32 TMPL_LuaVariantPair_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00780CC0, 0x780CC0, self, {a1, a2}); }
inline s32 TMPL_LuaVariantPair_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00780D10, 0x780D10, self, {a1}); }
inline s32 NetTableKey_SetString(Word self, Word a1) { return callVia<s32>(k3_00781430, 0x781430, self, {a1}); }
inline s32 NetTableKey_SetInteger(Word self, Word a1) { return call<s32>(0x7814E0, self, {a1}); }
inline String* NetTableSyncEntity_CopyName(Word self, Word a1) { return callVia<String*>(k3_00781540, 0x781540, self, {a1}); }
inline s32 NetTableSyncMessage_Construct(Word self, Word a1) { return call<s32>(0x781F60, self, {a1}); }
inline s32 clear_four_dwords(Word self) { return callVia<s32>(k3_008849A0, 0x8849A0, self); }
inline s32 MissionLuaVariant_InitializeRaw20(Word self) { return callVia<s32>(k3_008849B0, 0x8849B0, self); }
inline char* variant_destruct(Word self) { return callVia<char*>(k3_00884AF0, 0x884AF0, self); }
inline s32 variant_set_int(Word self, Word a1) { return callVia<s32>(k3_008869F0, 0x8869F0, self, {a1}); }
inline s32 variant_set_string(Word self, Word a1) { return callVia<s32>(k3_00886A10, 0x886A10, self, {a1}); }
}
}
