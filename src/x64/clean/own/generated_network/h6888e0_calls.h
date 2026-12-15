#pragma once
#include "h6888e0_types.h"

namespace game::h6888e0 {
constexpr u32 kTable_MultiMenu = 0xCF7820;   // table of functions
inline s32& g_E198B4 = global<s32>(0xE198B4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 FrontEndManager_DestroyBase(Word self) { return call<s32>(0x684FA0, self); }
inline s32 ScreenList_PushBack(Word self, Word a1) { return call<s32>(0x686C20, self, {a1}); }
}
}
