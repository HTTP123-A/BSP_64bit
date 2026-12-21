#pragma once
#include "../generated_shared_layouts/xlayout772af0e_calls.h"

namespace game::xlayout772af0e::exe {
inline s32 function_429390(Word self) { return callVia<s32>(k3_00429390, game::exe::fn::network::fn_429390, self); }
inline s32 function_42A000() { return callVia<s32>(k3_0042A000, game::exe::fn::network::fn_42A000, 0); }
inline s32 function_76EB40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0076EB40, game::exe::fn::network::fn_76EB40, self, edx_, {a1, a2, a3, a4}); }
}
