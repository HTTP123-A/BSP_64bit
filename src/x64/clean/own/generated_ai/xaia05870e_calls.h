// xaia05870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xaia05870e_types.h"

namespace game::xaia05870e {

namespace exe {
inline s32 function_9FED00(Word self) { return callVia<s32>(k3_009FED00, game::exe::fn::other::fn_9FED00, self); }
inline s32 function_9FF140(Word self) { return callVia<s32>(k3_009FF140, game::exe::fn::other::fn_9FF140, self); }
inline u32 function_9FF490(Word self) { return callVia<u32>(k3_009FF490, game::exe::fn::other::fn_9FF490, self); }
inline u32 function_9FF6B0(Word a1, Word a2, Word a3) { return callVia<u32>(k3_009FF6B0, game::exe::fn::AI::fn_9FF6B0, 0, {a1, a2, a3}); }
inline u32 function_A00FB0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<u32>(k3_00A00FB0, game::exe::fn::AI::fn_A00FB0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_A02600(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A02600, game::exe::fn::other::fn_A02600, 0, {a1, a2, a3}); }
inline s32 function_A03DE0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A03DE0, game::exe::fn::AI::fn_A03DE0, self, {a1, a2, a3, a4, a5}); }
inline u32 function_A03E60(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00A03E60, game::exe::fn::AI::fn_A03E60, self, {a1, a2, a3}); }
inline u32 function_A04400(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_00A04400, game::exe::fn::AI::fn_A04400, self, {a1, a2, a3, a4, a5}); }
inline u32 function_A04480(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00A04480, game::exe::fn::other::fn_A04480, self, {a1, a2, a3}); }
inline Object_6* function_A050A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_6*>(k3_00A050A0, game::exe::fn::other::fn_A050A0, self, {a1, a2, a3, a4}); }
inline s32 function_A05290() { return callVia<s32>(k3_00A05290, game::exe::fn::AI::fn_A05290, 0); }
inline s32 function_A05600(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A05600, game::exe::fn::AI::fn_A05600, self, {a1, a2, a3, a4}); }
inline u32 function_A05990(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_00A05990, game::exe::fn::AI::fn_A05990, self, {a1, a2, a3, a4}); }
inline u32 function_A065A0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<u32>(k3_00A065A0, game::exe::fn::AI::fn_A065A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 AiGroup_LeaderPoint(Word self) { return callVia<s32>(k3_00A10C20, game::exe::fn::other::BSP_AiGroup_LeaderPoint, self); }
inline s32 AiCommand_RetreatPickDirection(Word self, Word a1) { return callVia<s32>(k3_00A11530, game::exe::fn::other::BSP_AiCommand_RetreatPickDirection, self, {a1}); }
inline AiGroup* AiCautiousApproach_VisitRoutePoints(Word self, Word a1, Word a2) { return callVia<AiGroup*>(k3_00A12580, game::exe::fn::other::BSP_AiCautiousApproach_VisitRoutePoints, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline AiGroup* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<AiGroup*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_59CAC0(Word self) { return callVia<s32>(k3_0059CAC0, game::exe::fn::planes::countPoints, self); }
inline s32 function_59CAE0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0059CAE0, game::exe::fn::shared::fn_59CAE0, self, {a1, a2}); }
inline Object_16* Unit_DirectorPathObject0(Word self) { return callVia<Object_16*>(k3_00778860, game::exe::fn::unit::directorPathObject0, self); }
}
}
