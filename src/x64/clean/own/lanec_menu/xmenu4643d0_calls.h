// xmenu4643d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4643d0_types.h"

namespace game::xmenu4643d0 {
constexpr u32 kTable_BulletVisualEntity = 0xCE5B90;   // table of functions
constexpr u32 kTable_BulletVisualEntity_ = 0xCE5B70;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kText_AA_Flak = 0xCE5460;   // "AA_Flak"
constexpr u32 kText_All = 0xCE5468;   // "All"
constexpr u32 kText_Artillery = 0xCE5454;   // "Artillery"
constexpr u32 kText_DC = 0xCE5448;   // "DC"
constexpr u32 kText_P_G = 0xCE5B78;   // "P(G"
constexpr u32 kText_Torpedo = 0xCE544C;   // "Torpedo"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x471490, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_ConstructNode_4748D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4748D0, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, 0x476550, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
}
}
