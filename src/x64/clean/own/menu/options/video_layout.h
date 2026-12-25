// video_layout.h - the vertical fit of our Options pages (Graphics, Sea and weather, Realism: 14 rows; the game's own pages have 13 rows and a one line help).
// Pure arithmetic (no game headers, no windows.h): video_page.cpp applies it to the list (fitRows), tests/video_menu checks it offline for every page and aspect.
// All lengths are in ROW STEPS of the game's list (one row = 1.0). Measured on the shipped pictures (D:\BSP_work\shipproof\row03_video_menu.png, 507x380 px
// panel, row step 10.5 px): the list starts at 0; the help text is anchored at its LAST line (centre 14.31 steps) and grows upward, 0.92 steps a line,
// so a help of 2 lines starts 0.92 higher than one of 1 line. The game's page with 13 rows and 1 line fits (13 < 13.7).
// Menus use one flat projection (menu/widgets/widget_update.cpp setFlatProjection): x is stretched to 4:3 or 16:9, y by display aspect, and rows and help
// are in the same space, so the order of the two does not depend on the aspect; the offline test still computes the pixels of every aspect.
#pragma once
#include <algorithm>
#include <cstring>
namespace bsp::video_layout {
constexpr float kHelpLastCentre = 14.31f;   // centre of the last help line, from the top of the first row
constexpr float kHelpLinePitch = 0.92f;
constexpr float kHelpHalfLine = 0.46f;
constexpr float kMargin = 0.15f;            // free space kept between the last row and the help text
constexpr int kMaxHelpLines = 2;            // the text box wraps at about 34 characters; a longer help does not fit the band
constexpr int kWrapChars = 34;

// lines of a help text: greedy word wrap at kWrapChars (the real box is proportional, 34 average characters)
inline int helpLines(const char* text) {
    int lines = 1, cur = 0;
    const char* p = text;
    while (*p) {
        while (*p == ' ') ++p;
        const char* w = p;
        while (*p && *p != ' ') ++p;
        const int len = int(p - w);
        if (!len) break;
        if (cur && cur + 1 + len > kWrapChars) { ++lines; cur = len; } else cur += (cur ? 1 : 0) + len;
    }
    return lines;
}
// top of the help text (steps from the top of the first row) for a help of `lines` lines
inline float helpTop(int lines) { return kHelpLastCentre - (lines - 1) * kHelpLinePitch - kHelpHalfLine; }
// factor on the game's row step so that `rows` rows end above a help of `lines` lines (1 = the game's step; rows never get farther apart)
inline float rowScale(int rows, int lines) {
    if (rows <= 0) return 1.0f;
    return std::min(1.0f, (helpTop(lines) - kMargin) / float(rows));
}
// bottom of the last row: the rows turn about their centre line (pivot 0.5), the first centre stays half a step below the top, the others follow
inline float rowsBottom(int rows, float scale) { return 0.5f + (float(rows) - 0.5f) * scale; }

// ---- the rows of the list, all by the ONE scale of rowScale()
// The row's own height is what everything else is measured from: the step to the next row (list A9C0A0 LayoutRows: height + gap), the highlight bar
// (AC0820 FitRelativeToSource takes the height of the row, A9C540 adds a constant) and the area that answers to the mouse (AA8BD0 hit test: the
// row's rectangle; where two overlap the upper row wins). So the scale goes into the height and the gap; a smaller gap alone left bar and mouse area
// at the game's height, 9 % into the next row. The parts of a row hang from its top edge, which moves down by half of what the row loses: they go up by
// as much and stay on the centre line. ROWS: count(), height(i), setHeight(i, h), moveParts(i, dy), gap(), setGap(g), place() (the list's LayoutRows).
// The rows must be new ones (at the game's height: BuildSettingsPage clones them each time), gameGap = the list's own gap.
template <class Rows> void fitRows(Rows& rows, float gameGap, float scale) {
    for (int i = 0; i < rows.count(); ++i) {
        const float game = rows.height(i), height = game * scale;
        rows.setHeight(i, height);
        rows.moveParts(i, (height - game) * 0.5f);
    }
    rows.setGap(gameGap * scale);
    rows.place();
}

// pixels per row step on a screen: the picture is 36.2 steps tall at display aspect = projection aspect; setFlatProjection scales y by
// (4:3 or 16:9) / display aspect, so a display that is wider than the menu's own shows fewer steps (bigger), a narrower one more
constexpr float kStepsOnScreen = 36.2f;
inline float pixelsPerStep(float displayAspect, float screenHeight) {
    const float menu = displayAspect < 1.5f ? 4.0f / 3.0f : 16.0f / 9.0f;
    return screenHeight / (kStepsOnScreen * menu / displayAspect);
}
}  // namespace bsp::video_layout
