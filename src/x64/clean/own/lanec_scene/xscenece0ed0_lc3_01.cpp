// xscenece0ed0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenece0ed0_lc3_calls.h"

namespace game::xscenece0ed0_lc3 {
namespace {
// CE0ED0
s32 DestroyStaticNativeHierarchyPool() {
    return exe::NativeMaterialParameterPool_Destroy(game::exe::var::allocateStaticNativeHierarchySlot::object);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_DestroyStaticNativeHierarchyPool), "lanec_scene", "DestroyStaticNativeHierarchyPool", GAME_STDCALL(DestroyStaticNativeHierarchyPool)},
};
const bool installed = install(rows);
}  // namespace
}
