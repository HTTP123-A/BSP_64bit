// xmenubece30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubece30e_types.h"

namespace game::xmenubece30e {
constexpr u32 kFunction_GuiTextPool_DestroyGlobal = game::exe::fn::hud::BSP_GuiTextPool_DestroyGlobal;
constexpr u32 kImport_SystemParametersInfoA = game::exe::var::import::user32_SystemParametersInfoA;   // import
constexpr u32 kTable_Win32Platform = game::exe::var::rdata::rdata_D68CC4;   // table of functions
inline s32& g_E15334 = global<s32>(game::exe::var::data::data_E15334);
namespace exe {
inline s32 STL_ButtonList_Destroy(Word self) { return callVia<s32>(k3_00AAC3B0, game::exe::fn::other::STL_ButtonList_Destroy, self); }
inline s32 GuiTextPool_Construct(Word self) { return callVia<s32>(k3_00AB77C0, game::exe::fn::hud::BSP_GuiTextPool_Construct, self); }
inline s32 WindowPlatformBase_Destroy(Word self) { return callVia<s32>(k3_00BE2B10, game::exe::fn::other::BSP_WindowPlatformBase_Destroy, self); }
inline s32 TextQueue_Destroy(Word self) { return callVia<s32>(k3_00BEC730, game::exe::fn::hud::BSP_TextQueue_Destroy, self); }
inline Object_6* TextQueue_CreateNode(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_00BEC7B0, game::exe::fn::hud::BSP_TextQueue_CreateNode, 0, {a1, a2, a3}); }
inline s32 TextQueue_EraseIterator(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BEC990, game::exe::fn::hud::BSP_TextQueue_EraseIterator, self, {a1, a2, a3}); }
inline s32 TextQueue_IncreaseCount(Word self, Word a1) { return callVia<s32>(k3_00BED290, game::exe::fn::hud::BSP_TextQueue_IncreaseCount, self, {a1}); }
inline s32 TextScanner_AcceptToken(Word self) { return callVia<s32>(k3_00BEE800, game::exe::fn::mission::takeWord, self); }
inline u8 TextScanner_PeekByte(Word self) { return callVia<u8>(k3_00BEE840, game::exe::fn::hud::BSP_TextScanner_PeekByte, self); }
inline s32 TextScanner_AdvanceByte(Word self) { return callVia<s32>(k3_00BEE8C0, game::exe::fn::hud::BSP_TextScanner_AdvanceByte, self); }
inline Object_10* TextScanner_PeekToken(Word self) { return callVia<Object_10*>(k3_00BEE8E0, game::exe::fn::mission::peekWord, self); }
inline s32 TextScanner_SkipWhitespace(Word self) { return callVia<s32>(k3_00BEEDB0, game::exe::fn::hud::BSP_TextScanner_SkipWhitespace, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(game::exe::fn::scene::atEnd, 0, {a1}); }
inline s32 strchr(Word a1, Word a2) { return callVia<s32>(k3_00BF86F0, game::exe::fn::other::strchr, 0, {a1, a2}); }
inline s32 function_BFB7B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFB7B0, game::exe::fn::other::fn_BFB7B0, 0, {a1, a2, a3}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline s32 LocaleNodePool_Destroy(Word self) { return callVia<s32>(k3_00435A50, game::exe::fn::other::BSP_LocaleNodePool_Destroy, self); }
}
}
