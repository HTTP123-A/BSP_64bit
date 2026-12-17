// xocean6e2570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean6e2570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xocean6e2570e {
namespace {
// 6E2570
bool ProjectileShot_IsInWater(ProjectileTickableEntity* self) {
    return self->field_44 != 0;
}

// 6E6450
void ProjectileShot_SetWaterMode(ProjectileTickableEntity* self, u32) {
    if (self->field_44 == 0) {
        auto* pointEffect_28 = self->pointEffect_28.get();
        self->field_44 = 1;
        if (pointEffect_28) exe::PointEffect_StopChildren(pointEffect_28);
        auto* effectHandle_24 = self->effectHandle_24.get();
        if (effectHandle_24) exe::EffectHandle_RequestStop(effectHandle_24);
    }
}

// 6EA5E0
WaterMineClass* WaterMineClass_Construct(WaterMineClass* self) {
    exe::BulletClass_Construct(self);
    self->field_D4 = 0;
    self->v0RandomFactorD8 = kTable_WaterMineClass;
    self->field_E0.address = 0;
    self->hasWaterSplashEfxE0 = 19;
    return self;
}

// 6EA610
s32 function_6EA610() {
    return kText_MWaterMine;
}

// 6EA620
s32 WaterMineClass_IsKindOf(s32 arg1) {
    if (arg1 != 52 && arg1 != 42 && arg1 != 41) return 0;
    return 1;
}

// 6EA640
void WaterMineClass_Destruct(WaterMineClass* self) {
    auto* child_E0 = self->field_E0.get();
    if (child_E0) {
        letGo(child_E0);
        self->field_E0.address = 0;
    }
    exe::BombClass_DestructBody(self);
}

// 6FCD20
Object_8* DepthChargeProjectile_AdvanceInWater(DepthChargeProjectile* self, u32 arg1) {
    float local{};
    local = floatOf(arg1);
    const float x = -self->field_468;
    const float x2 = x * self->field_318;
    const float x3 = x * self->field_320;
    Vec3 place{};
    place.y = self->field_31C * x - 9.81f;
    const float local2 = local;
    local = x2 * local2;
    const float x4 = place.y * local2;
    self->field_318 += local;
    self->field_31C += x4;
    self->field_320 = local2 * x3 + self->field_320;
    auto* object_8 = g_E188A8.get();
    if (object_8->field_1FE4 == 2) return object_8;
    if (self->field_C8 == 0) object_8 = exe::EntityPose_RefreshWorld(self, object_8);
    if (!(-5.0f > self->field_FC.field_4)) return object_8;
    auto* child_7C = self->field_30->field_7C.get();
    bool leave = false;
    auto* vector3f = &self->field_FC;
    while (child_7C) {
        auto* entityPose_8 = child_7C->entityPose_8.get();
        if (entityPose_8->worldValid == 0) object_8 = exe::EntityPose_RefreshWorld(entityPose_8, object_8);
        if (self->field_C8 == 0) object_8 = exe::EntityPose_RefreshWorld(self, object_8);
        const float x5 = vector3f->field_0 - entityPose_8->field_FC;
        local = vector3f->field_4 - entityPose_8->field_100;
        const float local3 = local;
        const float x6 = vector3f->field_8 - entityPose_8->field_104;
        local = local3 * local3 + x5 * x5 + x6 * x6;
        if (!(local > 625.0f)) {
            if (entityPose_8->clearedOnRefresh == 0) {
                object_8 = exe::EntityPose_RefreshWorld(entityPose_8, object_8);
                entityPose_8->clearedOnRefresh = 1;
                exe::Matrix_BuildOrthogonalScaledAffineInverse(&entityPose_8->field_110, &entityPose_8->world);
            }
            if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, object_8);
            exe::Vector3f_TransformAffinePoint(vector3f, &place, &entityPose_8->field_110);
            auto* child_538 = entityPose_8->field_538.get();
            object_8 = pointer<Object_8>(bitsOf(place.z) & 0x7FFFFFFFu);
            const float x7 = std::fabs(place.y) - child_538->field_A8 * 0.5f;
            const float x8 = floatOf(addressOf(object_8)) - 0.5f * child_538->field_A0;
            if (1e+01f > std::fabs(place.x) - child_538->field_A4 * 0.5f && 1e+01f > x7 && 1e+01f > x8) {
                leave = true;
                break;
            }
        }
        child_7C = child_7C->field_4.get();
    }
    if (!leave) {
        if (self->field_C8 == 0) object_8 = exe::EntityPose_RefreshWorld(self, object_8);
        const float x_4 = self->field_FC.field_4;
        local = self->field_470;
        local = floatOf(bitsOf(local) & 0x7FFFFFFFu);
        if (!(-local > x_4)) return object_8;
    }
    auto* child_314 = self->field_314.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, child_314->field_B4, child_314->field_B8);
    const s32 value_C8 = self->field_C8;
    local = uniformFloatRange;
    const s32 value_3D8 = self->field_3D8;
    if (value_C8 == 0) exe::EntityPose_RefreshWorld(self, 0);
    auto* vector3f2 = &self->field_FC;
    auto* applyRadialDamage = exe::Explosion_ApplyRadialDamage(vector3f2, &self->field_314->field_70, &local, 0, value_3D8, self);
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, applyRadialDamage);
    const s32 value_370 = self->field_370;
    const s32 value_374 = self->field_374;
    const s32 value_378 = self->field_378;
    auto* gameWorld_19F0 = g_E188A8->gameWorld_19F0.get();
    auto* bisectWaterCrossing = exe::GameWorld_BisectWaterCrossing(gameWorld_19F0, &place, value_370, value_374, value_378, vector3f2->field_0, vector3f2->field_4, vector3f2->field_8);
    self->field_C8 = 1;
    self->field_10C = 0;
    vector3f2->field_0 = bisectWaterCrossing->x;
    vector3f2->field_4 = bisectWaterCrossing->y;
    vector3f2->field_8 = bisectWaterCrossing->z;
    auto* kill = exe::MissionEntity_Kill(self, 1);
    return kill;
}

