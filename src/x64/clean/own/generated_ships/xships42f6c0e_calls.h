// xships42f6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships42f6c0e_types.h"

namespace game::xships42f6c0e {
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_Maxdepth = game::exe::var::text::Maxdepth;   // "Maxdepth"
constexpr u32 kText_Periscope = game::exe::var::text::Periscope;   // "Periscope"
constexpr u32 kText_Surface = game::exe::var::text::Surface;   // "Surface"
constexpr u32 kText_Underwater = game::exe::var::text::Underwater;   // "Underwater"
constexpr u32 kText_VG = game::exe::var::text::VG;   // " VG"
inline s32& g_E18698 = global<s32>(game::exe::var::data::data_E18698);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 CameraMover_SetTarget(Word self, Word a1) { return callVia<s32>(k3_0042F650, game::exe::fn::ai::BSP_CameraMover_SetTarget, self, {a1}); }
inline Object_9* function_474650() { return callVia<Object_9*>(k3_00474650, game::exe::fn::other::fn_474650, 0); }
inline s32 function_475090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00475090, game::exe::fn::other::fn_475090, self, {a1, a2, a3, a4, a5}); }
inline s32 SubmarineUnit_SetDepthLevel(Word self, Word a1) { return callVia<s32>(k3_008528B0, game::exe::fn::shipAi::setDepthLevel, self, {a1}); }
}
}
