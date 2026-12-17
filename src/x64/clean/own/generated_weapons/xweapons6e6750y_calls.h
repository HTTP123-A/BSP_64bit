// xweapons6e6750y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e6750y_types.h"

namespace game::xweapons6e6750y {
constexpr u32 kText_start = game::exe::var::text::start;   // "start"
inline Ref<MissionEvents>& g_F8A0C4 = global<Ref<MissionEvents>>(game::exe::var::missionEvents);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline bool WeaponDirector_CommandAcceptsTarget(Word a1, Word a2) { return callVia<bool>(k3_0071D6D0, game::exe::fn::weapons::BSP_WeaponDirector_CommandAcceptsTarget, 0, {a1, a2}); }
inline s32 RefCountedPtr_Release(Word self) { return callVia<s32>(k3_0071F3B0, game::exe::fn::path::releaseSource, self); }
inline s32 Entity_PathInterfaceForKind(Word self) { return callVia<s32>(k3_007AC9D0, game::exe::fn::entity::pathOf, self); }
inline s32 EntityCommand_PathCursorStartThunk(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007B1D30, game::exe::fn::path::start, self, {a1, a2, a3, a4}); }
inline s32 EntityPathSource_CreateForSlot(Word self, Word edx_) { return callRegistersVia<s32>(k3_007B2250, game::exe::fn::path::sourceFromPoints, self, edx_); }
inline s32 EntityPathSource_CreateForEntity(Word self, Word edx_) { return callRegistersVia<s32>(k3_007B22A0, game::exe::fn::path::sourceFromEntity, self, edx_); }
inline s32 MissionEvents_ReportCommand(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00984300, game::exe::fn::missionScript::reportOrder, self, {a1, a2, a3, a4}); }
inline s32 MissionEvents_ReportTarget(Word self, Word a1, Word a2) { return callVia<s32>(k3_00984800, game::exe::fn::missionScript::reportTarget, self, {a1, a2}); }
}
}
