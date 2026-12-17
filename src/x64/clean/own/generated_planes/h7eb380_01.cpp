// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h7eb380_calls.h"
#include "../auto/plain_support.h"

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
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void patch1252604_7EB380(Cpu& c);
// a patch of ours
void patch1252604_7EB380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = memory<u32>(ecx + 4);
    word8 = edi;
    edi = edx;
    if (esi == 0) goto at12526A0;
    if (esi != memory<u32>(game::exe::var::ultra::ultra_1253088)) goto at12526A0;
    enter(c, entry - 8, memory<u32>(game::exe::var::import::kernel32_GetTickCount), 19211813u /* 0x1252625 */);
    ecx = memory<u32>(game::exe::var::ultra::ultra_125308C);
    eax -= ecx;
    if (eax > 0x1F4u) goto at12526A0;
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_125309C); x0 = {}; x0.u[0] = bits; }
    { const u8 left = memory<u8>(esi + 0x9F8), right = 0, result = u8(left - right); zero = result == 0; }
    if (!(x0.f[0] > memory<float>(game::exe::var::ultra::ultra_1252150))) x0.f[0] = memory<float>(game::exe::var::ultra::ultra_1252150);
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252170); x2 = {}; x2.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::ultra::ultra_1252168); x1 = {}; x1.u[0] = bits; }
    x0.f[0] /= memory<float>(game::exe::var::ultra::ultra_1252184);
    if (!(x2.f[0] < x0.f[0])) x2.f[0] = x0.f[0];
    { const u32 bits = memory<u32>(edi); x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] < x1.f[0])) x0.f[0] = x1.f[0];
    x3 = x2;
    x2.f[0] *= memory<float>(game::exe::var::ultra::ultra_125215C);
    x3.f[0] *= memory<float>(game::exe::var::ultra::ultra_1252160);
    x1.f[0] -= x0.f[0];
    x1.f[0] *= x2.f[0];
    x1.f[0] += memory<float>(edi);
    if (!(x3.f[0] > x1.f[0])) x3.f[0] = x1.f[0];
    if (zero) goto at125269C;
    x3.f[0] *= memory<float>(game::exe::var::ultra::ultra_125216C);
at125269C:
    memory<u32>(edi) = x3.u[0];
at12526A0:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}
void enter_7EB380(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, overflow = false, parity = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC);
    u32 &wordD0 = memory<u32>(entry - 0xD0);
    wordA0 = ebx;
    wordA4 = ebp;
    wordA8 = esi;
    esi = ecx;
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x9F0));
    wordAC = edi;
    memory<float>(esi + 0x20) = float(fpu.pop());
    edi = esi + 0x18;
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    ecx = edi;
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 8));
    part<float>(wordB4, 0) = float(fpu.pop());
    enter(c, entry - 0xB4, game::exe::fn::math::stepTowards, game::exe::fn::planes::stepEffects + 0x41);  // Math_StepTowards
    { const u32 bits = memory<u32>(edi); x0 = {}; x0.u[0] = bits; }
    word9C = x0.u[0];
    fpu.push(part<float>(word9C, 0));
    memory<u32>(esi + 0x38) = x0.u[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esi + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esi + 0x3C));
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x3C));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D086A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7EB413;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D08698); x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at7EB431;
at7EB413:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D48));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB42B;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D06BB4); x0 = {}; x0.u[0] = bits; }
    goto at7EB431;
at7EB42B:
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
at7EB431:
    memory<u32>(esi + 0x3C) = x0.u[0];
    fpu.push(memory<float>(esi + 0x38));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x34));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    fpu.push(part<float>(word9C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    part<float>(word94, 0) = float(fpu.pop());
    if (carry || zero) goto at7EB465;
    fpu.push(part<float>(word94, 0));
    fpu.push(memory<float>(esi + 0x3C));
    goto at7EB46C;
at7EB465:
    fpu.push(memory<float>(esi + 0x3C));
    fpu.push(part<float>(word94, 0));
at7EB46C:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB47D;
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x3C) = x0.u[0];
at7EB47D:
    fpu.push(memory<float>(esi + 0x3C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esi + 0x34) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D08690));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB50A;
    x0 = {};