// 78CF20
float GameWorld_SampleWaterHeight(GameWorld* self, float x1, float x2) {
    const float sampleHeight = exe::OceanWaveField_SampleHeight(self->oceanWaveField_A8, x1, x2);
    return exe::OceanWaveField_CoverageMask(self->oceanWaveField_A8, x1, x2) * sampleHeight;
}

// 78D1B0
Vec3* GameWorld_BisectWaterCrossing(GameWorld* self, Vec3* to, float x2, float x3, float x4, s32 arg5, s32 arg6, s32 arg7) {
    Object_19& local3 = argumentObject<Object_19>(5);
    const double value_0 = local3.field_0;
    Object_18 local{};
    local.field_0 = float(x2 + value_0);
    const double value_4 = local3.field_4;
    local.field_4 = float(x3 + value_4);
    const double value_8 = local3.field_8;
    local.field_8 = float(x4 + value_8);
    Object_19 local2{};
    local2.field_0 = float(local.field_0 * 0.5);
    local2.field_4 = float(local.field_4 * 0.5);
    local2.field_8 = float(0.5 * local.field_8);
    const double value = float(value_4 - x3);
    const double value2 = !(value > 0.0) ? float(-0.0 - value) : value;
    Vector3 vector3{};
    Object_19* object{};
    if (value2 > 0.01) {
        vector3.field_4 = float(value);
        vector3.field_0 = float(value_0 - x2);
        vector3.field_8 = float(value_8 - x4);
        double lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
        if (lengthFloatThreshold > 1.0) {
            s32 value3{};
            do {
                const double sampleHeight = exe::OceanWaveField_SampleHeight(self->oceanWaveField_A8, local2.field_0, local2.field_4);
                auto* oceanWaveField_A8 = self->oceanWaveField_A8.get();
                at<double>(&local, 0) = sampleHeight;
                const double coverageMask = exe::OceanWaveField_CoverageMask(oceanWaveField_A8, local2.field_0, local2.field_4);
                const double value_02 = local2.field_0;
                local.field_0 = float(coverageMask * at<double>(&local, 0));
                if (local2.field_4 > local.field_0) {
                    x3 = local2.field_4;
                    x4 = local2.field_8;
                    x2 = float(value_02);
                    value3 = 1;
                }
                else {
                    local3.field_0 = float(value_02);
                    local3.field_4 = local2.field_4;
                    local3.field_8 = local2.field_8;
                    value3 = 0;
                }
                local2.field_C = float(double(x2) + local3.field_0);
                local2.field_10 = float(double(x3) + local3.field_4);
                local2.field_14 = float(double(x4) + local3.field_8);
                vector3.field_0 = float(local2.field_C * 0.5);
                vector3.field_4 = float(local2.field_10 * 0.5);
                vector3.field_8 = float(local2.field_14 * 0.5);
                local2.field_0 = vector3.field_0;
                local2.field_4 = vector3.field_4;
                local2.field_8 = vector3.field_8;
                lengthFloatThreshold = float(0.5 * lengthFloatThreshold);
            } while (lengthFloatThreshold > 1.0);
            if (u8(value3) != 0) {
                object = &local3;
                to->x = object->field_0;
                to->y = object->field_4;
                to->z = object->field_8;
                return to;
            }
        }
    }
    object = &local2;
    to->x = object->field_0;
    to->y = object->field_4;
    to->z = object->field_8;
    return to;
}

