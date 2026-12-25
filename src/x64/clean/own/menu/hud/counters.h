// counters.h - the counters of the HUD: small panels in a row at the top left with the hit points of units, the scores of a mission or a countdown.
// A mission script shows and hides them (DisplayUnitHP, DisplayScores, Countdown); in a network game the server sends message kCounterMessage to the player concerned.
#pragma once
#include "../menu.h"

namespace menu::counters {
// a unit of the game that a panel looks at; the game empties the entry when the unit is gone
struct WatchedUnit { u32 table; u32 links[3]; u8 isWatching, gap11[3]; Ref<void> unit; };
static_assert(sizeof(WatchedUnit) == 0x18);

enum Shows : s32 { kUnitHealth = 0, kScore = 1, kCountdown = 2, kNothing = 3 };
enum TimeFormat : s32 { kHours = 0, kMinutes = 1, kSeconds = 2 };         // hours:minutes:seconds, minutes:seconds, seconds

struct TextWidget : Widget {                                              // the part of a text widget that a counter uses
    u8 gapEC[0x10];
    u8 unknownFC, gapFD[3];                                               // ? 0 for a text that is laid out anew
    s32 alignment;
    u8 gap104[0x10];
    float textWidth;                                                      // in pixels of the 960 wide layout
};
AT_OFFSET(TextWidget, alignment, 0x100); AT_OFFSET(TextWidget, textWidth, 0x114);

struct Counter {                                                          // one panel
    Ref<Widget> group, frameLeft, frameRight, frameMiddle;                // group holds all the rest
    Ref<Widget> flagA, flagB;                                             // pictures of the sides
    Ref<Widget> bar, barDark, barLight;                                   // hit points: the ground, what is left, what was lost just now
    Ref<TextWidget> textA, textB;
    Ref<Widget> background;
    Vec3 rightPlace, leftPlace, barPlace, textPlace;                      // as the page of the editor has them: the layout starts from these
    Vec2 middleSize, barSize;
    Array<WatchedUnit> units;
    String label;
    float fullHealth;                                                     // of all units together
    String scoreA, scoreB;                                                // the two texts of a score
    float secondsLeft;
    s32 shows;                                                            // Shows
    s32 timeFormat;                                                       // TimeFormat
    u8 ownsGroup;                                                         // a clone deletes its widgets, the first panel leaves them to the page
    u8 hiddenByManager, hiddenByObjectives, hiddenByMap, hiddenByUnits, hiddenAtEdge;                  // the screens that cover the panel now. It comes back when they go
    u8 gapAA[2];

    bool isCovered() const { return hiddenByManager || hiddenByObjectives || hiddenByUnits || hiddenByMap || hiddenAtEdge; }
};
AT_OFFSET(Counter, flagA, 0x10); AT_OFFSET(Counter, bar, 0x18); AT_OFFSET(Counter, textA, 0x24); AT_OFFSET(Counter, rightPlace, 0x30); AT_OFFSET(Counter, textPlace, 0x54);
AT_OFFSET(Counter, units, 0x70); AT_OFFSET(Counter, label, 0x7C); AT_OFFSET(Counter, secondsLeft, 0x98); AT_OFFSET(Counter, ownsGroup, 0xA4); AT_OFFSET(Counter, hiddenAtEdge, 0xA9);
static_assert(sizeof(Counter) == 0xAC);

struct CountersScreen : Screen {
    Ref<Widget> page;
    Ref<Counter> unitCounter, countdown;
    Array<Ref<Counter>> scores;                                           // by the number the script gives; null = not made yet or removed
    Array<Ref<Counter>> shown;                                            // the panels of the row from left to right
};
AT_OFFSET(CountersScreen, unitCounter, 0xC); AT_OFFSET(CountersScreen, scores, 0x14); static_assert(sizeof(CountersScreen) == 0x2C);

Counter* constructClone(Counter* counter, const Counter* from);
void destroyCounter(Counter* counter);

// ---- the message that shows or removes a panel at one player of a network game
constexpr s32 kCounterMessage = 35;
enum CounterKind : s32 { kUnitCounter = 0, kScoreCounter = 1 };
struct CounterMessage {
    u32 table;
    s32 unknown04;
    u8 base[0x10];
    s32 score;                                                            // number of the score panel
    s32 player;                                                           // place in the session
    s32 kind;                                                             // CounterKind
    u8 isRemoved, hasValues, gap26[2];
    String textA, textB;
    s32 valueA, valueB;                                                   // only with hasValues
    Array<u16> units;                                                     // network numbers
    String label;
};
AT_OFFSET(CounterMessage, score, 0x18); AT_OFFSET(CounterMessage, isRemoved, 0x24); AT_OFFSET(CounterMessage, textA, 0x28); AT_OFFSET(CounterMessage, units, 0x40); static_assert(sizeof(CounterMessage) == 0x54);
}  // namespace menu::counters