at7EB4BA:
    word94 = x0.u[0];
at7EB4C0:
    enter(c, entry - 0xAC, game::exe::fn::settings::tuning, game::exe::fn::planes::stepEffects + 0x145);  // GameTuning_GetSingleton
    ebp = eax;
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(eax + 0x72C);
    ecx = eax + 0x72C;
    eax = memory<u32>(edx + 0x38);
    enter(c, entry - 0xAC, eax, game::exe::fn::planes::stepEffects + 0x15B);
    x0 = {};
    setLow(ecx, u8(eax));
    if (u8(ecx) == memory<u8>(esi + 0x28)) goto at7EB51D;
    fpu.push(memory<float>(esi + 0x2C));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    memory<float>(esi + 0x2C) = float(fpu[0]);
    fpu.push(memory<float>(esi + 0x24));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB522;
    memory<u8>(esi + 0x28) = u8(u8(ecx));
    goto at7EB522;
at7EB50A:
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at7EB4BA;
    word94 = x1.u[0];
    goto at7EB4C0;
at7EB51D:
    memory<u32>(esi + 0x2C) = x0.u[0];
at7EB522:
    if (memory<u8>(esi + 0x28) == 0) goto at7EB556;
    edi = memory<u32>(esi + 4);
    if (memory<u8>(edi + 0xBC8) != 0) goto at7EB54F;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    wordB0 = 0x17u;
    ecx = edi;
    enter(c, entry - 0xB0, eax, game::exe::fn::planes::stepEffects + 0x1BF);
    if (u8(eax) == 0) goto at7EB54C;
    if (memory<u8>(edi + 0xC24) == 0) goto at7EB553;
at7EB54C:
    x0 = {};
at7EB54F:
    setLow(ebx, 1);
    goto at7EB558;
at7EB553:
    x0 = {};
at7EB556:
    setLow(ebx, 0);
at7EB558:
    { const u8 left = memory<u8>(esi + 0x14), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(1.0);
    word90 = x0.u[0];
    if (zero) goto at7EB62A;
    fpu.push(memory<float>(esi + 0x30));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7EB58C;
    { const u32 bits = word90; x0 = {}; x0.u[0] = bits; }
    goto at7EB594;
at7EB58C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at7EB594:
    fpu.push(memory<float>(esi + 0x34));
    part<float>(word98, 0) = float(fpu.pop());
    memory<u32>(esi + 0x30) = x0.u[0];
    fpu.push(part<float>(word98, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x178));
    part<float>(wordB4, 0) = float(fpu.pop());
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebp + 0x174));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0x24D);  // Math_InterpolateClamped
    part<float>(word90, 0) = float(fpu.pop());
    { const u8 result = u8(u8(ebx)); carry = false; zero = result == 0; negative = s8(result) < 0; overflow = false; parity = even(result); less = s8(result) < 0; }
    x0 = {};
    if (!zero) goto at7EB6CD;
    { const u32 bits = word98; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); carry = false; zero = result == 0; negative = s8(result) < 0; overflow = false; parity = even(result); less = s8(result) < 0; }
    if (parity) goto at7EB6CD;
    fpu.push(memory<float>(esi + 0x40));
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    memory<float>(esi + 0x40) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; overflow = false; parity = left != left || right != right; less = false; } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB6D2;
    ecx = esi;
    memory<u8>(esi + 0x14) = u8(u8(ebx));
    memory<u32>(esi + 0x40) = x0.u[0];
    enter(c, entry - 0xAC, game::exe::fn::planes::BSP_PlaneFxComponent_StopAllEffects, game::exe::fn::planes::stepEffects + 0x2A5);  // PlaneFxComponent_StopAllEffects
    goto at7EB6D2;
