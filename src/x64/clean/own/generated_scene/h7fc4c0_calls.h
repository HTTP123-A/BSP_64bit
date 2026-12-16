#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7fc4c0_types.h"

namespace game::h7fc4c0 {
constexpr u32 kText_x = 0xD08D18;   // " ,"
namespace exe {
inline const char* strtok(Word a1, Word a2) { return call<const char*>(0xBFB10D, 0, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline SetPlace* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<SetPlace*>(k3_004C7F10, 0x4C7F10, self, {a1, a2}); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, 0x5097D0, self, {a1}); }
inline bool Profile_OwnsContentId(Word self, Word a1) { return callVia<bool>(k3_007F8890, 0x7F8890, self, {a1}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, 0x90C560, self, {a1}); }
}
}
