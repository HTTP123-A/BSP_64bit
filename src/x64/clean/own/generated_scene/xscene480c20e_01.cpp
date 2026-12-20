// xscene480c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene480c20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene480c20e {
namespace {
// 480C20
void SceneEntity_ForwardBlastNotify(SceneEntity* self, float damage) {
    if (g_E188A8->sessionMode != 2 && self->field_DC) callVirtual(self->field_DC.get(), 107, {damage});
}

// 4812F0
u8 EntityViewCheck_IsInView(EntityViewCheck* self, s32 check) {
    if (self->field_180 == 0) {
        auto* entityPose_14C = self->entityPose_14C.get();
        if (entityPose_14C->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_14C, check);
        auto* child_538 = self->entityPose_14C->field_538.get();
        const float x_100 = entityPose_14C->field_100;
        const float x_104 = entityPose_14C->field_104;
        const float x_A0 = child_538->field_A0;
        const float x_A4 = child_538->field_A4;
        const float x_FC = entityPose_14C->field_FC;
        const float x_AC = child_538->field_AC;
        Object_4 local{};
        local.field_C = x_A4 + x_FC;
        local.field_10 = x_AC + x_100;
        local.field_14 = x_A0 + x_104;
        local.field_0 = x_FC - x_A4;
        local.field_4 = x_100 - x_AC;
        local.field_8 = x_104 - x_A0;
        const bool isAabbInView = exe::Game_IsAabbInView(g_E188A8, &local);
        if (!isAabbInView) return isAabbInView;
    }
    else {
        const bool isAabbInView2 = exe::Game_IsAabbInView(g_E188A8, &self->field_19C);
        if (!isAabbInView2) return isAabbInView2;
    }
    return 1;
}

// 481510
Box* Box_CornersFromBounds(Box* self, Object_11* object) {
    self->field_6C = 0;
    self->field_68 = 0;
    self->field_64 = 0;
    self->field_60 = 0;
    const float x_0 = object->field_0;
    const float x = object->field_C + x_0;
    const float x2 = object->field_10 + object->field_4;
    const float x3 = object->field_14 + object->field_8;
    self->lo = x_0;
    const float x4 = x * 0.5f;
    const float x5 = x2 * 0.5f;
    const float x6 = 0.5f * x3;
    self->field_4 = object->field_4;
    self->most = object->field_8;
    self->hi = x4;
    self->field_10 = x5;
    self->field_14 = x6;
    self->ok = object->field_0;
    self->field_20 = x6;
    self->field_1C = 0.0f;
    const float x_14 = object->field_14;
    self->field_24 = x4;
    self->field_28 = 0.0f;
    self->field_2C = x_14;
    const float x_8 = object->field_8;
    self->field_30 = x4;
    self->field_34 = 0.0f;
    self->field_38 = x_8;
    const float x_C = object->field_C;
    self->field_40 = 0.0f;
    self->field_3C = x_C;
    self->field_44 = x6;
    self->field_48 = x4;
    self->field_4C = x5;
    self->field_50 = x6;
    self->field_54 = object->field_C;
    self->field_58 = object->field_10;
    self->field_5C = object->field_14;
    return self;
}

// 481630
void thunk_BSP_ObserverLink_DestroyBase(ObserverLink* self) {
    exe::ObserverLink_DestroyBase(self);
}

// 4837D0
Object_14* UnitList_EraseNode(UnitList* self, Object_14* object) {
    auto* child_0 = object->field_0.get();
    if (!child_0) {
        self->last.address = object->field_4.address;
    }
    else {
        child_0->field_4.address = object->field_4.address;
    }
    auto* child_02 = object->field_0.get();
    if (!object->field_4) {
        --self->count;
        self->first.address = addressOf(child_02);
        exe::free(object);
        return nullptr;
    }
    auto* child_4 = object->field_4.get();
    child_4->field_0.address = addressOf(child_02);
    --self->count;
    exe::free(object);
    return child_4;
}

// 483D90
s32 function_483D90(s32 arg1, s32 arg2, s32 arg3) {
    exe::function_47FE80(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 24;
    return arg3 - value * 24;
}

// 4845A0
s32 UnitList_Remove(UnitList* self, s32 arg1) {
    auto* last = self->last.get();
    while (last) {
        if (last->field_8 == arg1) {
            exe::UnitList_EraseNode(self, last);
            return arg1;
        }
        last = last->field_4.get();
    }
    return arg1;
}

// 484660
s32 function_484660(Object_16* self) {
    if (exe::function_415450(self) == 0) return 0;
    s32 value = 0;
    u32 value2 = 0u;
    for (;;) {
        const s32 value3 = value * 4241;
        ::game::checked::checkIndex<4>(self, value2);
        value = value3 + *advance(self->field_4, s32(value2 * 4));
        ++value2;
        if (value2 >= u32(exe::function_415450(self))) return value;
    }
}

// 484700
SoldierGlobals* SoldierGlobals_Construct(SoldierGlobals* self) {
    self->shadowClipDistance = kText_pGH;
    self->field_1C = 0;
    exe::SoldierGlobals_LoadLua(self);
    return self;
}

// 4847A0
void SceneNode_HideAndMaybeDisable(SceneNode* self) {
    exe::SceneNode_SetVisibilityFactor(self->field_178->field_160->sceneNode_C, 0, 0);
    if (self->field_5C != 0) exe::SceneNode_Disable(self, 0);
}

// 4847D0
void AnimClass_CreateInstance(AnimClass* self) {
    auto* allocate2 = as<UnitPartInstance>(allocate(428u));
    Object_23* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::UnitPartInstance_Construct(allocate2, self, callVirtual<s32>(self->field_170->field_10.get(), 2, {0, 1.0f}));
    }
    auto* child_3C = self->field_3C.get();
    self->field_178.address = addressOf(construct);
    if (child_3C && callVirtual<bool>(child_3C, 23, {68})) {
        auto* node_C = self->field_178->field_160->node_C.get();
        exe::Node_SetParent(node_C, callVirtual<s32>(self->field_3C->field_3D0.get(), 16));
        return;
    }
    auto* child_3C2 = self->field_3C.get();
    if (!child_3C2 || !callVirtual<bool>(child_3C2, 23, {4})) {
        auto* child_178 = self->field_178.get();
        exe::Node_PropagateRootRegistration(child_178->field_160->node_C, child_178, g_E188A8->effects);
        return;
    }
    auto* child_3C3 = self->field_3C.get();
    for (;;) {
        auto* child_360 = child_3C3->field_360.get();
        if ((child_360 && child_360->field_160) || !child_3C3->field_3C || !callVirtual<bool>(child_3C3->field_3C.get(), 23, {4})) break;
        child_3C3 = child_3C3->field_3C.get();
    }
    auto* child_3602 = child_3C3->field_360.get();
    auto* object = !child_3602 ? nullptr : child_3602->field_160.get();
    exe::Node_SetParent(self->field_178->field_160->node_C, object->field_C);
}

// ---- functions whose arguments come in registers
void enter_4812F0(Cpu& c) { enterPrivate(c, 0, [&] { return EntityViewCheck_IsInView(incoming<EntityViewCheck*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::soldier::tellGroup), "auto_scene", "SceneEntity_ForwardBlastNotify", GAME_MEMBER(SceneEntity_ForwardBlastNotify)},
    {s32(game::exe::fn::other::BSP_EntityViewCheck_IsInView_004812f0), "auto_scene", "EntityViewCheck_IsInView", enter_4812F0},
    {EXE_ROW(fn::scene::trafficBoxes), "auto_scene", "Box_CornersFromBounds", GAME_MEMBER(Box_CornersFromBounds)},
    {EXE_ROW(fn::scene::thunk_BSP_ObserverLink_DestroyBase), "auto_scene", "thunk_BSP_ObserverLink_DestroyBase", GAME_MEMBER(thunk_BSP_ObserverLink_DestroyBase)},
    {EXE_ROW(fn::list::erase), "auto_scene", "UnitList_EraseNode", GAME_MEMBER(UnitList_EraseNode)},
    {EXE_ROW(fn::scene::function_483D90), "auto_scene", "function_483D90", GAME_CDECL(function_483D90)},
    {EXE_ROW(fn::other::BSP_UnitList_Remove), "auto_scene", "UnitList_Remove", GAME_MEMBER(UnitList_Remove)},
    {EXE_ROW(fn::scene::fn_484660), "auto_scene", "function_484660", GAME_MEMBER(function_484660)},
    {EXE_ROW(fn::scene::SoldierGlobals_Construct), "auto_scene", "SoldierGlobals_Construct", GAME_MEMBER(SoldierGlobals_Construct)},
    {EXE_ROW(fn::scene::SceneNode_HideAndMaybeDisable), "auto_scene", "SceneNode_HideAndMaybeDisable", GAME_MEMBER(SceneNode_HideAndMaybeDisable)},
    {EXE_ROW(fn::scene::AnimClass_CreateInstance), "auto_scene", "AnimClass_CreateInstance", GAME_MEMBER(AnimClass_CreateInstance)},
};
extern "C" const x32::Fn k3a_00480C20 = GAME_MEMBER(SceneEntity_ForwardBlastNotify); extern "C" void k3_00480C20(x32::Cpu& c) { k3a_00480C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004837D0 = GAME_MEMBER(UnitList_EraseNode); extern "C" void k3_004837D0(x32::Cpu& c) { k3a_004837D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004845A0 = GAME_MEMBER(UnitList_Remove); extern "C" void k3_004845A0(x32::Cpu& c) { k3a_004845A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00484660 = GAME_MEMBER(function_484660); extern "C" void k3_00484660(x32::Cpu& c) { k3a_00484660(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
