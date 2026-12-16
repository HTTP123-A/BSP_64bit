// xmenu52e2c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu52e2c0e_types.h"

namespace game::xmenu52e2c0e {
constexpr u32 kTable_BriefingScreen = 0xCEB110;   // table of functions
constexpr u32 kTable_CreditsScreen = 0xCED200;   // table of functions
constexpr u32 kTable_CreditsScreen_ = 0xCED1E0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
namespace exe {
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline bool FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<bool>(0x4D92B0, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 function_52D270(Word self) { return call<s32>(0x52D270, self); }
inline Object_4* function_52D4A0(Word self) { return call<Object_4*>(0x52D4A0, self); }
inline Object_1* TMPL_IntStringPair_CopyConstruct(Word self, Word a1) { return callVia<Object_1*>(k3_0052E2C0, 0x52E2C0, self, {a1}); }
inline Object_4* TMPL_IntStringPair_Assign(Word self, Word a1) { return callVia<Object_4*>(k3_0052E340, 0x52E340, self, {a1}); }
inline s32* TMPL_IntStringPair_CopyRange(Word a1, Word a2, Word a3) { return callVia<s32*>(k3_0052E410, 0x52E410, 0, {a1, a2, a3}); }
inline Object_4* function_52E760(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_4*>(0x52E760, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_52E9C0() { return callVia<s32>(k3_0052E9C0, 0x52E9C0, 0); }
inline s32 function_52EA30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0052EA30, 0x52EA30, 0, {a1, a2, a3}); }
inline s32 function_52EA60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x52EA60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_52EB00(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0052EB00, 0x52EB00, self, edx_, {a1, a2}); }
inline s32 function_52ECC0(Word a1, Word a2, Word a3) { return call<s32>(0x52ECC0, 0, {a1, a2, a3}); }
inline Object_4* function_52EDA0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_4*>(k3_0052EDA0, 0x52EDA0, self, {a1, a2, a3}); }
inline Object_4* function_52F970(Word self, Word a1, Word a2, Word a3) { return call<Object_4*>(0x52F970, self, {a1, a2, a3}); }
}
}
