#pragma once
#include "../generated_shared_layouts/xlayout5707a0e_calls.h"

namespace game::xlayout5707a0e::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, game::exe::fn::network::BSP_SessionRecord_LessBySortKey, self, {a1, a2}); }
inline s32 STL_WString_AssignSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0056F160, game::exe::fn::other::STL_WString_AssignSubstr_0056f160, self, {a1, a2, a3}); }
inline s32 STL_WString_Clear(Word self) { return callVia<s32>(k3_0056F280, game::exe::fn::other::STL_WString_Clear_0056f280, self); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, game::exe::fn::network::BSP_SessionRecord_Reset, self); }
inline SessionRecord* SessionRecord_CopyConstruct(Word self, Word a1) { return callVia<SessionRecord*>(k3_00570A30, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, self, {a1}); }
inline SessionRecord* SessionRecord_Assign(Word self, Word a1) { return callVia<SessionRecord*>(k3_00571A20, game::exe::fn::network::BSP_SessionRecord_Assign, self, {a1}); }
}
