#pragma once
#include "h5efab0_types.h"

namespace game::h5efab0 {
inline s32& g_F88A38 = global<s32>(0xF88A38);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return call<bool>(0xA3E510, self); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return call<s32>(0xA3EAC0, self); }
inline s32 function_A4D43A(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0xA4D43A, 0, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 function_BF9DAA(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF9DAA, 0, {a1, a2, a3, a4, a5}); }
}
}
