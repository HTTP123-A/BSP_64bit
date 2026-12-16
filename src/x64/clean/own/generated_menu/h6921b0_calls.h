#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6921b0_types.h"

namespace game::h6921b0 {
constexpr u32 kText_Gameplay = 0xCF7C80;   // "Gameplay"
constexpr u32 kText_HintSystemMessages = 0xCF7CA4;   // "HintSystemMessages"
constexpr u32 kText_Multi = 0xCF7C68;   // "Multi"
constexpr u32 kText_OTHER = 0xCF7C78;   // "OTHER"
constexpr u32 kText_SYSTEM = 0xCF7C9C;   // "SYSTEM"
constexpr u32 kText_Scripts_datatables_HintSystemMessages_lu = 0xCF7CB8;   // "Scripts/datatables/HintSystemMessages.lua"
constexpr u32 kText_Single = 0xCF7C70;   // "Single"
constexpr u32 kText_Unit = 0xCF7C8C;   // "Unit"
constexpr u32 kText_Weapon = 0xCF7C94;   // "Weapon"
namespace exe {
inline s32 AwardTracker_LoadHintDefinitions_placed(Word self, const void* arguments) { return callPlaced<s32>(0x68F030, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4D7370(Word self, Word a1) { return callVia<s32>(k3_004D7370, 0x4D7370, self, {a1}); }
inline s32 function_4DCDB0(Word self, Word a1) { return callVia<s32>(k3_004DCDB0, 0x4DCDB0, self, {a1}); }
inline s32 AwardTracker_RebuildHintHistory(Word self) { return callVia<s32>(k3_00690CD0, 0x690CD0, self); }
}
}
