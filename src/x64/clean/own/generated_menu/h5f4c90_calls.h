#pragma once
#include "h5f4c90_types.h"

namespace game::h5f4c90 {
inline s32* const table_E089F4 = &global<s32>(0xE089F4);
inline s32* const table_E08A2C = &global<s32>(0xE08A2C);
namespace exe {
inline ControlBindingScreen* STL_inst(Word self, Word a1) { return call<ControlBindingScreen*>(0xA9BE00, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline s32 OptionsScreen_SetRowValueText(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5F0800, self, {a1, a2, a3, a4}); }
inline s32 ControlBindingScreen_SetSliderRow(Word self, Word edx_) { return callRegisters<s32>(0x5F3750, self, edx_); }
inline s32 Settings_GetUnitLabelKey(Word self) { return call<s32>(0x8D4260, self); }
inline s32 Settings_GetLanguageLockitId(Word self) { return call<s32>(0x8D48C0, self); }
}
}
