// xeffectsbbd770e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffectsbbd770e_types.h"

namespace game::xeffectsbbd770e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_CloudInstance = 0xD64528;   // table of functions
constexpr u32 kTable_CloudManager = 0xD644F8;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kText_cloud_group = 0xD6450C;   // "cloud group"
inline Object_11& g_1090920 = global<Object_11>(0x1090920);
inline Ref<Object_13>& g_10909B0 = global<Ref<Object_13>>(0x10909B0);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_UnlinkAndRelease(Word self) { return call<s32>(0xB6DFA0, self); }
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline Group* GroupPool_AllocateStaticRawSlot() { return call<Group*>(0xB8F450, 0); }
inline Node* Group_Construct(Word self, Word a1) { return call<Node*>(0xB8F5E0, self, {a1}); }
inline s32 CloudInstanceVector_Reserve(Word self, Word a1) { return call<s32>(0xBBD110, self, {a1}); }
inline s32 CloudClassVector_Resize(Word self, Word a1) { return call<s32>(0xBBD170, self, {a1}); }
inline s32 CloudInstanceVector_Resize(Word self, Word a1) { return call<s32>(0xBBD1D0, self, {a1}); }
inline s32 CloudManager_UpdateFrameAndInstances(Word self, Word a1, Word a2) { return call<s32>(0xBBD310, self, {a1, a2}); }
inline s32 TMPL_PointerArray_Resize(Word self, Word a1) { return call<s32>(0xBBD640, self, {a1}); }
inline bool PointerVector_RemoveSwapLast(Word self, Word a1) { return call<bool>(0xBBD880, self, {a1}); }
inline s32 Atmosphere_GetSource(Word self) { return call<s32>(0xBBDDC0, self); }
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
