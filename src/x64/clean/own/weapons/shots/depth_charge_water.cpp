// by hand: fix_scene, 15.12.2026; the judge: proven
#include "depth_charge_water_calls.h"

namespace game::weapon_depth_charge_water {
namespace {
// 6FD660
Vec3 placeOf(const Entity* entity) { return {entity->world.m[3][0], entity->world.m[3][1], entity->world.m[3][2]}; }

// a depth charge dives in with a splash, or goes off when it comes too fast
void DepthChargeShot_WaterEntry(DepthChargeShot* self, s32 arg1) {
    callVirtual(self, 8, {1.0f});
    if (self->isInWater != 0) return;
    Entity* entity = reinterpret_cast<Entity*>(self) - 1;
    const DepthChargeClass* projectileClass = self->projectileClass.get();
    const float speed = exe::Vector3_LengthFloatThreshold(&self->velocity);
    const bool dives = !(speed > projectileClass->highestSpeed) && !(-projectileClass->highestFall > self->velocity.y);
    if (dives) {
        exe::ProjectileShot_SetWaterMode(self, arg1);
        if (!projectileClass->splashEffect) return;
        if (entity->worldIsFresh == 0) exe::EntityPose_RefreshWorld(entity);
        Ref<EffectKind> kind{};                                           // the callee frees it
        exe::RefPtr_Copy(&kind, &projectileClass->splashEffect);
        Ref<PointEffect> slot{};
        PointEffect* splash = exe::PointEffect_CreateFromMatrix(&slot, g_E188A8->effects, kind, &entity->world)->get();
        exe::RefPtrSlot_Release(&slot);
        if (splash) splash->field_9 = 1;
        return;
    }
    if (projectileClass->hitEffect) {
        if (entity->worldIsFresh == 0) exe::EntityPose_RefreshWorld(entity);
        Vec3 room{};
        const Vec3* surface = exe::GameWorld_BisectWaterCrossing(g_E188A8->gameWorld, &room, self->positionBefore, placeOf(entity));
        entity->worldIsFresh = 1;
        entity->hasInverse = 0;
        entity->world.m[3][0] = surface->x;
        entity->world.m[3][1] = surface->y;
        entity->world.m[3][2] = surface->z;
        const Ref<EffectKind> kind = self->projectileClass->hitEffect;
        hold(kind.get());
        Ref<PointEffect> slot{};
        PointEffect* blast = exe::PointEffect_CreateFromMatrix(&slot, g_E188A8->effects, kind, &entity->world)->get();
        letGo(slot.get());
        blast->field_9 = 1;
    }
    if (g_E188A8->role != 2) exe::MissionEntity_Kill(entity, 1);
    else exe::ProjectileShot_SetWaterMode(self, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::DepthChargeShot_WaterEntry), "weapon_depth_charge_water", "DepthChargeShot_WaterEntry", GAME_MEMBER(DepthChargeShot_WaterEntry)},
};
const bool installed = install(rows);
}  // namespace
}
