// xships759330e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships759330e_types.h"

namespace game::xships759330e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_UnitMessage = game::exe::var::rdata::rdata_D034C8;   // table of functions
constexpr u32 kText_reconlevel = game::exe::var::text::reconlevel;   // "reconlevel"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_SetIntegerAtIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B665D0, game::exe::fn::luaObject::setIntegerAtIndex, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return callVia<s32>(k3_00B67930, game::exe::fn::luaObject::newTable, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 AirOpsStockSnapshot_Read(Word self, Word a1) { return callVia<s32>(k3_006D4EB0, game::exe::fn::other::BSP_AirOpsStockSnapshot_Read, self, {a1}); }
inline s32 SessionMessage_MOTHERSHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_00759020, game::exe::fn::ships::BSP_SessionMessage_MOTHERSHIP_CREATE_Destruct, self); }
inline s32 SessionMessage_MOTHERSHIP_CREATE_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007592A0, game::exe::fn::ships::BSP_SessionMessage_MOTHERSHIP_CREATE_Construct, self, {a1, a2}); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 SessionMessage_SHIP_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_00813BD0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Read, self, {a1}); }
inline s32 Entity_GetPropertyUnitCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_00927AD0, game::exe::fn::other::BSP_Entity_GetPropertyUnitCommand, self, {a1, a2}); }
}
}
