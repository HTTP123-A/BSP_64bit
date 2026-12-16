// xmenu7001e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu7001e0_types.h"

namespace game::xmenu7001e0 {
constexpr u32 kText_blastDist = 0xCFD524;   // "blastDist"
constexpr u32 kText_distErr = 0xCFD51C;   // "distErr"
constexpr u32 kText_flakBullet = 0xCFD548;   // "_flakBullet"
constexpr u32 kText_minDist2 = 0xCFD53C;   // "minDist2"
constexpr u32 kText_shouldBlast = 0xCFD530;   // "shouldBlast"
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline DummyTarget* operator_new(Word a1) { return call<DummyTarget*>(0xBF55BE, 0, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 Bullet_WriteState(Word self, Word a1) { return call<s32>(0x6E71B0, self, {a1}); }
inline s32 Bullet_Activate(Word self) { return call<s32>(0x6E7E80, self); }
inline Object_6* DummyTarget_Construct(Word self, Word a1) { return callVia<Object_6*>(k3_00700A20, 0x700A20, self, {a1}); }
inline s32 MessageTimedKey_Assign(Word self, Word a1) { return callVia<s32>(k3_00703230, 0x703230, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
}
}
