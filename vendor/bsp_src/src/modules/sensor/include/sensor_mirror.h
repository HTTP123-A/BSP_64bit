// sensor_mirror.h - C1 readers (claude_sub world_readers, 14/12/2026): sensor positions from the world mirror, x64 side. CHUA THU in game.
// The DLL builds a plan on the main thread (that refreshes every dirty pose, 0x414DB0), then writes mirror frame `mirrorFrame`, then asks:
// the frame holds the very positions (+FCh / +104h) the exe's 0x8048A0 would read in these passes. The items come without positions: they
// are filled in here from the mirror, with the bearing atan2(dx, dz).
// The bearing must have the bits of the exe's CRT (_CIatan2 0xBF701A, stored as float). Both are within a few double ulps of the true
// angle, so they give the same float unless the double lies next to a float rounding boundary: then (and for NaN / inf / denormals) the
// item is answered SN_ATAN and the call runs in the DLL.
#pragma once
#include <chrono>
#include <cmath>
#include <vector>
#include "lg_sensor.h"
#include "../../../entry_x64/common/world_wait.h"

namespace lg {

constexpr uint32_t kSensorMirrorWaitUs = 1200;   // the adapter's budget_us is 3000

inline bool SensorBearing(float y, float x, float& out) {
    if (!std::isfinite(y) || !std::isfinite(x)) return false;
    const double r = ::atan2(double(y), double(x));
    if (r == 0.0) { out = float(r); return y == 0.0f; }          // +-0 for y = +-0; an underflow otherwise
    if (std::fabs(r) < 1.2e-38) return false;
    const double e = std::fabs(r) * 0x1p-49;                     // 8 to 16 double ulps
    out = float(r);
    return float(r - e) == float(r + e);
}

// positions of one item; 0 = ok, else SN_*
inline uint32_t SensorItemPos(const w64::World& w, const SensorItem& it, float& tx, float& tz, float& ox, float& oz) {
    uint32_t why = 0;
    const float* t = wacc::RowPos(w, it.tgtKey, why);
    if (!t) return why == wacc::kRowMissing ? SN_TGT_MISSING : SN_TGT_STALE;
    const float* o = wacc::RowPos(w, it.obsKey, why);
    if (!o) return why == wacc::kRowMissing ? SN_OBS_MISSING : SN_OBS_STALE;
    tx = t[0]; tz = t[2]; ox = o[0]; oz = o[2];
    return 0;
}

// v.item points into `store` afterwards
inline void SensorMirrorResolve(SensorPlanView& v, std::vector<SensorItem>& store, SensorMirrorSum& sum) {
    std::memset(&sum, 0, sizeof sum);
    sum.magic = kSensorMirrorMagic;
    const uint32_t n = v.h->nItems;
    store.assign(v.item, v.item + n);
    v.item = store.data();
    struct C { std::vector<SensorItem>* store; SensorMirrorSum* s; } c{&store, &sum};
    const wacc::FrameWait w = wacc::ReadFrame(v.h->mirrorFrame, kSensorMirrorWaitUs, [](const w64::World& world, void* p) {
        C& c = *static_cast<C*>(p);
        SensorMirrorSum& s = *c.s;
        const auto t0 = std::chrono::steady_clock::now();
        for (SensorItem& it : *c.store) {
            if (!(it.flags & SI_TABLE)) continue;
            ++s.items;
            float tx = 0, tz = 0, ox = 0, oz = 0, bearing = 0;
            uint32_t why = SensorItemPos(world, it, tx, tz, ox, oz);
            if (!why && (it.flags & SI_ARC) && !SensorBearing(tx - ox, tz - oz, bearing)) why = SN_ATAN;
            if (why) { ++s.noPos; ++s.why[why]; it.flags |= why << SI_NOPOS_SHIFT; }
            else { it.in.tx = tx; it.in.tz = tz; it.in.ox = ox; it.in.oz = oz; it.bearing = bearing; }
            if (why == SN_TGT_MISSING || why == SN_OBS_MISSING) {
                const uint32_t key = why == SN_TGT_MISSING ? it.tgtKey : it.obsKey;
                for (uint32_t& k : s.missKey) { if (!k) k = key; if (k == key) break; }
            }
        }
        s.lookupNs = uint32_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - t0).count());
    }, &c);
    sum.waitedUs = w.waitedUs;
    if (w.result == wacc::kFrameOk) return;
    const uint32_t why = w.result == wacc::kFrameNoMirror ? SN_NO_MIRROR : SN_LATE;
    for (SensorItem& it : store) {
        if (!(it.flags & SI_TABLE)) continue;
        ++sum.items; ++sum.noPos; ++sum.why[why];
        it.flags |= why << SI_NOPOS_SHIFT;
    }
}

}  // namespace lg
