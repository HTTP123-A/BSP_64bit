#pragma once
#include "../lanec_shared_layouts/xlayout468cd0_calls.h"

namespace game::xlayout468cd0::exe {
inline s32 function_A53330(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A53330, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_17* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_MapNativeStringPtr_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00468140, game::exe::fn::other::STL_MapNativeStringPtr_LowerBound, self, {a1}); }
inline s32 function_47BE60(Word self) { return callVia<s32>(k3_0047BE60, game::exe::fn::other::fn_47BE60, self); }
inline Object_17* function_47C680(Word self) { return callVia<Object_17*>(k3_0047C680, game::exe::fn::other::fn_47C680, self); }
inline Object_17* function_47C6A0(Word self) { return callVia<Object_17*>(k3_0047C6A0, game::exe::fn::other::fn_47C6A0, self); }
inline s32 function_47C6E0(Word self, Word a1) { return callVia<s32>(k3_0047C6E0, game::exe::fn::other::fn_47C6E0, self, {a1}); }
inline s32 Record54_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D250, game::exe::fn::other::BSP_Record54_Copy, self, {a1}); }
inline s32 function_47D750(Word self) { return callVia<s32>(k3_0047D750, game::exe::fn::other::fn_47D750, self); }
inline s32 function_47EB20(Word self) { return callVia<s32>(k3_0047EB20, game::exe::fn::effects::fn_47EB20, self); }
inline s32 function_481ED0(Word self, Word a1) { return callVia<s32>(k3_00481ED0, game::exe::fn::other::fn_481ED0, self, {a1}); }
inline s32 function_4841F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004841F0, game::exe::fn::effects::fn_4841F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_486950(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00486950, game::exe::fn::effects::fn_486950, 0, {a1, a2, a3}); }
inline s32 function_489490(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00489490, game::exe::fn::other::fn_489490, 0, {a1, a2, a3}); }
inline s32 function_48D330(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048D330, game::exe::fn::effects::fn_48D330, self, {a1, a2, a3}); }
inline s32 function_48E6A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0048E6A0, game::exe::fn::other::fn_48E6A0, self, {a1, a2, a3}); }
inline s32 function_490400() { return callVia<s32>(k3_00490400, game::exe::fn::effects::fn_490400, 0); }
inline s32 STL_inst(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00751150, game::exe::fn::other::STL_inst_00751150, 0, {a1, a2, a3}); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, game::exe::fn::ships::fn_8484A0, self, {a1}); }
}
