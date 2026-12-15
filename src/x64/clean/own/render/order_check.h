// order_check.h - switch render_scene_check: counts whether the order of the entries still holds where the game would sort again. Costs time; only for test runs.
#pragma once
#include <map>
#include <string>
#include "entries.h"

namespace game::render {
class OrderCheck {
public:
    struct Counts {
        u64 lists, entries, equalPairs, samePairs, exchanged;             // same: of one section of one model; exchanged: the other way round than in the last picture
        u64 otherPlaces, wrongPlaces;                                     // where the game's sort puts another entry; wrong: one with another key
        u64 passes, changedKeys, changedLists, outOfOrder, notANumber;
    };
    explicit OrderCheck(const char* name) : name_(name) {}
    static bool isOn();
    void beforeSort(const Batch& batch, s32 kind);                        // the list as it came
    void afterSort(const Batch& batch, s32 kind);                         // against the game's own sort of the same list, and against the last picture
    void beforeLaterPass(const Batch& batch, s32 kind);                   // what would a new sort change now
    void endPicture(std::string_view label);                              // lines in the log every 300 pictures
    const Counts& counts(s32 kind) const { return counts_[kind]; }
private:
    const char* name_;
    struct Seen { Ref<Entry> entry; u64 key; u32 section, model; };
    static void look(std::vector<Seen>& seen, const Batch& batch, s32 kind);
    void compareWithGame(s32 kind);
    void countEqualPairs(s32 kind);
    std::vector<Ref<Entry>> unsorted_;
    std::vector<Seen> sorted_[2], now_;
    std::vector<u64> pairs_[2];                                           // equal neighbours of the last picture, by section and model
    Counts counts_[2] = {};
    std::map<std::string, u64, std::less<>> entriesOf_;                  // by the name of the picture: how much is drawn for what
    u32 pictures_ = 0;
};
}  // namespace game::render
