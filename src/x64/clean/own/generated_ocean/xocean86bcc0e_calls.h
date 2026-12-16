// xocean86bcc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xocean86bcc0e_types.h"

namespace game::xocean86bcc0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_EffectWaterTracer = 0xD0D5D4;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_WeakOwner = 0xD190F4;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_oceanwavedamp = 0xD0E65C;   // "oceanwavedamp"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_F878D4 = global<s32>(0xF878D4);
namespace exe {
inline String* Effect_GetName(Word self) { return callVia<String*>(k3_00B172D0, 0xB172D0, self); }
inline s32 ShadowTextureHolder_GetTexture(Word self) { return call<s32>(0xB4CB10, self); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline u32 MeshObject_GetCount58(Word self) { return call<u32>(0xB72B40, self); }
inline Object_20* MeshObject_GetElement(Word self, Word a1) { return call<Object_20*>(0xB732C0, self, {a1}); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline u32 GeneratedModel_HasGeometry(Word self) { return call<u32>(0xB74650, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline s32 FloatArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00818030, 0x818030, self, {a1}); }
inline s32 NativeQwordVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_0086A350, 0x86A350, self, {a1}); }
inline s32 NativeDwordVector_Resize(Word self, Word a1) { return call<s32>(0x86A430, self, {a1}); }
inline s32 EffectComponent_Destruct(Word self) { return callVia<s32>(k3_0086B7E0, 0x86B7E0, self); }
inline s32 TickElement_RunSubNodes(Word self, Word a1) { return call<s32>(0x8759B0, self, {a1}); }
inline s32 Landscape_ApplyOceanWaveDamp(Word self) { return callVia<s32>(k3_00882420, 0x882420, self); }
inline Object_25* WeakOwner_GetMutex(Word self) { return call<Object_25*>(0x924480, self); }
}
}
