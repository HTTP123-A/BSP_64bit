// xocean85eb20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean85eb20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xocean85eb20e {
namespace {
// 85EB20
s32 MWaterMine_IsKindOf(MWaterMine* self, s32 arg1) {
    if (arg1 != 52 && arg1 != 42 && arg1 != 2 && arg1 != 1 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 85EBC0
s32 WaterMine_Activate(WaterMine* self) {
    exe::BombProjectile_Activate(self);
    if (self->field_354 == 0) call(u32(self->field_310->field_20), &self->field_310, {0.25f});
    if (g_E188A8->field_1FE4 != 2) {
        const float x_D8 = self->field_314->field_D8;
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, 1.0f - x_D8, x_D8 + 1.0f);
        self->field_318 *= uniformFloatRange;
        self->field_31C *= uniformFloatRange;
        self->field_320 = uniformFloatRange * self->field_320;
    }
    const s32 value_34 = self->field_310->field_34;
    self->field_46C = 0;
    self->field_468.address = 0;
    return call<s32>(u32(value_34), &self->field_310, {game::exe::var::nowhere, game::exe::var::nowhere});
}

// 85ECD0
Object_6* WaterMine_StepMotion(WaterMine* self, float x1) {
    auto* child_314 = self->field_314.get();
    const float x = -9.81f / child_314->field_DC;
    const float x2 = self->field_318 * x;
    const float x3 = self->field_31C * x;
    const float x4 = x * self->field_320;
    if (self->field_C8 == 0) {
        auto* refreshWorld = exe::EntityPose_RefreshWorld(self, child_314);
        if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, refreshWorld);
    }
    auto* vector3f = &self->field_FC;
    const float sampleWaterHeight = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, vector3f->field_0, self->field_FC.field_8);
    auto* child_3142 = self->field_314.get();
    const float x5 = x3 - 0.25f * (self->field_A8 - child_3142->field_E4 - sampleWaterHeight * 0.25f);
    Object_8 local{};
    local.field_4 = x5;
    const float x6 = local.field_4 * x1;
    self->field_318 += x2 * x1;
    self->field_31C += x6;
    self->field_320 += x1 * x4;
    if (g_E188A8->field_1FE4 == 2) return child_3142;
    if (self->field_46C == 0) {
        auto* child_3143 = self->field_314.get();
        struct { SessionMessage part; u8 rest[23]; } sessionMessage_{};
        SessionMessage& sessionMessage = sessionMessage_.part;
        if (child_3143->field_E4 + 1.0f > self->field_A8) {
            const float x_31C = self->field_31C;
            const float x_318 = self->field_318;
            const float x_320 = self->field_320;
            if (0.0625f > x_31C * x_31C + x_318 * x_318 + x_320 * x_320) {
                child_3143 = exe::Session_RouteMessage(self, exe::SessionMessage_WATERMINE_ARM_Construct(&sessionMessage), 2, 0);
            }
        }
        if (self->field_46C == 0) return child_3143;
    }
    auto* child_30 = self->field_30.get();
    const float x_E8 = self->field_314->field_E8;
    auto* child_64 = child_30->field_64.get();
    const float x7 = x_E8 * x_E8;
    Object_6* kill{};
    while (child_64) {
        auto* entityPose_8 = child_64->entityPose_8.get();
        if (entityPose_8->worldValid == 0) child_30 = exe::EntityPose_RefreshWorld(entityPose_8, child_30);
        if (self->field_C8 == 0) child_30 = exe::EntityPose_RefreshWorld(self, child_30);
        const float x8 = vector3f->field_4 - entityPose_8->field_100;
        const float x9 = vector3f->field_0 - entityPose_8->field_FC;
        const float x10 = vector3f->field_8 - entityPose_8->field_104;
        if (!(x8 * x8 + x9 * x9 + x10 * x10 > 2.25e+04f)) {
            if (entityPose_8->clearedOnRefresh == 0) {
                child_30 = exe::EntityPose_RefreshWorld(entityPose_8, child_30);
                entityPose_8->clearedOnRefresh = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_8->field_110, &entityPose_8->world);
            }
            if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, child_30);
            exe::Vector3f_TransformAffinePoint(vector3f, &local, &entityPose_8->field_110);
            auto* child_538 = entityPose_8->field_538.get();
            child_30 = pointer<Object_6>(local.field_0 & 0x7FFFFFFFu);
            const float x11 = std::fabs(local.field_4) - child_538->field_A8 * 0.5f;
            const float x12 = std::fabs(local.field_8) - 0.5f * child_538->field_A0;
            if (x_E8 > floatOf(addressOf(child_30)) - child_538->field_A4 * 0.5f && x_E8 > x11 && x_E8 > x12) {
                kill = exe::MissionEntity_Kill(self, 1);
                return kill;
            }
        }
        child_64 = child_64->field_4.get();
    }
    auto* child_302 = self->field_30.get();
    auto* child_22C = child_302->field_22C.get();
    while (child_22C) {
        auto* entityPose_82 = child_22C->entityPose_8.get();
        if (entityPose_82->worldValid == 0) child_302 = exe::EntityPose_RefreshWorld(entityPose_82, child_302);
        if (self->field_C8 == 0) child_302 = exe::EntityPose_RefreshWorld(self, child_302);
        const float x13 = vector3f->field_4 - entityPose_82->field_100;
        const float x14 = vector3f->field_0 - entityPose_82->field_FC;
        const float x15 = vector3f->field_8 - entityPose_82->field_104;
        if (x7 > x13 * x13 + x14 * x14 + x15 * x15) {
            kill = exe::MissionEntity_Kill(self, 1);
            return kill;
        }
        child_22C = child_22C->field_4.get();
    }
    return child_302;
}

