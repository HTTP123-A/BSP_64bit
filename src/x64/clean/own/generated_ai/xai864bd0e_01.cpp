// xai864bd0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xai864bd0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai864bd0e {
namespace {
// 864BD0
void UnitGunneryAi_AttachToTickElement(UnitGunneryAi* self, TickSubnode* tickSubnode) {
    exe::GunBot_Attach(self, tickSubnode);
    auto* allocate2 = as<Object_4>(allocate(36u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = self->field_50;
        allocate2->field_4 = 0;
        allocate2->field_8 = 0;
        allocate2->field_C = 0;
        allocate2->field_20 = 0;
        allocate2->field_10 = -1.0f;
    }
    self->field_68.address = addressOf(allocate2);
    exe::UnitGunneryAi_InstallPolicies(self, self->field_50);
    auto* singleton = exe::GlobalConfig_GetSingleton(0);
    self->field_6C = singleton->field_88;
    self->field_80 = 3;
    self->field_84 = 3;
    self->field_88 = 3;
    self->field_8C = 3;
    self->field_90 = 3;
    self->field_94 = 3;
    self->field_98 = 3;
    self->field_9C = 3;
    self->field_A0 = 3;
    self->field_A4 = 3;
    self->field_A8 = 3;
    self->field_AC = 3;
    const s32 value_77 = self->field_77;
    const s32 value_78 = self->field_78;
    self->field_70 = game::exe::var::data::data_1010101;
    at<s32>(self, 116) = game::exe::var::data::data_1010101;
    at<s32>(self, 120) = game::exe::var::data::data_1010101;
    self->field_77 = u8(value_77);
    self->field_78 = u8(value_78);
    exe::UnitGunneryAi_CreateDirectorBridge(self);
}

// 864CA0
void UnitGunneryAi_AddGunToTargetRecord(UnitGunneryAi* self, GunneryTargetRecord* gunneryTargetRecord, s32 arg2) {
    Object_8& local3 = argumentObject<Object_8>(1);
    auto* object = &self->field_B0;
    Object_7 local{};
    exe::STL_Tree_Find(object, &local, &local3);
    auto* gunneryTargetRecord_4 = object->gunneryTargetRecord_4.get();
    u32 local2[3]{};
    GunneryTargetRecord* construct{};
    checked::checkIteratorOwner(local.gunneryTargetRecord_0.address, addressOf(object));
    if (local.gunneryTargetRecord_4.get() == gunneryTargetRecord_4) {
        auto* allocate2 = as<GunneryTargetRecord>(allocate(140u));
        local.gunneryTargetRecord_0.address = addressOf(allocate2);
        auto* gunneryTargetRecord_0 = local3.gunneryTargetRecord_0.get();
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::GunneryTargetRecord_Construct(allocate2, self->field_50, gunneryTargetRecord_0);
        }
        local.gunneryTargetRecord_4.address = addressOf(construct);
        local.gunneryTargetRecord_0.address = addressOf(gunneryTargetRecord_0);
        exe::function_864160(object, local2, &local);
    }
    else {
        checked::checkIteratorNode(local.gunneryTargetRecord_0.address, local.gunneryTargetRecord_4.address);
        construct = local.gunneryTargetRecord_4->gunneryTargetRecord_10.get();
    }
    exe::GunneryTargetRecord_RegisterGun(construct, local3.field_4);
}

// 8FB4C0
float AAGunnerBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E19998, self->field_34 * 16 + 24);
}

// 8FB4E0
float TailGunnerBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E199A0, self->field_34 * 36 + 28);
}

// 8FB500
float AAFlakBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E1999C, self->field_34 * 32 + 40);
}

// 8FB530
float GunBot_GetLevelRowField14TorpedoClass(GunBot* self) {
    return at<float>(g_E1998C, (self->field_34 + 1) * 20);
}

// 8FB550
float TorpedoBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E1998C, self->field_34 * 20 + 28);
}

// 8FB570
float DepthChargeBot_GetBulletThrowMul(GunBot* self) {
    return at<float>(g_E19988, self->field_34 * 20 + 16);
}

// 8FB590
bool GunBot_AcceptsTargetDepthChargeClass(Object_15* object) {
    if (object && callVirtual<bool>(object, 23, {8})) return true;
    return false;
}

// 8FBC80
void GunBot_Attach(GunBot* self, TickSubnode* unit2) {
    exe::TickSubnode_Reparent(unit2, self);
    auto* child_28 = unit2->field_28.get();
    self->field_50.address = addressOf(child_28);
    if (child_28 && callVirtual<bool>(child_28, 23, {5})) {
        callVirtual(self, 6 /* SetSkillIndex */, {callVirtual<s32>(self->field_50.get(), 75)});
        return;
    }
    callVirtual(self, 6 /* SetSkillIndex */, {1});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::UnitGunneryAi_AttachToTickElement), "auto_ai", "UnitGunneryAi_AttachToTickElement", GAME_MEMBER(UnitGunneryAi_AttachToTickElement)},
    {EXE_ROW(fn::weapons::BSP_UnitGunneryAi_AddGunToTargetRecord), "auto_ai", "UnitGunneryAi_AddGunToTargetRecord", GAME_MEMBER(UnitGunneryAi_AddGunToTargetRecord)},
    {EXE_ROW(fn::ai::AAGunnerBot_GetBulletThrowMul), "auto_ai", "AAGunnerBot_GetBulletThrowMul", GAME_MEMBER(AAGunnerBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::TailGunnerBot_GetBulletThrowMul), "auto_ai", "TailGunnerBot_GetBulletThrowMul", GAME_MEMBER(TailGunnerBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::AAFlakBot_GetBulletThrowMul), "auto_ai", "AAFlakBot_GetBulletThrowMul", GAME_MEMBER(AAFlakBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::GunBot_GetLevelRowField14TorpedoClass), "auto_ai", "GunBot_GetLevelRowField14TorpedoClass", GAME_MEMBER(GunBot_GetLevelRowField14TorpedoClass)},
    {EXE_ROW(fn::ai::TorpedoBot_GetBulletThrowMul), "auto_ai", "TorpedoBot_GetBulletThrowMul", GAME_MEMBER(TorpedoBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::DepthChargeBot_GetBulletThrowMul), "auto_ai", "DepthChargeBot_GetBulletThrowMul", GAME_MEMBER(DepthChargeBot_GetBulletThrowMul)},
    {EXE_ROW(fn::ai::GunBot_AcceptsTargetDepthChargeClass), "auto_ai", "GunBot_AcceptsTargetDepthChargeClass", GAME_STDCALL(GunBot_AcceptsTargetDepthChargeClass)},
    {EXE_ROW(fn::weapons::BSP_GunBot_Attach), "auto_ai", "GunBot_Attach", GAME_MEMBER(GunBot_Attach)},
};
extern "C" const x32::Fn k3a_00864CA0 = GAME_MEMBER(UnitGunneryAi_AddGunToTargetRecord); extern "C" void k3_00864CA0(x32::Cpu& c) { k3a_00864CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FBC80 = GAME_MEMBER(GunBot_Attach); extern "C" void k3_008FBC80(x32::Cpu& c) { k3a_008FBC80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
