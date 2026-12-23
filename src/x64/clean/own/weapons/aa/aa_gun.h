// aa_gun.h - what the AA rules (aa_rules.h) need to know of a gun of the game: its band, whether it is a CIWS, how far the camera is.
// weapon_cpp side (gun_fire.h, gunners.h); the gunnery AI (generated_ai/xmixed864fe0r_01.cpp) and gun_state.cpp reach it through aafire::hooks().
#pragma once
#include "aa_ini.h"
#include "../gun.h"

namespace weapon_cpp {
constexpr uint32_t kShotNameAt = 20;                                         // Ref<const char> name of the class (shots/shots_types.h ShotClass::name, FIELD_AT)
inline const char* shotNameOf(const ShotClass* shot) {
    const uint32_t at = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(shot) + kShotNameAt);
    return at != 0 ? ptr<const char>(at) : nullptr;
}
inline bool isAaBullet(const Gun* gun) {
    const ShotClass* const shot = gun->ammunition != nullptr ? static_cast<const ShotClass*>(gun->ammunition->shot) : nullptr;
    return shot != nullptr && gun::isAntiAir(gun->cls->kind) && shot->kind >= kBulletFirst && shot->kind <= kBulletLast;
}
inline aafire::Band bandOf(const Gun* gun) {
    const ShotClass* const shot = gun->ammunition->shot;
    return shot->kind == kFlakShot ? aafire::kHeavy : aafire::bandOfClass(shot, shotNameOf(shot));
}
inline float cameraMetres(Gun* gun) {
    Entity* const camera = static_cast<Game*>(owners::game<Ptr32<Game>>())->camera;
    return camera == nullptr ? 0.0f : lengthOf(positionOf(camera) - positionOf(gun));
}
inline bool isCiwsGun(const Gun* gun) {
    const ShotClass* const shot = gun->ammunition != nullptr ? static_cast<const ShotClass*>(gun->ammunition->shot) : nullptr;
    return shot != nullptr && shot->kind >= kBulletFirst && shot->kind <= kBulletLast && aafire::bandOfClass(shot, shotNameOf(shot)) == aafire::kCiws;
}
}  // namespace weapon_cpp