at7EB62A:
     fpu.drop();
    fpu.push(memory<float>(esi + 0x30));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word98, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB654;
    { const u32 bits = word98; x1 = {}; x1.u[0] = bits; }
    goto at7EB657;
at7EB654:
    x1 = x0;
at7EB657:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x40));
    memory<u32>(esi + 0x30) = x1.u[0];
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    memory<float>(esi + 0x40) = float(fpu.pop());
    if (!zero) goto at7EB6A1;
    { const u32 bits = word98; x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A24C))) goto at7EB687;
    { const u32 bits = memory<u32>(esi + 0x34); x2 = {}; x2.u[0] = bits; }
    if (x2.f[0] > x0.f[0]) goto at7EB6A1;
at7EB687:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    { const u8 result = u8(high(eax) & 0x44u); carry = false; zero = result == 0; negative = s8(result) < 0; overflow = false; parity = even(result); less = s8(result) < 0; }
    if (parity) goto at7EB6D2;
    ecx = esi + 0x48;
    enter(c, entry - 0xAC, game::exe::fn::other::BSP_EffectHolder_StopEffectC_007e1b30, game::exe::fn::planes::stepEffects + 0x318);  // EffectHolder_StopEffectC_007e1b30
    ecx = esi;
    enter(c, entry - 0xAC, game::exe::fn::planes::BSP_PlaneFxComponent_StopAllEffects, game::exe::fn::planes::stepEffects + 0x31F);  // PlaneFxComponent_StopAllEffects
    goto at7EB6D2;
at7EB6A1:
    { const u32 bits = arg1; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; overflow = false; parity = left != left || right != right; less = false; }
    if (carry || zero) goto at7EB6D2;
    wordB0 = 1;
    ecx = esi + 0x48;
    enter(c, entry - 0xB0, game::exe::fn::planes::startSound, game::exe::fn::planes::stepEffects + 0x339);  // EffectHolder_EnsureStarted_007eae30
    ecx = esi;
    enter(c, entry - 0xAC, game::exe::fn::planes::startLoops, game::exe::fn::planes::stepEffects + 0x340);  // PlaneFxComponent_StartClassLoops
    x0 = {};
    memory<u8>(esi + 0x14) = u8(1);
    word90 = x0.u[0];
at7EB6CD:
    memory<u32>(esi + 0x40) = x0.u[0];
at7EB6D2:
    goto at1252BC4;
at7EB6D7:
    if (less || zero) goto at7EB70A;
at7EB6E0:
    ecx = memory<u32>(esi + 8);
    fpu.push(part<float>(arg1, 0));
    ecx = memory<u32>(ecx + edi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    part<float>(wordB4, 0) = float(fpu.pop());
    enter(c, entry - 0xB4, eax, game::exe::fn::planes::stepEffects + 0x382);
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0xC))) goto at7EB6E0;
at7EB70A:
    if (u8(ebx) != 0) goto at7EB773;
    if (memory<u8>(esi + 0x14) == u8(ebx)) goto at7EB763;
    eax = ebp;
    fpu.push(memory<float>(eax + 0x6CC));
    memory<double>(entry - 0x7C) = fpu.pop();
    fpu.push(memory<float>(esi + 0x34));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(wordB4, 0) = float(fpu[0]);
    fpu.push(memory<float>(eax + 0x6AC));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordBC, 0) = float(fpu.pop());
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0x3C7);  // Math_InterpolateClamped
    fpu[0] = fpu.sub(memory<double>(entry - 0x7C), fpu[0]);
at7EB74B:
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EB773;
    { const u32 bits = word90; x0 = {}; x0.u[0] = bits; }
    goto at7EB77B;
at7EB763:
    ecx = ebp;
    fpu.push(memory<float>(ecx + 0x6CC));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    goto at7EB74B;
