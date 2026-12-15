#pragma once
#include "h90ea00_types.h"

namespace game::h90ea00 {
constexpr u32 kTable_LuaObjectHolder = 0xD18784;   // table of functions
constexpr u32 kTable_PlayerProfile = 0xCE3784;   // table of functions
constexpr u32 kText_scoring = 0xCF8268;   // "scoring"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObjectHolder_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x90E920, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaObject_SetNil(Word self, Word a1) { return call<s32>(0xB67350, self, {a1}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return call<s32>(0xB67580, self, {a1}); }
inline s32 LuaObject_Destruct(Word self) { return call<s32>(0xB67700, self); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return call<s32>(0x908A30, self, {a1}); }
}
}
