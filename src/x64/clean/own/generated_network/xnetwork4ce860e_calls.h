// xnetwork4ce860e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork4ce860e_types.h"

namespace game::xnetwork4ce860e {
constexpr u32 kFunction_PromptResult_LeaveSession = game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10;
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FE_multi_cablelost_live = game::exe::var::text::FE_multi_cablelost_live;   // "FE.multi_cablelost_live"
constexpr u32 kText_FE_multi_conlost = game::exe::var::text::FE_multi_conlost;   // "FE.multi_conlost"
constexpr u32 kText_ingame_multi_kicked = game::exe::var::text::ingame_multi_kicked;   // "ingame.multi_kicked"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_26>& g_E19698 = global<Ref<Object_26>>(game::exe::var::menu::pleaseWait);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(game::exe::var::menus::network);
inline s32& g_E198C4 = global<s32>(game::exe::var::view);
inline s32& g_F1B038 = global<s32>(game::exe::var::data::data_F1B038);
inline Ref<Object_28>& g_F8A2FC = global<Ref<Object_28>>(game::exe::var::networkSession);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadQword(Word self, Word a1) { return callVia<s32>(k3_00428E90, game::exe::fn::other::BSP_BitCursor_ReadQword, self, {a1}); }
inline s32 function_4B8B00(Word self) { return callVia<s32>(k3_004B8B00, game::exe::fn::network::fn_4B8B00, self); }
inline s32 TMPL_RefPtrRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004C3430, game::exe::fn::other::TMPL_RefPtrRange_Copy, 0, {a1, a2, a3}); }
inline s32 WideString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C53E0, game::exe::fn::menu::resizeWide, self, {a1, a2}); }
inline Object_22* function_4C6090(Word a1, Word a2, Word a3) { return callVia<Object_22*>(k3_004C6090, game::exe::fn::network::fn_4C6090, 0, {a1, a2, a3}); }
inline s32 ReferencePointerRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CC760, game::exe::fn::other::BSP_ReferencePointerRange_Release, self, edx_, {a1, a2}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 function_4CF790() { return callVia<s32>(k3_004CF790, game::exe::fn::network::fn_4CF790, 0); }
inline s32 function_4CF800(Word self, Word a1) { return callVia<s32>(k3_004CF800, game::exe::fn::other::fn_4CF800, self, {a1}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, game::exe::fn::network::fn_4D0B80, self, edx_, {a1, a2}); }
inline s32 function_4D0BC0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_004D0BC0, game::exe::fn::network::fn_4D0BC0, self, edx_, {a1, a2, a3, a4}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MultiMenu_PopRequestInterface(Word self) { return callVia<s32>(k3_006881F0, game::exe::fn::menu::popNetworkScreen, self); }
inline s32 MultiMenu_LeaveToMainInterface(Word self) { return callVia<s32>(k3_00688C70, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, self); }
}
}
