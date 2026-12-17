// xsounda7c6c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7c6c0e_types.h"

namespace game::xsounda7c6c0e {
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_SoundListener = game::exe::var::rdata::rdata_D5ABB0;   // table of functions
inline Ref<VFS>& g_109CEEC = global<Ref<VFS>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 SoundSamplePointers_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7B3D0, game::exe::fn::sound::BSP_SoundSamplePointers_Resize, self, {a1}); }
inline bool VFS_ResolveExistingName(Word self, Word a1) { return callVia<bool>(k3_00BDF4C0, game::exe::fn::effects::resolveName, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
