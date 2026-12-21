#pragma once
#include "../lanec_shared_layouts/xlayout468cd0_calls.h"

namespace game::xlayout468cd0::exe {
inline bool function_A51D40() { return call<bool>(game::exe::fn::other::fn_A51D40, 0); }
inline s32 function_A51EE0(Word a1) { return call<s32>(game::exe::fn::other::fn_A51EE0, 0, {a1}); }
inline s32 function_A54010(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_A54010, self, {a1, a2}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
}
