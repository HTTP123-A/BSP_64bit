// objective_pages.h - the rows of objectives of the pause menu and of the result page after the game has made them: every text gets the width of its
// column and as many lines as it needs, the rows below, the frames and the groups follow (objective_rows.h has the arithmetic and the reason).
// Called at the end of HudPauseScreen_Enter (generated_menu/xmenu603120o_01.cpp) and behind the three groups of RewardsScreen_Enter
// (generated_menu/xmenu62c2c0f_01.cpp). The layout of the result page says "Multiline" (tools/loc/objective_stage.py); without it every row stays one line.
#pragma once
#include "menu.h"
#include "widgets/list_parts.h"
#include "widgets/text_parts.h"
#include "objective_rows.h"

namespace menu::objective_pages {
namespace rules = ::objective_rows;
constexpr float kPicture = rules::kPicture;
struct FontHead { GAP(0, 14); s16 height; };                               // pixels of a picture 960 wide
struct PausePage { GAP(0, 30); Ref<ListBox> lists[2]; GAP(38, FC); Ref<Widget> frame; };                          // HudPauseScreen_Register 602280
struct ResultPage { GAP(0, E0); Ref<Widget> frames[3], headings[3]; Vector<Ref<Widget>> rows; };                  // three groups; rows: of all groups, one after the other
AT_OFFSET(FontHead, height, 0x14); AT_OFFSET(PausePage, lists, 0x30); AT_OFFSET(PausePage, frame, 0xFC);
AT_OFFSET(ResultPage, frames, 0xE0); AT_OFFSET(ResultPage, headings, 0xEC); AT_OFFSET(ResultPage, rows, 0xF8);

inline TextWidget* textOf(Widget* w) { return w && kindOf(w) == kText ? static_cast<TextWidget*>(w) : nullptr; }
inline Widget* partOf(Widget* w, const char* name) { const OwnedString wanted(name); return call<Widget*>(exe::fn::widget::findChild, w, {&wanted, 1}); }
inline float lineHeight(const TextWidget* t) { return static_cast<float>(t->font ? reinterpret_cast<const FontHead*>(t->font.get())->height : 0) / kPicture; }
inline float textHeight(const TextWidget* t) { return t->hasOwnHeight ? t->ownHeight / kPicture : lineHeight(t); }
inline void resize(Widget* w, Vec2 size) { callVirtual(w, 22, {&size}); }
inline void putAt(Widget* w, Vec3 place) { call(exe::fn::widget::setPlace, w, {&place}); }
// the text again in a box of this size. A text that is set to what it says already is not written anew, so it is emptied first
inline void writeAgain(TextWidget* t, Vec2 size) {
    const OwnedString source(std::string_view(t->source.text()));
    resize(t, size);
    setText(t, "");
    call(exe::fn::widget::setTextSource, t, {&source, 1});
}

// ---- pause menu
inline void fitPauseMenu(u32 screen) {
    struct FrameOfLayout { u32 frame; float top, height; };               // the frame keeps what it was made to the last time, so the layout's own is remembered
    static FrameOfLayout layout{};
    const PausePage& page = global<PausePage>(screen);
    Widget* const frame = page.frame.get();
    ListBox* const lists[2] = {page.lists[0].get(), page.lists[1].get()};
    if (!frame || !lists[0] || !lists[1]) return;
    if (layout.frame != addressOf(frame)) layout = {addressOf(frame), frame->position.y, frame->size.y};
    constexpr int kMostRows = 8;                                          // the game puts in three
    float heights[2][kMostRows], line = 0;
    int counts[2] = {};
    for (int k = 0; k < 2; ++k)
        for (const Ref<Widget>& row : lists[k]->rows) {
            TextWidget* const t = textOf(row.get());
            if (!t || counts[k] == kMostRows) return;
            writeAgain(t, {lists[k]->size.x, t->size.y});
            heights[k][counts[k]++] = textHeight(t);
            line = lineHeight(t);
        }
    const rules::PauseFrame now = rules::pauseFrame({heights[0], counts[0]}, {heights[1], counts[1]}, line, layout.top, layout.height, lists[0]->position.y);
    call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, frame, {frame->position.x, now.top});
    resize(frame, {frame->size.x, now.height});
    if (!now.changes) return;
    for (int k = 0; k < 2; ++k) {
        int i = 0;
        for (const Ref<Widget>& row : lists[k]->rows) writeAgain(textOf(row.get()), {lists[k]->size.x, rules::pauseRowHeight(heights[k][i++])});
        callVirtual(lists[k], kPlaceRows);
    }
}

// ---- result page
inline void fitResultPage(u32 screen) {
    const ResultPage& page = global<ResultPage>(screen);
    const auto& rows = page.rows;
    const auto extraOf = [](Widget* row) {
        const TextWidget* t = textOf(partOf(row, "primary_Text"));
        return t ? rules::scoreRowHeight(textHeight(t), lineHeight(t)) - rules::kRow : 0.0f;
    };
    struct Group { Widget *frame, *heading; int first, count; } groups[3];
    int used = 0;
    float more = 0;
    for (int k = 0, at = 0; k < 3 && at < rows.size(); ++k) {
        Widget* const frame = page.frames[k].get();
        if (!frame || !isVisible(frame)) continue;                        // a group without rows: the game has hidden its frame
        const int count = std::min(static_cast<int>(std::lround(frame->size.y / rules::kRow)) - 1, rows.size() - at);
        groups[used++] = {frame, page.headings[k].get(), at, count};
        for (int i = 0; i < count; ++i) more += extraOf(rows[at + i].get());
        at += count;
    }
    if (!used || more <= 0) return;                                       // every text in one line: the page stays as the game laid it
    const float gap = rules::scoreGap(placeOf(groups[0].heading).y - rules::kPageTop, more, used);
    float y = rules::kPageTop + gap;
    for (int k = 0; k < used; ++k) {
        const Group& g = groups[k];
        Vec3 heading = placeOf(g.heading), frame = placeOf(g.frame);
        const float below = frame.y - heading.y;                          // the frame below its heading, as the layout has it
        heading.y = y;
        putAt(g.heading, heading);
        frame.y = y += below;
        putAt(g.frame, frame);
        y += rules::kFramePad;
        for (int i = 0; i < g.count; ++i) {
            Widget* const row = rows[g.first + i].get();
            const float extra = extraOf(row);
            Vec3 place = placeOf(row);
            place.y = y;
            putAt(row, place);
            if (Widget* line = partOf(row, "primary_line_FrameBox"); line && extra > 0)                                              // the line under the row
                call(exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, line, {line->position.x, line->position.y + extra});
            y += rules::kRow + extra;
        }
        y += rules::kFramePad;
        resize(g.frame, {g.frame->size.x, y - frame.y});
        y += gap;
    }
}
}  // namespace menu::objective_pages
