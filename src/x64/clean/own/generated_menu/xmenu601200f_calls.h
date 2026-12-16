// xmenu601200f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu601200f_types.h"

namespace game::xmenu601200f {
constexpr u32 kText_AAAAAA = 0xCF3F58;   // "AAAAAA"
constexpr u32 kText_button_Icon = 0xCF3F70;   // "button_Icon"
constexpr u32 kText_felkialtojel_Text = 0xCF3F84;   // "felkialtojel_Text"
constexpr u32 kText_hint_Text = 0xCEF2F4;   // "hint_Text"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
namespace exe {
inline s32 GuiListbox_ClearItems(Word self) { return call<s32>(0xA9BF90, self); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiListbox_EnablePaging(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA9E230, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline Object_18* GuiWidget_GetSize(Word self) { return call<Object_18*>(0xAA6740, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 function_4B7DE0(Word self) { return call<s32>(0x4B7DE0, self); }
inline Object_19* PooledStringList_AllocateSentinel() { return call<Object_19*>(0x4C3020, 0); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 RenderAliasList_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x4D26A0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline Object_12* AwardTracker_GetSingleton(Word self) { return call<Object_12*>(0x4E1CA0, self); }
inline AwardTracker* function_5FD120(Word self, Word a1) { return call<AwardTracker*>(0x5FD120, self, {a1}); }
inline Object_21* function_5FD4B0(Word self, Word a1, Word a2) { return callVia<Object_21*>(k3_005FD4B0, 0x5FD4B0, self, {a1, a2}); }
inline s32 HintDefinition_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_005FE010, 0x5FE010, self, {a1}); }
inline s32 function_5FE9E0(Word self, Word a1) { return call<s32>(0x5FE9E0, self, {a1}); }
inline String* function_5FF5D0(Word self, Word a1) { return callVia<String*>(k3_005FF5D0, 0x5FF5D0, self, {a1}); }
inline s32 function_5FFB20(Word self, Word a1) { return callVia<s32>(k3_005FFB20, 0x5FFB20, self, {a1}); }
inline Object_20* STL_StringMapCI_Subscript(Word self, Word a1) { return call<Object_20*>(0x6002B0, self, {a1}); }
}
}
