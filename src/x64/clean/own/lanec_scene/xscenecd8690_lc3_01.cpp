// xscenecd8690_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd8690_lc3_calls.h"

namespace game::xscenecd8690_lc3 {
namespace {
// CD8690
void InitializeMeshResource() {
    if (g_1090440 != 0) return;
    g_1090440 = 1;
    g_1090450 = kText_cRenderMeshResource;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_1090448.address = g_1090210.address;
    g_109044C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090444 = value_4;
}

// CD86F0
void InitializeSkinedMeshResource() {
    if (g_1090441 != 0) return;
    g_1090441 = 1;
    g_1090464 = kText_cSkinedMeshResource;
    if (g_1090440 == 0) {
        g_1090440 = 1;
        g_1090450 = kText_cRenderMeshResource;
        exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
        auto* typeId = g_1090214.get();
        g_1090448.address = g_1090210.address;
        g_109044C.address = addressOf(typeId);
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_1090444 = value_4;
    }
    auto* typeId2 = g_1090448.get();
    g_1090458 = g_1090444;
    g_109045C.address = addressOf(typeId2);
    g_1090460.address = g_109044C.address;
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId2);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    g_1090454 = value_42;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::InitializeMeshResource), "lanec_scene", "InitializeMeshResource", GAME_STDCALL(InitializeMeshResource)},
    {EXE_ROW(fn::scene::InitializeSkinedMeshResource), "lanec_scene", "InitializeSkinedMeshResource", GAME_STDCALL(InitializeSkinedMeshResource)},
};
const bool installed = install(rows);
}  // namespace
}
