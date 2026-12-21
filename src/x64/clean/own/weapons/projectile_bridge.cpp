#include "shots/shots_types.h"
#include "projectile/projectile.h"
#include "projectile_identity.h"
#include "own/native64/marshal_projectile.h"
#include "own/shared/k3_direct.h"

namespace weapons::projectile {
using namespace game;
using namespace game::native64;
using shots::Flight;

namespace {
Owners<Projectile>& projectiles() {
    static Owners<Projectile> owners;
    return owners;
}

struct Marshal : ProjectileMarshal {
    static bool live(u32 self, Check& check) { return projectile::live(self, check); }
    static bool importFrom(const Flight& from, Projectile& to, Check& check) {
        to.shell = const_cast<Flight*>(&from);
        return ProjectileMarshal::importFrom(from, to, check);
    }
};

template<int Offset> bool embedded(u32 self, Check& check, std::vector<u32>& found) {
    const auto at = static_cast<std::int64_t>(self) + Offset;
    if (!self || at <= 0 || at > UINT32_MAX) return check.fail("Projectile body", self, "has no shot");
    const auto address = static_cast<u32>(at);
    if (!live(address, check)) return false;
    const auto* shot = reinterpret_cast<const Flight*>(static_cast<std::uintptr_t>(address));
    if constexpr (Offset < 0) {
        if (!check.pointer(self, sizeof(u32), "Projectile step")) return false;
        if (address - shot->entity.address != bombOffset) return check.fail("Projectile step", self, "is not a bomb step");
    } else if (shot->entity.address != self) return check.fail("Projectile body", self, "does not hold this shot");
    found.push_back(address);
    return true;
}

const bool twins = registerTwin<Flight, Projectile, Marshal, projectiles>()
    && registerThrough<Flight, Projectile, Marshal, projectiles, embedded<bulletOffset>>("bullet")
    && registerThrough<Flight, Projectile, Marshal, projectiles, embedded<bombOffset>>("bomb")
    && registerThrough<Flight, Projectile, Marshal, projectiles, embedded<planeOffset>>("plane")
    && registerThrough<Flight, Projectile, Marshal, projectiles, embedded<-static_cast<int>(sizeof(Flight))>>("step");
}

void begin(Flight* shot) {
    auto& owner = *projectiles().make(shellAddress(shot));
    owner.shell = shot;
    // Construction clears the flag but leaves the six words alone.
    std::memcpy(owner.aim, shot->oldAim, sizeof owner.aim);
    shot->table = exe::vtable::ShotPart;
    shot->waterTrail.address = shot->airTrail.address = 0;
    shot->launcher.begin(exe::vtable::TargetWatcher);
    shot->owner.begin(exe::vtable::TargetWatcher);
    shot->launcherId = 0;
    shot->entity.address = 0;
    shot->shooterKind = 19;
    shot->side = shot->player = -1;
    shot->hitAnything = shot->isInWater = shot->hasTrail = 0;
    shot->showsImpact = 1;
    shot->trailPlace = {0, 0, 0};
    owner.setDamage(1.0f);
}

Projectile& of(Flight* shot) {
    return *projectiles().adopt(shellAddress(shot), [shot](Projectile& owner) {
        Check check;
        if (!live(shellAddress(shot), check) || !Marshal::importFrom(*shot, owner, check)) ownerStop(check.why, shot);
    });
}
const Projectile& of(const Flight* shot) { return of(const_cast<Flight*>(shot)); }

void bridge::endObservers(Flight& shot) {
    shot.table = exe::vtable::ShotPart;
    shots::endWatcher(&shot.owner);
    shots::endWatcher(&shot.launcher);
}

void bridge::releaseTrails(Flight& shot) {
    for (auto* slot : {&shot.airTrail, &shot.waterTrail}) {
        if (!*slot) continue;
        // The last user can still see the slot while the effect ends.
        auto held = *slot;
        held.set(nullptr);
        slot->address = 0;
    }
}

namespace {
void endShotPart(Flight* shot) {
    of(shot).end();
    projectiles().drop(shellAddress(shot));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ProjectileShot_Destruct), "weapon_projectile", "endShotPart", entryOf<x32::CC_THISCALL, &endShotPart>()},
};
extern "C" const x32::Fn k3a_006E25A0 = entryOf<x32::CC_THISCALL, &endShotPart>();
extern "C" void k3_006E25A0(x32::Cpu& c) { k3a_006E25A0(c); }
const bool installed = game::install(rows);
}
}
