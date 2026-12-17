// xmenu458050e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu458050e_types.h"

namespace game::xmenu458050e {
constexpr u32 kTable_MovieCameraTrack = game::exe::var::rdata::rdata_CE4DCC;   // table of functions
constexpr u32 kTable_MovieEntityTrack = game::exe::var::rdata::rdata_CE4DB8;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_455520() { return callVia<s32>(k3_00455520, game::exe::fn::other::fn_455520, 0); }
inline Object_23* function_455540() { return callVia<Object_23*>(k3_00455540, game::exe::fn::other::fn_455540, 0); }
inline s32 function_4555D0() { return callVia<s32>(k3_004555D0, game::exe::fn::other::fn_4555D0, 0); }
inline Object_11* function_455680(Word a1, Word a2, Word a3) { return callVia<Object_11*>(k3_00455680, game::exe::fn::menu::fn_455680, 0, {a1, a2, a3}); }
inline s32 EntityTrack_FindActionBefore(Word self, Word a1, Word a2) { return callVia<s32>(k3_00455E30, game::exe::fn::other::BSP_EntityTrack_FindActionBefore, self, {a1, a2}); }
inline s32 ShakeChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00456420, game::exe::fn::other::BSP_ShakeChannel_Construct, self, {a1, a2, a3, a4, a5}); }
inline Object_16* function_457F30(Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_00457F30, game::exe::fn::menu::fn_457F30, 0, {a1, a2, a3}); }
inline s32 function_457FF0(Word self, Word a1) { return callVia<s32>(k3_00457FF0, game::exe::fn::scene::fn_457FF0, self, {a1}); }
inline Vec3* EntityTrack_EvalPosition(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_004581E0, game::exe::fn::other::BSP_EntityTrack_EvalPosition, self, {a1, a2, a3}); }
inline s32 MovieEntityTrack_Update(Word self, Word a1) { return callVia<s32>(k3_00459020, game::exe::fn::other::BSP_MovieEntityTrack_Update, self, {a1}); }
inline s32 function_459900(Word self, Word a1) { return callVia<s32>(k3_00459900, game::exe::fn::other::fn_459900, self, {a1}); }
inline s32 function_4599A0(Word self, Word a1) { return callVia<s32>(k3_004599A0, game::exe::fn::other::fn_4599A0, self, {a1}); }
inline s32 function_459AE0(Word self, Word a1) { return callVia<s32>(k3_00459AE0, game::exe::fn::other::fn_459AE0, self, {a1}); }
inline Object_7* function_459EA0(Word a1, Word a2, Word a3) { return callVia<Object_7*>(k3_00459EA0, game::exe::fn::menu::fn_459EA0, 0, {a1, a2, a3}); }
inline s32 MovieNamedList_Clear(Word self) { return callVia<s32>(k3_00459F40, game::exe::fn::other::BSP_MovieNamedList_Clear, self); }
inline Object_8* function_459FE0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_8*>(k3_00459FE0, game::exe::fn::menu::fn_459FE0, self, {a1, a2, a3, a4}); }
inline s32 CameraTrack_UpdateShakes(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_CameraTrack_UpdateShakes, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline MovieEntityTrack* MovieEntityTrack_Construct(Word self) { return callVia<MovieEntityTrack*>(k3_0045B100, game::exe::fn::other::BSP_MovieEntityTrack_Construct, self); }
inline s32 MovieAction_DestructBase(Word self) { return callVia<s32>(k3_00465610, game::exe::fn::other::BSP_MovieAction_DestructBase, self); }
inline s32 MovieTimedFlag_Construct(Word self, Word a1) { return callVia<s32>(k3_004658D0, game::exe::fn::other::BSP_MovieTimedFlag_Construct, self, {a1}); }
}
}
