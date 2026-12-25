// objective_rows.h - where the rows of objectives stand when a text takes more than one line: the pause menu (HudPauseScreen_Enter 603120, page
// gui_pause_objectives.lua) and the result page (RewardsScreen_Enter 62C2C0, page fe_scoring.lua). Pure arithmetic, no game: objective_pages.h
// runs it in the game, tests/objective_rows checks it (plants). tools/loc/objective_layout.py is the same arithmetic for every text of the game.
//
// Why: both pages give a row one line. In the pause menu the text ran out of the frame; on the result page it ran under "Completed" (secondary,
// hidden) or ended in "..." (primary). Now a text breaks at the width of its column and the rows behind it, the frame and the groups move down.
// A page on which every text fits in one line stays exactly as the game places it.
// Unit: 1.0 = the height of the GUI frame (720 pixels of the layout), y downwards, as the widgets have it.
#pragma once
#include <algorithm>

namespace objective_rows {
#ifdef OBJECTIVE_ROWS_PLANTS
bool planted(const char* name);                                          // tests/objective_rows: a rule broken on purpose
#else
inline bool planted(const char*) { return false; }
#endif

constexpr float kPicture = 720.0f;                                       // pixels of the layout, the unit of the numbers below
inline bool isWrapped(float textHeight, float lineHeight) { return textHeight > lineHeight * 1.5f; }

// ---- pause menu: two lists side by side in one frame, at most three rows each
struct PauseRows { const float* textHeights; int count; };
struct PauseFrame { bool changes; float top, height; };                  // changes = false: leave the page alone
constexpr float kBetweenRows = 2.0f / kPicture;                          // so that a new row is told from a second line
constexpr float kFoot = 6.0f / kPicture;                                 // from the last row to the lower edge of the frame
constexpr float kTitleTop = 154.0f / kPicture;                           // the wings of the title "Paused" begin here (gui_pause_title.lua, title_ingame.tga)
constexpr float kFrameTopLeast = 12.0f / kPicture;                       // the frame goes up at most to here
inline float pauseRowHeight(float textHeight) { return textHeight + (planted("glued") ? 0.0f : kBetweenRows); }
inline float heightOf(const PauseRows& rows) {
    float sum = 0;
    for (int i = 0; i < rows.count; ++i) sum += planted("oneline") ? 21.0f / kPicture : pauseRowHeight(rows.textHeights[i]);
    return sum;
}
inline bool hasWrapped(const PauseRows& rows, float lineHeight) {
    for (int i = 0; i < rows.count; ++i) if (isWrapped(rows.textHeights[i], lineHeight)) return true;
    return false;
}
// the frame as the layout has it: its top, its height, and where the lists begin below its top
inline PauseFrame pauseFrame(const PauseRows& primary, const PauseRows& secondary, float lineHeight, float top, float height, float listsBelowTop) {
    if (!hasWrapped(primary, lineHeight) && !(hasWrapped(secondary, lineHeight) && !planted("primaryonly"))) return {false, top, height};
    const float longer = planted("sum") ? heightOf(primary) : std::max(heightOf(primary), heightOf(secondary));
    const float needed = std::max(height, listsBelowTop + longer + kFoot);
    if (top + needed > kTitleTop && !planted("title")) top = std::max(std::min(top, kFrameTopLeast), kTitleTop - needed);
    return {true, top, needed};
}

// ---- result page: up to three groups (primary, secondary, hidden), each a heading, a frame and its rows, spread over the page
constexpr float kRow = 0.02777777798473835f;                             // the game's step from row to row, 20 pixels
constexpr float kFramePad = 0.013888888992369175f;                       // from the frame to its first row, and below the last
constexpr float kPageTop = 0.1736111111111111f;                          // the first heading stands one gap below
constexpr float kGapLeast = 4.0f / kPicture;                             // between two groups
inline float scoreRowHeight(float textHeight, float lineHeight) {        // one line: the game's step, which is a pixel less than a line
    if (planted("rowstep")) return kRow;
    return kRow + std::max(0.0f, textHeight - lineHeight);
}
// the gap between the groups: what the game left (gap) less the lines that came, shared by the gaps above, between and below the groups
inline float scoreGap(float gap, float moreHeight, int groups) {
    if (planted("gap")) return gap;
    return std::max(std::min(gap, kGapLeast), gap - moreHeight / static_cast<float>(groups + 1));
}
}  // namespace objective_rows
