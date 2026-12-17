// xnetwork6e8320_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork6e8320_types.h"

namespace game::xnetwork6e8320 {
constexpr u32 kImport_xlive_5254 = game::exe::var::import::xlive_ordinal_5254;   // import
constexpr u32 kTable_BulletClass = game::exe::var::rdata::rdata_CFA138;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline s32 GuiTextureRef_Release(Word self) { return callVia<s32>(k3_00AD0860, game::exe::fn::render::BSP_GuiTextureRef_Release_00ad0860, self); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloatVia(k3_0041BC20, game::exe::fn::planes::groundForPilots, self, {a1, a2}); }
inline s32 STL_Tree_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004990B0, game::exe::fn::other::STL_Tree_CopyConstruct_004990B0, self, {a1}); }
inline s32 STL_Tree_CopyConstruct_49DEC0(Word self, Word a1) { return callVia<s32>(k3_0049DEC0, game::exe::fn::other::STL_Tree_CopyConstruct_0049DEC0, self, {a1}); }
inline s32 PointerVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006E8150, game::exe::fn::other::BSP_PointerVector_Reserve_006e8150, self, {a1}); }
inline s32 STL_ConstructGeomMeshElement(Word self, Word edx_) { return callRegistersVia<s32>(k3_007267B0, game::exe::fn::models::STL_ConstructGeomMeshElement_007267b0, self, edx_); }
inline s32 function_728160(Word self) { return callVia<s32>(k3_00728160, game::exe::fn::other::fn_728160, self); }
inline Object_32* function_7285A0(Word self) { return callVia<Object_32*>(k3_007285A0, game::exe::fn::other::fn_7285A0, self); }
inline Object_32* STL_Fill20(Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_00728740, game::exe::fn::other::STL_Fill20_00728740, 0, {a1, a2, a3}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007287E0, game::exe::fn::other::STL_Copy20_007287e0, 0, {a1, a2, a3}); }
inline Object_32* function_72A9D0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_32*>(k3_0072A9D0, game::exe::fn::weapons::fn_72A9D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72BA60(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072BA60, game::exe::fn::weapons::fn_72BA60, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN_Dwords(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0072BB00, game::exe::fn::app::STL_UninitFillN_Dwords_0072bb00, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_72CCE0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0072CCE0, game::exe::fn::other::fn_72CCE0, 0, {a1, a2, a3}); }
inline Object_32* function_72D450(Word self, Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_0072D450, game::exe::fn::weapons::fn_72D450, self, {a1, a2, a3}); }
inline Object_32* function_72D7B0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_32*>(k3_0072D7B0, game::exe::fn::other::fn_72D7B0, self, {a1, a2, a3}); }
inline s32 function_72DC90() { return callVia<s32>(k3_0072DC90, game::exe::fn::weapons::fn_72DC90, 0); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93F0, game::exe::fn::armedPlane::carriesTorpedo, self, {a1}); }
inline bool PlaneNeighbours_LineOfSightClear(Word self, Word a1, Word a2) { return callVia<bool>(k3_007DF360, game::exe::fn::planes::BSP_PlaneNeighbours_LineOfSightClear, self, {a1, a2}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, game::exe::fn::planes::groundBetween, self, {a1, a2}); }
inline s32 function_931EC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00931EC0, game::exe::fn::effects::fn_931EC0, 0, {a1, a2, a3}); }
}
}
