// xmenu53ba60_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu53ba60_types.h"

namespace game::xmenu53ba60 {

namespace exe {
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 function_541370(Word self) { return call<s32>(0x541370, self); }
inline Object_10* function_541790(Word self) { return call<Object_10*>(0x541790, self); }
inline s32 DebugTextList_DeleteRows(Word self) { return call<s32>(0x542620, self); }
inline s32 function_543BB0() { return callVia<s32>(k3_00543BB0, 0x543BB0, 0); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, 0x543C20, self, edx_, {a1, a2}); }
inline s32 TMPL_ByteSboPair_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00543CA0, 0x543CA0, 0, {a1, a2, a3}); }
inline Object_8* TMPL_ByteSboPair_CopyBackward(Word a1, Word a2, Word a3) { return call<Object_8*>(0x543CF0, 0, {a1, a2, a3}); }
inline Object_10* TMPL_ByteSboPair_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_10*>(0x543D40, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_ByteSboPair_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x5443B0, 0, {a1, a2, a3}); }
inline s32 TMPL_ByteSboPair_UninitFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x5443F0, self, edx_, {a1, a2, a3, a4}); }
inline Object_10* function_5446F0(Word a1, Word a2, Word a3) { return call<Object_10*>(0x5446F0, 0, {a1, a2, a3}); }
inline Object_10* function_544820(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_10*>(0x544820, self, {a1, a2, a3, a4, a5}); }
inline Object_10* function_544880(Word self, Word a1, Word a2, Word a3) { return call<Object_10*>(0x544880, self, {a1, a2, a3}); }
inline s32 function_5448C0(Word a1, Word a2, Word a3) { return call<s32>(0x5448C0, 0, {a1, a2, a3}); }
inline Object_10* function_544A40(Word self, Word a1, Word a2, Word a3) { return call<Object_10*>(0x544A40, self, {a1, a2, a3}); }
inline s32 TMPL_ByteSboPairVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x544B60, self, {a1, a2, a3, a4}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
