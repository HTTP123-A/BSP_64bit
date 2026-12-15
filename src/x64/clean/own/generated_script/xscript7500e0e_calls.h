// xscript7500e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript7500e0e_types.h"

namespace game::xscript7500e0e {
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_LineOfSightTrigger = 0xD005AC;   // table of functions
constexpr u32 kTable_LineOfSightTrigger_ = 0xD00594;   // table of functions
namespace exe {
inline Object_5* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_5*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 HitRecord_Reset(Word self) { return call<s32>(0x470470, self); }
inline Object_5* HitRecord_Destroy(Word self) { return call<Object_5*>(0x4704B0, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 LuaTrigger_FireCallback(Word self) { return call<s32>(0x74FDD0, self); }
inline bool function_84B6B0(Word self, Word edx_, Word a1) { return callRegisters<bool>(0x84B6B0, self, edx_, {a1}); }
}
}
