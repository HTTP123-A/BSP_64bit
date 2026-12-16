// xnetwork6e8320_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6e8320_types.h"

namespace game::xnetwork6e8320 {
constexpr u32 kImport_xlive_5254 = 0xCE2680;   // import
constexpr u32 kTable_BulletClass = 0xCFA138;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline s32 GuiTextureRef_Release(Word self) { return call<s32>(0xAD0860, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloat(0x41BC20, self, {a1, a2}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return call<s32>(0x4990B0, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return call<s32>(0x49DEC0, self, {a1}); }
inline s32 PointerVector_Reserve(Word self, Word a1) { return call<s32>(0x6E8150, self, {a1}); }
inline s32 STL_ConstructGeomMeshElement(Word self, Word edx_) { return callRegisters<s32>(0x7267B0, self, edx_); }
inline s32 function_728160(Word self) { return call<s32>(0x728160, self); }
inline Object_32* function_7285A0(Word self) { return call<Object_32*>(0x7285A0, self); }
inline Object_32* STL_Fill20(Word a1, Word a2, Word a3) { return call<Object_32*>(0x728740, 0, {a1, a2, a3}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return call<s32>(0x7287E0, 0, {a1, a2, a3}); }
inline Object_32* function_72A9D0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_32*>(0x72A9D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72BA60(Word a1, Word a2, Word a3) { return call<s32>(0x72BA60, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_Dwords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x72BB00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72CCE0(Word a1, Word a2, Word a3) { return call<s32>(0x72CCE0, 0, {a1, a2, a3}); }
inline Object_32* function_72D450(Word self, Word a1, Word a2, Word a3) { return call<Object_32*>(0x72D450, self, {a1, a2, a3}); }
inline Object_32* function_72D7B0(Word self, Word a1, Word a2, Word a3) { return call<Object_32*>(0x72D7B0, self, {a1, a2, a3}); }
inline s32 function_72DC90() { return callVia<s32>(k3_0072DC90, 0x72DC90, 0); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return call<bool>(0x7B93F0, self, {a1}); }
inline bool PlaneNeighbours_LineOfSightClear(Word self, Word a1, Word a2) { return callVia<bool>(k3_007DF360, 0x7DF360, self, {a1, a2}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, 0x903BC0, self, {a1, a2}); }
inline s32 function_931EC0(Word a1, Word a2, Word a3) { return call<s32>(0x931EC0, 0, {a1, a2, a3}); }
}
}
