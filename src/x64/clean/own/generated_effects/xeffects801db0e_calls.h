// xeffects801db0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects801db0e_types.h"

namespace game::xeffects801db0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_InterlockedIncrement = 0xCE221C;   // import
constexpr u32 kTable_CommandControllerBase = 0xCFD99C;   // table of functions
constexpr u32 kTable_RainModel = 0xD08D58;   // table of functions
constexpr u32 kTable_ShipExplosionFailureTask = 0xD094A4;   // table of functions
constexpr u32 kTable_UnitPoseHistoryRing = 0xD09480;   // table of functions
constexpr u32 kText_Explosion = 0xD080C8;   // "Explosion"
constexpr u32 kText_v = 0xD034A0;   // "`&v"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_32>& g_E188A8 = global<Ref<Object_32>>(0xE188A8);
inline u8& g_F87152 = global<u8>(0xF87152);
inline float& g_F87470 = global<float>(0xF87470);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, 0x74D780, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Mit_PoolAllocator_532_2_Free(Word self, Word a1) { return call<s32>(0x8007A0, self, {a1}); }
inline u32 function_801A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_00801A50, 0x801A50, self, {a1, a2, a3, a4, a5}); }
inline s32 RainModel_Destruct(Word self) { return callVia<s32>(k3_00801B70, 0x801B70, self); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u32>(0x801E20, self, {a1, a2, a3, a4}); }
inline s32 EffectGroup_SetScalar(Word self, Word a1) { return call<s32>(0x815370, self, {a1}); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return call<s32>(0x817E00, 0, {a1, a2, a3}); }
inline s32 STL_DestroyRangeRefPtrPair(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x81C980, self, edx_, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_33>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_33>*>(k3_008685E0, 0x8685E0, self, edx_, {a1, a2, a3, a4}); }
inline Object_16* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Object_16*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x982C50, self, {a1, a2, a3}); }
}
}
