// shot_inbox.h - how Missile shots pass from the threads that step rockets to the one thread that may run the game's Lua.
// The exe steps rockets in job wave 3 of the fixed step 875BB0 (FrameJobPool workers: StepJobWave3 -> BombProjectile_TickAdvance -> Rocket_AirStep)
// and runs smartweapons.lua only on the thread of the fixed step. The guidance of a Missile shot is Lua (missile_host.h stepShot), so:
//   rocket threads (any): announce() a launch, askStep() after an air step; they hold the inbox lock for a few stores and never touch Lua;
//   the Lua thread: claimLuaThread() once per fixed step, then takeLaunches() / takeSteps() and does the Lua work with the lock released.
// stepShot refuses to run on any other thread (onLuaThread). No game headers here so the offline test runs the exact same code.
#pragma once
#include <algorithm>
#include <atomic>
#include <cstdint>
#include <mutex>
#include <thread>

namespace weapons::missile {
// ---- the thread of the game's Lua: the one that runs the fixed step (B10.35 crashed in lua_pushstring called from a FrameJobPool worker)
inline std::atomic<std::thread::id>& luaThreadSlot() { static std::atomic<std::thread::id> id{}; return id; }
inline void claimLuaThread() { luaThreadSlot().store(std::this_thread::get_id(), std::memory_order_release); }
inline bool onLuaThread() { return luaThreadSlot().load(std::memory_order_acquire) == std::this_thread::get_id(); }
inline std::atomic<uint32_t>& refusedOffLuaThread() { static std::atomic<uint32_t> n{0}; return n; }   // stepShot calls from another thread

// a launch: the shot's Flight part (rocket + 310h), the unit numbers of who fired it and of its target (Actor+174h, 0 = none);
// outOfRange: the local player's own shot at a target it cannot reach (missile_reach.h): the HUD warns, the shot flies (owner 17/12)
// ordered: the local player's own trigger (its target is kept; others take the salvo plan's, missile_host.h launchTick)
// sam: a SAM (shared/salvo_plan.h isSam), for the count of what one ship guides (missile_flight.cpp guidedBy)
// side: the launcher's (0 Allied, 1 Axis), for the missiles of a side whose target is not chosen yet (missile_flight.cpp unbornOf)
// rail: the shot left an arm launcher whose rail was drawn at yaw (clockwise from the bow) / pitch (above the deck), degrees, the
// missile on it at x y z of the world (rail_arm_nodes.h)
struct RailDrawn { bool isArm = false; float yaw = 0.0f, pitch = 0.0f, x = 0.0f, y = 0.0f, z = 0.0f; };
// plane: a SAM's target as one plane (of a squadron the nearest), for the SAMs on their way to it (missile_flight.cpp committedOn)
struct LaunchRequest { uint32_t flight; int32_t owner, target; bool outOfRange = false; bool ordered = false; bool sam = false; int32_t side = -1; int32_t plane = 0; RailDrawn rail{}; };
// an air step: the rocket object, the fixed step it happened in (exe stepNumber; the Lua thread takes only the current one), its seconds
struct StepRequest { uint32_t rocket; uint32_t step; float seconds; };

template <int kCapacity> class ShotInbox {
public:
    // any thread. false = full (the request is dropped and counted; the shot flies on its motor)
    bool announce(uint32_t flight, int32_t owner, int32_t target, bool outOfRange = false, bool ordered = false, bool sam = false, int32_t side = -1,
                  int32_t plane = 0, const RailDrawn& rail = {}) {
        const std::lock_guard<std::mutex> guard(lock_);
        if (launchCount_ >= kCapacity) { dropped_.fetch_add(1, std::memory_order_relaxed); return false; }
        launches_[launchCount_++] = LaunchRequest{flight, owner, target, outOfRange, ordered, sam, side, plane, rail};
        return true;
    }
    // any thread. A rocket asked twice in one fixed step is one request with both times
    bool askStep(uint32_t rocket, uint32_t step, float seconds) {
        const std::lock_guard<std::mutex> guard(lock_);
        for (int i = 0; i < stepCount_; ++i)
            if (steps_[i].rocket == rocket && steps_[i].step == step) { steps_[i].seconds += seconds; return true; }
        if (stepCount_ >= kCapacity) { dropped_.fetch_add(1, std::memory_order_relaxed); return false; }
        steps_[stepCount_++] = StepRequest{rocket, step, seconds};
        return true;
    }
    // the Lua thread: everything waiting, oldest first; the inbox is empty afterwards
    // any thread: launches of `owner` (SAMs or the others) not yet taken by the fixed step
    int waitingBy(int32_t owner, bool sam) {
        const std::lock_guard<std::mutex> guard(lock_);
        int n = 0;
        for (int i = 0; i < launchCount_; ++i) n += launches_[i].owner == owner && launches_[i].sam == sam ? 1 : 0;
        return n;
    }
    // any thread: anti-ship launches of `side` not yet taken by the fixed step (their target is not chosen yet)
    int waitingOf(int32_t side) {
        const std::lock_guard<std::mutex> guard(lock_);
        int n = 0;
        for (int i = 0; i < launchCount_; ++i) n += launches_[i].side == side && !launches_[i].sam ? 1 : 0;
        return n;
    }
    // any thread: SAM launches of `side` at `plane` not yet taken by the fixed step
    int waitingAt(int32_t plane, int32_t side) {
        const std::lock_guard<std::mutex> guard(lock_);
        int n = 0;
        for (int i = 0; i < launchCount_; ++i) n += launches_[i].sam && launches_[i].side == side && launches_[i].plane == plane ? 1 : 0;
        return n;
    }
    // any thread: this rocket is destructed: nothing of it may be asked for or entered any more (rocket: the object, flight: its Flight part)
    void forget(uint32_t rocket, uint32_t flight) {
        const std::lock_guard<std::mutex> guard(lock_);
        launchCount_ = static_cast<int>(std::remove_if(launches_, launches_ + launchCount_, [flight](const LaunchRequest& r) { return r.flight == flight; }) - launches_);
        stepCount_ = static_cast<int>(std::remove_if(steps_, steps_ + stepCount_, [rocket](const StepRequest& r) { return r.rocket == rocket; }) - steps_);
    }
    int takeLaunches(LaunchRequest (&out)[kCapacity]) {
        const std::lock_guard<std::mutex> guard(lock_);
        const int n = launchCount_;
        for (int i = 0; i < n; ++i) out[i] = launches_[i];
        launchCount_ = 0;
        return n;
    }
    int takeSteps(StepRequest (&out)[kCapacity]) {
        const std::lock_guard<std::mutex> guard(lock_);
        const int n = stepCount_;
        for (int i = 0; i < n; ++i) out[i] = steps_[i];
        stepCount_ = 0;
        return n;
    }
    uint32_t dropped() const { return dropped_.load(std::memory_order_relaxed); }

private:
    std::mutex lock_;
    LaunchRequest launches_[kCapacity]{};
    StepRequest steps_[kCapacity]{};
    int launchCount_ = 0, stepCount_ = 0;
    std::atomic<uint32_t> dropped_{0};
};
}  // namespace weapons::missile
