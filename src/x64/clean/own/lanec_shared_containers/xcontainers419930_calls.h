#pragma once
#include "../lanec_shared_layouts/xlayout419930_calls.h"

namespace game::xlayout419930::exe {
inline s32 function_A32930(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00A32930, game::exe::fn::AI::fn_A32930, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 function_43F640(Word self) { return callVia<s32>(k3_0043F640, game::exe::fn::other::fn_43F640, self); }
inline s32 function_4413D0() { return callVia<s32>(k3_004413D0, game::exe::fn::script::fn_4413D0, 0); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0044ADA0, game::exe::fn::other::STL_inst_0044ada0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_CheckedNativeStringVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557BC0, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, self, {a1}); }
inline s32 function_5735B0(Word self, Word a1) { return callVia<s32>(k3_005735B0, game::exe::fn::other::fn_5735B0, self, {a1}); }
}
