// xmenubece30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenubece30e_types.h"

namespace game::xmenubece30e {
constexpr u32 kFunction_GuiTextPool_DestroyGlobal = 0xCE0A80;
constexpr u32 kImport_SystemParametersInfoA = 0xCE2340;   // import
constexpr u32 kTable_Win32Platform = 0xD68CC4;   // table of functions
inline s32& g_E15334 = global<s32>(0xE15334);
namespace exe {
inline s32 STL_ButtonList_Destroy(Word self) { return call<s32>(0xAAC3B0, self); }
inline s32 GuiTextPool_Construct(Word self) { return call<s32>(0xAB77C0, self); }
inline s32 WindowPlatformBase_Destroy(Word self) { return callVia<s32>(k3_00BE2B10, 0xBE2B10, self); }
inline s32 TextQueue_Destroy(Word self) { return call<s32>(0xBEC730, self); }
inline Object_6* TextQueue_CreateNode(Word a1, Word a2, Word a3) { return callVia<Object_6*>(k3_00BEC7B0, 0xBEC7B0, 0, {a1, a2, a3}); }
inline s32 TextQueue_EraseIterator(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBEC990, self, {a1, a2, a3}); }
inline s32 TextQueue_IncreaseCount(Word self, Word a1) { return call<s32>(0xBED290, self, {a1}); }
inline s32 TextScanner_AcceptToken(Word self) { return callVia<s32>(k3_00BEE800, 0xBEE800, self); }
inline u8 TextScanner_PeekByte(Word self) { return callVia<u8>(k3_00BEE840, 0xBEE840, self); }
inline s32 TextScanner_AdvanceByte(Word self) { return call<s32>(0xBEE8C0, self); }
inline Object_10* TextScanner_PeekToken(Word self) { return callVia<Object_10*>(k3_00BEE8E0, 0xBEE8E0, self); }
inline s32 TextScanner_SkipWhitespace(Word self) { return callVia<s32>(k3_00BEEDB0, 0xBEEDB0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF6FF5(Word a1) { return call<s32>(0xBF6FF5, 0, {a1}); }
inline s32 strchr(Word a1, Word a2) { return call<s32>(0xBF86F0, 0, {a1, a2}); }
inline s32 function_BFB7B0(Word a1, Word a2, Word a3) { return call<s32>(0xBFB7B0, 0, {a1, a2, a3}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, 0x427110, self, {a1}); }
inline s32 LocaleNodePool_Destroy(Word self) { return call<s32>(0x435A50, self); }
}
}