// 85F120
s32 WaterMine_ReleaseSubObjects(WaterMine* self) {
    if (self->field_468) {
        self->field_464 = 0;
        auto* child_468 = self->field_468.get();
        if (child_468) {
            callVirtual(child_468, 1, {1});
            self->field_468.address = 0;
        }
    }
    return exe::MDestroyer_ReleaseSubObjects(self);
}

// 85F160
bool WaterMine_ApplyHitRecord(WaterMine* self, Object_16* object) {
    if (self->field_46C != 0) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || !callVirtual<bool>(child_4, 23, {52})) exe::MissionEntity_Kill(self, 1);
    }
    return false;
}

// 85F1A0
// to polish: 3 places without a name
Object_19* WaterMineShot_PlaceStepPose(CG* self, float x1) {
    exe::BombProjectile_PlaceStepPose(self, x1);
    Object_19* object = pointer<Object_19>(at<s32>(self, 132));
    if (!object) return object;
    auto* result = callVirtual<Object_19*>(object->field_160->field_C.get(), 14, {advance(self, -880)});
    return result;
}

// 85F1E0
void WaterMine_Arm(WaterMine* self) {
    self->field_46C = 1;
    auto* allocate2 = as<UnitPartInstance>(allocate(428u));
    Object_15* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::UnitPartInstance_Construct(allocate2, self, self->field_464);
    }
    self->field_468.address = addressOf(construct);
    auto* child_160 = construct->field_160.get();
    exe::Node_PropagateRootRegistration(child_160->node_C, child_160, g_E188A8->field_19EC);
}

// 85F270
s32 WaterMine_RegisterInWorldLists(WaterMine* self) {
    exe::GameEntity_RegisterInParentEntityList(self);
    exe::UnitList_PushBack(&self->field_30->field_30, self);
    exe::UnitList_PushBack(&self->field_30->field_210, self);
    return exe::UnitList_PushBack(&self->field_30->field_288, self);
}

// 85F2B0
Object_23* WaterMine_DetachFromWorldLists(WaterMine* self) {
    exe::BombFamily_DetachFromWorldLists(self);
    auto* child_30 = self->field_30.get();
    auto* child_28C = child_30->field_28C.get();
    auto* unitList = &child_30->field_288;
    while (child_28C) {
        if (child_28C->waterMine_8.get() == self) {
            auto* eraseNode = exe::UnitList_EraseNode(unitList, child_28C);
            return eraseNode;
        }
        child_28C = child_28C->field_4.get();
    }
    return child_28C;
}

// 85F2F0
bool WaterMine_HandleMessage(WaterMine* self, Object_24* object) {
    if (object->field_10 != 181) return exe::BombProjectile_HandleMessage(self, object);
    exe::WaterMine_Arm(self);
    return true;
}

