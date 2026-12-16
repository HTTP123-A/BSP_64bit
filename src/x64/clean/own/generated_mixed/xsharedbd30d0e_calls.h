// xsharedbd30d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbd30d0e_types.h"

namespace game::xsharedbd30d0e {
constexpr u32 kTable_AllocationStats = 0xD685F4;   // table of functions
constexpr u32 kTable_FileBlock = 0xD68494;   // table of functions
constexpr u32 kTable_FrameJobPool = 0xD68638;   // table of functions
constexpr u32 kTable_LogicalTextureBase = 0xCEB130;   // table of functions
constexpr u32 kTable_WindowPlatformBase = 0xD68608;   // table of functions
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(0x109CEEC);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, 0xBD30F0, self); }
inline bool Matrix4x4_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD4BF0, 0xBD4BF0, self, {a1}); }
inline s32 VFS_LeaveFileBlock(Word self, Word a1) { return callVia<s32>(k3_00BDC9B0, 0xBDC9B0, self, {a1}); }
inline s32 FileBlock_PrepareIdentifier(Word self) { return callVia<s32>(k3_00BDF950, 0xBDF950, self); }
inline s32 VFS_EnterFileBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0980, 0xBE0980, self, {a1, a2}); }
inline s32 AllocationStats_BaseConstruct(Word self) { return call<s32>(0xBE2750, self); }
inline s32 PlatformBase_RegisterSingleton(Word self) { return call<s32>(0xBE2960, self); }
inline s32 PlatformBase_UnregisterSingleton(Word self) { return call<s32>(0xBE2A00, self); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline bool Vector3_ExactEquals(Word self, Word a1) { return call<bool>(0x453F40, self, {a1}); }
inline bool Vector4_ExactEquals(Word self, Word a1) { return call<bool>(0x475DF0, self, {a1}); }
inline bool Vec2f_Equal(Word self, Word a1) { return callVia<bool>(k3_00533D30, 0x533D30, self, {a1}); }
}
}
