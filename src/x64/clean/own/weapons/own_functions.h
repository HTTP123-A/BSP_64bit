// own_functions.h - functions of this folder that another file of it calls directly. Each stands in the file named above it.
#pragma once
#include "clock.h"

namespace weapons {
using game::s32; using game::u32; using game::Vec3;
namespace guns {
struct Gun; struct Mount; struct Sector;
// gun_setup.cpp
void selectMode(Gun* gun, s32 index, bool isFirst);                       // another ammunition
void initGun(Gun* gun);
// gun_state.cpp
void applyNodeFlags(Gun* gun);
// mounts.cpp
void cutSector(Mount* mount, const Sector* piece);
// turrets.cpp
void setAngles(Gun* gun, float wantedYaw, float wantedPitch, float nowYaw, float nowPitch);
void turnAround(Vec3* out, const Vec3* v, const Vec3* axis, float angle); // axis: length 1
}  // namespace guns
// the objects below have a type of their own in each file
namespace own {
// director/director_settings.cpp
void sendOrderFlags(void* director, u32 flags);
// parts/devices.cpp
s32 idOfClass(const void* cls);
void setShot(void* hit, void* shot);
// parts/messages.cpp
void* fireMessage(void* room, u32 number);
void* kamikazeMessage(void* room, const void* target, const Vec3* towards);
// racks/catapult.cpp
void beginLaunch(void* catapult, s32 step);
// shots/flight.cpp
bool deriveRange(void* shotClass);
void launchBomb(void* bomb, const void* message);
void showBomb(void* bomb, bool visible);
// shots/hit_accuracy.cpp
bool canUseDeckGun(void* submarine);
// shots/impact.cpp
void showImpact(s32 surface, const void* shotClass, s32 moves, const Vec3* place, const Vec3* along);
// shots/plane_weapons.cpp
float rocketDropOf(const void* plane);
// sight/sight.cpp
bool mayShootAt(void* lineOfFire, void* target);
}  // namespace own
}  // namespace weapons
