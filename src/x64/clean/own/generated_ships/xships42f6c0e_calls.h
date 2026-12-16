// xships42f6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships42f6c0e_types.h"

namespace game::xships42f6c0e {
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Maxdepth = 0xCE5478;   // "Maxdepth"
constexpr u32 kText_Periscope = 0xCE5418;   // "Periscope"
constexpr u32 kText_Surface = 0xCE5490;   // "Surface"
constexpr u32 kText_Underwater = 0xCE5484;   // "Underwater"
constexpr u32 kText_VG = 0xCE5E38;   // " VG"
inline s32& g_E18698 = global<s32>(0xE18698);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, 0x42F650, self, {a1}); }
inline Object_9* function_474650() { return call<Object_9*>(0x474650, 0); }
inline s32 function_475090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x475090, self, {a1, a2, a3, a4, a5}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, 0x8528B0, self, {a1}); }
}
}
