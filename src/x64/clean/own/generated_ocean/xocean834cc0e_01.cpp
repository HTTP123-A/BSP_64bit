// xocean834cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xocean834cc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xocean834cc0e {
namespace {
// 834CC0
void UnitInstance_UpdateSternWave(UnitInstance* self, float x1) {
    auto* pointEffect_9EC = self->pointEffect_9EC.get();
    auto* child_538 = self->field_538.get();
    Vec3* p = pointer<Vec3>(pointEffect_9EC ? -1 : 0);
    if (!(addressOf(p) & 0xE186ECu) || !pointEffect_9EC) return;
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, p);
    void* p2 = &self->field_CC;
    Vector3f vector3f{};
    auto* transformProjectPoint = exe::Vector3f_TransformProjectPoint(&vector3f, advance(child_538, 1592), p2, 0);
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, transformProjectPoint);
    Vector3f vector3f2{};
    exe::Vector3f_TransformProjectPoint(&vector3f2, advance(child_538, 1604), p2, 0);
    GameWorld* gameWorld = pointer<GameWorld>(at<s32>(pointer<u8>(g_E188A8), 6640));
    Object_2 local{};
    local.field_0 = double(vector3f2.field_4) - vector3f.field_4;
    const double sampleWaterHeight = exe::GameWorld_SampleWaterHeight(gameWorld, vector3f.field_0, vector3f.field_8);
    const double value_4 = vector3f.field_4;
    const double value_0 = local.field_0;
    part<float>(local.field_0, 0) = float((sampleWaterHeight - value_4) / value_0);
    const double value_02 = vector3f.field_0;
    vector3f.field_C = float(vector3f2.field_0 - value_02);
    vector3f.field_10 = float(value_0);
    const double value_8 = vector3f.field_8;
    vector3f.field_14 = float(vector3f2.field_8 - value_8);
    const double value = part<float>(local.field_0, 0);
    vector3f.field_0 = float(vector3f.field_C * value);
    vector3f.field_4 = float(vector3f.field_10 * value);
    vector3f.field_8 = float(value * vector3f.field_14);
    Vec3 place{};
    place.x = float(value_02 + vector3f.field_0);
    place.y = float(vector3f.field_4 + value_4);
    place.z = float(value_8 + vector3f.field_8);
    const double value_42 = vector3f2.field_4;
    const double y = place.y;
    if ((!(y > value_42) || !(value_4 > y)) && (!(value_42 > y) || !(y > value_4))) {
        const double value2 = float(double(self->field_9FC) + x1);
        self->field_9FC = float(value2);
        if (value2 > 0.800000011920929) {
            exe::PointEffect_StopChildren(pointEffect_9EC);
            return;
        }
    }
    else {
        self->field_9FC = float(0.0);
    }
    exe::EffectHandle_RequestStop(pointEffect_9EC);
    pointEffect_9EC->field_54 = callVirtualFloat(self, 14 /* GetBodyAxisSpeed */);
    pointEffect_9EC->field_50 = float(1.0 / child_538->field_500);
    exe::PointEffect_SetWorldPoint(pointEffect_9EC, &place);
}

// 84B4B0
// to polish: 15 places without a name
Projectile* Projectile_TraceWaterSurfaceExit(Projectile* self, Object_8* list) {
    if (list == advance(list, list->field_C0 * 24)) {
        self->field_C = 0;
        return self;
    }
    auto* object = &list->field_14;
    s32 value{};
    s32 value2{};
    s32 value_0{};
    s32 value3{};
    s32 value4{};
    float x{};
    for (;;) {
        value2 = at<s32>(object, -8);
        x = at<float>(object, -4);
        value = at<s32>(object, -20);
        value4 = at<s32>(object, -16);
        value3 = at<s32>(object, -12);
        value_0 = object->field_0;
        if (x > exe::GameWorld_SampleWaterHeight(at<s32>(pointer<u8>(g_E188A8), 6640), value2, x)) break;
        object = advance(object, 24);
        if (addressOf(advance(object, -20)) == addressOf(advance(list, list->field_C0 * 24))) {
            self->field_C = 0;
            return self;
        }
    }
    float local[3]{};
    auto* bisectWaterCrossing = exe::GameWorld_BisectWaterCrossing(at<s32>(pointer<u8>(g_E188A8), 6640), local, value2, x, value_0, value, value4, value3);
    self->field_0 = bisectWaterCrossing->x;
    self->field_4 = bisectWaterCrossing->y;
    self->field_C = 1;
    self->field_8 = bisectWaterCrossing->z;
    return self;
}

