#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6921b0_types.h"

namespace game::h6921b0 {
constexpr u32 kText_Gameplay = game::exe::var::text::Gameplay;   // "Gameplay"
constexpr u32 kText_HintSystemMessages = game::exe::var::text::HintSystemMessages;   // "HintSystemMessages"
constexpr u32 kText_Multi = game::exe::var::text::Multi;   // "Multi"
constexpr u32 kText_OTHER = game::exe::var::text::OTHER;   // "OTHER"
constexpr u32 kText_SYSTEM = game::exe::var::text::SYSTEM;   // "SYSTEM"
constexpr u32 kText_Scripts_datatables_HintSystemMessages_lu = game::exe::var::text::Scripts_datatables_HintSystemMessages_lu;   // "Scripts/datatables/HintSystemMessages.lua"
constexpr u32 kText_Single = game::exe::var::text::Single;   // "Single"
constexpr u32 kText_Unit = game::exe::var::text::Unit;   // "Unit"
constexpr u32 kText_Weapon = game::exe::var::text::Weapon;   // "Weapon"
namespace exe {
inline s32 AwardTracker_LoadHintDefinitions_placed(Word self, const void* arguments) { return callPlaced<s32>(game::exe::fn::app::BSP_AwardTracker_LoadHintDefinitions, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return callVia<s32>(k3_00B67700, game::exe::fn::lua::end, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4D7370(Word self, Word a1) { return callVia<s32>(k3_004D7370, game::exe::fn::menu::fn_4D7370, self, {a1}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, game::exe::fn::menu::fn_4DCDB0, self, {a1}); }
inline s32 AwardTracker_RebuildHintHistory(Word self) { return callVia<s32>(k3_00690CD0, game::exe::fn::other::BSP_AwardTracker_RebuildHintHistory, self); }
}
}
