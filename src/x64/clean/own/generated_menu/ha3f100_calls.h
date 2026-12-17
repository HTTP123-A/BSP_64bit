#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha3f100_types.h"

namespace game::ha3f100 {
constexpr u32 kText_SignInUser_d_S_d = game::exe::var::text::SignInUser_d_S_d;   // " ...   SignInUser(%d)   ... S:%d"
constexpr u32 kText_XenonSystemManager_ChangeState_To_d = game::exe::var::text::XenonSystemManager_ChangeState_To_d;   // " ...   XenonSystemManager  ChangeState To %d"
namespace exe {
inline s32 function_A4D572(Word a1) { return callVia<s32>(k3_00A4D572, game::exe::fn::network::fn_A4D572, 0, {a1}); }
template <class... A> s32 function_4254B0(A... a) { return call<s32>(game::exe::fn::planes::complain, 0, {Word(a)...}); }
}
}
