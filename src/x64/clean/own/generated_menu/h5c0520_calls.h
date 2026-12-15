#pragma once
#include "h5c0520_types.h"

namespace game::h5c0520 {
constexpr u32 kTable_HudMinimapScreen = 0xCF1404;   // table of functions
constexpr u32 kTable_HudMinimapScreen_ = 0xCF13EC;   // table of functions
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 function_5BFAC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5BFAC0, self, {a1, a2, a3, a4, a5}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
