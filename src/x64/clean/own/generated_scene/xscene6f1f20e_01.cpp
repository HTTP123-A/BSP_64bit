// xscene6f1f20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the last hit of a unit lives in the owner of the role owner layer
#include "xscene6f1f20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene6f1f20e {
namespace {
// 6F1F20
void CommandBuilding_TakeCriticalHit(CommandBuilding* self, s32 arg1) {
    if (self->field_7D8 != 0.0f) return;
    auto* child_764 = self->field_764.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
    exe::UnitInstance_AddDamageWithCriticalRoll(self, arg1);
    auto* child_7642 = self->field_764.get();
    --child_7642->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
}

// 6F2780
s32 CommandBuilding_InitializeFromProperties(CommandBuilding* self, s32 building) {
    exe::LandFort_InitSceneAndCreateStaticBody(self);
    exe::CommandBuildingPowerupBinding_InitFromProperties(&self->field_758, building, self->field_C0);
    auto* find = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_Level);
    const s32 value = !find ? 0 : find->field_C;
    self->field_770 = value;
    auto* find2 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_LevelUpSeconds);
    const s32 value2 = !find2 ? 10 : find2->field_C;
    self->field_76C = value2;
    auto* find3 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_CaptureRange);
    const s32 value3 = !find3 ? 500 : find3->field_C;
    self->captureRange = value3;
    auto* find4 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_CaptureValue);
    const s32 value4 = !find4 ? 1000 : find4->field_C;
    self->field_7A4 = value4;
    self->field_7A8 = 0.0f;
    auto* find5 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_LandingRange);
    const s32 value5 = !find5 ? 500 : find5->field_C;
    self->landingRange = value5;
    auto* find6 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_InferiorRange);
    const s32 value6 = !find6 ? 200 : find6->field_C;
    self->inferiorRange = value6;
    auto* find7 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_LandingPointRange);
    const s32 value7 = !find7 ? 500 : find7->field_C;
    self->landingPointRange = value7;
    auto* find8 = exe::ScenePropertyBag_Find(self->field_C0->scenePropertyBag_8, kText_MinShootingRange);
    const s32 value8 = !find8 ? 100 : find8->field_C;
    self->field_7D0 = value8;
    self->field_7B0 = 2;
    self->field_7B4 = -1;
    s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    if (effectiveGameMode != 0) {
        effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
        if (effectiveGameMode != 1) {
            effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
            if (effectiveGameMode != 2) {
                effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
                if (effectiveGameMode != 3) return effectiveGameMode;
            }
        }
    }
    self->field_790 = 1;
    return effectiveGameMode;
}

// 6F2940
void CommandBuilding_SendNeutralize(CommandBuilding* self) {
    self->field_7A8 = 0.0f;
    if (self->field_54 == 2) return;
    SessionMessage sessionMessage{};
    exe::SessionMessage_ConstructBase(&sessionMessage, 211);
    sessionMessage.name = 0;
    sessionMessage.field_4 = 1;
    sessionMessage.field_1A = 0;
    sessionMessage.vtable = kTable_CommandBuilding;
    sessionMessage.direction = 9;
    sessionMessage.entries = 0;
    exe::Session_RouteMessage(self, &sessionMessage, 7, 0);
}

// 6F29D0
// to polish: 4 places without a name
void CommandBuilding_HandleMessageD5(CommandBuilding* self, float x1, s32 arg2, s32 arg3) {
    auto* game2 = g_E188A8.get();
    const s32 value = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40);
    if (arg3 == value && self->field_7A8 == 0.0f && x1 != 0.0f && self->field_54 == 2) {
        exe::WarningManager_ReportCaptureShip(g_F8A0C4, self, 0);
    }
    self->field_7AC = arg3;
    self->field_7A8 = x1;
    self->field_7A4 = arg2;
}

// 6F2D90
bool CommandBuilding_HasFreePad(CommandBuilding* self) {
    for (auto* child_794 = self->field_794.get(); child_794 != advance(self->field_794.get(), self->field_798 * 4); child_794 = advance(child_794, 4)) {
        if (!exe::function_6AC220(child_794->buildingPad_0)) return true;
    }
    return false;
}

