// xmenu41c4d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu41c4d0_types.h"

namespace game::xmenu41c4d0 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_BulletClass = game::exe::var::rdata::rdata_CFA138;   // table of functions
constexpr u32 kTable_ShipAiSubAttack = game::exe::var::rdata::rdata_D218C0;   // table of functions
constexpr u32 kTable_ShipAiSubAttack_ = game::exe::var::rdata::rdata_D21880;   // table of functions
constexpr u32 kTable_ShipAiSubAttack__ = game::exe::var::rdata::rdata_D2198C;   // table of functions
constexpr u32 kTable_ShipAiSubAttack___ = game::exe::var::rdata::rdata_D2195C;   // table of functions
constexpr u32 kTable_ShipAiSubAttack____ = game::exe::var::rdata::rdata_D218F0;   // table of functions
constexpr u32 kTable_ShipAiSubAttack_____ = game::exe::var::rdata::rdata_D21920;   // table of functions
constexpr u32 kTable_WeaponDirectorAutoTarget = game::exe::var::rdata::rdata_D21B48;   // table of functions
constexpr u32 kText_approach = game::exe::var::text::approach;   // "approach"
constexpr u32 kText_fire = game::exe::var::text::fire;   // "fire"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D05704;   // "@>{"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(game::exe::var::theGame);
namespace exe {
inline s32 AutoTarget_SearchStateInit(Word self, Word a1) { return callVia<s32>(k3_009F69C0, game::exe::fn::ai::BSP_AutoTarget_SearchStateInit, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, game::exe::fn::other::BSP_BotStateRegistry_Construct, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, game::exe::fn::other::BSP_BotStateRegistry_Add, self, {a1, a2}); }
inline s32 STL_Vector12_Allocate(Word self) { return callVia<s32>(k3_00415720, game::exe::fn::other::STL_Vector12_Allocate_00415720, self); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00419330, game::exe::fn::other::STL_Vector12_MoveForward_00419330, 0, {a1, a2, a3}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, game::exe::fn::scene::fn_41F870, 0); }
inline s32 STL_NativeStringIntNode1c_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00502170, game::exe::fn::other::STL_NativeStringIntNode1c_Construct, self, {a1, a2, a3, a4, a5}); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return callVia<s32>(k3_006E86F0, game::exe::fn::shotClass::resizeCache, self, {a1}); }
inline Object_3* BulletClassCache_Get(Word self) { return callVia<Object_3*>(k3_006E9B70, game::exe::fn::shotClass::cache, self); }
inline s32 function_7440F0(Word self) { return callVia<s32>(k3_007440F0, game::exe::fn::other::fn_7440F0, self); }
inline Object_25* function_7443D0(Word self) { return callVia<Object_25*>(k3_007443D0, game::exe::fn::ships::fn_7443D0, self); }
inline Object_25* function_745100(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_25*>(k3_00745100, game::exe::fn::ships::fn_745100, self, edx_, {a1, a2, a3, a4}); }
inline Object_25* function_745480(Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_00745480, game::exe::fn::physics::fn_745480, 0, {a1, a2, a3}); }
inline Object_25* function_7454F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_25*>(k3_007454F0, game::exe::fn::physics::fn_7454F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_745850(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00745850, game::exe::fn::other::fn_745850, 0, {a1, a2, a3}); }
inline Object_25* function_7468B0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_007468B0, game::exe::fn::physics::fn_7468B0, self, {a1, a2, a3}); }
inline Object_25* function_747760(Word self, Word a1, Word a2, Word a3) { return callVia<Object_25*>(k3_00747760, game::exe::fn::other::fn_747760, self, {a1, a2, a3}); }
inline s32 function_747890() { return callVia<s32>(k3_00747890, game::exe::fn::ships::fn_747890, 0); }
inline Object_45* STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_45*>(k3_00747900, game::exe::fn::other::STL_Vector_InsertN_00747900, self, {a1, a2, a3, a4}); }
inline RefPtrRange* function_80F170(Word self) { return callVia<RefPtrRange*>(k3_0080F170, game::exe::fn::other::fn_80F170, self); }
inline s32 STL_FillRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00817C40, game::exe::fn::other::STL_FillRefPtr_00817C40, 0, {a1, a2, a3}); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00817DA0, game::exe::fn::other::STL_CopyRefPtr_00817DA0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00817F50, game::exe::fn::other::STL_CopyBackwardRefPtr_00817F50, 0, {a1, a2, a3}); }
inline s32 function_81C330(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0081C330, game::exe::fn::ships::fn_81C330, 0, {a1, a2, a3}); }
inline RefPtrRange* function_81C460(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<RefPtrRange*>(k3_0081C460, game::exe::fn::ships::fn_81C460, self, edx_, {a1, a2, a3, a4}); }
inline s32 RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0081C940, game::exe::fn::other::BSP_RefPtrRange_Release, self, edx_, {a1, a2}); }
inline s32 function_81CB80() { return callVia<s32>(k3_0081CB80, game::exe::fn::ships::fn_81CB80, 0); }
inline RefPtrRange* function_81D7E0(Word self, Word a1, Word a2, Word a3) { return callVia<RefPtrRange*>(k3_0081D7E0, game::exe::fn::other::fn_81D7E0, self, {a1, a2, a3}); }
inline RefPtrRange* function_81DC50(Word self, Word a1, Word a2, Word a3) { return callVia<RefPtrRange*>(k3_0081DC50, game::exe::fn::other::fn_81DC50, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline s32 Copy48hRecords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092DFE0, game::exe::fn::other::BSP_Copy48hRecords, 0, {a1, a2, a3}); }
inline Object_45* function_92FEC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_45*>(k3_0092FEC0, game::exe::fn::physics::fn_92FEC0, self, {a1, a2, a3, a4, a5}); }
inline Object_45* function_931610(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19) { return callVia<Object_45*>(k3_00931610, game::exe::fn::physics::fn_931610, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19}); }
}
}
