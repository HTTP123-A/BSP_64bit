// xweapons6fd0d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xweapons6fd0d0e_types.h"

namespace game::xweapons6fd0d0e {
constexpr u32 kTable_DepthCharge = 0xCFBC28;   // table of functions
constexpr u32 kTable_SessionMessage = 0xCF9324;   // table of functions
namespace exe {
inline DummyKamikazePlane* operator_new(Word a1) { return call<DummyKamikazePlane*>(0xBF55BE, 0, {a1}); }
inline s32 SessionMessage_BOMB_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6E0D20, self, {a1, a2, a3}); }
inline s32 BulletClass_ResolveLinkedClass(Word self, Word ebx_) { return callWith<s32>(0x6E97F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_6* DummyKamikazePlane_Construct(Word self, Word a1) { return call<Object_6*>(0x6FE950, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return call<s32>(0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return call<s32>(0x779FC0, self, {a1, a2}); }
}
}
