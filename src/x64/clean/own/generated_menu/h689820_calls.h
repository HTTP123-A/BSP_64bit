#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h689820_types.h"

namespace game::h689820 {
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 GameInputContexts_SetLevel4Set(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004D8C00, 0x4D8C00, 0, {a1, a2, a3}); }
template <class... A> s32 FrontEndScreens_SetLevel4Set(A... a) { return call<s32>(0x4F8710, 0, {Word(a)...}); }
inline bool FrontEndManager_ApplyInterfaceRequest(Word self, Word a1, Word a2) { return callVia<bool>(k3_00684600, 0x684600, self, {a1, a2}); }
}
}
