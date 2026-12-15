// addresses.h - functions and variables of the game that several menu files use. What only one file needs stands at its top.
#pragma once
#include "../shared/game.h"

namespace menu::calls {
using game::u32;
// variables: pointers to the one-of-a-kind objects
constexpr u32 kGame = 0xE188A8, kControlledUnit = 0xE188D8, kMainMenu = 0xE198AC, kNetworkMenu = 0xE198B4, kOptionsMenu = 0xE198B8, kHud = 0xE198C4;
constexpr u32 kMoviePlayer = 0xE18D48, kHelpBar = 0xE1930C, kNetworkSession = 0xF8A2FC, kUsers = 0xF8ABE8, kInputDevices = 0xF8BBF4, kSettings = 0xF88980;
constexpr u32 kScreens = 0xE18B60, kScreensEnd = 0xE18CDC;                // table: number of a screen -> screen
constexpr u32 kNow = 0xF876A4;                                            // time of the game, seconds
constexpr u32 kEmptyText = 0xCE3A0C;
// tables of functions
constexpr u32 kScreenTable = 0xCEAE54, kObserverTable = 0xCE3CD4, kListListenerTable = 0xCEB0FC, kWidgetListenerTable = 0xCEB110, kNoTable = 0xCE3818;
// widgets
constexpr u32 kSetText = 0xABBE50, kPlaceOfWidget = 0xAA6750, kSelectedRow = 0xA9C920, kSelectRow = 0xA9C7C0, kRowData = 0xA9C990;
constexpr u32 kRecompose = 0xAA7220, kRefreshBounds = 0xAA70E0;
constexpr u32 kGuiManager = 0x4C12B0, kRemovePage = 0xAA31F0;
// screens
constexpr u32 kCommitVisibility = 0x4F83B0, kAddPage = 0x4D6790, kOpenScreen = 0x4CC460, kRecaptureScroller = 0x6833F0;
constexpr u32 kObserve = 0x694A60, kStopObserving = 0x6952A0, kIsObserving = 0x694AF0, kEndObserver = 0x695870;
constexpr u32 kSetMenuInput = 0x4D6410;
// game
constexpr u32 kActionPressed = 0x4C43C0, kActionRepeats = 0x4D92B0, kInput = 0x4BEC00, kSetInputContext = 0xA933F0, kUpdateInput = 0xA92C40;
constexpr u32 kSetCinematic = 0x4CD0F0, kSetHintPause = 0x4D94F0, kSetPause = 0x4D95F0, kSoundRequests = 0x4C1B90, kSendRole = 0x77C470, kSaveSettings = 0x8D6C00;
constexpr u32 kNothingToDo = 0xBD53C0;                                    // a function: what to do after saving
}  // namespace menu::calls
