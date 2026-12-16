// planes_edges.h - the made-up world bent for single functions, so that the sides of their branches that chance hardly ever reaches are tested, too.
#pragma once
#include "planes_world.h"

namespace game::planes::test_world {
inline void placeAt(Unit* u, const Matrix& pose) {
    at<Matrix>(u, 0x74) = at<Matrix>(u, 0xCC) = pose;
    at<Matrix>(u, 0x110) = inverseOf(pose);
    at<u8>(u, 0xC8) = at<u8>(u, 0x10C) = 1;
}
inline void makeCrowd(Random& r) {                                           // many units near the plane that looks around
    World& w = *world;
    Thing* things[] = {&w.plane[0], &w.plane[1], &w.plane[2], &w.ship, &w.other, &w.part[0], &w.part[1], &w.part[2], &w.part[3], &w.squadron};
    const Vec3 middle = placeOf(planeAt(0));
    for (Thing* t : things) if (r.chance(60)) placeAt(unitOf(*t), Matrix::of({turnFromAngles(0, r.number(-3, 3), 0), middle + anyVec(r, r.chance(50) ? 400.0f : 1300.0f)}));
    for (int i = 0; i < kCrowd; ++i) {
        setRef(w.crowd[i].unit, unitOf(*things[r.below(10)]));
        w.crowd[i].previous.address = i + 1 < kCrowd ? addressOf(&w.crowd[i + 1]) : 0;
    }
    reinterpret_cast<ai::UnitChain*>(w.map)[7].last.address = r.chance(5) ? 0 : addressOf(&w.crowd[r.below(kCrowd)]);
    at<float>(w.neighbourhood, 0x88) = r.chance(30) ? r.number(-3, 0) : r.number(0.5f, 6);
    const bool isLong = r.chance(50);                                        // one unit many times, and others far behind in the list
    if (isLong) placeAt(squadron(), Matrix::of({turnFromAngles(0, 0, 0), middle + Vec3{20, 9, 20}}));
    for (u32 i = 0; i < 3; ++i) {
        auto& units = at<Array<Ref<Unit>>>(w.neighbourhood, 0x30 + 0x20 * i);
        setRef(units.items, w.manyNearby[i]); units.capacity = kCrowd; units.count = isLong ? kCrowd - r.below(8) : r.chance(50) ? r.below(4) : r.below(kCrowd);
        for (s32 k = 0; k < units.count; ++k) setRef(w.manyNearby[i][k], isLong && r.chance(95) ? squadron() : unitOf(*things[r.below(10)]));
    }
}
inline void makeEdges(u32 function, Plane* p, Random& r) {
    World& w = *world;
    FlightController& f = p->flight;
    auto* base = reinterpret_cast<AirBase*>(w.airOps[0]);
    const bool rare = r.chance(25);
    switch (function) {
    case 0x7F2EB0: case 0x7F2F90: if (rare) at<u32>(squadron(), 0x48) = addressOf(&w.part[0]); break;                                             // a squadron with parts
    case 0x7F44E0: if (rare) w.list.construct(); break;
    case 0x7DDBC0: case 0x7F10E0:
        setRef(w.nodes[1].previous, &w.nodes[2]); setRef(w.nodes[3].previous, &w.nodes[4]);
        for (int i = 0; i < 80; ++i) if (auto& last = reinterpret_cast<ai::UnitChain*>(w.map)[i].last; last && rare) last.address = r.chance(50) ? 0 : addressOf(&w.nodes[r.below(4)]);
        break;
    case 0x7E11D0: makeCrowd(r); break;
    case 0x7C18B0:
        if (rare) f.velocity = f.velocityBefore = Vec3{0, 0.01f, 0};
        if (r.chance(25)) placeAt(p, Matrix::of({{{1, 0, 0}, {0, 0, -1}, {0, 1, 0}}, {5, 50, 9}}));                                                // nose straight up
        if (r.chance(40)) p->heading = std::atan2(worldPose(p).turn().front.x, worldPose(p).turn().front.z) + r.number(-0.1f, 0.1f);
        break;
    case 0x7CA8A0: for (u32 place : {0x10u, 0x14u, 0x18u, 0x1Cu}) at<float>(w.tuning, place) = r.number(0.1f, 0.4f); at<s32>(p, 0x800) = r.below(3); p->rammed = r.chance(15); at<float>(p, 0x370) = rare ? 1.0f : -0.1f; break;
    case 0x7D9360: if (rare) w.cls[0].thrust = r.chance(50) ? 400.0f : -5.0f; break;
    case 0x7D7DA0: if (rare) f.plane.address = 0; break;
    case 0x7D9EE0: if (rare) f.cls.address = 0; break;
    case 0x7DB2C0: if (rare) f.cls.address = 0; if (r.chance(25)) f.plane.address = 0; if (r.chance(25)) p->cls.address = 0; break;
    case 0x6BC890: if (rare) base->deck.address = 0; break;
    case 0x6C6540: if (rare && base->ready.count) base->starting.address = (*base->ready.begin()).address; break;
    case 0x6C65B0: if (rare) base->slotCount = 0; for (Slot& s : w.slots) if (r.chance(30)) s.squadron.address = 0; break;
    case 0x6BF880: case 0x6C0750: case 0x6C0D20:
        if (!rare) break;
        for (Holder& h : w.holders) h.previous.address = h.next.address = 0;
        w.holderList.count = function == 0x6BF880 ? 1 : 0; w.holderList.first.address = w.holderList.last.address = function == 0x6BF880 ? addressOf(&w.holders[0]) : 0;
        global<HolderList>(::game::exe::var::planes::holders) = w.holderList;
        break;
    case 0x6C8800: if (rare) global<HolderList>(::game::exe::var::planes::holders) = {}; if (r.chance(30)) w.holders[1].base.address = 0; break;
    case 0x6C0840: case 0x6C45C0: case 0x6C46B0: case 0x6C5E20:
        at<float>(w.tuning, 0x500) = r.number(20, 1800);
        if (rare) at<s32>(&w.ship, 0x54) = 2;
        if (function == 0x6C0840 && r.chance(10)) global<HolderList>(::game::exe::var::planes::holders) = {};
        if (function == 0x6C0840 && r.chance(10)) w.holders[1].base.address = 0;
        break;
    case 0x6C7210: if (rare) base->slotCount = 0; break;
    case 0x6C7B10: w.stockDebt = static_cast<u32>(r.below(3)); for (Slot& s : w.slots) if (r.chance(60)) { s.cls.address = addressOf(&w.cls[r.below(2)]); s.state = r.chance(50) ? kSlotFree : kSlotFilled; } break;
    case 0x6CF3E0: if (rare) at<u32>(w.spot[0], 0x44) = 0; break;
    case 0x6CF730: if (rare) for (Vec3& v : w.points) v = {1, 2, 3}; if (r.chance(50)) at<u32>(&w.ship, 0x7AC) = 0; break;
    case 0x6CE910: if (rare) { at<u32>(w.spot[0], 0x34) = 0; at<u32>(w.spot[0], 0x38) = at<u32>(w.spot[0], 0x3C) = 0; } break;
    case 0x6D3F20: for (u32 i = 0; i < 6; ++i) at<Vec3>(&w.ship, 0x83C + 12 * i) = anyVec(r, 25); at<s32>(&w.ship, 0x884) = r.below(7); break;
    case 0x6BC5E0: at<float>(squadron()->type.get(), 0x268) = r.number(50, 900); break;
    case 0x6C5050: for (PlaneClass& c : w.cls) if (r.chance(30)) at<u32>(&c, 0x13C) = 0; break;
    case 0x7C6820:
        if (r.chance(40)) { p->isSelected = 0; at<u8>(p, 0xC25) = 0; at<u32>(p, 0xC20) = 0; }
        if (r.chance(50)) at<u8>(p, 0xC34) = 0;
        at<u8>(p, 0x520) = rare;
        break;
    case 0x7C5AC0: case 0x7C71E0: case 0x7C6F50: case 0x7CC2F0:
        if (r.chance(50)) at<u32>(p, 0xC08) = 0;
        if (function == 0x7C5AC0 && r.chance(60)) {                          // it flies close to its base
            p->state = kFlying; p->stateSeconds = r.number(0, 60); at<u8>(p, 0xC02) = 1; p->unknownC04 = -1; p->gearMode = 0; p->inWorld = 1; p->dead = p->dying = p->removed = 0; at<s32>(theGame(), 0x5D4) = 13; p->cls->hookOrWheels = 5;
            setRef(p->site, &w.site[0]); setRef(p->site->base, base); setRef(base->owner, unitOf(w.ship)); base->isClosed = 0;
            p->side = w.ship.words[0x50 / 4] & 1; at<s32>(&w.ship, 0x54) = p->side;
        }
        if (function == 0x7C71E0) posesAreOld = true;                        // the exe works the pose out at once, ours when somebody asks for it
        if (rare) { posesAreOld = true; p->poseIsFresh = 0; }
        if (r.chance(50)) f.localVelocity = {0, 0, r.number(0, 20)};
        if (function == 0x7C71E0 && r.chance(70)) p->cls->hookOrWheels = 5;
        if (function == 0x7CC2F0 && r.chance(50)) { placeAt(p, worldPose(p)); at<float>(p, 0x100) = at<float>(p, 0x74 + 0x34) = r.number(-4, 12); }
        break;
    default: break;
    }
}
}  // namespace game::planes::test_world
