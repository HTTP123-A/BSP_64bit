#pragma once
#include "h4affe0_types.h"

namespace game::h4affe0 {

namespace exe {
inline s32 NativeTaggedB6_ReadDword38(Word self) { return call<s32>(0xB6D980, self); }
inline void Node_SetWord50(Word self, Word a1) { call(0xB6DCA0, self, {a1}); }
inline SoldierGlobals* SoldierGlobals_GetSingleton() { return call<SoldierGlobals*>(0x485520, 0); }
inline void ClassEntity37_SEntityInitBase(Word self) { call(0x48DBD0, self); }
}
}
