#pragma once
#include "ha3f100_types.h"

namespace game::ha3f100 {
constexpr u32 kText_SignInUser_d_S_d = 0xD240E0;   // " ...   SignInUser(%d)   ... S:%d"
constexpr u32 kText_XenonSystemManager_ChangeState_To_d = 0xD240B0;   // " ...   XenonSystemManager  ChangeState To %d"
namespace exe {
inline s32 function_A4D572(Word a1) { return call<s32>(0xA4D572, 0, {a1}); }
template <class... A> s32 function_4254B0(A... a) { return call<s32>(0x4254B0, 0, {Word(a)...}); }
}
}