// 855F00
// to polish: 2 places without a name
s32 TorpedoProjectileShot_IsInWater(TorpedoProjectile* self, Vec3* to) {
    auto* entityPose = as<EntityPose>(advance(self, -784));
    if (at<u8>(self, -584) == 0) exe::EntityPose_RefreshWorld(entityPose, to);
    const float x_16C = self->field_16C;
    if (!(x_16C + x_16C > entityPose->field_100)) return self->field_44 != 0;
    return 2;
}

// 8568E0
// to polish: 12 places without a name
void TorpedoProjectileShot_EnterWater(TorpedoProjectile* self, s32 arg1) {
    PointEffect pointEffect2{};
    pointEffect2.field_0 = floatOf(arg1);
    if (self->field_44 == 0) {
        callVirtual(self, 8, {1.0f});
        PointEffect pointEffect{};
        pointEffect.field_0 = exe::Vector3_LengthFloatThreshold(&self->field_8);
        auto* child_4 = self->field_4.get();
        Object_14 local2{};
        Ref<Object_14> local3{};
        float local4[3]{};
        if (!(pointEffect.field_0 > child_4->field_DC) && !(-child_4->field_EC > self->field_C)) {
            const s32 value_0 = bitsOf(pointEffect2.field_0);
            exe::ProjectileShot_SetWaterMode(self, value_0);
            if (u8(value_0) != 0 && self->field_4->field_D8 != 0) {
                auto* worldPositionRefreshed = exe::EntityPose_GetWorldPositionRefreshed(advance(self, -784));
                const s32 value_60 = bitsOf(self->field_60);
                const s32 value_64 = bitsOf(self->field_64);
                const s32 value_68 = self->field_68;
                GameWorld* gameWorld = pointer<GameWorld>(at<s32>(pointer<u8>(g_E188A8), 6640));
                exe::GameWorld_BisectWaterCrossing(gameWorld, local4, value_60, value_64, value_68, worldPositionRefreshed->x, worldPositionRefreshed->y, worldPositionRefreshed->z);
                const s32 global_E188A8 = g_E188A8;
                const s32 value_19EC = pointer<Object_16>(global_E188A8)->field_19EC;
                local2.field_C = 0;
                local2.field_8 = 0;
                local2.field_4 = floatOf(addressOf(local4));
                auto* child_42 = self->field_4.get();
                local2.table = global_E188A8;
                pointEffect2.field_0 = floatOf(addressOf(&local2));
                exe::function_440490(&local2, &child_42->field_D8);
                auto* fromPosition = exe::PointEffect_CreateFromPosition(&pointEffect2, value_19EC, local2.table, local2.field_4, local2.field_8, local2.field_C);
                auto* fromPosition2 = (*fromPosition).get();
                exe::RefPtrSlot_Release(&pointEffect2);
                if (fromPosition2) fromPosition2->field_9 = 1;
            }
        }
        else {
            if (child_4->field_24 != 0) {
                auto* entityPose = as<EntityPose>(advance(self, -784));
                if (at<u8>(self, -584) == 0) exe::EntityPose_RefreshWorld(entityPose, 0);
                const s32 value_FC = bitsOf(entityPose->field_FC);
                const s32 value_100 = bitsOf(entityPose->field_100);
                Object_14 local{};
                pointEffect.field_0 = floatOf(addressOf(&local));
                const s32 value_104 = bitsOf(entityPose->field_104);
                local.table = bitsOf(self->field_60);
                local.field_4 = self->field_64;
                const s32 value_4 = bitsOf(local.field_4);
                auto* bisectWaterCrossing = exe::GameWorld_BisectWaterCrossing(at<s32>(pointer<u8>(g_E188A8), 6640), local4, local.table, value_4, self->field_68, value_FC, value_100, value_104);
                entityPose->worldValid = 1;
                entityPose->clearedOnRefresh = 0;
                entityPose->field_FC = bisectWaterCrossing->x;
                local2.field_C = 0;
                const float y = bisectWaterCrossing->y;
                local2.field_8 = 0;
                entityPose->field_100 = y;
                entityPose->field_104 = bisectWaterCrossing->z;
                if (entityPose->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose, bisectWaterCrossing);
                auto* child_43 = self->field_4.get();
                local2.field_4 = floatOf(addressOf(&entityPose->field_FC));
                const s32 value = at<s32>(pointer<u8>(g_E188A8), 6636);
                local2.table = 0u;
                const s32 value_24 = child_43->field_24;
                local3.address = addressOf(&local2);
                if (value_24 != 0) {
                    local2.table = value_24;
                    hold(pointer<void>(value_24));
                }
                auto* fromPosition3 = exe::PointEffect_CreateFromPosition(&pointEffect, value, local2.table, local2.field_4, local2.field_8, local2.field_C);
                auto* fromPosition32 = (*fromPosition3).get();
                const s32 value_02 = bitsOf(pointEffect.field_0);
                if (value_02 != 0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {value_02 + 4}) == 0) {
                    callVirtual(pointer<void>(value_02), 0);
                }
                fromPosition32->field_9 = 1;
            }
            if (at<s32>(pointer<u8>(g_E188A8), 8164) == 2) {
                exe::ProjectileShot_SetWaterMode(self, pointEffect2.field_0);
            }
            else {
                exe::MissionEntity_Kill(advance(self, -784), 1);
            }
        }
        if (self->field_15C == 1e+04f) {
            auto* entityPose2 = as<EntityPose>(advance(self, -784));
            if (at<u8>(self, -584) == 0) exe::EntityPose_RefreshWorld(entityPose2, 0);
            exe::Direction_ToPitchYaw(&entityPose2->field_EC, &local3, &pointEffect2);
            self->field_15C = pointEffect2.field_0;
        }
    }
}