// 6F2DE0
void CommandBuilding_ReleaseUnitPads(CommandBuilding* self, EntityPose* entityPose) {
    auto* child_764 = self->field_764.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
    for (auto* child_794 = self->field_794.get(); child_794 != advance(self->field_794.get(), self->field_798 * 4); child_794 = advance(child_794, 4)) {
        if (exe::function_6AC220(child_794->buildingPad_0) == entityPose) exe::BuildingPad_SetOccupant(child_794->buildingPad_0, 0);
    }
    auto* child_7642 = self->field_764.get();
    --child_7642->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
}

// 6F2E60
// to polish: 2 places without a name
BuildingPad* CommandBuilding_FindPadForUnit(CommandBuilding* self, EntityPose* entityPose, s32 arg2) {
    if (entityPose) {
        auto* child_794 = self->field_794.get();
        if (child_794 != advance(self->field_794.get(), self->field_798 * 4)) {
            BuildingPad* buildingPad = nullptr;
            float x = 3.4028235e+38f;
            for (;;) {
                auto* buildingPad_0 = child_794->buildingPad_0.get();
                auto* result = exe::function_6AC220(buildingPad_0);
                if (!result) {
                    if (buildingPad_0->field_C8 == u8(addressOf(result))) result = exe::EntityPose_RefreshWorld(buildingPad_0, result);
                    if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, result);
                    const float x2 = entityPose->field_FC - buildingPad_0->field_FC;
                    const float x3 = entityPose->field_100 - buildingPad_0->field_100;
                    const float x4 = entityPose->field_104 - buildingPad_0->field_104;
                    const float x5 = x2 * x2 + x3 * x3 + x4 * x4;
                    if (!buildingPad || x > x5) {
                        buildingPad = buildingPad_0;
                        x = x5;
                    }
                }
                else if (u8(arg2) == 0 && exe::function_6AC220(buildingPad_0) == entityPose) return buildingPad_0;
                child_794 = advance(child_794, 4);
                if (child_794 == advance(self->field_794.get(), self->field_798 * 4)) return buildingPad;
            }
        }
    }
    return nullptr;
}

// 6F3010
// to polish: 2 places without a name
s32 CommandBuilding_RefreshPads(CommandBuilding* self) {
    const s32 value_798 = self->field_798;
    auto* child_794 = self->field_794.get();
    if (child_794 == advance(self->field_794.get(), value_798 * 4)) return value_798;
    for (;;) {
        exe::EntryList_RegisterWithManager21D0(child_794->buildingPad_0);
        const s32 value_7982 = self->field_798;
        child_794 = advance(child_794, 4);
        if (child_794 == advance(self->field_794.get(), value_7982 * 4)) return value_7982;
    }
}

// 6F31B0
void GarrisonEntry_Destruct(GarrisonEntry* self) {
    auto* child_58 = self->field_58.get();
    if (child_58) callVirtual(child_58, 0, {1});
    exe::HudWeaponGroupEntryB_Destruct(self);
}

// 6F3270
// to be polished: plain form, because: plain form asked for
void enter_6F3270(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    x32::Xmm &x0 = c.x[0];
    const u32 entry = c.esp;
    x0 = {};
    if (!(x0.f[0] >= memory<float>(ecx + 0x370))) goto at6F329B;
    eax = memory<u32>(ecx + 0x54);
    if (eax == 2) goto at6F32A0;
    memory<u32>(ecx + 0x7B0) = eax;
    eax = ::units::roleOf(ecx).lastHit.player;
    memory<u32>(ecx + 0x7B4) = eax;
    { leaveTo(c, entry, game::exe::fn::other::BSP_CommandBuilding_SendNeutralize); return; }  // CommandBuilding_SendNeutralize
at6F329B:
    { leaveTo(c, entry, game::exe::fn::unitLife::showDamage); return; }  // UnitInstance_ReactToHealthChange_00958a30
at6F32A0:
    c.esp = entry + 4; return;
}

