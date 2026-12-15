// score_rows.h - the rows of the score table
#pragma once
#include "../gui_common.h"

namespace gui::powerup_markers {

// ---- virtual functions of a widget
inline void setRotation(const GuiWidget* w, float angle) { vcall<void, 0x44>(w, angle); }
inline int32_t widgetType(const GuiWidget* w) { return vcall<int32_t, 0x5C>(w); }
inline void setFrame(const GuiWidget* w, int32_t frame) { vcall<void, 0x88>(w, frame, 0, 1.0f); }      // picture / animation number, 0, speed 1 (guess)
inline void removeAndDestroyPage(const Ptr32<GuiWidget>& page) {
    void* const manager = guiManager();
    game::guiManagerRemoveAndDestroyPage(manager, static_cast<GuiWidget*>(page));
}

inline bool actionPressed(int32_t action) { return game::frontEndActionEdgeOrRepeat(theGame(), action); }

// ------------------------------------------------------------------------------------------------ score rows (std::vector<HudScoreRow>)
struct HudScoreRow { uint32_t unknown00[9]; };
static_assert(sizeof(HudScoreRow) == 0x24);
using ScoreRows = Vector<HudScoreRow>;

// signed distance in rows, as the game computes it
inline uint32_t rowsBetween(const HudScoreRow* from, const HudScoreRow* to) { return static_cast<uint32_t>(static_cast<int32_t>(addressOf(to) - addressOf(from)) / 0x24); }
inline uint32_t rowCount(const HudScoreRow* first, const HudScoreRow* last) { return first == nullptr ? 0 : rowsBetween(first, last); }
// the address of row number count from here on: 32-bit arithmetic as in the game
inline HudScoreRow* rowAt(const HudScoreRow* from, uint32_t count) { return ptr<HudScoreRow>(addressOf(from) + count * 0x24); }
inline void copyConstructRow(HudScoreRow* row, const HudScoreRow* from) { game::hudScoreRowCopyConstruct(row, from); }
inline HudScoreRow* uninitializedCopy(HudScoreRow* first, HudScoreRow* last, HudScoreRow* to, ScoreRows* rows) {
    return game::hudScoreRowVectorUninitializedCopy<HudScoreRow*>(first, last, to, rows, to, 0);
}
inline HudScoreRow* uninitializedCopyThunk(ScoreRows* rows, HudScoreRow* first, HudScoreRow* last, HudScoreRow* to) {
    return game::hudScoreRowVectorUninitializedCopyThunk<HudScoreRow*>(rows, first, last, to);
}
inline HudScoreRow* uninitializedFillThunk(ScoreRows* rows, HudScoreRow* to, uint32_t count, const HudScoreRow* value) {
    return game::hudScoreRowVectorUninitializedFillThunk<HudScoreRow*>(rows, to, count, value);
}
inline void fillAssign(HudScoreRow* first, HudScoreRow* last, const HudScoreRow* value) { game::hudScoreRowVectorFillAssign(first, last, value); }
inline void libraryFree(void* memory) { game::freeObject(memory); }

// copies of one row into raw memory
inline void __fastcall uninitializedFill(HudScoreRow* row, uint32_t count, const HudScoreRow* value, uint32_t /*allocator*/, uint32_t /*tag*/, uint32_t /*tag*/) {
    for (; count != 0; --count, ++row)
        if (row != nullptr) copyConstructRow(row, value);
}

inline void __fastcall pushBack(ScoreRows* self, int /*edx*/, const HudScoreRow* value) {
    HudScoreRow* const first = self->first;
    HudScoreRow* const last = self->last;
    if (rowCount(first, last) < rowCount(first, self->capacityEnd)) {
        game::hudScoreRowVectorUninitializedFill(last, 1, value, self, value, 0);
        self->last = rowAt(last, 1);
        return;
    }
    uint32_t position[2];            // the iterator Insert returns, not used
    game::hudScoreRowVectorInsert(self, position, self, last, value);
}

// count copies of value before position
inline void __fastcall insertN(ScoreRows* self, int /*edx*/, uint32_t /*iteratorOwner*/, HudScoreRow* position, uint32_t count, const HudScoreRow* value) {
    constexpr uint32_t MOST_ROWS = 0x71C71C7;
    HudScoreRow row;                 // a copy: value may lie in the memory that moves
    copyConstructRow(&row, value);
    HudScoreRow* const first = self->first;
    uint32_t capacity = rowCount(first, self->capacityEnd);
    if (count != 0) {
        if (MOST_ROWS - rowCount(first, self->last) < count) game::throwScoreRowsTooLong();                  // "vector<T> too long", does not return
        if (capacity < rowCount(first, self->last) + count) {
            capacity = MOST_ROWS - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
            if (capacity < rowCount(first, self->last) + count) capacity = game::hudScoreRowVectorSize(self) + count;
            HudScoreRow* const memory = game::hudScoreRowVectorAllocate<HudScoreRow*>(ptr<void>(capacity), 0);
            HudScoreRow* const inserted = uninitializedCopy(self->first, position, memory, self);
            HudScoreRow* const rest = uninitializedFillThunk(self, inserted, count, &row);
            uninitializedCopy(position, self->last, rest, self);
            HudScoreRow* const oldFirst = self->first;
            const uint32_t newCount = count + rowCount(oldFirst, self->last);
            if (oldFirst != nullptr) {
                game::hudScoreRowVectorDestroyRange(self, oldFirst, static_cast<HudScoreRow*>(self->last));        // destroys the old rows
                libraryFree(self->first);
            }
            self->capacityEnd = rowAt(memory, capacity);
            self->last = rowAt(memory, newCount);
            self->first = memory;
        } else {
            HudScoreRow* const last = self->last;
            if (rowsBetween(position, last) < count) {                                                  // the new rows reach beyond the old end
                uninitializedCopyThunk(self, position, last, rowAt(position, count));
                HudScoreRow* const oldLast = self->last;
                uninitializedFillThunk(self, oldLast, count - rowsBetween(position, oldLast), &row);
                HudScoreRow* const end = self->last;
                self->last = rowAt(end, count);
                fillAssign(position, end, &row);
            } else {
                HudScoreRow* const tail = rowAt(last, 0u - count);
                self->last = uninitializedCopyThunk(self, tail, last, last);
                game::hudScoreRowVectorCopyBackwardThunk(position, tail, last);
                fillAssign(position, rowAt(position, count), &row);
            }
        }
    }
    game::hudScoreRowDestroy(&row);
}

struct HudScoringScreen {
    uint32_t vtable, unknown04, vtable08, vtable0C;
    uint8_t unknown10[0xC];
    ScoreRows rows1C, rows2C;
    uint8_t unknown3C[8];
    Ptr32<GuiWidget> page;           // +44
};
static_assert(offsetof(HudScoringScreen, rows1C) == 0x1C && offsetof(HudScoringScreen, rows2C) == 0x2C && offsetof(HudScoringScreen, page) == 0x44);

inline void __fastcall destroyScoringScreen(HudScoringScreen* self, int /*edx*/) {
    self->vtable = game::kHudScoringScreenVtableCF4B98;
    self->vtable08 = game::kHudScoringScreenVtableCF4B84;
    self->vtable0C = game::kHudScoringScreenVtable;
    removeAndDestroyPage(self->page);
    self->page = nullptr;
    game::hudScoreRowVectorTidy(&self->rows2C);
    game::hudScoreRowVectorTidy(&self->rows1C);
    self->vtable08 = game::kTacticalLibraryScreenVtable;
    game::frontEndScreenDestruct(self);
}

}  // namespace gui::powerup_markers
