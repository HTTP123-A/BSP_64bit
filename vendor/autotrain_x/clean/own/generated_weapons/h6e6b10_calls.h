#pragma once
#include "h6e6b10_types.h"

namespace game::h6e6b10 {
constexpr u32 kText_id = 0xCF16BC;   // "id"
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_5>& g_F89A54 = global<Ref<Object_5>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_4>& g_F89AA8 = global<Ref<Object_4>>(0xF89AA8);
namespace exe {
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
