#pragma once
#include "h7fc4c0_types.h"

namespace game::h7fc4c0 {
constexpr u32 kText_x = 0xD08D18;   // " ,"
namespace exe {
inline const char* strtok(Word a1, Word a2) { return call<const char*>(0xBFB10D, 0, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return call<String*>(0x41E870, self, {a1}); }
inline SetPlace* NativeStringSet_Find(Word self, Word a1, Word a2) { return call<SetPlace*>(0x4C7F10, self, {a1, a2}); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return call<s32>(0x5097D0, self, {a1}); }
inline bool Profile_OwnsContentId(Word self, Word a1) { return call<bool>(0x7F8890, self, {a1}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return call<bool>(0x90C560, self, {a1}); }
}
}
