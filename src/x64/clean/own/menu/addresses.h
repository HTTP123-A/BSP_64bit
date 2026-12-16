// addresses.h - functions and variables of the game that several menu files use. What only one file needs stands at its top.
#pragma once
#include "../shared/game.h"
#include "../exe/addresses.h"

namespace menu::calls {
using game::u32;
// variables: pointers to the one-of-a-kind objects
constexpr u32 kGame = game::exe::var::theGame, kControlledUnit = game::exe::var::playerObject, kMainMenu = game::exe::var::menus::main, kNetworkMenu = game::exe::var::menus::network, kOptionsMenu = game::exe::var::menus::options, kHud = game::exe::var::view;
constexpr u32 kMoviePlayer = game::exe::var::moviePlayer, kHelpBar = game::exe::var::helpBar, kNetworkSession = game::exe::var::networkSession, kUsers = game::exe::var::users, kInputDevices = game::exe::var::inputDevices, kSettings = game::exe::var::settingsObject;
constexpr u32 kScreens = game::exe::var::screens::table, kScreensEnd = game::exe::var::screens::tableEnd;                // table: number of a screen -> screen
constexpr u32 kNow = game::exe::var::gameTime;                                            // time of the game, seconds
constexpr u32 kEmptyText = game::exe::var::strings::empty;
// tables of functions
constexpr u32 kScreenTable = game::exe::vtable::Screen, kObserverTable = game::exe::vtable::Observer, kListListenerTable = game::exe::vtable::ListListener, kWidgetListenerTable = game::exe::vtable::WidgetListener, kNoTable = game::exe::vtable::NoTable;
// widgets
constexpr u32 kSetText = game::exe::fn::widget::setText, kPlaceOfWidget = game::exe::fn::widget::place, kSelectedRow = game::exe::fn::listbox::selectedRow, kSelectRow = game::exe::fn::listbox::selectRow, kRowData = game::exe::fn::listbox::rowData;
constexpr u32 kRecompose = game::exe::fn::widget::recompose, kRefreshBounds = game::exe::fn::widget::refreshBounds;
constexpr u32 kGuiManager = game::exe::fn::gui::managerOf, kRemovePage = game::exe::fn::gui::removePage;
// screens
constexpr u32 kCommitVisibility = game::exe::fn::screen::commitVisibility, kAddPage = game::exe::fn::gui::addPage, kOpenScreen = game::exe::fn::screen::open, kRecaptureScroller = game::exe::fn::screen::recaptureScroller;
constexpr u32 kObserve = game::exe::fn::entity::watch, kStopObserving = game::exe::fn::entity::watchEnds, kIsObserving = game::exe::fn::entity::isWatching, kEndObserver = game::exe::fn::observer::end;
constexpr u32 kSetMenuInput = game::exe::fn::gui::setMenuInput;
// game
constexpr u32 kActionPressed = game::exe::fn::input::actionPressed, kActionRepeats = game::exe::fn::input::actionRepeats, kInput = game::exe::fn::input::get, kSetInputContext = game::exe::fn::input::setContext, kUpdateInput = game::exe::fn::input::update;
constexpr u32 kSetCinematic = game::exe::fn::session::setCinematic, kSetHintPause = game::exe::fn::game::setHintPause, kSetPause = game::exe::fn::game::setPause, kSoundRequests = game::exe::fn::sound::requests, kSendRole = game::exe::fn::message::sendRole, kSaveSettings = game::exe::fn::settings::save;
constexpr u32 kNothingToDo = game::exe::fn::session::nothingToDo;                                    // a function: what to do after saving
}  // namespace menu::calls