// 85F6D0
// to polish: 8 places without a name
Object_6* WaterMineShot_EnterWater(s32 value, Object_6* object) {
    PointEffect pointEffect{};
    pointEffect.field_0.address = addressOf(object);
    Object_25 local{};
    local.field_C = value;
    local.field_C = bitsOf(1.0f);
    auto* result = callVirtual<Object_6*>(pointer<void>(value), 8, {local.field_C});
    if (at<u8>(pointer<CG>(value), 68) != 0) return result;
    exe::ProjectileShot_SetWaterMode(value, pointEffect.field_0);
    Object_6* object2 = pointer<Object_6>(at<s32>(pointer<CG>(value), 4));
    const u32 value2 = object2->field_E0 ? -1 : 0;
    if (!(value2 & 0xE17BF8u)) return object2;
    const s32 value3 = at<u8>(pointer<CG>(value), -584);
    EntityPose* entityPose = pointer<EntityPose>(value - 784);
    local.field_C = 0;
    local.field_8 = 0;
    if (value3 == 0) exe::EntityPose_RefreshWorld(entityPose, object2);
    Object_6* object3 = pointer<Object_6>(at<s32>(pointer<CG>(value), 4));
    const s32 value_19EC = g_E188A8->field_19EC;
    local.field_4.address = addressOf(&entityPose->world);
    local.field_0.address = 0;
    auto* child_E0 = object3->field_E0.get();
    if (child_E0) {
        local.field_0.address = addressOf(child_E0);
        hold(child_E0);
    }
    auto* fromMatrix = exe::PointEffect_CreateFromMatrix(&pointEffect, value_19EC, local.field_0, local.field_4, local.field_8, local.field_C);
    auto* fromMatrix2 = (*fromMatrix).get();
    auto* child_0 = pointEffect.field_0.get();
    Object_6* result2{};
    if (!child_0) {
        result2 = child_0;
    }
    else {
        result2 = call<Object_6*>(imported(kImport_InterlockedDecrement), 0, {advance(child_0, 4)});
        if (!result2) result2 = callVirtual<Object_6*>(child_0, 0);
    }
    if (fromMatrix2) fromMatrix2->field_9 = 1;
    return result2;
}

// 85F7A0
// to be polished: plain form, because: plain form asked for
void enter_85F7A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word44 = memory<u32>(entry - 0x44);
    u32 &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54);
    u32 &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    word48 = ebx;
    ebx = ecx;
    eax = memory<u32>(ebx + 0x70);
    { const u32 left = eax, right = 1, result = u32(left - right); zero = result == 0; }
    word4C = esi;
    word50 = edi;
    if (!zero) goto at85F8C4;
    eax = memory<u32>(ebx + 0x314);
    fpu.push(memory<float>(eax + 0xB8));
    part<float>(word54, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(eax + 0xB4));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::random::between, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x3A);  // Random_UniformFloatRange
    { const u8 left = memory<u8>(ebx + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word44, 0) = float(fpu.pop());
    esi = memory<u32>(ebx + 0x3D8);
    if (!zero) goto at85F7F4;
    ecx = ebx;
    enter(c, entry - 0x50, game::exe::fn::entity::refreshWorld, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x54);  // EntityPose_RefreshWorld
at85F7F4:
    edx = memory<u32>(ebx + 0x314);
    word54 = ebx;
    word58 = esi;
    word5C = 0;
    eax = entry - 0x44;
    word60 = eax;
    edx += 0x70u;
    ecx = ebx + 0xFC;
    enter(c, entry - 0x60, game::exe::fn::shot::burstDamage, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x71);  // Explosion_ApplyRadialDamage
    if (memory<u8>(ebx + 0xC8) != 0) goto at85F821;
    ecx = ebx;
    enter(c, entry - 0x50, game::exe::fn::entity::refreshWorld, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x81);  // EntityPose_RefreshWorld
at85F821:
    esi = ebx + 0xCC;
    ecx = 0x10u;
    edi = entry - 0x40;
    for (; ecx; --ecx) { memory<u32>(edi) = memory<u32>(esi); edi += 4; esi += 4; }
    fpu.push(part<float>(word8, 0));
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x19F0);
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    part<float>(word58, 0) = float(fpu.pop());
    enter(c, entry - 0x58, game::exe::fn::sea::waveHeight, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0xB5);  // GameWorld_SampleWaterHeight
    eax = memory<u32>(game::exe::var::theGame);
    part<float>(wordC, 0) = float(fpu.pop());
    esi = memory<u32>(eax + 0x19EC);
    eax = memory<u32>(ebx + 0x314);
    word54 = 0;
    word58 = 0;
    edx = entry - 0x40;
    word5C = edx;
    word60 = ecx;
    word44 = (entry - 0x60);
    ecx = (entry - 0x60);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax + 0x24);
    if (eax == 0) goto at85F893;
    memory<u32>(ecx) = eax;
    eax += 4;
    word64 = eax;
    enter(c, entry - 0x64, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0xF3);
