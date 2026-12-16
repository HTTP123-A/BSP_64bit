// xai9d9cc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9d9cc0e_types.h"

namespace game::xai9d9cc0e {
constexpr u32 kTable_ShipAiPathPlan = 0xD2152C;   // table of functions
inline float& g_F8A6C8 = global<float>(0xF8A6C8);
inline float& g_F8A6CC = global<float>(0xF8A6CC);
inline float& g_F8A6D0 = global<float>(0xF8A6D0);
inline float& g_F8A6D4 = global<float>(0xF8A6D4);
inline u8& g_F8A6D8 = global<u8>(0xF8A6D8);
inline float& g_F8A6F0 = global<float>(0xF8A6F0);
inline float& g_F8A6F4 = global<float>(0xF8A6F4);
inline float& g_F8A6F8 = global<float>(0xF8A6F8);
inline float& g_F8A6FC = global<float>(0xF8A6FC);
inline u8& g_F8A700 = global<u8>(0xF8A700);
namespace exe {
inline s32 ShipAiPathNode_ObserverDestructBody(Word self) { return callVia<s32>(k3_009D5EB0, 0x9D5EB0, self); }
inline s32 ShipAiAvoidZoneSearcher_RefreshCachedQuery(Word self, Word a1) { return call<s32>(0x9D7050, self, {a1}); }
inline bool ShipAi_GoalReachedTest(Word self, Word a1) { return callVia<bool>(k3_009DA590, 0x9DA590, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 AvoidZoneSegmentList_Clear(Word self) { return callVia<s32>(k3_004158A0, 0x4158A0, self); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return callVia<s32>(k3_0064A610, 0x64A610, self); }
inline Object_13* WeaponDirector_CommandPathCursor(Word self, Word a1) { return call<Object_13*>(0x71BFF0, self, {a1}); }
inline Object_6* UnitInstance_WeaponDirectorDirect(Word self) { return call<Object_6*>(0x80E160, self); }
inline s32 DebugDraw_LineRgbaFloats(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return callRegistersVia<s32>(k3_0085F990, 0x85F990, self, edx_, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline s32 DebugDraw_ArrowRgbaFloatsOneColour(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x85FFF0, self, edx_, {a1, a2, a3, a4}); }
}
}
