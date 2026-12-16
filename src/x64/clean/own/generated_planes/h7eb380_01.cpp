// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h7eb380_calls.h"

namespace game::h7eb380 {
namespace {
void refreshWorld(Plane* plane) {
    if (plane->worldIsNew) return;
    if (plane->parent.get()) exe::EntityPose_RefreshWorld(plane->parent);
    Matrix product{};
    const Matrix* world = &plane->local;
    if (auto* parent = plane->parent.get()) world = exe::Matrix_Multiply4x4(&plane->local, &product, &parent->world);
    exe::Matrix_Copy4x4X87(&plane->world, world);
    plane->worldIsNew = 1;
    plane->inverseIsNew = 0;
}

float distance(const Vec3& a, const Vec3& b) {
    const Vec3 way{a.x - b.x, a.y - b.y, a.z - b.z};
    const float square = float(double(way.y) * way.y + double(way.x) * way.x + double(way.z) * way.z);
    return square > 1e-10 ? float(std::sqrt(double(square))) : 0.0f;
}

void setSound(const EffectHolder& holder, u32 name, float value) {
    if (auto* sound = holder.sound.get()) callVirtual(sound, 7 /* setParameter */, {name, value});
}

// the propeller follows the throttle like a spring; gives the load of the engine, 0 .. 1
float stepThrottle(PlaneFxComponent* self, float seconds) {
    self->throttle.target = self->plane->throttle;
    exe::Math_StepTowards(&self->throttle, self->throttle.target, self->throttle.speed * seconds);
    const float wanted = self->throttle.value;
    self->wanted = wanted;
    self->acceleration = float((double(wanted) - self->turning) * double(0.8f) * seconds + self->acceleration);
    if (-1.6f > self->acceleration) self->acceleration = -1.6f;
    else if (self->acceleration > 1.6f) self->acceleration = 1.6f;
    const float limit = float((double(wanted) - self->turning) * 3.0);
    if (wanted > self->turning ? self->acceleration > limit : limit > self->acceleration) self->acceleration = limit;
    self->turning = float(double(self->acceleration) * seconds + self->turning);
    const float load = float(self->acceleration * double(2.7f) + 0.5);
    return 0.0f > load ? 0.0f : load > 1.0f ? 1.0f : load;
}

bool engineRuns(PlaneFxComponent* self, float seconds) {
    const u8 on = callVirtual<u8>(&self->plane->engine, 14);
    if (on == self->engineOn) {
        self->switchTime = 0.0f;
    }
    else {
        self->switchTime = float(double(self->switchTime) + seconds);
        if (self->switchTime > self->switchDelay) self->engineOn = on;
    }
    if (!self->engineOn) return false;
    auto* plane = self->plane.get();
    return plane->engineForced || !callVirtual<bool>(plane, 23, {0x17}) || plane->engineKept;
}

// starts and stops the effects of the engine; gives the strength for the parts
float stepRunning(PlaneFxComponent* self, const GameTuning* tuning, bool alive, float seconds) {
    if (self->running) {
        const float fade = float(double(self->fade) + seconds);
        self->fade = 1.0f > fade ? fade : 1.0f;
        const float strength = exe::Math_InterpolateClamped(0.0f, tuning->idleStrength, 1.0f, tuning->fullStrength, self->turning);
        if (alive || self->turning != 0.0f) {
            self->idleTime = 0.0f;
            return strength;
        }
        self->idleTime = float(double(self->idleTime) + seconds);
        if (self->idleTime > 3.0f) {
            self->running = 0;
            self->idleTime = 0.0f;
            exe::PlaneFxComponent_StopAllEffects(self);
        }
        return strength;
    }
    const float fade = float(double(self->fade) - seconds);
    self->fade = fade > 0.0f ? fade : 0.0f;
    self->idleTime = float(double(self->idleTime) + seconds);
    if (alive || (self->idleTime > 1.0f && self->turning > 0.0f)) {
        if (seconds > 0.0f) {
            exe::EffectHolder_EnsureStarted(&self->engineSound, 1);
            exe::PlaneFxComponent_StartClassLoops(self);
            self->running = 1;
            self->idleTime = 0.0f;
        }
    }
    else if (self->fade == 0.0f) {
        exe::EffectHolder_StopEffectC(&self->engineSound);
        exe::PlaneFxComponent_StopAllEffects(self);
    }
    return 0.0f;
}

// this part is not from the game: the exe jumps here to the code of our mod at 1252604
float modStrength(const Plane* plane, float strength) {
    if (!plane || plane != g_modPlane.get() || exe::GetTickCount() - g_modTime > 500) return strength;
    const float force = (g_modForce > g_modLeastForce ? g_modForce : g_modLeastForce) / g_modForceUnit;
    const float part = g_modMostForce < force ? g_modMostForce : force;
    const float missing = g_modFullStrength - (strength < g_modFullStrength ? strength : g_modFullStrength);
    const float least = part * g_modLeast, more = missing * (part * g_modAdded) + strength;
    const float result = least > more ? least : more;
    return plane->boosted ? result * g_modBoost : result;
}

float engineVolume(const PlaneFxComponent* self, const GameTuning* tuning, bool alive) {
    if (alive) return 1.0f;
    const double less = self->running ? double(exe::Math_InterpolateClamped(0.0f, 1.0f, tuning->quietSpeed, 0.0f, self->turning)) : 1.0;
    const float volume = float(tuning->engineVolume - less);
    return 1.0f > volume ? volume : 1.0f;
}

// the pitch changes with the way between plane and camera, and there is a sound when the plane rushes past
void stepEngineSound(PlaneFxComponent* self, const GameTuning* tuning, float volume, float load, float seconds) {
    auto* plane = self->plane.get();
    const Vec3& cameraSpeed = g_E188A8->camera->velocity;
    Vec3 room{};
    const Vec3& speed = *callVirtual<const Vec3*>(plane, 13 /* velocity */, {&room});
    const Vec3 relative{speed.x - cameraSpeed.x, speed.y - cameraSpeed.y, speed.z - cameraSpeed.z};
    const Vec3 moved{relative.x * seconds, relative.y * seconds, relative.z * seconds};
    plane = self->plane.get();
    refreshWorld(plane);
    const Vec3& at = plane->world.position;
    const Vec3 before{at.x - moved.x, at.y - moved.y, at.z - moved.z};
    plane = self->plane.get();
    refreshWorld(plane);
    const Vec3 now = plane->world.position;
    auto* camera = g_E188A8->camera.get();
    if (!(camera->flags & 2)) exe::Transform_RefreshWorldMatrix(camera);
    const Vec3 ear = camera->position;

    const float farBefore = distance(before, ear), farNow = distance(now, ear);
    const auto* settings = g_F8BBD8.get();
    float doppler = float((double(farBefore) - farNow) / seconds / settings->soundSpeed);
    if (settings->dopplerLow > doppler) doppler = settings->dopplerLow;
    else if (doppler > settings->dopplerHigh) doppler = settings->dopplerHigh;
    self->engineSound.volume = volume;
    self->engineSound.pitch = float((doppler + 1.0) * tuning->enginePitch);
    setSound(self->engineSound, kText_rpm, self->turning);
    setSound(self->engineSound, kText_load, load);

    const Vec3 way{ear.x - now.x, ear.y - now.y, ear.z - now.z};
    Vec3 own{};
    callVirtual(self->plane.get(), 13 /* velocity */, {&own});
    const float square = float(double(own.z) * own.z + (double(own.y) * own.y + double(own.x) * own.x));
    double arrival = 10000.0;                                              // seconds until it passes
    if (square > 0.0f) arrival = double(float(double(own.z) * way.z + (double(own.x) * way.x + double(own.y) * way.y))) / square;
    settings = g_F8BBD8.get();
    const float apart = float(double(float(arrival)) - settings->passTime * 0.5);
    const bool passes = 0.3 > (apart > 0.0f ? apart : -apart) && settings->passDistance > farNow;
    setSound(self->engineSound, kText_Pass, passes ? 0.2f : 0.0f);
}

void stepDamage(PlaneFxComponent* self, const GameTuning* tuning, float seconds) {
    auto* plane = self->plane.get();
    if (!plane || plane->damageState < 4 || plane->damageState > 7) return;
    const auto* unitClass = plane->unitClass.get();
    const float health = float(double(callVirtualFloat(plane, 14 /* health */)) / unitClass->maxHealth);
    if (self->plane->damaged) {
        self->damageTime = float(double(seconds) + self->damageTime);
        if (30.0 > self->damageTime) {
            if (self->damageTime >= 2.0f && health > 0.6f) {
                exe::EffectHolder_EnsureStarted(&self->damageSound, 1);
                self->damageSound.unknown_20 = 0.0f;
                self->damageSound.volume = 0.0f;
                self->damageTime = 30.0f;
            }
        }
        else {
            self->damageTime = float(double(self->damageTime) + seconds);
            const float volume = float((self->damageTime - 30.0) * double(0.8f));
            self->damageSound.volume = 1.0f > volume ? volume : 1.0f;
        }
    }
    const float smoke = exe::Math_InterpolateClamped(tuning->smokeLow, 0.0f, tuning->smokeHigh, 1.0f, health);
    const float smokePitch = exe::Math_InterpolateClamped(tuning->smokePitchLow, tuning->smokePitchAtLow, tuning->smokePitchHigh, tuning->smokePitchAtHigh, health);
    exe::EffectHolder_EnsureStarted(&self->smoke, 0);
    self->smoke.volume = smoke;
    self->smoke.pitch = smokePitch;
    const float fire = exe::Math_InterpolateClamped(tuning->fireLow, 0.0f, tuning->fireHigh, 1.0f, health);
    const float firePitch = exe::Math_InterpolateClamped(tuning->firePitchLow, tuning->firePitchAtLow, tuning->firePitchHigh, tuning->firePitchAtHigh, health);
    exe::EffectHolder_EnsureStarted(&self->fire, 0);
    self->fire.volume = fire;
    self->fire.pitch = firePitch;
}

// 7EB380
void PlaneFxComponent_Step(PlaneFxComponent* self, float seconds) {
    const float load = stepThrottle(self, seconds);
    const auto* tuning = exe::GameTuning_GetSingleton();
    const bool alive = engineRuns(self, seconds);
    float strength = stepRunning(self, tuning, alive, seconds);
    strength = modStrength(self->plane.get(), strength);
    for (s32 i = 0; i < self->partCount; ++i) callVirtual(self->parts.get()[i].get(), 4 /* step */, {strength, seconds});
    stepEngineSound(self, tuning, engineVolume(self, tuning, alive), load, seconds);
    if (seconds > 0.0f) stepDamage(self, tuning, seconds);
    for (auto* holder : {&self->engineSound, &self->damageSound, &self->smoke, &self->fire}) exe::PlaneEngineSound_StepParams(holder, seconds);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::stepEffects), "auto_planes", "PlaneFxComponent_Step", GAME_MEMBER(PlaneFxComponent_Step)},
};
const bool installed = install(rows);
}  // namespace
}
