// xai8fdac0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fdac0_types.h"

namespace game::xai8fdac0 {
constexpr u32 kTable_RobotConfig = 0xD17DC0;   // table of functions
constexpr u32 kText_DepthChargeBot = 0xD17DB0;   // "DepthChargeBot"
constexpr u32 kText_IJN = 0xD18780;   // "IJN"
constexpr u32 kText_USN = 0xCF1468;   // "USN"
constexpr u32 kText_actFireState = 0xD18210;   // "actFireState"
constexpr u32 kText_aimPeriodMax = 0xD1819C;   // "aimPeriodMax"
constexpr u32 kText_aimPeriodMin = 0xD181AC;   // "aimPeriodMin"
constexpr u32 kText_aimTime = 0xD181CC;   // "aimTime"
constexpr u32 kText_angleError = 0xD181BC;   // "angleError"
constexpr u32 kText_bot = 0xCF904C;   // "_bot"
constexpr u32 kText_fireDelay = 0xD181F4;   // "fireDelay"
constexpr u32 kText_horzAngleError = 0xD181E4;   // "horzAngleError"
constexpr u32 kText_nextFireState = 0xD18200;   // "nextFireState"
constexpr u32 kText_shootRange = 0xD18190;   // "shootRange"
constexpr u32 kText_tr = 0xD181C8;   // "tr"
constexpr u32 kText_vertAngleError = 0xD181D4;   // "vertAngleError"
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline Object_19* STL_CaseInsensitiveStringIntMap_LowerBound(Word self, Word a1) { return call<Object_19*>(0x4BF370, self, {a1}); }
inline s32 TickSubnodeOwner_DestructBase(Word self) { return callVia<s32>(k3_007293D0, 0x7293D0, self); }
inline s32 GunBot_ClearFireTarget(Word self) { return callVia<s32>(k3_0072BD50, 0x72BD50, self); }
inline s32 GunBot_ReadBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE660, 0x8FE660, self, {a1}); }
inline s32 GunBot_WriteBaseProperties(Word self, Word a1) { return callVia<s32>(k3_008FE6D0, 0x8FE6D0, self, {a1}); }
inline s32 find_robot_config(Word self) { return callVia<s32>(k3_00900AF0, 0x900AF0, self); }
inline s32 function_904250(Word a1, Word a2) { return callVia<s32>(k3_00904250, 0x904250, 0, {a1, a2}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
