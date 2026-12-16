// xphysicsc3cc30f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc3cc30f_types.h"

namespace game::xphysicsc3cc30f {

namespace exe {
inline s32 Vec3d_CrossReversed(Word self, Word edx_, Word eax_) { return callWith<s32>(game::exe::fn::other::BSP_Vec3d_CrossReversed, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {}); }
inline s32 Vec3d_ScaleInPlace(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::other::BSP_Vec3d_ScaleInPlace, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
