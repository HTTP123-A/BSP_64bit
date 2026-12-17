// by hand: fix_scene, 15.12.2026; the judge: proven
#include "water_mine_class_create_projectile_calls.h"

namespace game::ocean_water_mine_class_create_projectile {
namespace {
// 85F310
constexpr s32 kInitialise = 38;                                           // virtual function

ProjectileShot* WaterMineClass_CreateProjectile(WaterMineClass* self, s32 arg1, s32 arg2, const Vec3* position, const Vec3* direction, u32, u32, u32) {
    WaterMine* mine = exe::operator_new(sizeof(WaterMine));
    std::memset(mine, 0, sizeof(WaterMine));
    if (mine) mine = exe::WaterMine_Construct(mine, arg1);
    mine->field_54 = arg2;
    ProjectileShot* shot = &mine->shot;
    shot->projectileClass.address = addressOf(self);
    Matrix identity{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}};
    callVirtual(mine, kInitialise, {0, g_E188A8->world, &identity});
    const float speed = shot->projectileClass->speed;
    shot->velocity = {direction->x * speed, direction->y * speed, direction->z * speed};
    mine->local.m[2][0] = direction->x;
    mine->local.m[2][1] = direction->y;
    mine->local.m[2][2] = direction->z;
    exe::Matrix_OrthonormalizeBasisRows(&mine->local);
    mine->local.m[3][0] = position->x;
    mine->local.m[3][1] = position->y;
    mine->local.m[3][2] = position->z;
    shot->position = *position;
    shot->positionBefore = *position;
    mine->worldIsFresh = 0;
    mine->hasInverse = 0;
    for (auto* child = mine->firstChild.get(); child; child = child->nextSibling.get()) exe::SceneNode_InvalidateSubtreePose(child);
    return shot;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::WaterMineClass_CreateProjectile), "ocean_water_mine_class_create_projectile", "WaterMineClass_CreateProjectile", GAME_MEMBER(WaterMineClass_CreateProjectile)},
};
const bool installed = install(rows);
}  // namespace
}
