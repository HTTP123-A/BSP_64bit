// xmenu68f030f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu68f030f_types.h"

namespace game::xmenu68f030f {
constexpr u32 kText_AlliedDescription = game::exe::var::text::AlliedDescription;   // "AlliedDescription"
constexpr u32 kText_AlliedLuaCommand = game::exe::var::text::AlliedLuaCommand;   // "AlliedLuaCommand"
constexpr u32 kText_AlliedTitle = game::exe::var::text::AlliedTitle;   // "AlliedTitle"
constexpr u32 kText_Description = game::exe::var::text::Description;   // "Description"
constexpr u32 kText_JapaneseDescription = game::exe::var::text::JapaneseDescription;   // "JapaneseDescription"
constexpr u32 kText_JapaneseLuaCommand = game::exe::var::text::JapaneseLuaCommand;   // "JapaneseLuaCommand"
constexpr u32 kText_JapaneseTitle = game::exe::var::text::JapaneseTitle;   // "JapaneseTitle"
constexpr u32 kText_LuaCommand = game::exe::var::text::LuaCommand;   // "LuaCommand"
constexpr u32 kText_Title = game::exe::var::text::Title;   // "Title"
constexpr u32 kText_TitleDescList = game::exe::var::text::TitleDescList;   // "TitleDescList"
constexpr u32 kText_Type = game::exe::var::planes::nameType;   // "Type"
constexpr u32 kText_cooldowntime = game::exe::var::text::cooldowntime;   // "cooldowntime"
constexpr u32 kText_critical = game::exe::var::text::critical;   // "critical"
constexpr u32 kText_duration = game::exe::var::text::duration;   // "duration"
constexpr u32 kText_hidden = game::exe::var::text::hidden;   // "hidden"
constexpr u32 kText_hints_gameplay_general_hint = game::exe::var::text::hints_gameplay_general_hint;   // "hints.gameplay_general_hint"
constexpr u32 kText_hints_missionhint = game::exe::var::text::hints_missionhint;   // "hints.missionhint"
constexpr u32 kText_id = game::exe::var::text::id;   // "id"
constexpr u32 kText_missionspecific = game::exe::var::text::missionspecific;   // "missionspecific"
constexpr u32 kText_repeatable = game::exe::var::text::repeatable;   // "repeatable"
constexpr u32 kText_storingrule = game::exe::var::text::storingrule;   // "storingrule"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline Object_5* LuaObject_GetInteger(Word self) { return callVia<Object_5*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline Object_7* LuaObject_GetString(Word self) { return callVia<Object_7*>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline Object_5* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_5*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline Object_5* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<Object_5*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 HintDefinitionRecord_Destruct(Word self) { return callVia<s32>(k3_004C5720, game::exe::fn::menu::endPart, self); }
inline s32 HintDefinition_Destruct(Word self) { return callVia<s32>(k3_004C8F00, game::exe::fn::app::BSP_HintDefinition_Destruct_004c8f00, self); }
inline Object_9* function_5FD0C0(Word self, Word a1) { return callVia<Object_9*>(k3_005FD0C0, game::exe::fn::other::fn_5FD0C0, self, {a1}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, game::exe::fn::menu::fn_5FD650, self); }
inline s32 HintDefinition_Assign(Word self, Word a1) { return callVia<s32>(k3_005FD6F0, game::exe::fn::menu::copyPart, self, {a1}); }
inline Object_5* HintDefinition_AssignFull(Word self, Word a1) { return callVia<Object_5*>(k3_005FDD90, game::exe::fn::app::BSP_HintDefinition_AssignFull, self, {a1}); }
inline HintDefinition* function_5FFB20(Word self, Word a1) { return callVia<HintDefinition*>(k3_005FFB20, game::exe::fn::menu::fn_5FFB20, self, {a1}); }
}
}