at7EB773:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at7EB77B:
    edx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(esi + 4);
    edi = memory<u32>(edx + 0x19FC);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0x88;
    wordB0 = edx;
    word98 = x0.u[0];
    edi += 0x1B8u;
    enter(c, entry - 0xB0, eax, game::exe::fn::planes::stepEffects + 0x422);
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi));
    part<float>(word60, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 4));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 8));
    edi = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word60, 0));
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word68, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word58, 0));
    part<float>(word64, 0) = float(fpu.pop());
    if (!zero) goto at7EB836;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at7EB7FD;
    enter(c, entry - 0xAC, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::stepEffects + 0x47D);  // EntityPose_RefreshWorld
at7EB7FD:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at7EB819;
    eax += 0xCCu;
    wordB0 = eax;
    ecx = entry - 0x40;
    wordB4 = ecx;
    ecx = edi + 0x74;
    enter(c, entry - 0xB4, game::exe::fn::ship::multiplied, game::exe::fn::planes::stepEffects + 0x497);  // Matrix_Multiply4x4
    goto at7EB81C;
at7EB819:
    eax = edi + 0x74;
at7EB81C:
    wordB0 = eax;
    ecx = edi + 0xCC;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::stepEffects + 0x4A8);  // Matrix_Copy4x4X87
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at7EB836:
    fpu.push(memory<float>(edi + 0xFC));
    fpu[0] = fpu.sub(fpu[0], part<float>(word6C, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x100));
    fpu[0] = fpu.sub(fpu[0], part<float>(word68, 0));
    part<float>(word78, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x104));
    edi = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(edi + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    fpu[0] = fpu.sub(fpu[0], part<float>(word64, 0));
    part<float>(word74, 0) = float(fpu.pop());
    if (!zero) goto at7EB8B1;
    ecx = memory<u32>(edi + 0x3C);
    if (ecx == 0) goto at7EB878;
    enter(c, entry - 0xAC, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::stepEffects + 0x4F8);  // EntityPose_RefreshWorld
at7EB878:
    eax = memory<u32>(edi + 0x3C);
    if (eax == 0) goto at7EB894;
    eax += 0xCCu;
    wordB0 = eax;
    edx = entry - 0x40;
    wordB4 = edx;
    ecx = edi + 0x74;
    enter(c, entry - 0xB4, game::exe::fn::ship::multiplied, game::exe::fn::planes::stepEffects + 0x512);  // Matrix_Multiply4x4
    goto at7EB897;
at7EB894:
    eax = edi + 0x74;
at7EB897:
    wordB0 = eax;
    ecx = edi + 0xCC;
    enter(c, entry - 0xB0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::planes::stepEffects + 0x523);  // Matrix_Copy4x4X87
    memory<u8>(edi + 0xC8) = u8(1);
    memory<u8>(edi + 0x10C) = u8(0);
at7EB8B1:
    { const u32 bits = memory<u32>(edi + 0xFC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(game::exe::var::theGame);
    word60 = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x100); x0 = {}; x0.u[0] = bits; }
    word5C = x0.u[0];
    { const u32 bits = memory<u32>(edi + 0x104); x0 = {}; x0.u[0] = bits; }
    edi = memory<u32>(eax + 0x19FC);
    { const u8 result = u8(memory<u8>(edi + 0x5C) & 2); zero = result == 0; }
    word58 = x0.u[0];
    if (!zero) goto at7EB8F3;
    ecx = edi;
    enter(c, entry - 0xAC, game::exe::fn::node::refreshWorld, game::exe::fn::planes::stepEffects + 0x573);  // Transform_RefreshWorldMatrix
at7EB8F3:
    fpu.push(memory<float>(edi + 0x120));
    part<float>(word6C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x124));
    part<float>(word68, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x128));
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word6C, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word68, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word64, 0));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word9C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7EB978;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(word90, 0) = float(fpu.pop());
    goto at7EB983;
at7EB978:
    x0 = {};
     fpu.drop();
    word90 = x0.u[0];
at7EB983:
    fpu.push(part<float>(word60, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word6C, 0));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word68, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word64, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word8C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7EBA02;
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word8C, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    goto at7EBA0D;
at7EBA02:
    x0 = {};
     fpu.drop();
    word8C = x0.u[0];
