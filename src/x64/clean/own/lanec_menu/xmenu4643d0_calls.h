// xmenu4643d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4643d0_types.h"

namespace game::xmenu4643d0 {
constexpr u32 kTable_BulletVisualEntity = game::exe::var::rdata::rdata_CE5B90;   // table of functions
constexpr u32 kTable_BulletVisualEntity_ = game::exe::var::rdata::rdata_CE5B70;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kText_AA_Flak = game::exe::var::text::AA_Flak;   // "AA_Flak"
constexpr u32 kText_All = game::exe::var::text::All;   // "All"
constexpr u32 kText_Artillery = game::exe::var::text::Artillery;   // "Artillery"
constexpr u32 kText_DC = game::exe::var::text::DC;   // "DC"
constexpr u32 kText_P_G = game::exe::var::text::P_G;   // "P(G"
constexpr u32 kText_Torpedo = game::exe::var::text::Torpedo;   // "Torpedo"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004685A0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00471490, game::exe::fn::other::STL_Tree_ConstructNode_00471490, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Tree_ConstructNode_4748D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004748D0, game::exe::fn::other::STL_Tree_ConstructNode_004748D0, self, {a1, a2, a3, a4, a5}); }
inline s32 CloudParticleArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00476550, game::exe::fn::ocean::BSP_CloudParticleArray_Reserve, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_ClassEntity37_DestructBase, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ClassEntity37_ConstructBase(Word self) { return callVia<s32>(k3_00489F30, game::exe::fn::ship::createBuoy, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
}
}