// 6F32B0
// to polish: 3 places without a name
bool PointerArray_EraseValue(PointerArray* self, s32* to) {
    auto* block = self->block.get();
    const s32 count = self->count;
    const u32 value = addressOf(advance(block, count * 4));
    s32 value2{};
    if (addressOf(block) >= value) {
        value2 = -1;
    }
    else {
        const s32 to2 = *to;
        auto* object = block;
        while (object->items_0[0] != to2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(block)) >> 2;
        if (value2 != -1) {
            if (value2 != count - 1) at<s32>(block, value2 * 4) = at<s32>(block, count * 4 + -4);
            --self->count;
        }
    }
    return value2 != -1;
}

// 6F34B0
void CommandBuilding_RemoveGarrisonParatrooper(CommandBuilding* self, s32 arg1) {
    s32 local{};
    local = arg1;
    auto* child_764 = self->field_764.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
    exe::PointerArray_EraseValue(&self->field_7DC, &local);
    auto* child_7642 = self->field_764.get();
    --child_7642->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
}

// ---- functions whose arguments come in registers
void enter_6F2780(Cpu& c) { enterPrivate(c, 0, [&] { return CommandBuilding_InitializeFromProperties(incoming<CommandBuilding*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::CommandBuilding_TakeCriticalHit), "auto_scene", "CommandBuilding_TakeCriticalHit", GAME_MEMBER(CommandBuilding_TakeCriticalHit)},
    {s32(game::exe::fn::app::BSP_CommandBuilding_InitializeFromProperties), "auto_scene", "CommandBuilding_InitializeFromProperties", enter_6F2780},
    {EXE_ROW(fn::other::BSP_CommandBuilding_SendNeutralize), "auto_scene", "CommandBuilding_SendNeutralize", GAME_MEMBER(CommandBuilding_SendNeutralize)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_HandleMessageD5), "auto_scene", "CommandBuilding_HandleMessageD5", GAME_MEMBER(CommandBuilding_HandleMessageD5)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_HasFreePad), "auto_scene", "CommandBuilding_HasFreePad", GAME_MEMBER(CommandBuilding_HasFreePad)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_ReleaseUnitPads), "auto_scene", "CommandBuilding_ReleaseUnitPads", GAME_MEMBER(CommandBuilding_ReleaseUnitPads)},
    {EXE_ROW(fn::commandBuilding::findPadForUnit), "auto_scene", "CommandBuilding_FindPadForUnit", GAME_MEMBER(CommandBuilding_FindPadForUnit)},
    {EXE_ROW(fn::scene::CommandBuilding_RefreshPads), "auto_scene", "CommandBuilding_RefreshPads", GAME_MEMBER(CommandBuilding_RefreshPads)},
    {EXE_ROW(fn::other::BSP_GarrisonEntry_Destruct), "auto_scene", "GarrisonEntry_Destruct", GAME_MEMBER(GarrisonEntry_Destruct)},
    {s32(game::exe::fn::other::BSP_CommandBuilding_OnHealthChanged), "auto_scene", "CommandBuilding_OnHealthChanged", enter_6F3270},
    {EXE_ROW(fn::other::BSP_PointerArray_EraseValue_006f32b0), "auto_scene", "PointerArray_EraseValue", GAME_MEMBER(PointerArray_EraseValue)},
    {EXE_ROW(fn::units::leaveGarrison), "auto_scene", "CommandBuilding_RemoveGarrisonParatrooper", GAME_MEMBER(CommandBuilding_RemoveGarrisonParatrooper)},
};
extern "C" const x32::Fn k3a_006F29D0 = GAME_MEMBER(CommandBuilding_HandleMessageD5); extern "C" void k3_006F29D0(x32::Cpu& c) { k3a_006F29D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F2E60 = GAME_MEMBER(CommandBuilding_FindPadForUnit); extern "C" void k3_006F2E60(x32::Cpu& c) { k3a_006F2E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F32B0 = GAME_MEMBER(PointerArray_EraseValue); extern "C" void k3_006F32B0(x32::Cpu& c) { k3a_006F32B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
