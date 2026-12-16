// xnetwork6e1930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6e1930e_types.h"

namespace game::xnetwork6e1930e {
constexpr u32 kTable_SessionMessage = 0xCF9B44;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFAA0C;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xCFAA20;   // table of functions
constexpr u32 kText_Jn = 0xCF963C;   // " Jn"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline s32& g_F876AC = global<s32>(0xF876AC);
inline s32& g_F876B0 = global<s32>(0xF876B0);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_11>& g_F89AA8 = global<Ref<Object_11>>(0xF89AA8);
namespace exe {
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline s32 Projectile_BindOwner(Word self, Word a1) { return call<s32>(0x6E6BB0, self, {a1}); }
inline Ref<Object_5>* BulletClass_AcquireAndFinalise(Word self, Word edx_) { return callRegisters<Ref<Object_5>*>(0x6EAFE0, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Transform_SetIdentity(Word self, Word a1) { return callVia<s32>(k3_0075B500, 0x75B500, self, {a1}); }
inline s32 SimObject_RunFixedSteps_Provisional(Word self, Word a1) { return callVia<s32>(k3_008746A0, 0x8746A0, self, {a1}); }
}
}
