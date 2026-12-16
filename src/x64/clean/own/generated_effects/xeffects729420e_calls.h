// xeffects729420e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects729420e_types.h"

namespace game::xeffects729420e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_DecalListCFF230 = 0xCFF230;   // table of functions
constexpr u32 kTable_DecalSystem = 0xCFF2A0;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Decals = 0xCFA16C;   // "Decals"
constexpr u32 kText_FadeOutTime = 0xCFF250;   // "FadeOutTime"
constexpr u32 kText_LifeTime = 0xCFF25C;   // "LifeTime"
constexpr u32 kText_Maxnum = 0xCFF270;   // "Maxnum"
constexpr u32 kText_Radius = 0xCE5B54;   // "Radius"
constexpr u32 kText_Shader = 0xCFF268;   // "Shader"
constexpr u32 kText_Size = 0xCFF278;   // "Size"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_cDecalList_AddDecal = 0xCFF238;   // "cDecalList::AddDecal"
constexpr u32 kText_cDecalManager_Update = 0xCFF2A4;   // "cDecalManager::Update"
constexpr u32 kText_decal_mvfm = 0xCFF224;   // "decal.mvfm"
constexpr u32 kText_scripts_datatables_decals_lua = 0xCFF280;   // "scripts/datatables/decals.lua"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E1AEA4 = global<s32>(0xE1AEA4);
inline u8& g_E1AEA8 = global<u8>(0xE1AEA8);
inline s32& g_E1AEAC = global<s32>(0xE1AEAC);
inline u8& g_E1AEB0 = global<u8>(0xE1AEB0);
inline Ref<Object_33>& g_F8D394 = global<Ref<Object_33>>(0xF8D394);
inline s32& g_108FF50 = global<s32>(0x108FF50);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline DecalDefinition* LuaObject_GetString(Word self) { return call<DecalDefinition*>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 RefChain_UnlinkAndRelease(Word self, Word a1) { return callVia<s32>(k3_00B85B30, 0xB85B30, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline Object_27* EffectReference_AdoptWithoutRetain(Word self, Word a1) { return call<Object_27*>(0x484620, self, {a1}); }
inline s32 DecalRecordVector_Reserve(Word self, Word a1) { return call<s32>(0x73E9A0, self, {a1}); }
inline s32 NativeDwordVector_Resize_73EA40(Word self, Word a1) { return call<s32>(0x73EA40, self, {a1}); }
inline s32 DecalSystem_BaseCtor(Word self) { return call<s32>(0x73FA70, self); }
inline s32 DecalManager_Destruct(Word self) { return call<s32>(0x73FB10, self); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return call<s32>(0x73FC70, self, {a1}); }
inline s32 DecalRecordVector_Resize(Word self, Word a1) { return call<s32>(0x73FD00, self, {a1}); }
inline s32 RefPairHolder_ReleaseAll(Word self) { return callVia<s32>(k3_007401B0, 0x7401B0, self); }
inline DecalDefinition* DecalDefinition_Ctor(Word self) { return callVia<DecalDefinition*>(k3_00740410, 0x740410, self); }
inline s32 function_744C40(Word self, Word a1) { return call<s32>(0x744C40, self, {a1}); }
inline s32 LandFort_SetEffectAnchor(Word self, Word a1) { return callVia<s32>(k3_00745130, 0x745130, self, {a1}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<LandFort>* PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<Ref<LandFort>*>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008689C0, 0x8689C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 Unit_ReleaseEffects(Word self) { return call<s32>(0x95D400, self); }
}
}
