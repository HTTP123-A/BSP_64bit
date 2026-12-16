// xmission90e600_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission90e600_types.h"

namespace game::xmission90e600 {
constexpr u32 kText_active = 0xCE4A08;   // "active"
constexpr u32 kText_deadMeat = 0xD190D8;   // "deadMeat"
constexpr u32 kText_entity = 0xD190E4;   // "_entity"
constexpr u32 kText_invincible = 0xD190CC;   // "invincible"
constexpr u32 kText_localFrame = 0xCF82A4;   // "localFrame"
constexpr u32 kText_name = 0xCE49B8;   // "name"
constexpr u32 kText_parentID = 0xCF82B0;   // "parentID"
constexpr u32 kText_party = 0xD14754;   // "party"
constexpr u32 kText_race = 0xD190EC;   // "race"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
constexpr u32 kText_x = 0xD18BE4;   // "{...}"
constexpr u32 kText_x_ = 0xCF3F98;   // "..."
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, 0xBD2FC0, self); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_27* GameSettings_GetSingleton(Word self) { return call<Object_27*>(0x424C40, self); }
inline Object_6* NativeString_Concat(Word self, Word a1, Word a2) { return call<Object_6*>(0x4261A0, self, {a1, a2}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, 0x43C1C0, self, edx_); }
inline s32 DecalList_AddDecal(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x7407C0, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline u8 World_GroundHeightAt(Word self, Word a1, Word a2) { return call<u8>(0x903860, self, {a1, a2}); }
inline s32 function_90E600(Word self, Word a1) { return call<s32>(0x90E600, self, {a1}); }
inline s32 ObserverEndpoint_NotifySlot08IfAny(Word self) { return callVia<s32>(k3_00925C90, 0x925C90, self); }
inline s32 GameEntity_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x9289E0, self, {a1}); }
inline s32 function_92CD30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CD30, 0x92CD30, 0, {a1, a2, a3}); }
inline s32 function_92CD70(Word a1, Word a2, Word a3) { return call<s32>(0x92CD70, 0, {a1, a2, a3}); }
inline s32 function_92F080(Word a1, Word a2, Word a3) { return call<s32>(0x92F080, 0, {a1, a2, a3}); }
inline s32 named_row_find(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0093A8B0, 0x93A8B0, self, edx_, {a1}); }
inline s32 function_93BC30(Word self, Word a1) { return call<s32>(0x93BC30, self, {a1}); }
inline float Math_RoundToStep(Word a1, Word a2) { return callFloat(0x93EEE0, 0, {a1, a2}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x982C50, self, {a1, a2, a3}); }
}
}
