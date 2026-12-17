// xsave410730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave410730e_types.h"

namespace game::xsave410730e {
constexpr u32 kTable_ArchiveWriterRef = game::exe::vtable::WritePart;   // table of functions
constexpr u32 kTable_PlayerProfile = game::exe::var::rdata::rdata_CE3784;   // table of functions
constexpr u32 kTable_ProfileManager = game::exe::var::rdata::rdata_CE411C;   // table of functions
constexpr u32 kTable_VehicleClassRegistry = game::exe::var::rdata::rdata_CE417C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_E17680 = global<s32>(game::exe::var::data::data_E17680);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 VehicleClassPartyRows_Reserve(Word self, Word a1) { return callVia<s32>(k3_00435960, game::exe::fn::other::BSP_VehicleClassPartyRows_Reserve, self, {a1}); }
}
}
