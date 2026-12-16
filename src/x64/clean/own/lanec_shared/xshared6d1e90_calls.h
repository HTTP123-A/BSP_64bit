// xshared6d1e90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared6d1e90_types.h"

namespace game::xshared6d1e90 {
constexpr u32 kTable_AirFieldLockSingleton = 0xCF8E48;   // table of functions
constexpr u32 kTable_MarkerInstance = 0xCF8F68;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_eN = 0xCE89E8;   // "`eN"
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
inline s32& g_E19954 = global<s32>(0xE19954);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 AirOpsBlock_ForwardToTraffic08(Word self, Word a1) { return call<s32>(0x6BA670, self, {a1}); }
inline Object_4* AirField_FindUsableHangarObject(Word self) { return callVia<Object_4*>(k3_006D2730, 0x6D2730, self); }
inline s32 Unit_UpdateOwnerHudState(Word self, Word edi_, Word a1) { return callWith<s32>(0x779C60, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
}
}
