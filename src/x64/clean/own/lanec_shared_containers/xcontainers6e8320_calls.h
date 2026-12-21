#pragma once
#include "../lanec_shared_layouts/xlayout6e8320_calls.h"

namespace game::xlayout6e8320::exe {
inline s32 GuiTextureRef_Release(Word self) { return callVia<s32>(k3_00AD0860, game::exe::fn::render::BSP_GuiTextureRef_Release_00ad0860, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return callVia<s32>(k3_0049DEC0, game::exe::fn::other::STL_Tree_CopyConstruct_0049DEC0, self, {a1}); }
inline s32 STL_ConstructGeomMeshElement(Word self, Word edx_) { return callRegistersVia<s32>(k3_007267B0, game::exe::fn::models::STL_ConstructGeomMeshElement_007267b0, self, edx_); }
inline s32 function_728160(Word self) { return callVia<s32>(k3_00728160, game::exe::fn::other::fn_728160, self); }
inline Object_32* function_7285A0(Word self) { return callVia<Object_32*>(k3_007285A0, game::exe::fn::other::fn_7285A0, self); }
inline Object_32* STL_Fill20(Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_00728740, game::exe::fn::other::STL_Fill20_00728740, 0, {a1, a2, a3}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007287E0, game::exe::fn::other::STL_Copy20_007287e0, 0, {a1, a2, a3}); }
inline Object_32* function_72A9D0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_32*>(k3_0072A9D0, game::exe::fn::weapons::fn_72A9D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72BA60(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072BA60, game::exe::fn::weapons::fn_72BA60, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_Dwords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0072BB00, game::exe::fn::app::STL_UninitFillN_Dwords_0072bb00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72CCE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072CCE0, game::exe::fn::other::fn_72CCE0, 0, {a1, a2, a3}); }
inline Object_32* function_72D450(Word self, Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_0072D450, game::exe::fn::weapons::fn_72D450, self, {a1, a2, a3}); }
inline Object_32* function_72D7B0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_0072D7B0, game::exe::fn::other::fn_72D7B0, self, {a1, a2, a3}); }
inline s32 function_72DC90() { return callVia<s32>(k3_0072DC90, game::exe::fn::weapons::fn_72DC90, 0); }
inline s32 function_931EC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00931EC0, game::exe::fn::effects::fn_931EC0, 0, {a1, a2, a3}); }
}
