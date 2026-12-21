#include "gun_owner/gun.h"
#include "guns/guns_types.h"
#include <unordered_set>
#include "own/exe/addresses.h"
#include "own/native64/marshal_gun.h"

namespace weapons::gun {
namespace {
using namespace game;
using namespace game::native64;
using Address = std::uint32_t;
namespace vt = game::exe::vtable;

// All variants share the base up to the end of the steady effect.
struct GunShell {
    Address table;
    std::uint8_t unknown004[0x310 - 4];
    Address tick;
    std::uint8_t unknown314[0x420 - 0x314];
    std::int32_t oldOrderSteps;
    Address decisionTable, decisionOwner;
    std::uint8_t unknown42C[0x478 - 0x42C];
    float oldTriggerPause;
    Address steadyEffect;
};
static_assert(offsetof(GunShell, tick) == 0x310 && offsetof(GunShell, decisionOwner) == 0x428);
Owners<Gun>& gunOwners() {
    static Owners<Gun> owners;
    return owners;
}

struct Marshal : GunMarshal {
    static bool matches(Address body, Address tick) {
        struct Tables { Address body, tick; };
        static constexpr Tables types[] = {
            {vt::Gun, vt::Gun_at310}, {vt::FixedGun, vt::FixedGun_at310},
            {vt::TurningGun, vt::TurningGun_at310}, {vt::RapidTurningGun, vt::RapidTurningGun_at310},
            {vt::SingleTurningGun, vt::SingleTurningGun_at310}, {vt::DepthChargeRack, vt::DepthChargeRack_at310},
            {vt::BombRack, vt::BombRack_at310}, {vt::MultipleBombRack, vt::MultipleBombRack_at310},
            {vt::Catapult, vt::Catapult_at310},
        };
        for (const auto& t : types) if (body == t.body && (!tick || tick == t.tick)) return true;
        return false;
    }
    static bool live(Address self, Check& check) {
        if (!self || (self & 3) || self > UINT32_MAX - (sizeof(GunShell) - 1))
            return check.fail("Gun", self, "is not a gun address");
        if (!check.pointer(self, sizeof(GunShell), "Gun")) return false;
        const auto& gun = *reinterpret_cast<const GunShell*>(static_cast<std::uintptr_t>(self));
        if (gun.decisionTable != vt::ShotDecision || gun.decisionOwner != self)
            return check.fail("Gun", self, "has no matching shot decision");
        if (gun.tick && matches(gun.table, gun.tick)) return true;
        return check.fail("Gun", self, "has no matching tick part");
    }
};

template<Address Offset> bool fromPart(Address self, Check& check, std::vector<Address>& found) {
    if (self <= Offset) return check.fail("Gun part", self, "has no body");
    const Address body = self - Offset;
    if (!Marshal::live(body, check)) return false;
    found.push_back(body);
    return true;
}

template<class T> const T* view(Address self, Address bytes, Check& check) {
    if (!self || (self & 3) || self > UINT32_MAX - (bytes - 1)) {
        check.fail("Gun holder", self, "is not an object address");
        return nullptr;
    }
    if (!check.pointer(self, bytes, "Gun holder")) return nullptr;
    return reinterpret_cast<const T*>(static_cast<std::uintptr_t>(self));
}

template<int Offset> bool fromCrew(Address self, Check& check, std::vector<Address>& found) {
    const auto* crew = view<std::uint8_t>(self, Offset + sizeof(Address), check);
    if (!crew) return false;
    Address body;
    std::memcpy(&body, crew + Offset, sizeof body);
    if (!body) return true;                                                   // a crew without a gun: the steps ask for it, and nothing is to be taken over
    return fromPart<0>(body, check, found);
}

bool unitGuns(Address self, Check& check, std::vector<Address>& found) {
    const auto* unit = view<guns::Entity>(self, offsetof(guns::Entity, firstChild) + sizeof(Address), check);
    if (!unit) return false;
    std::unordered_set<Address> seen;
    for (auto at = unit->firstChild.address; at;) {
        if (!seen.insert(at).second) return check.fail("Unit child", at, "appears twice");
        const auto* child = view<guns::Entity>(at, offsetof(guns::Entity, next) + sizeof(Address), check);
        if (!child) return false;
        if (Marshal::matches(child->table, 0) && !fromPart<0>(at, check, found)) return false;
        at = child->next.address;
    }
    return true;
}

bool depthCharges(Address self, Check& check, std::vector<Address>& found) {
    const auto* unit = view<guns::Unit>(self, offsetof(guns::Unit, allGuns), check);
    if (!unit) return false;
    std::unordered_set<Address> seen;
    for (int category : {8, 9}) {
        for (auto at = unit->guns[category].first.address; at;) {
            if (!seen.insert(at).second) return check.fail("Gun list", at, "repeats a node");
            const auto* node = view<guns::GunNode>(at, sizeof(guns::GunNode), check);
            if (!node || !fromPart<0>(node->item.address, check, found)) return false;
            at = node->next.address;
        }
    }
    return true;
}

const bool twins = registerTwin<GunShell, Gun, Marshal, gunOwners>()
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromPart<offsetof(GunShell, tick)>>("tick")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromPart<16>>("at10")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromPart<36>>("at24")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromCrew<88>>("crew58")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromCrew<92>>("crew5C")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, fromCrew<104>>("crew68")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, unitGuns>("unitGuns")
    && registerThrough<GunShell, Gun, Marshal, gunOwners, depthCharges>("depthCharges");
}

void begin(void* shell) { gunOwners().make(shellAddress(shell)); }
void end(void* shell) { gunOwners().drop(shellAddress(shell)); }
Gun& of(const void* shell) {
    const Address address = shellAddress(shell);
    return *gunOwners().adopt(address, [=](Gun& gun) {
        Check check;
        if (!Marshal::live(address, check) || !Marshal::importFrom(*static_cast<const GunShell*>(shell), gun, check))
            ownerStop(check.why, shell);
    });
}
}
