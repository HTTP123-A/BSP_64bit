// xweapons4307f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons4307f0e_types.h"

namespace game::xweapons4307f0e {
constexpr u32 kTable_BombViewCamera = 0xCE3FD0;   // table of functions
constexpr u32 kTable_BombViewCamera_ = 0xCE3FAC;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
constexpr u32 kText_SC = 0xCE3F94;   // "@SC"
constexpr u32 kText__0SC = 0xCE3FB4;   // "0SC"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 CameraMover_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x42A830, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 CameraMover_ConstructBase(Word self) { return call<s32>(0x432750, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
