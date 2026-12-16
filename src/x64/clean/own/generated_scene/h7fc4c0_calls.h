#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7fc4c0_types.h"

namespace game::h7fc4c0 {
constexpr u32 kText_x = game::exe::var::rdata::rdata_D08D18;   // " ,"
namespace exe {
inline const char* strtok(Word a1, Word a2) { return call<const char*>(game::exe::fn::other::fn_BFB10D, 0, {a1, a2}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline SetPlace* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<SetPlace*>(k3_004C7F10, game::exe::fn::other::BSP_NativeStringSet_Find, self, {a1, a2}); }
inline s32 Profile_GetNamedCounter(Word self, Word a1) { return callVia<s32>(k3_005097D0, game::exe::fn::files::BSP_Profile_GetNamedCounter, self, {a1}); }
inline bool Profile_OwnsContentId(Word self, Word a1) { return callVia<bool>(k3_007F8890, game::exe::fn::files::BSP_Profile_OwnsContentId, self, {a1}); }
inline bool MissionProgress_IsCompleted(Word self, Word a1) { return callVia<bool>(k3_0090C560, game::exe::fn::script::BSP_MissionProgress_IsCompleted, self, {a1}); }
}
}
