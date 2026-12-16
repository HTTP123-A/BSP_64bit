// xships759330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships759330e_types.h"

namespace game::xships759330e {
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_UnitMessage = 0xD034C8;   // table of functions
constexpr u32 kText_reconlevel = 0xD03DA0;   // "reconlevel"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 LuaObject_SetIntegerAtIndex(Word self, Word a1, Word a2) { return call<s32>(0xB665D0, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 AirOpsStockSnapshot_Read(Word self, Word a1) { return call<s32>(0x6D4EB0, self, {a1}); }
inline s32 SessionMessage_MOTHERSHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_00759020, 0x759020, self); }
inline s32 SessionMessage_MOTHERSHIP_CREATE_Construct(Word self, Word a1, Word a2) { return call<s32>(0x7592A0, self, {a1, a2}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_00813BD0, 0x813BD0, self, {a1}); }
inline s32 Entity_GetPropertyUnitCommand(Word self, Word a1, Word a2) { return call<s32>(0x927AD0, self, {a1, a2}); }
}
}
