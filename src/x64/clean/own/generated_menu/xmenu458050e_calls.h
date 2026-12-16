// xmenu458050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu458050e_types.h"

namespace game::xmenu458050e {
constexpr u32 kTable_MovieCameraTrack = 0xCE4DCC;   // table of functions
constexpr u32 kTable_MovieEntityTrack = 0xCE4DB8;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_455520() { return call<s32>(0x455520, 0); }
inline Object_23* function_455540() { return call<Object_23*>(0x455540, 0); }
inline s32 function_4555D0() { return call<s32>(0x4555D0, 0); }
inline Object_11* function_455680(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_00455680, 0x455680, 0, {a1, a2, a3}); }
inline s32 EntityTrack_FindActionBefore(Word self, Word a1, Word a2) { return callVia<s32>(k3_00455E30, 0x455E30, self, {a1, a2}); }
inline s32 ShakeChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00456420, 0x456420, self, {a1, a2, a3, a4, a5}); }
inline Object_16* function_457F30(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00457F30, 0x457F30, 0, {a1, a2, a3}); }
inline s32 function_457FF0(Word self, Word a1) { return callVia<s32>(k3_00457FF0, 0x457FF0, self, {a1}); }
inline Vec3* EntityTrack_EvalPosition(Word self, Word a1, Word a2, Word a3) { return call<Vec3*>(0x4581E0, self, {a1, a2, a3}); }
inline s32 MovieEntityTrack_Update(Word self, Word a1) { return call<s32>(0x459020, self, {a1}); }
inline s32 function_459900(Word self, Word a1) { return call<s32>(0x459900, self, {a1}); }
inline s32 function_4599A0(Word self, Word a1) { return call<s32>(0x4599A0, self, {a1}); }
inline s32 function_459AE0(Word self, Word a1) { return call<s32>(0x459AE0, self, {a1}); }
inline Object_7* function_459EA0(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_00459EA0, 0x459EA0, 0, {a1, a2, a3}); }
inline s32 MovieNamedList_Clear(Word self) { return call<s32>(0x459F40, self); }
inline Object_8* function_459FE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_00459FE0, 0x459FE0, self, {a1, a2, a3, a4}); }
inline s32 CameraTrack_UpdateShakes(Word self, Word ebx_) { return callWith<s32>(0x45ACC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline MovieEntityTrack* MovieEntityTrack_Construct(Word self) { return callVia<MovieEntityTrack*>(k3_0045B100, 0x45B100, self); }
inline s32 MovieAction_DestructBase(Word self) { return call<s32>(0x465610, self); }
inline s32 MovieTimedFlag_Construct(Word self, Word a1) { return callVia<s32>(k3_004658D0, 0x4658D0, self, {a1}); }
}
}
