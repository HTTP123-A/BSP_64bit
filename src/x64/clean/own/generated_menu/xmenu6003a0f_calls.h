// xmenu6003a0f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu6003a0f_types.h"

namespace game::xmenu6003a0f {
constexpr u32 kText_AAAAAA = 0xCF3F58;   // "AAAAAA"
constexpr u32 kText_Nincs_description_a_hintben = 0xCF3F38;   // "Nincs description a hintben."
constexpr u32 kText_pc = 0xCEBD30;   // "_pc"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline u8& g_F88A30 = global<u8>(0xF88A30);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 Localization_ResolveKeyList(Word self, Word a1, Word a2) { return call<s32>(0xA9FAD0, self, {a1, a2}); }
inline Object_14* GuiWidget_GetSize(Word self) { return call<Object_14*>(0xAA6740, self); }
inline Object_12* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Object_12*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<String*>(0x436630, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline s32 AwardTracker_GetSingleton(Word self) { return call<s32>(0x4E1CA0, self); }
inline s32 function_5FCE00(Word self) { return call<s32>(0x5FCE00, self); }
inline Object_7* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_005FD220, 0x5FD220, self, {a1, a2}); }
inline s32 HudPauseScreen_RunLuaCommand(Word a1, Word a2) { return callVia<s32>(k3_005FD360, 0x5FD360, 0, {a1, a2}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, 0x5FD650, self); }
inline s32 HintDefinition_AssignFull(Word self, Word a1) { return call<s32>(0x5FDD90, self, {a1}); }
inline s32 function_5FF5D0(Word self, Word a1) { return callVia<s32>(k3_005FF5D0, 0x5FF5D0, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, 0x5FFB20, self, {a1}); }
inline s32 STL_StringMapCI_Subscript(Word self, Word a1) { return call<s32>(0x6002B0, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
