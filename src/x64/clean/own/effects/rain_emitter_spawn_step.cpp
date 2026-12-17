// by hand: fix_scene, 15.12.2026; the judge: proven
#include "rain_emitter_spawn_step_calls.h"

namespace game::effects_rain_emitter_spawn_step {
namespace {
// 801400
constexpr double kLeastRain = 25.0;                                        // percent
constexpr double kSurfaceHeight = 200.0;                                   // seen from higher up there are no drops on the water

// an effect that goes along with the camera
void makeEffect(Ref<PointEffect>& to, const Ref<EffectKind>& kind, float y, float z) {
    const Matrix matrix{{{1.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f, 0.0f}, {0.0f, y, z, 1.0f}}};
    const Transform* camera = g_E188A8->camera.get();
    hold(kind.get());                                                     // the callee frees it
    Ref<PointEffect> slot{};
    exe::RetainedReference_Assign(&to, exe::PointEffect_CreateWithParentMatrix(&slot, camera, kind, &matrix));
    letGo(slot.get());
}

void RainEmitter_SpawnStep(RainEmitter* self, float seconds, const Vec3* eye, s32) {
    const float percent = float(g_F87470 * 100.0);
    Ref<PointEffect> drop{};
    const float chance = exe::Random_UniformFloatRange(1, 0.0f, percent * seconds);
    if (chance > seconds * 0.3 * percent) {
        Transform* camera = g_E188A8->camera.get();
        if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
        if (camera->height > 0.0f) {
            makeEffect(drop, self->dropKind, 0.0f, 0.0f);
            drop->field_9 = 1;
        }
    }
    if (!self->rain && percent > kLeastRain) {
        makeEffect(self->rain, self->rainKind, 40.0f, 150.0f);
        PointEffect* rain = self->rain.get();
        rain->field_5C = {float(self->wind.x * 100.0), float(self->wind.y * 100.0), float(self->wind.z * 100.0)};
        rain->field_28 = 0;
    }
    const float height = eye->y;
    if (height < kSurfaceHeight && !self->surface && percent > kLeastRain) makeEffect(self->surface, self->surfaceKind, -height, 150.0f);
    if ((eye->y > kSurfaceHeight || percent < kLeastRain) && self->surface) {
        PointEffect* surface = self->surface.get();
        exe::PointEffect_StopChildren(surface);
        surface->field_9 = 1;
        letGo(self->surface.get());
        self->surface.address = 0;
    }
    letGo(drop.get());
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::RainEmitter_SpawnStep), "effects_rain_emitter_spawn_step", "RainEmitter_SpawnStep", GAME_MEMBER(RainEmitter_SpawnStep)},
};
const bool installed = install(rows);
}  // namespace
}
