// xmenu65a550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu65a550e_types.h"

namespace game::xmenu65a550e {
constexpr u32 kTable_HudSupportManagerScreen = 0xCF6544;   // table of functions
inline Ref<Object_24>& g_E188A8 = global<Ref<Object_24>>(0xE188A8);
namespace exe {
inline float* GuiWidget_GetSize(Word self) { return call<float*>(0xAA6740, self); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 GuiWidget_SetAlphaRecursive(Word self, Word a1) { return call<s32>(0xAA8610, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(0x436630, self, {a1}); }
inline s32 function_653490(Word self, Word a1) { return callVia<s32>(k3_00653490, 0x653490, self, {a1}); }
inline s32 function_654D50(Word self) { return call<s32>(0x654D50, self); }
inline s32 function_65B1F0(Word self, Word a1) { return callVia<s32>(k3_0065B1F0, 0x65B1F0, self, {a1}); }
inline s32 HudSupportManager_LayoutNameLabel(Word self, Word ebx_) { return callWith<s32>(0x65BBC0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