// 85E9C0
WaterMine* WaterMine_Construct(WaterMine* self, s32 arg1) {
    exe::BombProjectile_Construct(self, arg1);
    self->field_0 = game::exe::var::rdata::rdata_D0D130;
    self->field_10 = kTable_CG;
    self->field_24 = kTable_CG_;
    self->field_170 = kTable_CG__;
    self->field_1E4 = kTable_CG___;
    self->field_310 = kTable_CG____;
    self->field_3E4 = kTable_CG_____;
    self->field_C4 = 52;
    return self;
}

// 85EA20
u8 unit_byte_46c(BSP* self) {
    return self->field_46C;
}

// 85EA30
s32 WaterMine_GetTypeName() {
    return kText_WaterMine;
}

// 85EA50
s32 WaterMine_GetModelPointer(WaterMine* self) {
    if (self->field_46C == 0) return 0;
    return self->field_468;
}

// 85EAE0
BombProjectile* function_85EAE0(CG* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -16));
    bombProjectile->field_0 = game::exe::var::rdata::rdata_D0D130;
    bombProjectile->field_10 = kTable_CG;
    bombProjectile->field_24 = kTable_CG_;
    bombProjectile->field_170 = kTable_CG__;
    bombProjectile->field_1E4 = kTable_CG___;
    bombProjectile->field_310 = kTable_CG____;
    bombProjectile->field_3E4 = kTable_CG_____;
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 85EAF0
BombProjectile* CG_scalar_delete_adjustor_85EAF0(CG* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -996));
    bombProjectile->field_0 = game::exe::var::rdata::rdata_D0D130;
    bombProjectile->field_10 = kTable_CG;
    bombProjectile->field_24 = kTable_CG_;
    bombProjectile->field_170 = kTable_CG__;
    bombProjectile->field_1E4 = kTable_CG___;
    bombProjectile->field_310 = kTable_CG____;
    bombProjectile->field_3E4 = kTable_CG_____;
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 85EB00
BombProjectile* function_85EB00(CG* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -36));
    bombProjectile->field_0 = game::exe::var::rdata::rdata_D0D130;
    bombProjectile->field_10 = kTable_CG;
    bombProjectile->field_24 = kTable_CG_;
    bombProjectile->field_170 = kTable_CG__;
    bombProjectile->field_1E4 = kTable_CG___;
    bombProjectile->field_310 = kTable_CG____;
    bombProjectile->field_3E4 = kTable_CG_____;
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// 85EB10
BombProjectile* CG_scalar_delete_adjustor_85EB10(CG* self, u32 arg1) {
    auto* bombProjectile = as<BombProjectile>(advance(self, -784));
    bombProjectile->field_0 = game::exe::var::rdata::rdata_D0D130;
    bombProjectile->field_10 = kTable_CG;
    bombProjectile->field_24 = kTable_CG_;
    bombProjectile->field_170 = kTable_CG__;
    bombProjectile->field_1E4 = kTable_CG___;
    bombProjectile->field_310 = kTable_CG____;
    bombProjectile->field_3E4 = kTable_CG_____;
    exe::BombProjectile_Destruct(bombProjectile);
    if (arg1 & 1) exe::free(bombProjectile);
    return bombProjectile;
}

