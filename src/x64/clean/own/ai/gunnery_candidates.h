// gunnery_candidates.h - the targets one weapon category of a unit may shoot at, in the order in which its guns try them (last = first choice).
// The exe keeps them on its stack: order[80] and right behind it candidate[80], without a test. Target 81 writes a number of the order over the pointer
// of candidate 0, and the next comparison reads address number + C4 (USN05 20/12: 2E + C4 = F2). Here both lists grow.
#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

namespace game::ai {
template <class Target> struct GunneryCandidate { Target* target; float distance; };
template <class Target> class GunneryCandidates {
    static constexpr size_t kOfTheExe = 80;
    std::vector<GunneryCandidate<Target>> candidates;
    std::vector<int32_t> order;
public:
    GunneryCandidates() { candidates.reserve(kOfTheExe); order.reserve(kOfTheExe); }
    int32_t count() const { return static_cast<int32_t>(order.size()); }
    const GunneryCandidate<Target>& operator[](int32_t place) const { return candidates[order[place]]; }
    void clear() { candidates.clear(); order.clear(); }
    void add(Target* target, float distance) {                              // behind all others: the guns try it first
        order.push_back(count());
        candidates.push_back({target, distance});
    }
    template <class RankOf> void addRanked(Target* target, float distance, RankOf rankOf) {   // before the first one with a lower rank, or with the same rank and nearer
        const int32_t rank = rankOf(target);
        size_t place = 0;
        for (; place < order.size(); ++place) {
            const GunneryCandidate<Target>& other = candidates[order[place]];
            const int32_t otherRank = rankOf(other.target);
            if (rank > otherRank || (rank == otherRank && distance > other.distance)) break;
        }
        order.insert(order.begin() + place, count());
        candidates.push_back({target, distance});
    }
    // ours ([aa] spread, weapons/aa/aa_rules.h): the first n places again in the order of addRanked, but inside a rank by key (greater = tried
    // later, as the farther one before) instead of the distance; the places from n on (the director's target and its neighbours) stay
    template <class RankOf, class Key> void reorderFront(int32_t n, RankOf rankOf, Key key) {
        if (n > count()) n = count();
        if (n < 2) return;
        std::vector<int32_t> rank(candidates.size());
        std::vector<float> later(candidates.size());
        for (int32_t p = 0; p < n; ++p) {
            const int32_t c = order[p];
            rank[c] = rankOf(candidates[c].target);
            later[c] = key(candidates[c].target);
        }
        std::stable_sort(order.begin(), order.begin() + n, [&](int32_t a, int32_t b) { return rank[a] != rank[b] ? rank[a] > rank[b] : later[a] > later[b]; });
    }
    // ours ([ddshore], dd_shore.h): of the first n places (the ranked ones, before the director's target) those that `first` picks come before all
    // others, in the order they had. Returns how many
    template <class Pick> int32_t putFirst(int32_t n, Pick first) {
        if (n > count()) n = count();
        std::vector<int32_t> rest, picked;
        for (int32_t p = 0; p < count(); ++p) (p < n && first(candidates[order[p]].target) ? picked : rest).push_back(order[p]);
        rest.insert(rest.end(), picked.begin(), picked.end());
        order = rest;
        return static_cast<int32_t>(picked.size());
    }
};
}