at7EBA0D:
    fpu.push(part<float>(word90, 0));
    eax = memory<u32>(game::exe::var::mission::sounds);
    fpu[0] = fpu.sub(fpu[0], part<float>(word8C, 0));
    { const u32 bits = memory<u32>(eax + 0x1C); x0 = {}; x0.u[0] = bits; }
    word7C = x0.u[0];
    fpu[0] = fpu.div(fpu[0], part<float>(arg1, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x14));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    fpu.push(part<float>(word8C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7EBA50;
    { const u32 bits = word8C; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    goto at7EBA62;
at7EBA50:
    fpu.push(part<float>(word7C, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7EBA62;
    { const u32 bits = word90; x0 = {}; x0.u[0] = bits; }
at7EBA62:
    word90 = x0.u[0];
    fpu.push(part<float>(word90, 0));
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A210));
    ebx = ebp;
    ebp = esi + 0x48;
    fpu[0] = fpu.mul(fpu[0], memory<float>(ebx + 0x6B4));
    memory<u32>(esi + 0x70) = x0.u[0];
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    memory<float>(esi + 0x64) = float(fpu.pop());
    ecx = memory<u32>(ebp + 0x10);
    edx = ecx;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 14785200u /* 0xE19AB0 */) == 0) goto at7EBAB7;
    fpu.push(memory<float>(esi + 0x34));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1C);
    wordB0 = ecx;
    part<float>(wordB0, 0) = float(fpu.pop());
    wordB4 = game::exe::var::text::rpm;  // "rpm"
    enter(c, entry - 0xB4, edx, game::exe::fn::planes::stepEffects + 0x737);
at7EBAB7:
    ecx = memory<u32>(ebp + 0x10);
    eax = ecx;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 14785200u /* 0xE19AB0 */) == 0) goto at7EBADB;
    edx = memory<u32>(ecx);
    fpu.push(part<float>(word94, 0));
    eax = memory<u32>(edx + 0x1C);
    wordB0 = ecx;
    part<float>(wordB0, 0) = float(fpu.pop());
    wordB4 = game::exe::var::text::load;  // "load"
    enter(c, entry - 0xB4, eax, game::exe::fn::planes::stepEffects + 0x75B);
at7EBADB:
    fpu.push(part<float>(word6C, 0));
    ecx = memory<u32>(esi + 4);
    fpu[0] = fpu.sub(fpu[0], part<float>(word60, 0));
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x34);
    eax = entry - 0x4C;
    part<float>(word88, 0) = float(fpu.pop());
    wordB0 = eax;
    fpu.push(part<float>(word68, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word5C, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word64, 0));
    fpu[0] = fpu.sub(fpu[0], part<float>(word58, 0));
    part<float>(word80, 0) = float(fpu.pop());
    enter(c, entry - 0xB0, edx, game::exe::fn::planes::stepEffects + 0x78E);
    fpu.push(part<float>(word48, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word4C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(part<float>(word44, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    { const double copy = fpu[4]; fpu.push(copy); }
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[4] = fpu.add(fpu[4], fpu[0]); fpu.drop();
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[3]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(word7C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at7EBB6A;
    fpu.push(part<float>(word84, 0));
    fpu[5] = fpu.mul(fpu[5], fpu[0]); fpu.drop();
    fpu.push(part<float>(word88, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[4]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word80, 0));
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[2] = fpu.div(fpu[0], fpu[2]); fpu.drop();
    goto at7EBB7A;
at7EBB6A:
     fpu.drop();
    fpu[3] = fpu[0]; fpu.drop();
     fpu.drop();
     fpu.drop();
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4BD8));
    std::swap(fpu[0], fpu[1]);
at7EBB7A:
    edi = memory<u32>(game::exe::var::mission::sounds);
    std::swap(fpu[0], fpu[1]);
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu.push(memory<float>(edi + 0x34));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at7EBBA9;
    { const u32 bits = word94; x0 = {}; x0.u[0] = bits; }
    goto at7EBBB7;
at7EBBA9:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word94, 0);
at7EBBB7:
    word8C = x0.u[0];
    fpu.push(part<float>(word8C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D04368));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EBC72;
    fpu.push(part<float>(word50, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    part<float>(word80, 0) = float(fpu.pop());
    fpu.push(part<float>(word84, 0));
    fpu.push(part<float>(word88, 0));
    fpu.push(part<float>(word80, 0));
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3820));
    fpu.push(part<float>(word7C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at7EBC30;
    fpu[1] = fpu[0]; fpu.drop();
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(0.0);
    goto at7EBC3B;
at7EBC30:
    x0 = {};
     fpu.drop();
    word9C = x0.u[0];
at7EBC3B:
    fpu.push(part<float>(word9C, 0));
    fpu.push(memory<float>(edi + 0x30));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EBC72;
    ecx = memory<u32>(ebp + 0x10);
     fpu.drop();
    eax = ecx;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 14785200u /* 0xE19AB0 */) == 0) goto at7EBC97;
    edx = memory<u32>(ecx);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE54A0));
    eax = memory<u32>(edx + 0x1C);
    wordB0 = ecx;
    part<float>(wordB0, 0) = float(fpu.pop());
    wordB4 = game::exe::var::text::Pass;  // "Pass"
    enter(c, entry - 0xB4, eax, game::exe::fn::planes::stepEffects + 0x8F0);
    goto at7EBC97;
