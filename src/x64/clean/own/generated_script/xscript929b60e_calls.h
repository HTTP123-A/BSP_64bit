// xscript929b60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript929b60e_types.h"

namespace game::xscript929b60e {
constexpr u32 kText_EngineJam = 0xCF6124;   // "EngineJam"
namespace exe {
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 MissionScoring_NotifyEntity(Word self) { return call<s32>(0x927F60, self); }
inline s32 SEntity_MirrorIdentityToThisTable(Word self) { return call<s32>(0x928100, self); }
inline s32 MissionEntity_PublishLuaDead(Word self) { return call<s32>(0x929800, self); }
inline s32 function_93BC30(Word self, Word a1) { return call<s32>(0x93BC30, self, {a1}); }
}
}
