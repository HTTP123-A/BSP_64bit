#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6037d0_types.h"

namespace game::h6037d0 {
constexpr u32 kText_felkialtojel_Text = 0xCF3F84;   // "felkialtojel_Text"
namespace exe {
inline GuiWidget* STL_inst_A9BE00(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline Object_8* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_8*>(0xAA7E00, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GuiWidget* STL_inst(Word self) { return call<GuiWidget*>(0x425E50, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline s32 HintDefinition_Destruct(Word self) { return call<s32>(0x4C8F00, self); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, 0x4D05E0, self); }
inline s32 PooledStringList_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004D48A0, 0x4D48A0, self, {a1}); }
inline HudPauseScreen* AwardTracker_GetSingleton(Word self) { return call<HudPauseScreen*>(0x4E1CA0, self); }
inline s32 function_5FCE00(Word self) { return call<s32>(0x5FCE00, self); }
inline Object_10* function_5FD220(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_005FD220, 0x5FD220, self, {a1, a2}); }
inline s32 function_5FD650(Word self) { return callVia<s32>(k3_005FD650, 0x5FD650, self); }
inline s32 function_5FF5D0(Word self, Word a1) { return callVia<s32>(k3_005FF5D0, 0x5FF5D0, self, {a1}); }
inline s32 STL_StringMapCI_Subscript(Word self, Word a1) { return call<s32>(0x6002B0, self, {a1}); }
inline s32 HudPauseScreen_HintMapPair(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FB0, 0x690FB0, self, {a1, a2}); }
}
}
