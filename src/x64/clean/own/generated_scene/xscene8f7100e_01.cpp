// xscene8f7100e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f7100e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene8f7100e {
namespace {
// 8F7100
void PropTreeLibrary_LoadFolder(PropTreeLibrary* self, s32 extra, s32 arg1) {
    exe::PropTreeLibrary_LoadExtension(self, extra, arg1, kText_enums);
    exe::PropTreeLibrary_LoadExtension(self, extra, arg1, kText_props);
}

// ---- functions whose arguments come in registers
void enter_8F7100(Cpu& c) { enterPrivate(c, 1, [&] { return PropTreeLibrary_LoadFolder(incoming<PropTreeLibrary*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_PropTreeLibrary_LoadFolder), "auto_scene", "PropTreeLibrary_LoadFolder", enter_8F7100},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008F7100 = &::game::xscene8f7100e::enter_8F7100; extern "C" void k3_008F7100(x32::Cpu& c) { k3a_008F7100(c); }   // K3 direct target (batch 6: adapter of this module)
