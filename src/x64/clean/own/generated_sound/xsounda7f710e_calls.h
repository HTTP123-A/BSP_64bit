// xsounda7f710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f710e_types.h"

namespace game::xsounda7f710e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
namespace exe {
inline s32 SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<s32>(k3_00A7A3F0, game::exe::fn::sound::BSP_SoundManager_DirtyClassEntries, self, {a1}); }
inline s32 SoundSamplePointers_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::sound::BSP_SoundSamplePointers_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, game::exe::fn::sound::BSP_SoundClassTable_Resize, self, {a1}); }
inline s32 SoundConfiguredType_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::sound::BSP_SoundConfiguredType_DestroyStorage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline SoundListener* SoundListener_ConstructCopy(Word self, Word a1) { return callVia<SoundListener*>(k3_00A7D380, game::exe::fn::sound::BSP_SoundListener_ConstructCopy, self, {a1}); }
inline s32 SoundListenerTable_AppendRetained(Word self, Word a1) { return callVia<s32>(k3_00A7F050, game::exe::fn::sound::BSP_SoundListenerTable_AppendRetained, self, {a1}); }
inline SoundConfiguredType* SoundConfiguredType_CopyConstruct(Word self, Word a1) { return callVia<SoundConfiguredType*>(k3_00A7FB50, game::exe::fn::sound::BSP_SoundConfiguredType_CopyConstruct, self, {a1}); }
inline s32 SoundConfiguredTypes_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7FBD0, game::exe::fn::sound::BSP_SoundConfiguredTypes_Reserve, self, {a1}); }
inline bool SoundSample_HasFmodSound(Word self) { return callVia<bool>(k3_00A818C0, game::exe::fn::sound::BSP_SoundSample_HasFmodSound, self); }
inline s32 SpatialSoundEvent_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00A89DC0, game::exe::fn::sound::BSP_SpatialSoundEvent_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 SpatialSoundChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00A8A2E0, game::exe::fn::sound::BSP_SpatialSoundChannel_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
}
}
