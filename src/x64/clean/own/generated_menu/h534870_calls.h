#pragma once
#include "h534870_types.h"

namespace game::h534870 {
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline Ref<Unit>* UnitGroup_MemberRecordAt(Word self, Word a1) { return call<Ref<Unit>*>(0x70D070, self, {a1}); }
inline u32 WeaponDirector_CurrentCommand(Word self) { return call<u32>(0x71BE40, self); }
inline s32 GuiText_SetLocalisedCString(Word self, Word a1, Word a2) { return call<s32>(0xABBE50, self, {a1, a2}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
inline float function_939F70(Word self) { return callFloat(0x939F70, self); }
inline float function_939F80(Word self) { return callFloat(0x939F80, self); }
inline float function_939FB0(Word self) { return callFloat(0x939FB0, self); }
inline float function_939FC0(Word self) { return callFloat(0x939FC0, self); }
inline s32 Hud_PayloadIconFrame(Word a1) { return call<s32>(0x653200, 0, {a1}); }
}
}
