// xcamera_and_input42aa00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xcamera_and_input42aa00e_types.h"

namespace game::xcamera_and_input42aa00e {

namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CameraMover_ApplyZoom(Word self) { return call<s32>(0x42C610, self); }
inline s32 CameraMover_BuildFrustumPlanes(Word self) { return callVia<s32>(k3_0042E180, 0x42E180, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
