// order_check.cpp - counts for the claim "one sort for a picture is enough": keys that change between the passes, equal entries that change places.
#include "order_check.h"

namespace game::render {
bool OrderCheck::isOn() { static const bool on = x32::rep_on("render_scene_check"); return on; }
void OrderCheck::look(std::vector<Seen>& seen, const Batch& batch, s32 kind) {
    seen.clear();
    for (s32 i = 0; i < batch.entries.count; ++i) {
        const Ref<Entry> entry = batch.entries[i];
        Entry copy = *entry.get();                                        // the sort writes into the entry, the check must not
        if (kind == kSolid) setOrder(copy);
        seen.push_back({entry, keyOf(copy, kind), entry->section.address, entry->model.address});
    }
}
void OrderCheck::beforeSort(const Batch& batch, s32) {
    unsorted_.clear();
    for (s32 i = 0; i < batch.entries.count; ++i) unsorted_.push_back(batch.entries[i]);
}
void OrderCheck::afterSort(const Batch& batch, s32 kind) {
    if (!isSorted(kind)) { sorted_[kind].clear(); return; }
    look(sorted_[kind], batch, kind);
    Counts& counts = counts_[kind];
    ++counts.lists;
    counts.entries += sorted_[kind].size();
    for (const Seen& seen : sorted_[kind]) counts.notANumber += seen.entry->distance != seen.entry->distance;
    compareWithGame(kind);
    countEqualPairs(kind);
}
void OrderCheck::compareWithGame(s32 kind) {                              // needs render_sort=0, or it compares our sort with ours
    const u32 count = static_cast<u32>(unsorted_.size());
    if (count < 2 || count != sorted_[kind].size()) return;
    auto* list = static_cast<Ref<Entry>*>(allocate(4 * count));
    std::copy(unsorted_.begin(), unsorted_.end(), list);
    callRegisters(::game::exe::fn::render::sort, list, list + count, {count, kind == kSolid ? ::game::exe::fn::render::byOrder : ::game::exe::fn::render::byDistance});
    for (u32 i = 0; i < count; ++i) {
        const Seen& ours = sorted_[kind][i];
        if (ours.entry.address == list[i].address) continue;
        ++counts_[kind].otherPlaces;
        counts_[kind].wrongPlaces += ours.key != keyOf(*list[i].get(), kind);
    }
    release(list);
}
void OrderCheck::countEqualPairs(s32 kind) {
    const auto nameOf = [](const Seen& a, const Seen& b) { return (static_cast<u64>(a.section ^ a.model * 0x9E3779B1u) << 32) | (b.section ^ b.model * 0x9E3779B1u); };
    std::vector<u64> pairs;
    const std::vector<Seen>& list = sorted_[kind];
    for (size_t i = 1; i < list.size(); ++i) {
        if (list[i].key != list[i - 1].key) continue;
        ++counts_[kind].equalPairs;
        const u64 name = nameOf(list[i - 1], list[i]);
        const u64 turned = name << 32 | name >> 32;
        if (name == turned) { ++counts_[kind].samePairs; continue; }
        counts_[kind].exchanged += std::binary_search(pairs_[kind].begin(), pairs_[kind].end(), turned);
        pairs.push_back(name);
    }
    std::sort(pairs.begin(), pairs.end());
    pairs_[kind].swap(pairs);
}
void OrderCheck::beforeLaterPass(const Batch& batch, s32 kind) {
    if (!isSorted(kind)) return;
    look(now_, batch, kind);
    const std::vector<Seen>& before = sorted_[kind];
    Counts& counts = counts_[kind];
    ++counts.passes;
    for (size_t i = 1; i < now_.size(); ++i) counts.outOfOrder += now_[i].key < now_[i - 1].key;
    if (now_.size() != before.size()) { ++counts.changedLists; return; }
    for (size_t i = 0; i < now_.size(); ++i) {
        if (now_[i].entry.address != before[i].entry.address) { ++counts.changedLists; return; }
        counts.changedKeys += now_[i].key != before[i].key;
    }
}
void OrderCheck::endPicture(std::string_view label) {
    constexpr u32 kEvery = 300;
    entriesOf_[std::string(label)] += sorted_[kSolid].size() + sorted_[kClear].size();
    if (++pictures_ % kEvery != 0) return;
    std::string names;
    for (const auto& [name, entries] : entriesOf_) names += " " + name + "=" + std::to_string(entries);
    x32::glog("render_scene_check, entries by picture:%s", names.c_str());
    for (s32 kind : {kSolid, kClear}) {
        const Counts& c = counts_[kind];
        x32::glog("render_scene_check %s %s: pictures %u, lists %llu, entries %llu; later passes %llu: keys changed %llu, lists changed %llu, out of order %llu; game's sort: other places %llu, with another key %llu; equal neighbours %llu, same thing twice %llu, exchanged since the last picture %llu; distance not a number %llu",
                  name_, kind == kSolid ? "solid" : "clear", pictures_, c.lists, c.entries, c.passes, c.changedKeys, c.changedLists, c.outOfOrder, c.otherPlaces, c.wrongPlaces,
                  c.equalPairs, c.samePairs, c.exchanged, c.notANumber);
    }
}
}  // namespace game::render
