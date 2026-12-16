// movie.cpp - what a cut scene can do with weapons: fire guns, turn them, drop a depth charge, launch a torpedo or a catapult plane.
#include "../racks/racks_types.h"
#include "../../shared/strings.h"

namespace weapons::parts {
using namespace weapons::racks;
namespace {
namespace scene {
constexpr u32 kNewAction = game::exe::fn::movie::newAction, kNewMessage = game::exe::fn::message::construct, kCatapultTable = game::exe::vtable::CatapultAction;
}
template <class T> T& at(void* object, u32 offset) { return *reinterpret_cast<T*>(static_cast<u8*>(object) + offset); }
struct Action {                                                           // one line of a scene
    u32 table;
    u8 unknown04[0xC];
    s32 kind;
    u8 unknown14[0xC];
    float gunNumber, yaw, pitch;                                          // words of the line; gunNumber 0 = all. A catapult: the angle in degrees
    game::String word;
    bool says(const char* text) const { return game::sameName(word, text); }
};
FIELD_AT(Action, gunNumber, 0x20); FIELD_AT(Action, word, 0x2C);
constexpr s32 kUnitKind = kinds::kUnit, kPlaneKind = kinds::kPlane, kSquadronKind = kinds::kSquadron, kDeviceKind = kinds::kGunBase;
constexpr s32 kShooterKind = kinds::kSingleTurningGun;                    // turrets with one gun and depth charge racks (built on them)

template <s32 KIND, u32 TABLE> Action* newAction(Action* action, float time) {
    call(scene::kNewAction, action, {time});
    action->table = TABLE;
    action->kind = KIND;
    return action;
}
template <class F> void forDevices(const Unit* unit, s32 kind, F f) {
    for (Entity* part = unit->firstChild.get(); part; part = part->next.get())
        if (part->isKindOf(kDeviceKind) && part->isKindOf(kind)) f(static_cast<Gun*>(part));
}
bool isMeant(const Action* action, const Gun* gun) { return action->gunNumber == static_cast<float>(gun->mountIndex) || action->gunNumber == 0.0f; }

void planesFire(const Action* action, Entity* who) {
    const auto set = [](void* plane, s32 will) { at<u8>(plane, 0x9B0) = static_cast<u8>(will); };                                    // 1 fires, -1 holds fire
    const s32 will = action->says("OpenFire") ? 1 : -1;
    if (who->isKindOf(kSquadronKind)) {
        const auto* squadron = static_cast<const PlaneSquadron*>(who);
        constexpr s32 kPlanesOrdered = 5;                                 // the game stops here: it wrote through null from the sixth plane on
        for (s32 i = 0; i < std::min(squadron->planeCount, kPlanesOrdered); ++i) if (squadron->planes[i]) set(squadron->planes[i].get(), will);
    } else if (who->isKindOf(kPlaneKind)) set(who, will);
}
void holdFire(const Action* action, Unit* unit) {
    if (!unit || !unit->isKindOf(kUnitKind)) return;
    constexpr std::pair<const char*, u32> kWhat[] = {{"All", 0xFF}, {"AA_Flak", 1}, {"Artillery", 2}, {"Torpedo", 4}, {"DC", 8}};
    for (const auto& [name, bits] : kWhat) if (action->says(name)) { at<u32>(unit, 0x634) |= bits; return; }
}
void fireAtTargetOnly(const Action* action, Unit* unit) {
    if (!unit || !unit->isKindOf(kUnitKind)) return;
    if (void* gunnery = at<Ref<void>>(unit, 0x6DC).get()) at<u8>(gunnery, 0x59) = action->says("TargetOnly");
}
void turnGuns(const Action* action, const Unit* unit) {
    forDevices(unit, kShooterKind, [action](Gun* gun) { if (isMeant(action, gun)) call(guns::calls::kOrderAngles, gun, {action->yaw, action->pitch}); });
}
void dropDepthCharges(const Action* action, const Unit* unit) {
    constexpr s32 kDepthCharges = 8;
    forDevices(unit, kShooterKind, [action](Gun* gun) { if (gun->cls->category == kDepthCharges && isMeant(action, gun)) callVirtual(gun, 124); });
}
void launchTorpedoes(const Action*, const Unit* unit) {
    constexpr float kDownRange = 80.0f;                                   // ?
    forDevices(unit, guns::kGunKind, [](Gun* gun) {
        for (s32 barrel = 0; barrel < gun->barrelCount; ++barrel) call(guns::calls::kSetReload, gun, {barrel, 0.0f, 0});
        callVirtual(gun, 118, {0, kDownRange, kDownRange});
    });
}
void launchPlane(const Action* action, Unit* ship) {
    constexpr u32 kUseCatapult = 0x7B;
    constexpr float kDegree = kPi / 180.0f;
    Message m;
    call(scene::kNewMessage, &m, {kUseCatapult});
    m.words[0] = scene::kCatapultTable;
    m.words[1] = 1;
    m.words[6] &= 0xFF000000;
    m.words[7] &= 0xFFFFFF00;
    m.words[8] = game::word(action->gunNumber * kDegree);
    route(ship, addressOf(&m), kTheHost);
}

#define ROW(ADDRESS, NAME, ...) {ADDRESS, "weapon_movie", NAME, game::entryOf<x32::CC_THISCALL, &__VA_ARGS__>()}
x32::Rep rows[] = {
    ROW(0x464910, "planesFire", planesFire), ROW(0x465350, "holdFire", holdFire), ROW(0x465410, "fireAtTargetOnly", fireAtTargetOnly), ROW(0x465450, "turnGuns", turnGuns),
    ROW(0x465180, "dropDepthCharges", dropDepthCharges), ROW(0x465210, "launchTorpedoes", launchTorpedoes), ROW(0x464E50, "launchPlane", launchPlane),
    ROW(0x465DE0, "newDropDepthCharges", newAction<6, 0xCE54E0>), ROW(0x465E10, "newPlanesFire", newAction<7, 0xCE54E8>), ROW(0x465E70, "newArtilleryAngle", newAction<9, 0xCE54F8>),
    ROW(0x465EA0, "newArtilleryTarget", newAction<10, 0xCE5500>), ROW(0x465ED0, "newLaunchTorpedoes", newAction<11, 0xCE5508>), ROW(0x465F00, "newAllowFire", newAction<12, 0xCE5510>),
    ROW(0x465F30, "newHoldFire", newAction<13, 0xCE5518>), ROW(0x465F60, "newFireAtTargetOnly", newAction<14, 0xCE5520>), ROW(0x465F90, "newTurnGuns", newAction<15, 0xCE5528>),
    ROW(0x466340, "newLaunchPlane", newAction<30, 0xCE55A0>),
};
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::parts
