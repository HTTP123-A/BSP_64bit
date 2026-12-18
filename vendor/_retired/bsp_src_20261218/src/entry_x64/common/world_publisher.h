// world_publisher.h - C1 mirror: the worker-side bookkeeping of a frame (claude2 world64_1412, 14/12/2026). CHUA THU in game.
// After the gather filled rows [0, count) (key, kindFlags, classId, parent, pose, vel, hp, hpMax, spin, dive), Finish() gives every row its
// serial (identity = key + serial), writes the create / destroy events against the previous frame and the change mask.
// Knows nothing of the exe: used by the DLL (dll\features\world_publish.cpp) and by the offline tests (tests\world), x86 and x64.
// No heap, no locks: one instance, one thread. ~128 KB.
#pragma once
#include "world_link.h"

namespace wlink {

class Publisher {
public:
    static constexpr uint32_t kSetCap = 2 * kCap;   // power of two; compacted when half full, so probes stay short

    // prev = the previous frame as published (its slot in the section; the worker wrote it, BSP.exe only reads it), or nullptr when the
    // last attempt was not published: then every row counts as changed. Rows of prev are found through prevRow_ (no copies kept here).
    void Finish(Frame& f, uint32_t count, WorldHeader& h, const Frame* prev) {
        const uint32_t mark = ++frames_;               // 1, 2, ... (0 = never seen)
        uint32_t nc = 0, nd = 0;
        for (uint32_t i = 0; i < count; i++) {
            const uint32_t k = f.key[i];
            uint32_t s = Find(k);
            if (s == kSetCap || !serial_[s]) {         // new key, or an address freed earlier and reused by a new object now
                if (s == kSetCap) {
                    if (used_ >= kSetCap / 2) { Compact(mark - 1); }
                    s = Insert(k);
                }
                serial_[s] = serialNext_++; if (!serialNext_) serialNext_ = 1;
                f.chg[i] = kChgAll;
                if (nc < kEventCap) f.created[nc++] = i; else h.eventsLost = h.eventsLost + 1;
            } else if (!prev || mark_[s] != mark - 1) {
                f.chg[i] = kChgAll;
            } else {
                const uint32_t j = prevRow_[s];
                uint32_t c = 0;
                if (memcmp(prev->pose[j], f.pose[i], 48)) c |= kChgPose;
                if (memcmp(prev->vel[j], f.vel[i], 12) || memcmp(prev->spin[j], f.spin[i], 12)) c |= kChgVel;
                if (memcmp(&prev->hp[j], &f.hp[i], 4) || memcmp(&prev->hpMax[j], &f.hpMax[i], 4)) c |= kChgHp;
                if (prev->kindFlags[j] != f.kindFlags[i] || prev->classId[j] != f.classId[i] || memcmp(prev->dive[j], f.dive[i], 8)) c |= kChgInfo;
                if (prev->parent[j] != f.parent[i]) c |= kChgParent;
                f.chg[i] = c;
            }
            f.serial[i] = serial_[s];
            mark_[s] = mark; prevRow_[s] = i;
        }
        for (uint32_t s = 0; s < kSetCap; s++) {      // seen last frame, not in this one = destroyed
            if (!key_[s] || !serial_[s] || mark_[s] != mark - 1) continue;
            if (nd < kEventCap) { f.destroyed[nd] = key_[s]; f.destroyedSerial[nd] = serial_[s]; nd++; } else h.eventsLost = h.eventsLost + 1;
            serial_[s] = 0;                            // gone: stays in the table (no tombstones); a comeback gets a new serial
        }
        f.h.count = count; f.h.createCount = nc; f.h.destroyCount = nd;
    }
    // a frame that could not be published (fault, over cap): the next Finish must still diff against the last PUBLISHED frame
    // -> nothing to do: marks only move in Finish.
    uint32_t Live() const { uint32_t n = 0; for (uint32_t s = 0; s < kSetCap; s++) n += key_[s] && serial_[s] && mark_[s] == frames_; return n; }

private:
    static uint32_t Hash(uint32_t k) { return (k >> 2) * 2654435761u; }
    uint32_t Find(uint32_t k) const {
        for (uint32_t i = Hash(k) & (kSetCap - 1), n = 0; n < kSetCap; i = (i + 1) & (kSetCap - 1), n++) {
            if (key_[i] == k) return i;
            if (!key_[i]) return kSetCap;
        }
        return kSetCap;
    }
    uint32_t Insert(uint32_t k) {
        for (uint32_t i = Hash(k) & (kSetCap - 1);; i = (i + 1) & (kSetCap - 1)) if (!key_[i]) { key_[i] = k; used_++; return i; }
    }
    // rebuild without the keys that are gone (serial 0) or were last seen before keepFrom; rows of THIS frame (mark == frames_)
    // are kept too, so a compaction in the middle of Finish loses nothing
    void Compact(uint32_t keepFrom) {
        static uint32_t k2[kSetCap], s2[kSetCap], m2[kSetCap], r2[kSetCap];   // static: never on the stack
        memset(k2, 0, sizeof k2); memset(s2, 0, sizeof s2); memset(m2, 0, sizeof m2);
        uint32_t used = 0;
        for (uint32_t i = 0; i < kSetCap; i++) {
            if (!key_[i] || !serial_[i] || mark_[i] < keepFrom) continue;
            uint32_t j = Hash(key_[i]) & (kSetCap - 1);
            while (k2[j]) j = (j + 1) & (kSetCap - 1);
            k2[j] = key_[i]; s2[j] = serial_[i]; m2[j] = mark_[i]; r2[j] = prevRow_[i]; used++;
        }
        memcpy(key_, k2, sizeof key_); memcpy(serial_, s2, sizeof serial_); memcpy(mark_, m2, sizeof mark_); memcpy(prevRow_, r2, sizeof prevRow_);
        used_ = used;
    }
    uint32_t key_[kSetCap] = {}, serial_[kSetCap] = {}, mark_[kSetCap] = {}, prevRow_[kSetCap] = {};
    uint32_t used_ = 0, frames_ = 0, serialNext_ = 1;
};

}  // namespace wlink
