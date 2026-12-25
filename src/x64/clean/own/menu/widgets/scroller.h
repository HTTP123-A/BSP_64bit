// scroller.h - moves a long text or list behind a window: a slider (thumb) on a track, an arrow at each end. Used by the credits, the library, the leaderboards and the warnings.
#pragma once
#include "../menu.h"

namespace menu {
enum ScrollWay : s32 { kStandsStill = 0, kToStart = 1, kToEnd = 2 };
struct Scroller {
    Ref<Widget> content, startArrow, endArrow;
    float hiddenHeight;                                                   // of the content, outside the window; 0 = all of it is seen
    Vec3 contentPlace;                                                    // of the content while its start is seen
    float scrolled;                                                       // how far the content stands above that place: 0 to -hiddenHeight
    s32 way;                                                              // ScrollWay
    float step;                                                           // of one tick
    Ref<Widget> thumb;
    float thumbWay, trackHeight;                                          // the slider can go down this far; the longest such way
    Vec3 thumbPlace;                                                      // of the slider at the start
    float shortestThumb, thumbHeight;
    u8 isDragged, gap49[3];
    Vec2 pointerAtStart;                                                  // where the mouse took hold of the slider,
    float thumbAtStart;                                                   // and how far down the slider was then
    u8 runsByItself, takesInput, canScroll, showsLimits;                  // a script or an arrow under the mouse moves it; keys and wheel do; all is grey while nothing is hidden
};
AT_OFFSET(Scroller, hiddenHeight, 0xC); AT_OFFSET(Scroller, scrolled, 0x1C); AT_OFFSET(Scroller, thumb, 0x28); AT_OFFSET(Scroller, thumbPlace, 0x34); AT_OFFSET(Scroller, thumbHeight, 0x44);
AT_OFFSET(Scroller, pointerAtStart, 0x4C); AT_OFFSET(Scroller, runsByItself, 0x58); static_assert(sizeof(Scroller) == 0x5C);
}  // namespace menu