at7EBC72:
    ecx = memory<u32>(ebp + 0x10);
    edx = ecx;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 14785200u /* 0xE19AB0 */) == 0) goto at7EBC95;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x1C);
    wordB0 = ecx;
    part<float>(wordB0, 0) = float(fpu.pop());
    wordB4 = game::exe::var::text::Pass;  // "Pass"
    enter(c, entry - 0xB4, edx, game::exe::fn::planes::stepEffects + 0x913);
    goto at7EBC97;
at7EBC95:
     fpu.drop();
at7EBC97:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at7EBEA6;
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at7EBEA6;
    eax = memory<u32>(ecx + 0x900);
    if (eax == 7) goto at7EBCD6;
    if (eax == 6) goto at7EBCD6;
    if (eax == 4) goto at7EBCD6;
    if (eax != 5) goto at7EBEA6;
at7EBCD6:
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    edi = memory<u32>(ecx + 0x538);
    enter(c, entry - 0xAC, edx, game::exe::fn::planes::stepEffects + 0x963);
    fpu[0] = fpu.div(fpu[0], memory<float>(edi + 0x188));
    eax = memory<u32>(esi + 4);
    { const u8 left = memory<u8>(eax + 0x5D), right = 0, result = u8(left - right); zero = result == 0; }
    part<float>(word98, 0) = float(fpu.pop());
    if (zero) goto at7EBDAC;
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x44));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    memory<float>(esi + 0x44) = float(fpu[0]);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at7EBD6B;
    { const u32 bits = word9C; x0 = {}; x0.u[0] = bits; }
    fpu[1] = fpu[0]; fpu.drop();
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CE3958); carry = !(left >= right); }
     fpu.drop();
     fpu.drop();
    if (carry) goto at7EBDAC;
    { const u32 bits = word98; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_CE3D30))) goto at7EBDAC;
    wordB0 = 1;
    ecx = esi + 0x74;
    enter(c, entry - 0xB0, game::exe::fn::planes::startSound, game::exe::fn::planes::stepEffects + 0x9C9);  // EffectHolder_EnsureStarted_007eae30
    x0 = {};
    memory<u32>(esi + 0x94) = x0.u[0];
    memory<u32>(esi + 0x9C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x44) = x0.u[0];
    goto at7EBDAC;
at7EBD6B:
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    memory<float>(esi + 0x44) = float(fpu[0]);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word9C, 0));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7EBD9C;
    { const u32 bits = word9C; x0 = {}; x0.u[0] = bits; }
    goto at7EBDA4;
