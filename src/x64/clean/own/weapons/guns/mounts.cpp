// mounts.cpp - where a gun may turn and fire: the ring of sectors of a mount. Unit files describe single sectors; here they cut the full circle into pieces.
#include "../own_functions.h"
#include "guns_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace weapons::guns {
namespace {
const Sector* firstSector(const Mount* mount, float yaw) {
    for (const Sector& s : mount->sectors) if (s.holdsYaw(yaw)) return &s;
    return nullptr;
}
void insertSector(Array<Sector>& sectors, s32 at, const Sector& sector) {
    if (sectors.count == sectors.capacity) {
        const Sector saved = sector;
        sectors.reserve(static_cast<s32>(2u * static_cast<u32>(sectors.capacity) + 1u));
        for (s32 i = sectors.count; i > at; --i) sectors[i] = sectors[i - 1];
        sectors[at] = saved;
    } else {
        // Open the slot before reading the source, which can be in the same array.
        if (Sector* last = sectors.place(sectors.count)) *last = sectors[sectors.count - 1];
        for (s32 i = sectors.count - 1; i > at; --i) sectors[i] = sectors[i - 1];
        sectors[at] = sector;
    }
    ++sectors.count;
}
bool holdsYaw(const Sector* sector, float yaw) { return sector->holdsYaw(yaw); }
}  // namespace

const Sector* sectorFor(const Mount* mount, float yaw, float pitch) {
    for (const Sector& s : mount->sectors) if (s.holdsYaw(yaw) && s.holdsPitch(pitch) && s.allows & kMayTurn) return &s;
    return nullptr;
}
bool mayFire(const Mount* mount, float yaw, float pitch) {
    for (const Sector& s : mount->sectors) if (s.holdsYaw(yaw) && s.holdsPitch(pitch) && s.allows & kMayFire) return true;
    return false;
}

// The wanted yaw if the mount may fire there, else the near edge of the next firing sector to the left or right, as far as the mount can turn without a break.
float nearestFiringYaw(const Mount* mount, float yaw, float most) {
    const Sector* at = firstSector(mount, yaw);
    if (!at) return kNever;
    if (at->allows & kMayFire) return yaw;
    float best = kNever, way = kTwoPi;
    bool backwards = true;
    const s32 count = mount->sectors.count, here = static_cast<s32>(at - mount->sectors.begin());
    for (const s32 step : {count - 1, 1}) {                               // one back, one on, around the ring
        for (s32 i = (here + step) % count; i != here && mount->sectors[i].allows & kMayTurn; i = (i + step) % count) {
            const Sector& s = mount->sectors[i];
            if (!(s.allows & kMayFire)) continue;
            const float left = gapBetween(yaw, s.yawMin), right = gapBetween(yaw, s.yawMax);
            if (backwards) {
                best = left <= right ? s.yawMin : s.yawMax;
                way = left <= right ? left : right;
            } else if (way > left && right >= left) best = s.yawMin;
            else if (way > right && left >= right) best = s.yawMax;
            break;
        }
        backwards = false;
    }
    return best == kNever || gapBetween(yaw, best) > most ? kNever : best;
}

// Cuts the new piece out of the sector that holds it; what is left to its sides keeps the old angles.
void cutSector(Mount* mount, const Sector* piece) {
    Array<Sector>& sectors = mount->sectors;
    s32 at = -1;
    for (s32 i = 0; i < sectors.count; ++i) if (sectors[i].holdsYaw(piece->yawMin) && sectors[i].holdsYaw(piece->yawMax)) at = i;
    if (at < 0) return;                                                   // overlaps two sectors: the game wrote to address 0 here
    const Sector old = sectors[at];
    if (gapBetween(old.yawMin, piece->yawMin) < kHalfDegree) sectors[at] = *piece;
    else {
        sectors[at].yawMax = piece->yawMin;
        insertSector(sectors, ++at, *piece);
    }
    const float end = sectors[at].yawMax;
    if (gapBetween(old.yawMax, end) < kHalfDegree) return;
    Sector rest = old;
    rest.yawMin = end;
    insertSector(sectors, at + 1, rest);
}

void addSector(Mount* mount, Sector* s) {
    if (s->yawMin == 0.0f && s->yawMax == 0.0f && s->pitchMin == 0.0f && s->pitchMax == 0.0f) return;                            // an empty line of the unit file
    constexpr float kTooNarrow = 0.01f;
    if (std::fabs(s->yawMin - s->yawMax) < kTooNarrow) {
        s->yawMin = wrapped(s->yawMin - kTooNarrow);
        s->yawMax = wrapped(s->yawMax + kTooNarrow);
    }
    s->yawMin = std::clamp(s->yawMin, -kAlmostPi, kAlmostPi);
    s->yawMax = std::clamp(s->yawMax, -kAlmostPi, kAlmostPi);
    if (!(s->yawMax >= s->yawMin)) {                                          // goes over the seam of the ring: two pieces
        const float end = s->yawMax;
        s->yawMax = kAlmostPi;
        cutSector(mount, s);
        s->yawMin = -kAlmostPi;
        s->yawMax = end;
    }
    cutSector(mount, s);
}

namespace {
Mount* construct(Mount* mount) {
    mount->table = exe::vtable::Mount;
    mount->users = 1;
    mount->unknown0C = mount->unknown0D = 0;
    mount->unknown10.construct();
    mount->unknown1C.construct();
    mount->unknown28.construct();
    mount->sectors = {};
    mount->frame = {{1, 0, 0}, 0, {0, 1, 0}, 0, {0, 0, 1}, 0, {0, 0, 0}, 1};
    mount->sectors.append({0, {}, -kAlmostPi, kAlmostPi, 0, 0}, Array<Sector>::Growth::kTwicePlusTwo);   // the full circle, nothing allowed (7F723D)
    return mount;
}
void destruct(Mount* mount) {
    mount->table = exe::vtable::Mount;
    game::release(mount->unknown8C.get());
    mount->unknown8C.address = 0;
    game::release(mount->sectors.items.get());                           // 7F7300 only frees the block: count and capacity stay
    mount->unknown28.destroy();
    mount->unknown1C.destroy();
    mount->unknown10.destroy();
    call(exe::fn::counted::end, mount);
}
void clearList(List<Counted<CountedObject>>* list) { list->clear(); }

x32::Rep rows[] = {
    {0x7F5960, "weapon_mounts", "holdsYaw", GAME_MEMBER(holdsYaw)},
    {0x7F5A10, "weapon_mounts", "cutSector", GAME_MEMBER(cutSector)},
    {0x7F6190, "weapon_mounts", "nearestFiringYaw", GAME_MEMBER(nearestFiringYaw)},
    {0x7F6840, "weapon_mounts", "sectorFor", GAME_MEMBER(sectorFor)},
    {0x7F6B10, "weapon_mounts", "addSector", GAME_MEMBER(addSector)},
    {0x7F7070, "weapon_mounts", "clearList", GAME_MEMBER(clearList)},
    {0x7F7110, "weapon_mounts", "construct", GAME_MEMBER(construct)},
    {0x7F7300, "weapon_mounts", "destruct", GAME_MEMBER(destruct)},
};
extern "C" const x32::Fn k3a_007F5A10 = GAME_MEMBER(cutSector); extern "C" void k3_007F5A10(x32::Cpu& c) { k3a_007F5A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F6B10 = GAME_MEMBER(addSector); extern "C" void k3_007F6B10(x32::Cpu& c) { k3a_007F6B10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7110 = GAME_MEMBER(construct); extern "C" void k3_007F7110(x32::Cpu& c) { k3a_007F7110(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace weapons::guns
