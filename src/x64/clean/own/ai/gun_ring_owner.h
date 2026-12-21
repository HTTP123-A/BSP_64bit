#pragma once
#include "gun_ring.h"
#include "own/native64/marshal_gun_ring.h"
#include "own/native64/marshal_ring_slot.h"
#include "own/native64/marshal_threat.h"
#include "own/native64/marshal_range_curve.h"

namespace game::ai {
struct RingMarshal : native64::GunRingMarshal {
    static bool importFrom(const GunRing& from, FireControl& to, native64::Check& check) {
        if (!GunRingMarshal::importFrom(from, to, check)) return false;
        for (int i = 0; i < GunRing::kSlots; ++i)
            if (!native64::RingSlotMarshal::importFrom(from.slots[i], to.slots[i], check)) return false;
        return true;
    }
    static void exportTo(const FireControl& from, GunRing& to) {
        GunRingMarshal::exportTo(from, to);
        for (int i = 0; i < GunRing::kSlots; ++i)
            native64::RingSlotMarshal::exportTo(from.slots[i], to.slots[i]);
    }
};

// Translated callers can replace the whole state between calls. Keep the owner
// through the complete calculation and publish it before giving control back.
template<class Shell, class Native, class Marshal> class FightWork {
    Shell* shell;
    u32 address;
public:
    static Owners<Native>& owners() {
        static Owners<Native> pool;
        return pool;
    }
    Native* value;
    explicit FightWork(Shell* source) : shell(source), address(native64::shellAddress(source)) {
        value = owners().adopt(address, [source](Native& owner) {
            native64::Check check;
            if (!Marshal::importFrom(*source, owner, check)) ownerStop(check.why, source);
        });
        if constexpr (std::is_same_v<Native, FireControl>) {
            value->shell = source;
            ++value->users;
        }
    }
    FightWork(const FightWork&) = delete;
    FightWork& operator=(const FightWork&) = delete;
    ~FightWork() {
        // A clearance probe borrows its parent ring during a heading search.
        if constexpr (std::is_same_v<Native, FireControl>) {
            if (--value->users) return;
        }
        Marshal::exportTo(*value, *shell);
        owners().drop(address);
    }
    static bool registerRows() { return native64::registerTwin<Shell, Native, Marshal, owners>(); }
};
using RingWork = FightWork<GunRing, FireControl, RingMarshal>;
using SlotWork = FightWork<RingSlot, HeadingScore, native64::RingSlotMarshal>;
using ThreatWork = FightWork<Threat, ThreatTrack, native64::ThreatMarshal>;
using CurveWork = FightWork<RangeCurve, ranges::DamageProfile, native64::RangeCurveMarshal>;
}  // namespace game::ai
