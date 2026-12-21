// guns_types.h - units, their guns, and the mounts on which the guns turn.
#pragma once
#include <algorithm>
#include <cmath>
#include <utility>
#include <vector>
#include "../world_list.h"
#include "guns_calls.h"
#include "../object_kinds.h"

namespace weapons { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace weapons::guns {
using game::Array; using game::Counted; using game::CountedObject; using game::List; using game::Ref; using game::Vec3; using game::Vector; using game::Word;
using game::addressOf; using game::call; using game::callFloat; using game::callRegisters; using game::callVirtual; using game::callVirtualFloat; using game::global; using game::setRef;
using game::s32; using game::u8; using game::u32;

#define FIELD_AT(TYPE, FIELD, OFFSET) static_assert(offsetof(TYPE, FIELD) == OFFSET)

// ---- angles: radians, yaw 0 looks along z
constexpr float kPi = 3.14159274f, kTwoPi = 6.28318548f, kHalfDegree = 0.00872664619f;
constexpr float kNever = 3.40282347e+38f;                                 // no angle, or a barrel that has nothing to load
inline float wrapped(float angle) {                                       // into -pi .. pi
    if (!(angle > -kPi && angle <= kPi)) angle = std::fmod(angle, kTwoPi);
    return angle <= -kPi ? angle + kTwoPi : angle > kPi ? angle - kTwoPi : angle;
}
inline float gapBetween(float a, float b) {
    // The difference rounds to float after each whole turn.
    float gap = std::fabs(a - b);
    while (gap > kPi) {
        const float next = gap - kTwoPi;
        if (next == gap) return std::fabs(wrapped(gap));                 // too large to lose a turn
        gap = next;
    }
    return std::fabs(gap);
}
struct Angles { float yaw, pitch; };

// ---- vectors
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator+(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator*(const Vec3& a, float k) { return {a.x * k, a.y * k, a.z * k}; }
inline float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
constexpr float kNoLength = 1e-5f;
inline Vec3 turnedAround(const Vec3& v, const Vec3& axis, float angle) {                 // as the exe (85C3F0): the part of v across the axis (length 1) goes around it;
    const Vec3 along = axis * dot(v, axis), across = v - along;            // sine and cosine are fsin / fcos rounded to float
    if (dot(across, across) < 1e-4f) return v;
    const float sine = static_cast<float>(std::sin(static_cast<double>(angle))), cosine = static_cast<float>(std::cos(static_cast<double>(angle)));
    return across * cosine + along + cross(axis, across) * sine;
}
inline Vec3 unitOf(const Vec3& v) { return v * (1.0f / std::max(std::sqrt(dot(v, v)), kNoLength)); }
inline Angles anglesOf(const Vec3& direction) { return {std::atan2(direction.x, direction.z), std::asin(std::clamp(direction.y, -1.0f, 1.0f))}; }
struct Matrix { Vec3 right; float w0; Vec3 up; float w1; Vec3 forward; float w2; Vec3 place; float w3; };
static_assert(sizeof(Matrix) == 64);
inline Vec3 turned(const Vec3& d, const Matrix& m) { return m.right * d.x + m.up * d.y + m.forward * d.z; }

// ---- mounts: a ring of sectors, each with the angles allowed in it. Half a degree outside still counts
enum Allows : u8 { kMayTurn = 1, kMayFire = 2 };
struct Sector {
    u8 allows, unknown01[3];
    float yawMin, yawMax, pitchMin, pitchMax;
    bool holdsYaw(float yaw) const { yaw = std::clamp(yaw, -kPi, kPi); return yawMin <= yaw + kHalfDegree && yaw - kHalfDegree <= yawMax; }
    bool holdsPitch(float pitch) const { return pitchMin <= pitch + kHalfDegree && pitch - kHalfDegree <= pitchMax; }
};
static_assert(sizeof(Sector) == 0x14);
struct Mount : CountedObject {
    u32 unknown08;
    u8 unknown0C, unknown0D, unknown0E[2];
    List<u32> unknown10;
    List<Counted<CountedObject>> unknown1C;
    Vector<u32> unknown28;
    u32 unknown38;
    Array<Sector> sectors;
    u32 unknown48;
    Matrix frame;                                                         // where it stands on its unit
    Ref<void> unknown8C;
    float restPitch, restYaw;                                             // restYaw = kNever: none given
};
FIELD_AT(Mount, unknown1C, 0x1C); FIELD_AT(Mount, unknown28, 0x28); FIELD_AT(Mount, sectors, 0x3C); FIELD_AT(Mount, frame, 0x4C); FIELD_AT(Mount, restYaw, 0x94);
constexpr float kAlmostPi = 3.14141846f;                                  // the ring begins and ends here
float nearestFiringYaw(const Mount* mount, float yaw, float most);        // kNever: none that near
const Sector* sectorFor(const Mount* mount, float yaw, float pitch);      // where it may turn to, else null
bool mayFire(const Mount* mount, float yaw, float pitch);
void addSector(Mount* mount, Sector* sector);

// ---- what is fired
struct Shot {
    u32 table, unknown04;
    s32 kind;
    u8 unknown0C[0x50 - 0x0C];
    float speed;
    u8 unknown54[0x60 - 0x54];
    float range;
    u8 unknown64[0xAC - 0x64];
    float damageMin, damageMax, armourMin, armourMax;                     // ? names from torpedoHitsToSink
    float splash;
};
FIELD_AT(Shot, damageMin, 0xAC); FIELD_AT(Shot, splash, 0xBC);
struct Ammunition { u8 unknown00[0x34]; Ref<Shot> shot; u8 unknown38[0x10]; };
static_assert(sizeof(Ammunition) == 0x48);
enum Category : s32 { kMachineGun = 1, kLightArtillery, kMediumArtillery, kHeavyArtillery, kFlak, kDualPurpose, kTorpedoTube, kNoCategory = 12 };        // ? names from use
struct GunClass {
    u8 unknown00[0x38];
    u32 unknown38;                                                        // 0: a gun that stands still may fire along its model
    u8 unknown3C[0x74 - 0x3C];
    Ref<Ammunition> ammunition;
    s32 ammunitionCount;
    u32 unknown7C;
    s32 category;
    u8 nodeFlag4, nodeFlag2, unknown86[0x95 - 0x86];
    u8 leadsTarget;                                                       // ?
    u8 unknown96[2];
    Vector<Vec3> muzzles;
};
FIELD_AT(GunClass, category, 0x80); FIELD_AT(GunClass, muzzles, 0x98);

// ---- things in the world
struct Node {
    u8 unknown00[0x34];
    Ref<Node> firstChild;
    u32 unknown38;
    Ref<Node> next;
    u8 unknown40[8];
    u32 flags;
    u8 unknown4C[0x10];
    u8 state, unknown5D[3];                                               // 2: the world place is up to date
    u8 unknown60[0x50];
    Matrix local, world;
};
FIELD_AT(Node, local, 0xB0); FIELD_AT(Node, world, 0xF0);
struct Entity {
    u32 table;
    u8 unknown04[0x2C];
    Ref<u8> descriptor;                                                   // ? what it was made from
    u8 unknown34[8];
    Ref<Entity> parent;
    u32 unknown40;
    Ref<Entity> next, firstChild;                                         // the parts of its parent, its own parts
    u8 unknown4C[0x10];
    u8 isActive, isDead, isLeaving, unknown5F, isDying, unknown61[0xC8 - 0x61];
    u8 worldIsFresh, unknownC9[3];
    Matrix world;
    u8 inverseIsFresh, unknown10D[3];
    Matrix inverse;
    bool isKindOf(s32 kind) const { return callVirtual<bool>(this, 23, {kind}); }
    u32 collisionNode() const { return callVirtual(this, 44); }          // its node in the hit tests, or 0
};
FIELD_AT(Entity, firstChild, 0x48); FIELD_AT(Entity, isActive, 0x5C); FIELD_AT(Entity, world, 0xCC); FIELD_AT(Entity, inverse, 0x110);
constexpr s32 kGunKind = kinds::kGun, kTurretKind = kinds::kTurningGun;
inline Vec3 positionOf(Entity* e) {
    if (!e->worldIsFresh) call(exe::fn::entity::refreshWorld, e);
    return e->world.place;
}
inline const Matrix& inverseOf(Entity* e) {
    if (!e->inverseIsFresh) {
        call(exe::fn::entity::refreshWorld, e);
        callRegisters(exe::fn::math::invertAffine, &e->inverse, &e->world);
        e->inverseIsFresh = 1;
    }
    return e->inverse;
}
inline Vec3 positionOf(Node* node) {
    if (!(node->state & 2)) call(exe::fn::node::refreshWorld, node);
    return node->world.place;
}

struct Unit;
struct Effect : CountedObject { u8 unknown08, isEnding; };
struct SavedState { u32 unknown00; s32 kind; Ref<u8> data; };             // kind 2: a saved game
struct Gun : Entity {
    u8 unknown150[0x354 - 0x150];
    Ref<GunClass> cls354;                                                 // the same class once more ?
    u8 unknown358[8];
    Ref<u8> failures;                                                     // ? at 0x168 a list of things that can break
    u8 unknown364[0x370 - 0x364];
    u8 unknown370[0x38C - 0x370];
    s32 mountIndex;
    u8 unknown390[0x3B8 - 0x390];
    u8 isDestroyed, unknown3B9[3];
    Ref<Node> yawNode;
    u8 unknown3C0[8];
    Ref<Node> pitchNode, muzzleNode;
    u8 unknown3D0[0x3F0 - 0x3D0];
    Ref<Unit> unit;
    Ref<GunClass> cls;
    Ref<Ammunition> ammunition;
    u8 unknown3FC[0x414 - 0x3FC];
    Ref<float> reloadLeft;                                                // seconds, one per barrel; kNever = empty
    Ref<float> reloadTime;
    Ref<void> shotOrder;                                                  // extra data of the next shot: the course of a torpedo, the fuse of a shell
    u8 unknown420[0x43C - 0x420];
    s32 groupSize, groupPlace;                                            // guns that fire in turn
    u32 unknown444;
    s32 barrelCount;
    u8 unknown44C[0x470 - 0x44C];
    u8 hasLoopedEffect, unknown471[0x47C - 0x471];
    Counted<Effect> steadyFire;
    Angles now, settled;                                                  // in this picture; at the end of the last step
    u32 unknown490;
    Angles wanted;
    u32 unknown49C;
    u8 unknown4A0[0x4BC - 0x4A0];
    Angles sentNow, sentWanted;                                           // last heard from the other computer
    s32 sentStep;                                                         // -1 = nothing heard yet
    bool isOperational() const;
    Mount* mount() const;                                                 // null: the class of the unit has no such mount
};
FIELD_AT(Gun, cls354, 0x354); FIELD_AT(Gun, mountIndex, 0x38C); FIELD_AT(Gun, yawNode, 0x3BC); FIELD_AT(Gun, unit, 0x3F0); FIELD_AT(Gun, reloadLeft, 0x414);
FIELD_AT(Gun, groupSize, 0x43C); FIELD_AT(Gun, barrelCount, 0x448); FIELD_AT(Gun, steadyFire, 0x47C); FIELD_AT(Gun, wanted, 0x494); FIELD_AT(Gun, sentStep, 0x4CC);

struct UnitClass {
    u32 table;
    u8 unknown04[0x4C - 4];
    float armour;
    u8 unknown50[0x94 - 0x50];
    Array<Counted<Mount>> mounts;
    float length;
    u8 unknownA4[0xD8 - 0xA4];
    Vector<Vector<s32>> fireGroups;                                       // each = numbers of mounts
};
FIELD_AT(UnitClass, mounts, 0x94); FIELD_AT(UnitClass, length, 0xA0); FIELD_AT(UnitClass, fireGroups, 0xD8);
using GunNode = ListNode<Gun>;
struct GunList : ItemList<Gun> { void clear(); void append(Gun* gun); };
struct Unit : Entity {
    u8 unknown150[0x370 - 0x150];
    float health;
    u8 unknown374[0x394 - 0x374];
    GunList guns[12];                                                     // the working ones, by Category
    GunList allGuns;
    float rangeOf[12], damageOf[12];
    float artilleryRange, longestRange;
    float aaShotSpeed, aaRangeSquared;                                    // speed -1 = no such gun
    u8 aaLeadsTarget, unknown4A1[0x538 - 0x4A1];
    Ref<UnitClass> cls;
    u8 unknown53C[0x6E0 - 0x53C];
    u8 hasTorpedoTubes, unknown6E1[0x720 - 0x6E1];
    u8 gunsAreOut, unknown721[0xC50 - 0x721];                             // ?
    Ref<void> neighbours;                                                 // planes only
    u8 unknownC54[0x104C - 0xC54];
    s32 spareTorpedoes;                                                   // ships only
};
FIELD_AT(Unit, health, 0x370); FIELD_AT(Unit, guns, 0x394); FIELD_AT(Unit, rangeOf, 0x430); FIELD_AT(Unit, aaShotSpeed, 0x498); FIELD_AT(Unit, cls, 0x538);
FIELD_AT(Unit, gunsAreOut, 0x720); FIELD_AT(Unit, neighbours, 0xC50); FIELD_AT(Unit, spareTorpedoes, 0x104C);
inline bool Gun::isOperational() const { return !unit->gunsAreOut && !isDestroyed && !isDead; }
inline Mount* Gun::mount() const {
    const Array<Counted<Mount>>& all = unit->cls->mounts;
    return mountIndex >= 0 && mountIndex < all.count ? all[mountIndex].get() : nullptr;
}

template <class F> void forParts(const Entity* whole, s32 kind, F f) {    // the parts of one kind; a part may leave while f runs
    for (Entity* part = whole->firstChild.get(); part;) {
        Entity* next = part->next.get();
        if (part->isKindOf(kind)) f(*static_cast<Gun*>(part));
        part = next;
    }
}
template <class F> void forGuns(const Unit* unit, u32 categories, F f) {  // the working guns of a list of categories
    for (const s32* category = &global<s32>(categories); *category < kNoCategory; ++category) {
        const GunList& list = unit->guns[*category];
        if (list.count == 0) continue;                                    // 952080, 9520E0: the count says whether a list is walked ...
        const GunNode* node = list.first.get();
        if (!node) return;                                                // ... and a walk without a node is over
        for (; node; node = node->next.get()) f(*node->item.get());
    }
}
void rebuildGunLists(Unit* unit);
}  // namespace weapons::guns
