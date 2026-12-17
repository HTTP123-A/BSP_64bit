#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "function_5ba1f0_types.h"

namespace game::menu_function_5ba1f0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_4484F0(Word self) { return callVia<s32>(k3_004484F0, game::exe::fn::other::fn_4484F0, self); }
inline s32 function_5B63C0(Word self) { return callVia<s32>(k3_005B63C0, game::exe::fn::menu::fn_5B63C0, self); }
inline s32 function_5B7140(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_005B7140, game::exe::fn::menu::fn_5B7140, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_5B79B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B79B0, game::exe::fn::menu::fn_5B79B0, 0, {a1, a2, a3}); }
inline s32 function_5B7EA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B7EA0, game::exe::fn::other::fn_5B7EA0, 0, {a1, a2, a3}); }
inline s32 function_5B8220(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B8220, game::exe::fn::menu::fn_5B8220, self, {a1, a2, a3}); }
inline s32 function_5B9020(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_005B9020, game::exe::fn::other::fn_5B9020, self, {a1, a2, a3}); }
inline s32 function_5B9CD0() { return callVia<s32>(k3_005B9CD0, game::exe::fn::menu::fn_5B9CD0, 0); }
}
}
