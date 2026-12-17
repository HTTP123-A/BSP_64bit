#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_record_vector_insert_n_types.h"

namespace game::net_session_record_vector_insert_n {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_566310(Word self) { return callVia<s32>(k3_00566310, game::exe::fn::other::fn_566310, self); }
inline SessionRecord* function_567BA0(Word self) { return callVia<SessionRecord*>(k3_00567BA0, game::exe::fn::network::fn_567BA0, self); }
inline s32 SessionRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00570A30, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, self, {a1}); }
inline s32 function_570B10() { return callVia<s32>(k3_00570B10, game::exe::fn::network::fn_570B10, 0); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 function_572640(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00572640, game::exe::fn::network::fn_572640, 0, {a1, a2, a3}); }
inline SessionRecord* function_572910(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<SessionRecord*>(k3_00572910, game::exe::fn::other::fn_572910, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_573640(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00573640, game::exe::fn::other::fn_573640, 0, {a1, a2, a3}); }
inline SessionRecord* function_573DC0(Word self, Word a1, Word a2, Word a3) { return callVia<SessionRecord*>(k3_00573DC0, game::exe::fn::network::fn_573DC0, self, {a1, a2, a3}); }
inline SessionRecord* function_574430(Word self, Word a1, Word a2, Word a3) { return callVia<SessionRecord*>(k3_00574430, game::exe::fn::other::fn_574430, self, {a1, a2, a3}); }
}
}