at85F893:
    edx = esi;
    ecx = entry - 0x44;
    enter(c, entry - 0x60, game::exe::fn::effect::startAtMatrix, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0xFE);  // PointEffect_CreateFromMatrix
    esi = memory<u32>(eax);
    eax = word44;
    if (eax == 0) goto at85F8C0;
    edi = eax;
    eax += 4;
    word54 = eax;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x114);
    if (eax != 0) goto at85F8C0;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x50, eax, game::exe::fn::ocean::BSP_WaterMine_OnWrecked + 0x120);
at85F8C0:
    memory<u8>(esi + 9) = u8(1);
at85F8C4:
    ecx = ebx;
    edi = word50;
    esi = word4C;
    ebx = word48;
    { leaveTo(c, entry, game::exe::fn::planes::onKilledInScript); return; }  // UnitInstance_OnKilledLua
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::MWaterMine_IsKindOf), "auto_ocean", "MWaterMine_IsKindOf", GAME_MEMBER(MWaterMine_IsKindOf)},
    {EXE_ROW(fn::ocean::WaterMine_Activate), "auto_ocean", "WaterMine_Activate", GAME_MEMBER(WaterMine_Activate)},
    {EXE_ROW(fn::ocean::WaterMine_StepMotion), "auto_ocean", "WaterMine_StepMotion", GAME_MEMBER(WaterMine_StepMotion)},
    {EXE_ROW(fn::ocean::WaterMine_ReleaseSubObjects), "auto_ocean", "WaterMine_ReleaseSubObjects", GAME_MEMBER(WaterMine_ReleaseSubObjects)},
    {EXE_ROW(fn::ocean::WaterMine_ApplyHitRecord), "auto_ocean", "WaterMine_ApplyHitRecord", GAME_MEMBER(WaterMine_ApplyHitRecord)},
    {EXE_ROW(fn::ocean::WaterMineShot_PlaceStepPose), "auto_ocean", "WaterMineShot_PlaceStepPose", GAME_MEMBER(WaterMineShot_PlaceStepPose)},
    {EXE_ROW(fn::ocean::BSP_WaterMine_Arm), "auto_ocean", "WaterMine_Arm", GAME_MEMBER(WaterMine_Arm)},
    {EXE_ROW(fn::ocean::WaterMine_RegisterInWorldLists), "auto_ocean", "WaterMine_RegisterInWorldLists", GAME_MEMBER(WaterMine_RegisterInWorldLists)},
    {EXE_ROW(fn::ocean::WaterMine_DetachFromWorldLists), "auto_ocean", "WaterMine_DetachFromWorldLists", GAME_MEMBER(WaterMine_DetachFromWorldLists)},
    {EXE_ROW(fn::ocean::WaterMine_HandleMessage), "auto_ocean", "WaterMine_HandleMessage", GAME_MEMBER(WaterMine_HandleMessage)},
    {EXE_ROW(fn::ocean::WaterMineShot_EnterWater), "auto_ocean", "WaterMineShot_EnterWater", GAME_MEMBER(WaterMineShot_EnterWater)},
    {s32(game::exe::fn::ocean::BSP_WaterMine_OnWrecked), "auto_ocean", "WaterMine_OnWrecked", enter_85F7A0},
};
extern "C" const x32::Fn k3a_0085F1E0 = GAME_MEMBER(WaterMine_Arm); extern "C" void k3_0085F1E0(x32::Cpu& c) { k3a_0085F1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
