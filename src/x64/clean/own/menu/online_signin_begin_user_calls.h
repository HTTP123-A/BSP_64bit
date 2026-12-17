#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "online_signin_begin_user_types.h"

namespace game::menu_online_signin_begin_user {
namespace exe {
inline s32 function_A4D572(Word a1) { return callVia<s32>(k3_00A4D572, game::exe::fn::network::fn_A4D572, 0, {a1}); }
template <class... A> s32 function_4254B0(A... a) { return call<s32>(game::exe::fn::planes::complain, 0, {Word(a)...}); }
}
}
