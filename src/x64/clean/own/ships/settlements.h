#pragma once
// settlements.h - what each landing craft on the beach remembers of its way from the water to its rest. The craft move in jobs of the FrameJobPool, several
// at once (step_jobs.cpp moveWave): one lock for the list. A remembered value stays in its place while others come and go (a node of the map), and only
// the craft's own job uses it, so it is used without the lock.
#include <mutex>
#include <unordered_map>
#include <utility>

namespace ships {
template <class Craft, class Value> class Settlements {
    std::mutex lock;
    std::unordered_map<const Craft*, Value> all;
public:
    Value* find(const Craft* craft) { const std::lock_guard hold(lock); const auto it = all.find(craft); return it == all.end() ? nullptr : &it->second; }
    Value* remember(const Craft* craft, Value value) { const std::lock_guard hold(lock); return &all.insert_or_assign(craft, std::move(value)).first->second; }
    void forget(const Craft* craft) { const std::lock_guard hold(lock); all.erase(craft); }
    void clear() { const std::lock_guard hold(lock); all.clear(); }
};
}  // namespace ships