// ---- functions whose arguments come in registers
void enter_855F00(Cpu& c) { enterPrivate(c, 0, [&] { return TorpedoProjectileShot_IsInWater(incoming<TorpedoProjectile*>(c.ecx), incoming<Vec3*>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::UnitInstance_UpdateSternWave), "auto_ocean", "UnitInstance_UpdateSternWave", GAME_MEMBER(UnitInstance_UpdateSternWave)},
    {EXE_ROW(fn::hit::meetSeaFloor), "auto_ocean", "Projectile_TraceWaterSurfaceExit", GAME_REGISTERS(Projectile_TraceWaterSurfaceExit)},
    {s32(game::exe::fn::weapons::BSP_TorpedoProjectileShot_IsInWater), "auto_ocean", "TorpedoProjectileShot_IsInWater", enter_855F00},
    {EXE_ROW(fn::ocean::TorpedoProjectileShot_EnterWater), "auto_ocean", "TorpedoProjectileShot_EnterWater", GAME_MEMBER(TorpedoProjectileShot_EnterWater)},
    {EXE_ROW(fn::ocean::BSP_WaterMine_Construct), "auto_ocean", "WaterMine_Construct", GAME_MEMBER(WaterMine_Construct)},
    {EXE_ROW(fn::ocean::unit_byte_46c), "auto_ocean", "unit_byte_46c", GAME_MEMBER(unit_byte_46c)},
    {EXE_ROW(fn::ocean::WaterMine_GetTypeName), "auto_ocean", "WaterMine_GetTypeName", GAME_STDCALL(WaterMine_GetTypeName)},
    {EXE_ROW(fn::ocean::WaterMine_GetModelPointer), "auto_ocean", "WaterMine_GetModelPointer", GAME_MEMBER(WaterMine_GetModelPointer)},
    {EXE_ROW(fn::ocean::function_85EAE0), "auto_ocean", "function_85EAE0", GAME_MEMBER(function_85EAE0)},
    {EXE_ROW(fn::ocean::CG_scalar_delete_adjustor_85EAF0), "auto_ocean", "CG_scalar_delete_adjustor_85EAF0", GAME_MEMBER(CG_scalar_delete_adjustor_85EAF0)},
    {EXE_ROW(fn::ocean::function_85EB00), "auto_ocean", "function_85EB00", GAME_MEMBER(function_85EB00)},
    {EXE_ROW(fn::ocean::CG_scalar_delete_adjustor_85EB10), "auto_ocean", "CG_scalar_delete_adjustor_85EB10", GAME_MEMBER(CG_scalar_delete_adjustor_85EB10)},
};
extern "C" const x32::Fn k3a_0084B4B0 = GAME_REGISTERS(Projectile_TraceWaterSurfaceExit); extern "C" void k3_0084B4B0(x32::Cpu& c) { k3a_0084B4B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0085E9C0 = GAME_MEMBER(WaterMine_Construct); extern "C" void k3_0085E9C0(x32::Cpu& c) { k3a_0085E9C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
