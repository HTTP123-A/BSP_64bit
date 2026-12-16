// xshared4e6590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared4e6590e_types.h"

namespace game::xshared4e6590e {
constexpr u32 kText_N = game::exe::var::rdata::rdata_CE8BA4;   // "@~N"
constexpr u32 kText_eN = game::exe::vtable::Node;   // "`eN"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CameraPath_Destruct(Word self) { return call<s32>(game::exe::fn::camera::BSP_CameraPath_Destruct, self); }
inline s32 Landscape_Destruct(Word self) { return call<s32>(game::exe::fn::ocean::BSP_Landscape_Destruct, self); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