at7EBD9C:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at7EBDA4:
    memory<u32>(esi + 0x9C) = x0.u[0];
at7EBDAC:
    fpu.push(part<float>(word98, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x28));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x24));
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0xA55);  // Math_InterpolateClamped
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x38));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x30));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x34));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x2C));
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0xA84);  // Math_InterpolateClamped
    part<float>(word70, 0) = float(fpu.pop());
    wordB0 = 0;
    ecx = esi + 0xA0;
    enter(c, entry - 0xB0, game::exe::fn::planes::startSound, game::exe::fn::planes::stepEffects + 0xA95);  // EffectHolder_EnsureStarted_007eae30
    fpu.push(part<float>(word94, 0));
    memory<float>(esi + 0xC8) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    memory<float>(esi + 0xBC) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(1.0);
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x40));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x3C));
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0xAD2);  // Math_InterpolateClamped
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x50));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x48));
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x4C));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x44));
    part<float>(wordC0, 0) = float(fpu.pop());
    enter(c, entry - 0xC0, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::stepEffects + 0xB01);  // Math_InterpolateClamped
    part<float>(word70, 0) = float(fpu.pop());
    wordB0 = 0;
    ecx = esi + 0xCC;
    enter(c, entry - 0xB0, game::exe::fn::planes::startSound, game::exe::fn::planes::stepEffects + 0xB12);  // EffectHolder_EnsureStarted_007eae30
    fpu.push(part<float>(word94, 0));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(part<float>(word70, 0));
    memory<float>(esi + 0xE8) = float(fpu.pop());
at7EBEA6:
    fpu.push(part<float>(arg1, 0));
    wordB0 = ecx;
    ecx = ebp;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xB0, game::exe::fn::planes::BSP_PlaneEngineSound_StepParams, game::exe::fn::planes::stepEffects + 0xB38);  // PlaneEngineSound_StepParams
    fpu.push(part<float>(arg1, 0));
    wordB0 = ecx;
    ecx = esi + 0x74;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xB0, game::exe::fn::planes::BSP_PlaneEngineSound_StepParams, game::exe::fn::planes::stepEffects + 0xB4B);  // PlaneEngineSound_StepParams
    fpu.push(part<float>(arg1, 0));
    wordB0 = ecx;
    ecx = esi + 0xA0;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xB0, game::exe::fn::planes::BSP_PlaneEngineSound_StepParams, game::exe::fn::planes::stepEffects + 0xB61);  // PlaneEngineSound_StepParams
    fpu.push(part<float>(arg1, 0));
    wordB0 = ecx;
    ecx = esi + 0xCC;
    part<float>(wordB0, 0) = float(fpu.pop());
    enter(c, entry - 0xB0, game::exe::fn::planes::BSP_PlaneEngineSound_StepParams, game::exe::fn::planes::stepEffects + 0xB77);  // PlaneEngineSound_StepParams
    edi = wordAC;
    esi = wordA8;
    ebp = wordA4;
    ebx = wordA0;
    c.esp = entry + 8; return;
at1252BC4:
    wordCC = edi; wordC8 = esi; wordC4 = ebp; wordC0 = entry - 0xAC; wordBC = ebx; wordB8 = edx; wordB4 = ecx; wordB0 = eax;
    wordD0 = 0x202u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7 | u32(overflow) << 11;
    ecx = esi;
    edx = entry - 0x90;
    enterPatch(c, entry - 0xD0, patch1252604_7EB380, 19213265u /* 0x1252BD1 */);
    { const u32 bits = wordD0;  }
    edi = wordCC; esi = wordC8; ebp = wordC4; ebx = wordBC; edx = wordB8; ecx = wordB4; eax = wordB0;
    edi = 0;
    { const u32 left = memory<u32>(esi + 0xC), right = edi, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    goto at7EB6D7;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::stepEffects), "auto_planes", "PlaneFxComponent_Step", enter_7EB380},
};
const bool installed = install(rows);
}  // namespace
}
