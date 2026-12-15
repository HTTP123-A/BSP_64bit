// FC (08/12, user decision through the coordinator, MOD\FEATURE_FC_SUB_2026-12-08.md part A): fire-control channels per ship.
// Portable core (no Lua): the DLL glue (msl_stepglue.h Fc*) feeds it from the staged smartweapons.lua (table SmartFc).
//   mode realistic (default): only ShipGuided missiles (SM, 5V55R / S-300F ...) take channels.
//     - launch: refused while the ship already guides `midcourse` missiles (0 = no limit);
//     - terminal phase (the SAM step, native only): a missile closer than SmartFc.terminalRange to its target asks for one
//       of the ship's `terminal` illuminator channels and keeps it until it is gone; without one it coasts on its last aim
//       point and its hit chance is lowered (SmartFc.coastHit). No kill, no waiting.
//     FireAndForget missiles (Harpoon, Tomahawk, Kh-55, P-700 / P-1000, Kalibr, AAM) are limited only by the launch rate
//     and the tubes, as before.
//   mode budget (arcade option): every missile in flight costs its weight (SmartFc.weight[class], default 1), guided or
//     not; a launch is refused when the ship's `budget` would be exceeded. Terminal channels as in realistic.
// A missile that is not reported for `expire` s (dead, gone) gives its channels back. Keys: lua_tonumber of the ID.
// Guidance laws are not touched here.
#pragma once
#include <cstdint>

namespace msl {

enum FcMode : int { kFcRealistic = 0, kFcBudget = 1 };

struct FcShipCfg {
    double terminal = 0;    // illuminator channels (missiles in the terminal phase at once); 0 = no limit
    double midcourse = 0;   // guided missiles in flight at once; 0 = no limit
    double budget = 0;      // budget mode: total weight in flight; 0 = no limit
};

struct FcUse { int guided = 0, terminal = 0, shots = 0; double weight = 0; };

class FcManager {
public:
    static constexpr int kMaxShots = 256;
    struct Shot {
        double key = 0, ship = 0, weight = 1, terminalCap = 0, seen = 0;
        bool used = false, guided = false, terminal = false;
    };

    double expire = 1.5;   // s without a report before a missile's channels are free again
    uint32_t refused = 0, coasting = 0, granted = 0;

    void Reset() { for (auto& s : shots_) s = Shot{}; refused = coasting = granted = 0; }

    // what the ship uses now (stale missiles dropped first)
    FcUse Use(double ship, double now) {
        Expire(now);
        FcUse u;
        for (auto& s : shots_) {
            if (!s.used || s.ship != ship) continue;
            ++u.shots;
            u.weight += s.weight;
            if (s.guided) ++u.guided;
            if (s.terminal) ++u.terminal;
        }
        return u;
    }

    // may the ship launch one more missile of this kind? `limit` = the limit that applies (for "FC n/m"), 0 = none
    bool CanLaunch(double ship, const FcShipCfg& c, int mode, bool guided, double weight, double now, FcUse& u, double& limit) {
        u = Use(ship, now);
        limit = 0;
        bool ok = true;
        if (mode == kFcBudget) {
            limit = c.budget;
            ok = c.budget <= 0 || u.weight + weight <= c.budget + 1e-9;
        } else if (guided) {
            limit = c.midcourse;
            ok = c.midcourse <= 0 || u.guided < c.midcourse;
        }
        if (!ok) ++refused;
        return ok;
    }

    // a launched missile (realistic mode: guided ones only need to be recorded; budget mode: all)
    void Launched(double ship, double key, bool guided, double weight, double terminalCap, double now) {
        Shot* s = Find(key);
        if (!s) s = Free(now);
        *s = Shot{};
        s->used = true;
        s->key = key; s->ship = ship; s->guided = guided; s->weight = weight; s->terminalCap = terminalCap; s->seen = now;
    }

    void Seen(double key, double now) { Expire(now); if (Shot* s = Find(key)) s->seen = now; }   // expire first (Codex review 08/12)

    // the missile is in its terminal phase: true = it has (or now gets) an illuminator channel. Unknown missiles (launched
    // before FC, or with no launcher ship) are always guided.
    bool Terminal(double key, double now) {
        Expire(now);
        Shot* s = Find(key);
        if (!s) return true;
        s->seen = now;
        if (s->terminal || !s->guided || s->terminalCap <= 0) return true;
        int inUse = 0;
        for (auto& o : shots_) if (o.used && o.ship == s->ship && o.terminal) ++inUse;
        if (inUse < s->terminalCap) { s->terminal = true; ++granted; return true; }
        ++coasting;
        return false;
    }

    void Release(double key) { if (Shot* s = Find(key)) *s = Shot{}; }

    const Shot* Get(double key) const {
        for (auto& s : shots_) if (s.used && s.key == key) return &s;
        return nullptr;
    }

private:
    Shot shots_[kMaxShots];
    Shot* Find(double key) {
        for (auto& s : shots_) if (s.used && s.key == key) return &s;
        return nullptr;
    }
    Shot* Free(double now) {
        Expire(now);
        Shot* oldest = &shots_[0];
        for (auto& s : shots_) {
            if (!s.used) return &s;
            if (s.seen < oldest->seen) oldest = &s;
        }
        return oldest;   // full: the one not seen for longest
    }
    void Expire(double now) {
        for (auto& s : shots_)
            if (s.used && (now - s.seen > expire || now + 1.0 < s.seen)) s = Shot{};   // gone, or game time went back
    }
};

}  // namespace msl
