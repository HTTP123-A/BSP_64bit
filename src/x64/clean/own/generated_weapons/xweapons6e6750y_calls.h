// xweapons6e6750y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e6750y_types.h"

namespace game::xweapons6e6750y {
constexpr u32 kText_start = 0xCFDB1C;   // "start"
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(0xF8A0C4);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, 0x521EA0, self); }
inline bool WeaponDirector_CommandAcceptsTarget(Word a1, Word a2) { return callVia<bool>(k3_0071D6D0, 0x71D6D0, 0, {a1, a2}); }
inline s32 RefCountedPtr_Release(Word self) { return call<s32>(0x71F3B0, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, 0x7AC9D0, self); }
inline s32 EntityCommand_PathCursorStartThunk(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B1D30, 0x7B1D30, self, {a1, a2, a3, a4}); }
inline s32 EntityPathSource_CreateForSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_007B2250, 0x7B2250, self, edx_); }
inline s32 EntityPathSource_CreateForEntity(Word self, Word edx_) { return callRegisters<s32>(0x7B22A0, self, edx_); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, 0x984300, self, {a1, a2, a3, a4}); }
inline s32 MissionEvents_ReportTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00984800, 0x984800, self, {a1, a2}); }
}
}
