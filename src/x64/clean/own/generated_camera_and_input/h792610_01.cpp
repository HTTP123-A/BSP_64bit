// by hand: fix_scene, 15.12.2026; the judge: weak
#include "h792610_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h792610 {
namespace {
// 792610
constexpr float kFirstTarget = 10000.0f;                                   // from here on a key names a target instead of an angle

float GameCameraModifier_ResolveRhoKey(GameCameraModifier* self, s32 key) {
    const float rho = self->keys[key].rho;
    if (!(rho >= kFirstTarget)) return rho;
    const u32 number = u32(s32(rho - 9999.9f));
    if (number >= u32(self->targets.size())) return 0.0f;
    Entity* target = exe::TargetVector_At(&self->targets, number)->entity.get();
    if (!target) return 0.0f;
    Entity* camera = self->camera->entity.get();
    if (target->worldIsFresh == 0) exe::EntityPose_RefreshWorld(target);
    Vec3 place{};
    exe::Vector3f_TransformAffinePoint(&target->world.m[3], &place, exe::EntityPose_GetDerivedAffineInverse(camera));
    return float(std::atan2(double(place.x), double(place.z)));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_GameCameraModifier_ResolveRhoKey), "auto_camera_and_input", "GameCameraModifier_ResolveRhoKey", GAME_MEMBER(GameCameraModifier_ResolveRhoKey)},
};
extern "C" const x32::Fn k3a_00792610 = GAME_MEMBER(GameCameraModifier_ResolveRhoKey); extern "C" void k3_00792610(x32::Cpu& c) { k3a_00792610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
