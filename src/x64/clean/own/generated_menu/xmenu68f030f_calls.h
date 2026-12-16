// xmenu68f030f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu68f030f_types.h"

namespace game::xmenu68f030f {
constexpr u32 kText_AlliedDescription = 0xCF7BA4;   // "AlliedDescription"
constexpr u32 kText_AlliedLuaCommand = 0xCF7BB8;   // "AlliedLuaCommand"
constexpr u32 kText_AlliedTitle = 0xCF7BCC;   // "AlliedTitle"
constexpr u32 kText_Description = 0xCEBB4C;   // "Description"
constexpr u32 kText_JapaneseDescription = 0xCF7B6C;   // "JapaneseDescription"
constexpr u32 kText_JapaneseLuaCommand = 0xCF7B80;   // "JapaneseLuaCommand"
constexpr u32 kText_JapaneseTitle = 0xCF7B94;   // "JapaneseTitle"
constexpr u32 kText_LuaCommand = 0xCEBB58;   // "LuaCommand"
constexpr u32 kText_Title = 0xCEA510;   // "Title"
constexpr u32 kText_TitleDescList = 0xCF7ADC;   // "TitleDescList"
constexpr u32 kText_Type = 0xCE4780;   // "Type"
constexpr u32 kText_cooldowntime = 0xCF7B38;   // "cooldowntime"
constexpr u32 kText_critical = 0xCF7B60;   // "critical"
constexpr u32 kText_duration = 0xCF7B2C;   // "duration"
constexpr u32 kText_hidden = 0xCF50F4;   // "hidden"
constexpr u32 kText_hints_gameplay_general_hint = 0xCF7B10;   // "hints.gameplay_general_hint"
constexpr u32 kText_hints_missionhint = 0xCF7AEC;   // "hints.missionhint"
constexpr u32 kText_id = 0xCF16BC;   // "id"
constexpr u32 kText_missionspecific = 0xCF7B00;   // "missionspecific"
constexpr u32 kText_repeatable = 0xCF7B48;   // "repeatable"
constexpr u32 kText_storingrule = 0xCF7B54;   // "storingrule"
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline Object_5* LuaObject_GetInteger(Word self) { return call<Object_5*>(0xB66290, self); }
inline Object_7* LuaObject_GetString(Word self) { return call<Object_7*>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline Object_5* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_5*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline Object_5* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<Object_5*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 HintDefinitionRecord_Destruct(Word self) { return call<s32>(0x4C5720, self); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline Object_9* function_5FD0C0(Word self, Word a1) { return call<Object_9*>(0x5FD0C0, self, {a1}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, 0x5FD650, self); }
inline s32 HintDefinition_Assign(Word self, Word a1) { return call<s32>(0x5FD6F0, self, {a1}); }
inline Object_5* HintDefinition_AssignFull(Word self, Word a1) { return call<Object_5*>(0x5FDD90, self, {a1}); }
inline HintDefinition* function_5FFB20(Word self, Word a1) { return callVia<HintDefinition*>(k3_005FFB20, 0x5FFB20, self, {a1}); }
}
}