// 7C3700
// to polish: block left with break
void Plane_UpdateBowWaveEffect(Plane* self, Object_8* setWorldPoint) {
    do {
        auto* pointEffect_AA4 = self->pointEffect_AA4.get();
        if (pointEffect_AA4) {
            Object_8* isFinished = pointer<Object_8>(exe::PointEffect_IsFinished(pointEffect_AA4));
            if (u8(addressOf(isFinished)) == 0) {
                if (self->poseIsFresh == u8(addressOf(isFinished))) isFinished = exe::EntityPose_RefreshWorld(self, isFinished);
                if (self->worldPosition.y > -5.0f) {
                    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, isFinished);
                    setWorldPoint = exe::PointEffect_SetWorldPoint(self->pointEffect_AA4, &self->worldPosition);
                    break;
                }
            }
            auto* pointEffect_AA42 = self->pointEffect_AA4.get();
            setWorldPoint = call<Object_8*>(imported(kImport_InterlockedDecrement), 0, {&pointEffect_AA42->field_4});
            if (!setWorldPoint) setWorldPoint = callVirtual<Object_8*>(pointEffect_AA42, 0);
            self->pointEffect_AA4.address = 0;
        }
    } while (false);
    if (self->poseIsFresh == 0) setWorldPoint = exe::EntityPose_RefreshWorld(self, setWorldPoint);
    Vec3 place{};
    Vec3 place2{};
    if (14.0f > self->worldPosition.y) {
        auto* child_4 = self->field_A3C.field_4.get();
        auto* object = &self->field_A3C;
        for (;;) {
            auto* child_8 = object->field_8.get();
            if (child_4 == child_8) break;
            if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, setWorldPoint);
            auto* matrix = &self->axisX;
            exe::Vector3f_TransformAffinePoint(advance(child_4, 4), &place, matrix);
            place2.y = place.y;
            place2.x = place.x;
            place2.z = place.z;
            const float sampleWaterHeight = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, place.x, place.z);
            const float x = place2.y - sampleWaterHeight;
            const bool yes = 0.1f > x && x > -4.0f;
            place2.y = sampleWaterHeight + 0.1f;
            setWorldPoint = pointer<Object_8>(child_4->pointEffect_0 ? -1 : 0);
            if (addressOf(setWorldPoint) & 0xE186ECu) {
                if (!yes) {
                    exe::PointEffect_StopChildren(child_4->pointEffect_0);
                }
                else {
                    exe::EffectHandle_RequestStop(child_4->pointEffect_0);
                }
                exe::PointEffect_SetWorldPoint(child_4->pointEffect_0, &place2);
                auto* pointEffect_0 = child_4->pointEffect_0.get();
                pointEffect_0->field_54 = exe::PlaneFlight_ForwardSpeed(&self->field_AB0);
            }
            child_4 = advance(child_4, 16);
        }
    }
    else {
        if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, setWorldPoint);
        if (2e+01f > self->worldPosition.y) {
            auto* child_42 = self->field_A3C.field_4.get();
            auto* object2 = &self->field_A3C;
            for (;;) {
                auto* child_82 = object2->field_8.get();
                if (child_42 == child_82) break;
                if (child_42->pointEffect_0) exe::PointEffect_StopChildren(child_42->pointEffect_0);
                child_42 = advance(child_42, 16);
            }
        }
    }
}

