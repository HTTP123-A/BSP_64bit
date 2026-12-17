// xsharedbd30d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsharedbd30d0e_types.h"

namespace game::xsharedbd30d0e {
constexpr u32 kTable_AllocationStats = game::exe::var::rdata::rdata_D685F4;   // table of functions
constexpr u32 kTable_FileBlock = game::exe::var::rdata::rdata_D68494;   // table of functions
constexpr u32 kTable_FrameJobPool = game::exe::var::rdata::rdata_D68638;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_WindowPlatformBase = game::exe::var::rdata::rdata_D68608;   // table of functions
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 RefCounted_DestroyBase(Word self) { return callVia<s32>(k3_00BD30F0, game::exe::fn::counted::end, self); }
inline bool Matrix4x4_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD4BF0, game::exe::fn::other::BSP_Matrix4x4_Equals, self, {a1}); }
inline s32 VFS_LeaveFileBlock(Word self, Word a1) { return callVia<s32>(k3_00BDC9B0, game::exe::fn::files::BSP_VFS_LeaveFileBlock, self, {a1}); }
inline s32 FileBlock_PrepareIdentifier(Word self) { return callVia<s32>(k3_00BDF950, game::exe::fn::other::BSP_FileBlock_PrepareIdentifier, self); }
inline s32 VFS_EnterFileBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0980, game::exe::fn::vfs::enterFileBlock, self, {a1, a2}); }
inline s32 AllocationStats_BaseConstruct(Word self) { return callVia<s32>(k3_00BE2750, game::exe::fn::other::BSP_AllocationStats_BaseConstruct, self); }
inline s32 PlatformBase_RegisterSingleton(Word self) { return callVia<s32>(k3_00BE2960, game::exe::fn::app::BSP_PlatformBase_RegisterSingleton, self); }
inline s32 PlatformBase_UnregisterSingleton(Word self) { return callVia<s32>(k3_00BE2A00, game::exe::fn::app::BSP_PlatformBase_UnregisterSingleton, self); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline bool Vector3_ExactEquals(Word self, Word a1) { return callVia<bool>(k3_00453F40, game::exe::fn::other::BSP_Vector3_ExactEquals, self, {a1}); }
inline bool Vector4_ExactEquals(Word self, Word a1) { return callVia<bool>(k3_00475DF0, game::exe::fn::other::BSP_Vector4_ExactEquals, self, {a1}); }
inline bool Vec2f_Equal(Word self, Word a1) { return callVia<bool>(k3_00533D30, game::exe::fn::other::BSP_Vec2f_Equal, self, {a1}); }
}
}
