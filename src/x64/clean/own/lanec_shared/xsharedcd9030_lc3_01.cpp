// xsharedcd9030_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd9030_lc3_calls.h"

namespace game::xsharedcd9030_lc3 {
namespace {
// CD9030
void PhysicalFileType_InitializeStatic() {
    if (g_109DC2C != 0) return;
    g_109DC2C = 1;
    g_109DC3C = kText_cFileX86;
    exe::FileType_InitializeDescriptor(0x109DB58u);
    auto* typeId = g_109DB5C.get();
    g_109DC34 = g_109DB58;
    g_109DC38.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109DC30 = value_4;
}

// CD91D0
s32 DynGeneralConvexIntersect_StaticTeardown() {
    return call<s32>(imported(kImport_DeleteCriticalSection), 0, {0x109ECC0u});
}

x32::Rep rows[] = {
    {0xCD9030, "lanec_shared", "PhysicalFileType_InitializeStatic", GAME_STDCALL(PhysicalFileType_InitializeStatic)},
    {0xCD91D0, "lanec_shared", "DynGeneralConvexIntersect_StaticTeardown", GAME_STDCALL(DynGeneralConvexIntersect_StaticTeardown)},
};
const bool installed = install(rows);
}  // namespace
}
