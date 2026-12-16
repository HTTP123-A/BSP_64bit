// xscene480c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene480c20e_types.h"

namespace game::xscene480c20e {
constexpr u32 kText_pGH = 0xCE6458;   // "pGH"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415450(Word self) { return callVia<s32>(k3_00415450, 0x415450, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return call<s32>(0x47BEC0, self); }
inline s32 function_47FE80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0047FE80, 0x47FE80, 0, {a1, a2, a3}); }
inline Object_14* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_14*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return call<bool>(0x4B48E0, self, {a1}); }
inline Object_23* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<Object_23*>(0x7135C0, self, {a1, a2}); }
inline s32 SoldierGlobals_LoadLua(Word self) { return callVia<s32>(k3_0084CB70, 0x84CB70, self); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, 0x922F80, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
}
}
