// xmenu41c4d0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu41c4d0_types.h"

namespace game::xmenu41c4d0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_BulletClass = 0xCFA138;   // table of functions
constexpr u32 kTable_ShipAiSubAttack = 0xD218C0;   // table of functions
constexpr u32 kTable_ShipAiSubAttack_ = 0xD21880;   // table of functions
constexpr u32 kTable_ShipAiSubAttack__ = 0xD2198C;   // table of functions
constexpr u32 kTable_ShipAiSubAttack___ = 0xD2195C;   // table of functions
constexpr u32 kTable_ShipAiSubAttack____ = 0xD218F0;   // table of functions
constexpr u32 kTable_ShipAiSubAttack_____ = 0xD21920;   // table of functions
constexpr u32 kTable_WeaponDirectorAutoTarget = 0xD21B48;   // table of functions
constexpr u32 kText_approach = 0xD21950;   // "approach"
constexpr u32 kText_fire = 0xCE6798;   // "fire"
constexpr u32 kText_x = 0xD05704;   // "@>{"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
namespace exe {
inline s32 AutoTarget_SearchStateInit(Word self, Word a1) { return callVia<s32>(k3_009F69C0, 0x9F69C0, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_Construct(Word self) { return callVia<s32>(k3_00411E20, 0x411E20, self); }
inline s32 BotStateRegistry_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411E70, 0x411E70, self, {a1, a2}); }
inline s32 STL_Vector12_Allocate(Word self) { return call<s32>(0x415720, self); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return call<s32>(0x419330, 0, {a1, a2, a3}); }
inline s32 function_41F870() { return callVia<s32>(k3_0041F870, 0x41F870, 0); }
inline s32 STL_NativeStringIntNode1c_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x502170, self, {a1, a2, a3, a4, a5}); }
inline s32 BulletClassCache_Resize(Word self, Word a1) { return call<s32>(0x6E86F0, self, {a1}); }
inline Object_3* BulletClassCache_Get(Word self) { return callVia<Object_3*>(k3_006E9B70, 0x6E9B70, self); }
inline s32 function_7440F0(Word self) { return call<s32>(0x7440F0, self); }
inline Object_25* function_7443D0(Word self) { return callVia<Object_25*>(k3_007443D0, 0x7443D0, self); }
inline Object_25* function_745100(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_25*>(k3_00745100, 0x745100, self, edx_, {a1, a2, a3, a4}); }
inline Object_25* function_745480(Word a1, Word a2, Word a3) { return call<Object_25*>(0x745480, 0, {a1, a2, a3}); }
inline Object_25* function_7454F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_25*>(0x7454F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_745850(Word a1, Word a2, Word a3) { return call<s32>(0x745850, 0, {a1, a2, a3}); }
inline Object_25* function_7468B0(Word self, Word a1, Word a2, Word a3) { return call<Object_25*>(0x7468B0, self, {a1, a2, a3}); }
inline Object_25* function_747760(Word self, Word a1, Word a2, Word a3) { return call<Object_25*>(0x747760, self, {a1, a2, a3}); }
inline s32 function_747890() { return callVia<s32>(k3_00747890, 0x747890, 0); }
inline Object_45* STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_45*>(0x747900, self, {a1, a2, a3, a4}); }
inline RefPtrRange* function_80F170(Word self) { return call<RefPtrRange*>(0x80F170, self); }
inline s32 STL_FillRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x817C40, 0, {a1, a2, a3}); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x817DA0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackwardRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x817F50, 0, {a1, a2, a3}); }
inline s32 function_81C330(Word a1, Word a2, Word a3) { return call<s32>(0x81C330, 0, {a1, a2, a3}); }
inline RefPtrRange* function_81C460(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<RefPtrRange*>(k3_0081C460, 0x81C460, self, edx_, {a1, a2, a3, a4}); }
inline s32 RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x81C940, self, edx_, {a1, a2}); }
inline s32 function_81CB80() { return callVia<s32>(k3_0081CB80, 0x81CB80, 0); }
inline RefPtrRange* function_81D7E0(Word self, Word a1, Word a2, Word a3) { return call<RefPtrRange*>(0x81D7E0, self, {a1, a2, a3}); }
inline RefPtrRange* function_81DC50(Word self, Word a1, Word a2, Word a3) { return call<RefPtrRange*>(0x81DC50, self, {a1, a2, a3}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline s32 Copy48hRecords(Word a1, Word a2, Word a3) { return call<s32>(0x92DFE0, 0, {a1, a2, a3}); }
inline Object_45* function_92FEC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<Object_45*>(0x92FEC0, self, {a1, a2, a3, a4, a5}); }
inline Object_45* function_931610(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19) { return call<Object_45*>(0x931610, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19}); }
}
}
