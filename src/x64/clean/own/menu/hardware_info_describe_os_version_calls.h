#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hardware_info_describe_os_version_types.h"

namespace game::menu_hardware_info_describe_os_version {
constexpr u32 kLocalMachine = 2147483650u;   // HKEY_LOCAL_MACHINE
namespace exe {
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
}
}
