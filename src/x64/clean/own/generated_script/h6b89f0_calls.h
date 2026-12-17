#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6b89f0_types.h"

namespace game::h6b89f0 {

namespace exe {
inline s32 function_A673D0(Word self) { return callVia<s32>(k3_00A673D0, game::exe::fn::other::fn_A673D0, self); }
inline s32 function_A673E0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A673E0, game::exe::fn::other::fn_A673E0, self, edx_); }
inline s32 function_A67810(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A67810, game::exe::fn::other::fn_A67810, self, edx_, {a1}); }
inline s32 function_A680E0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A680E0, game::exe::fn::other::fn_A680E0, self, edx_, {a1, a2}); }
inline s32 function_A6A160(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00A6A160, game::exe::fn::other::fn_A6A160, self, edx_, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 LuaVariantVectorHolder_Reset(Word self, Word a1) { return callVia<s32>(k3_006B89C0, game::exe::fn::script::BSP_LuaVariantVectorHolder_Reset, self, {a1}); }
inline s32 MissionLua_CollectStackResults(Word self, Word a1, Word a2) { return callVia<s32>(k3_00887220, game::exe::fn::script::BSP_MissionLua_CollectStackResults, self, {a1, a2}); }
}
}