// 7CB7F0
// to polish: 9 places without a name, block left with break
void Plane_OnWaterContact(Plane* self) {
    const bool yes = self->field_538->field_198 == 0.0f;
    Object_8* isDownOrHumanHeld = pointer<Object_8>(exe::Plane_IsDownOrHumanHeld(self));
    struct { String part; u8 rest[36]; } string_{};
    String& string = string_.part;
    if (u8(addressOf(isDownOrHumanHeld)) != 0 || yes) {
        if (self->leadingParty < 8) {
            isDownOrHumanHeld = callVirtual<Object_8*>(self, 23, {20});
            if (u8(addressOf(isDownOrHumanHeld)) != 0 && 8.0f > callVirtualFloat(self, 129) && 0.1 > self->field_9F0) {
                isDownOrHumanHeld = pointer<Object_8>(exe::UnitInstance_IsAliveAndVisible(self));
                if (u8(addressOf(isDownOrHumanHeld)) != 0 && self->field_C34 != 0) {
                    isDownOrHumanHeld = exe::MissionScoring_PlaneAchievement(g_E188A8->missionScoring_21A0, self, 3);
                }
            }
        }
        do {
            if (yes) {
                if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, isDownOrHumanHeld);
                if (self->field_E0 > 0.8f) break;
            }
            if (g_E188A8->field_1FE4 != 2) {
                exe::NativeString_Assign(&string, kText_powerlost);
                callVirtual(self, 101, {&string, 0});
                string.destroy();
            }
        } while (false);
        const s32 value_900 = self->field_900;
        if (value_900 != 6) {
            if (g_E188A8->field_1FE4 == 2) {
                if (value_900 == 7 || value_900 == 4 || value_900 == 5) exe::Plane_SetFlightState(self, 6);
            }
            else {
                exe::SessionMessage_ConstructBase(advance(&string, 8), 195);
                at<u16>(&string, 32) = 0;
                at<u8>(&string, 34) = 0;
                at<s32>(&string, 12) = 1;
                at<u8>(&string, 36) = 0;
                at<s32>(&string, 8) = kText_v;
                at<u8>(&string, 40) = u8(value_900);
                at<u8>(&string, 41) = 6;
                exe::Session_RouteMessage(self, advance(&string, 8), 7, 0);
            }
        }
    }
}

// ---- functions whose arguments come in registers
void enter_7C3700(Cpu& c) { enterPrivate(c, 0, [&] { return Plane_UpdateBowWaveEffect(incoming<Plane*>(c.ecx), incoming<Object_8*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::ProjectileShot_IsInWater), "auto_ocean", "ProjectileShot_IsInWater", GAME_MEMBER(ProjectileShot_IsInWater)},
    {EXE_ROW(fn::ocean::BSP_ProjectileShot_SetWaterMode), "auto_ocean", "ProjectileShot_SetWaterMode", GAME_MEMBER(ProjectileShot_SetWaterMode)},
    {EXE_ROW(fn::shotClass::makeWaterMine), "auto_ocean", "WaterMineClass_Construct", GAME_MEMBER(WaterMineClass_Construct)},
    {EXE_ROW(fn::ocean::function_6EA610), "auto_ocean", "function_6EA610", GAME_STDCALL(function_6EA610)},
    {EXE_ROW(fn::ocean::WaterMineClass_IsKindOf), "auto_ocean", "WaterMineClass_IsKindOf", GAME_STDCALL(WaterMineClass_IsKindOf)},
    {EXE_ROW(fn::ocean::WaterMineClass_Destruct), "auto_ocean", "WaterMineClass_Destruct", GAME_MEMBER(WaterMineClass_Destruct)},
    {EXE_ROW(fn::ocean::DepthChargeProjectile_AdvanceInWater), "auto_ocean", "DepthChargeProjectile_AdvanceInWater", GAME_MEMBER(DepthChargeProjectile_AdvanceInWater)},
    {EXE_ROW(fn::sea::waveHeight), "auto_ocean", "GameWorld_SampleWaterHeight", GAME_MEMBER(GameWorld_SampleWaterHeight)},
    {EXE_ROW(fn::sea::meetWave), "auto_ocean", "GameWorld_BisectWaterCrossing", GAME_MEMBER(GameWorld_BisectWaterCrossing)},
    {s32(game::exe::fn::planes::stepBowWave), "auto_ocean", "Plane_UpdateBowWaveEffect", enter_7C3700},
    {EXE_ROW(fn::planes::touchWater), "auto_ocean", "Plane_OnWaterContact", GAME_MEMBER(Plane_OnWaterContact)},
};
extern "C" const x32::Fn k3a_007CB7F0 = GAME_MEMBER(Plane_OnWaterContact); extern "C" void k3_007CB7F0(x32::Cpu& c) { k3a_007CB7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006E6450 = GAME_MEMBER(ProjectileShot_SetWaterMode); extern "C" void k3_006E6450(x32::Cpu& c) { k3a_006E6450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0078D1B0 = GAME_MEMBER(GameWorld_BisectWaterCrossing); extern "C" void k3_0078D1B0(x32::Cpu& c) { k3a_0078D1B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
