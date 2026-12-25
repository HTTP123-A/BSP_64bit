#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9f89f0_types.h"

namespace game::h9f89f0 {
constexpr u32 kText_AttackLists = game::exe::var::text::AttackLists;   // "AttackLists"
constexpr u32 kText_DepthCharge = game::exe::var::text::DepthCharge;   // "DepthCharge"
constexpr u32 kText_DiveBomb = game::exe::var::text::DiveBomb;   // "DiveBomb"
constexpr u32 kText_FighterGun = game::exe::var::text::FighterGun;   // "FighterGun"
constexpr u32 kText_Kamikaze = game::exe::var::text::Kamikaze;   // "Kamikaze"
constexpr u32 kText_LevelBomb = game::exe::var::text::LevelBomb;   // "LevelBomb"
constexpr u32 kText_NonFighterGun = game::exe::var::text::NonFighterGun;   // "NonFighterGun"
constexpr u32 kText_Strike = game::exe::var::text::Strike;   // "Strike"
constexpr u32 kText_TorpedoBomb = game::exe::var::text::TorpedoBomb;   // "TorpedoBomb"
constexpr u32 kText_initScript = game::exe::var::text::Scripts_global_luaMW_init_lua;   // "Scripts\\global\\luaMW_init.lua"
constexpr u32 kText_targetScript = game::exe::var::text::Scripts_datatables_SquadronFreeAttackTar;   // "Scripts\\datatables\\SquadronFreeAttackTargets.lua"
constexpr u32 kText_d = game::exe::var::text::formatOfInteger;   // "%d"
inline Ref<char>* const classNames = &global<Ref<char>>(game::exe::var::data::data_E0CD80);
namespace exe {
template <class... A> s32 FormatString4(A... a) { return callVia<s32>(k3_009F6F40, game::exe::fn::other::BSP_FormatString4, 0, {Word(a)...}); }
inline s32 ClassList_Add(Word self, Word a1) { return callVia<s32>(k3_009F8960, game::exe::fn::other::fn_9F8960, self, {a1}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline const char* LuaObject_GetString(Word self) { return callVia<const char*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
