#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f89f0_types.h"

namespace game::h9f89f0 {
constexpr u32 kText_AttackLists = 0xD21C30;   // "AttackLists"
constexpr u32 kText_DepthCharge = 0xCFA700;   // "DepthCharge"
constexpr u32 kText_DiveBomb = 0xD06E1C;   // "DiveBomb"
constexpr u32 kText_FighterGun = 0xD21C08;   // "FighterGun"
constexpr u32 kText_Kamikaze = 0xCFA714;   // "Kamikaze"
constexpr u32 kText_LevelBomb = 0xD06EB0;   // "LevelBomb"
constexpr u32 kText_NonFighterGun = 0xD21C14;   // "NonFighterGun"
constexpr u32 kText_Strike = 0xD06CA4;   // "Strike"
constexpr u32 kText_TorpedoBomb = 0xD21C24;   // "TorpedoBomb"
constexpr u32 kText_initScript = 0xCE7CBC;   // "Scripts\\global\\luaMW_init.lua"
constexpr u32 kText_targetScript = 0xD21C3C;   // "Scripts\\datatables\\SquadronFreeAttackTargets.lua"
constexpr u32 kText_d = 0xCE3A34;   // "%d"
inline Ref<char>* const classNames = &global<Ref<char>>(0xE0CD80);
namespace exe {
template <class... A> s32 FormatString4(A... a) { return callVia<s32>(k3_009F6F40, 0x9F6F40, 0, {Word(a)...}); }
inline s32 ClassList_Add(Word self, Word a1) { return call<s32>(0x9F8960, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline const char* LuaObject_GetString(Word self) { return call<const char*>(0xB662B0, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
