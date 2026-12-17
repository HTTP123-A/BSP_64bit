// xmenu52e2c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52e2c0e_types.h"

namespace game::xmenu52e2c0e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_CreditsScreen = game::exe::var::rdata::rdata_CED200;   // table of functions
constexpr u32 kTable_CreditsScreen_ = game::exe::var::rdata::rdata_CED1E0;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
namespace exe {
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return callVia<s32>(k3_00AA78F0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<bool>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 function_52D270(Word self) { return callVia<s32>(k3_0052D270, game::exe::fn::other::fn_52D270, self); }
inline Object_4* function_52D4A0(Word self) { return callVia<Object_4*>(k3_0052D4A0, game::exe::fn::other::fn_52D4A0, self); }
inline Object_1* TMPL_IntStringPair_CopyConstruct(Word self, Word a1) { return callVia<Object_1*>(k3_0052E2C0, game::exe::fn::other::TMPL_IntStringPair_CopyConstruct_0052e2c0, self, {a1}); }
inline Object_4* TMPL_IntStringPair_Assign(Word self, Word a1) { return callVia<Object_4*>(k3_0052E340, game::exe::fn::other::TMPL_IntStringPair_Assign_0052e340, self, {a1}); }
inline s32* TMPL_IntStringPair_CopyRange(Word a1, Word a2, Word a3) { return callVia<s32*>(k3_0052E410, game::exe::fn::other::TMPL_IntStringPair_CopyRange_0052e410, 0, {a1, a2, a3}); }
inline Object_4* function_52E760(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_4*>(k3_0052E760, game::exe::fn::other::fn_52E760, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_52E9C0() { return callVia<s32>(k3_0052E9C0, game::exe::fn::menu::fn_52E9C0, 0); }
inline s32 function_52EA30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052EA30, game::exe::fn::menu::fn_52EA30, 0, {a1, a2, a3}); }
inline s32 function_52EA60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0052EA60, game::exe::fn::other::fn_52EA60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_52EB00(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0052EB00, game::exe::fn::menu::fn_52EB00, self, edx_, {a1, a2}); }
inline s32 function_52ECC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052ECC0, game::exe::fn::other::fn_52ECC0, 0, {a1, a2, a3}); }
inline Object_4* function_52EDA0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_0052EDA0, game::exe::fn::menu::fn_52EDA0, self, {a1, a2, a3}); }
inline Object_4* function_52F970(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_0052F970, game::exe::fn::other::fn_52F970, self, {a1, a2, a3}); }
}
}
