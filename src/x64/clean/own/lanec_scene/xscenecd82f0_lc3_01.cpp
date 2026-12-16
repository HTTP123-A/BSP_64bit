// xscenecd82f0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenecd82f0_lc3_calls.h"

namespace game::xscenecd82f0_lc3 {
namespace {
// CD82F0
void AnimationResourceType_InitializeStatic() {
    if (g_1090264 != 0) return;
    g_1090264 = 1;
    g_1090274 = kText_cAnimationResource;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_109026C = g_1090210;
    g_1090270.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090268 = value_4;
}

// CD8340
void BoneResourceType_InitializeStatic() {
    if (g_1090265 != 0) return;
    g_1090265 = 1;
    g_1090284 = kText_cBoneResource;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_109027C = g_1090210;
    g_1090280.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090278 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::AnimationResourceType_InitializeStatic), "lanec_scene", "AnimationResourceType_InitializeStatic", GAME_STDCALL(AnimationResourceType_InitializeStatic)},
    {EXE_ROW(fn::scene::BoneResourceType_InitializeStatic), "lanec_scene", "BoneResourceType_InitializeStatic", GAME_STDCALL(BoneResourceType_InitializeStatic)},
};
const bool installed = install(rows);
}  // namespace
}
