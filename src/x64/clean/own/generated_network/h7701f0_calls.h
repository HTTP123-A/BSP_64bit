#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7701f0_types.h"

namespace game::h7701f0 {
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline s32& g_F1AF2C = global<s32>(0xF1AF2C);
namespace exe {
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 SceneRecordList_DestroyAll(Word self) { return callVia<s32>(k3_004BF930, 0x4BF930, self); }
inline s32 function_783F20(Word self, Word a1) { return callVia<s32>(k3_00783F20, 0x783F20, self, {a1}); }
}
}
