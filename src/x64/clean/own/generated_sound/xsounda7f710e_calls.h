// xsounda7f710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsounda7f710e_types.h"

namespace game::xsounda7f710e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline s32 SoundManager_DirtyClassEntries(Word self, Word a1) { return callVia<s32>(k3_00A7A3F0, 0xA7A3F0, self, {a1}); }
inline s32 SoundSamplePointers_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA7BAA0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 SoundClassTable_Resize(Word self, Word a1) { return callVia<s32>(k3_00A7C2C0, 0xA7C2C0, self, {a1}); }
inline s32 SoundConfiguredType_DestroyStorage(Word self, Word ebx_) { return callWith<s32>(0xA7C6C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline SoundListener* SoundListener_ConstructCopy(Word self, Word a1) { return callVia<SoundListener*>(k3_00A7D380, 0xA7D380, self, {a1}); }
inline s32 SoundListenerTable_AppendRetained(Word self, Word a1) { return callVia<s32>(k3_00A7F050, 0xA7F050, self, {a1}); }
inline SoundConfiguredType* SoundConfiguredType_CopyConstruct(Word self, Word a1) { return callVia<SoundConfiguredType*>(k3_00A7FB50, 0xA7FB50, self, {a1}); }
inline s32 SoundConfiguredTypes_Reserve(Word self, Word a1) { return callVia<s32>(k3_00A7FBD0, 0xA7FBD0, self, {a1}); }
inline bool SoundSample_HasFmodSound(Word self) { return callVia<bool>(k3_00A818C0, 0xA818C0, self); }
inline s32 SpatialSoundEvent_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00A89DC0, 0xA89DC0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 SpatialSoundChannel_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00A8A2E0, 0xA8A2E0, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
}
}
