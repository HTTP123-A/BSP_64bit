// score_list.cpp - every group remembers how well each possible target scored; the debug screen and scripts read it.
#include "ai_objects.h"
#include <algorithm>

namespace game::ai {
static ScoreEntry* entryFor(ScoreList* list, const Group* target) {          // the end when it has none
    return std::find_if(list->entries, list->entries + list->count, [&](const ScoreEntry& entry) { return entry.target.get() == target; });
}
void removeScore(ScoreList* list, const Group* target) {
    ScoreEntry* const end = list->entries + list->count;
    ScoreEntry* const found = entryFor(list, target);
    if (found == end) return;
    std::copy(found + 1, end, found);
    --list->count;
}
static ScoreEntry entryOf(const Group* target, u32 unknownA0, const ScoreParts& score) {
    ScoreEntry entry{};
    for (int i = 0; i < 16; ++i) {
        entry.values[i] = score.parts[i].value;
        if (score.parts[i].name) strncpy(entry.names[i], score.parts[i].name.get(), sizeof entry.names[i] - 1);      // a longer name would run into the next one
    }
    entry.unknownA0 = unknownA0;
    setRef(entry.target, target);
    return entry;
}
// the best one first; a full list loses its worst entry
void insertScore(ScoreList* list, const Group* target, u32 unknownA0, const ScoreParts& score) {
    removeScore(list, target);
    const ScoreEntry entry = entryOf(target, unknownA0, score);
    ScoreEntry* const end = list->entries + list->count;
    ScoreEntry* const place = std::find_if(list->entries, end, [&](const ScoreEntry& other) { return !(other.values[0] >= entry.values[0]); });
    if (place == list->entries + kMostScores) return;
    const bool isFull = list->count == kMostScores;
    std::copy_backward(place, isFull ? end - 1 : end, isFull ? end : end + 1);
    std::copy_n(entry.values, 16, place->values);
    place->target = entry.target;
    place->isChosen = 0;
    place->unknownA0 = entry.unknownA0;
    for (int i = 0; i < 16; ++i)
        std::copy_n(entry.names[i], std::strlen(entry.names[i]) + 1, place->names[i]);
    if (!isFull) ++list->count;
}
void markChosen(ScoreList* list, const Group* target) {
    for (s32 i = 0; i < list->count; ++i)
        if (list->entries[i].target.get() == target) list->entries[i].isChosen = 1;
}

namespace {
x32::Rep rows[] = {
    {0xA2B8F0, "ai_rules", "removeScore", GAME_MEMBER(removeScore)},
    {0xA2B950, "ai_rules", "insertScore", GAME_MEMBER(insertScore)},
    {0xA2BCC0, "ai_rules", "markChosen", GAME_MEMBER(markChosen)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
