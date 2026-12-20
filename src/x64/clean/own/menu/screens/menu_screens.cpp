// menu_screens.cpp - the short functions of the screens outside a battle: main menu, options, controls, library, questions, errors; and the managers that run them.
#include "../../shared/owners.h"
#include "../menu.h"
#include "../../shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_menu_screens";
// screens of the main menu by their place in its manager
constexpr u32 kMainScreen = 0x58, kRewards = 0x60, kLibrary = 0x70;
constexpr u32 kOptionsScreen = 0x40, kControlScreen = 0x48;               // in the manager of the options
enum Answer : s32 { kYes = 1, kNo = 2, kThird = 3 };                      // what a question hands to its callback ?

Widget* at(void* s, u32 offset) { return field<Ref<Widget>>(s, offset).get(); }
u8* mainScreen() { return menuScreen<u8>(kMainScreen); }

u8* optionsPart(u32 offset) { return field<Ref<u8>>(owners::options<hot::Ref<u8>>().get(), offset).get(); }
void saveSettings() { call(::game::exe::fn::settings::save, exe::var::settingsObject, {::game::exe::fn::session::nothingToDo}); }
void applySettings() { call(exe::fn::menu::applySettings, exe::var::settingsObject); }
void recaptureScroller(u8* s, u32 offset) { call(::game::exe::fn::screen::recaptureScroller, s + offset); }
template <u32 OFFSET> void recaptureScrollerAt(u8* s) { recaptureScroller(s, OFFSET); }

// ---- film player
struct MoviePlayer : Screen { GAP(08, 20); Ref<Widget> movie, completion[2], page; };
AT_OFFSET(MoviePlayer, page, 0x2C);
u32 moviePlays(MoviePlayer* p) { return p->movie ? call(exe::fn::menu::moviePlays, p->movie) : 0; }
void movieStop(MoviePlayer* p) {
    if (p->movie) call(exe::fn::menu::stopMovie, p->movie);
    show(p->page, false);
    p->isWanted = 0;
}
void movieStopCurrent(void*) { movieStop(owners::moviePlayer<hot::Ref<MoviePlayer>>().get()); }
void movieOnEnd(MoviePlayer* p, u32 callback) { for (const Ref<Widget>& m : p->completion) callVirtual(m.get(), 31, {callback}); }
bool moviePlaysFile(MoviePlayer* p, const String* name) {
    return p->movie && callVia<bool>(k3_00435C40, ::game::exe::fn::menu::equalNames, &field<String>(p->movie.get(), 0xFC), {name}) && moviePlays(p) != 0;
}
void finishMovie(void* game) {                                            // the game goes on after a film
    field<u8>(game, 0x7184) = 0;
    setInputContext(0x10, 0);
    auto* player = owners::moviePlayer<hot::Ref<MoviePlayer>>().get();
    movieStop(player);
    player->isWanted = 0;
    field<u8>(game, 0x5EC) = 0;
}
void movieDefaultEnd(void*) {
    const s32 state = missionState();
    if (state == 1 || state == 2 || state == 4) return;
    finishMovie(owners::game<hot::Ref<void>>().get());
    const s32 after = missionState();
    if (after == 0xD || after == 0xF) setCinematic(false, false, true);
}

// ---- keys of the menus
void readThree(u8* first, u8* second, u8* third, const s32 (&actions)[3]) {
    *first = actionRepeats(actions[0]);
    *second = actionRepeats(actions[1]);
    *third = actionRepeats(actions[2]);
}
void readNavigation(u8* a, u8* b, u8* c) { readThree(a, b, c, {0x46, 0x47, 0x4A}); }
void readSideKeys(u8* a, u8* b, u8* c) { readThree(a, b, c, {0x4C, 0x4D, 0x4A}); }
void readPageKeys(u8* a, u8* b, u8* c) { readThree(a, b, c, {0xF1, 0xF2, 0x4A}); }
void readClick(u8* to) { *to = actionPressed(0x55); }
void readClickRepeats(u8* to) { *to = actionRepeats(0x55); }
bool anyButtonEdge(u8* devices) {                                         // a game pad button that was up before
    const bool down = callRegistersVia<bool>(k3_00A91020, ::game::exe::fn::inputDeviceTable::anyDynamicDeviceButtonDown, devices, 0);
    const bool edge = down && !devices[0xDD];
    devices[0xDD] = down;
    return edge;
}

// ---- frame around the menus: title, selected entry
void frameSelect(u32 page) { global<u32>(::game::exe::var::menu::frameSelectValue) = page; call(exe::fn::menu::applyFrame, call(exe::fn::menu::frameOwner, 0)); }
void frameSelectWithTitle(u32 page, u32 entry, u32 variant, const String* title) {
    global<u32>(::game::exe::var::menu::frameSelectValue) = page;
    global<u32>(::game::exe::var::menu::frameSelectWithTitleValue) = entry;
    global<u32>(::game::exe::var::menu::frameSelectWithTitleValue2) = variant;
    call(exe::fn::menu::applyFrame, call(exe::fn::menu::frameOwner, 0));
    if (!title->isEmpty()) call(::game::exe::fn::frontEndFrame::setTitle, title);
}
void rankIcon(Widget* icon, s32 rank) { setFrame(icon, std::clamp(rank - 1, 0, 0x13)); }
// 549620: the argument is a whole word (callers pass a byte of the game, 5F54F0 the byte 61F with the rest of the word unset): the first page gets
// (low byte == 0), the second the WORD as it came, and +20 keeps the low byte. gate1095: a bool here turned 0C into 1 (5F54F0 diff, call 2 arg 1).
void setHelpVariant(u8* s, u32 other) {
    callVirtual(at(s, 0x2C), 13, {u32(u8(other) == 0)});
    callVirtual(at(s, 0x30), 13, {other});
    s[0x20] = u8(other);
}
void commandBarHideOthers(u8* bar) { for (u32 i = 0; i < 5; ++i) { show(at(bar, 0x84 + 4 * i), false); show(at(bar, 0x98 + 4 * i), false); } }

// ---- rows under the pointer are drawn brighter: texts only
void dimText(Widget* w) { if (kindOf(w) == kText) setAlpha(w, w->hovered ? 0.5f : 1.0f); }
void rowChanged(void*, Widget* w) { dimText(w); }
void rowChangedWithValue(void*, Widget* w, u32) { dimText(w); }
void rowChangedCredits(void*, Widget* w) { if (kindOf(w) == kText) setAlpha(w, w->hovered ? 0.5f : 1.0f); else kindOf(w); }
void rowTouched(void*, Widget* w) { kindOf(w); }

// ---- main menu
void libraryOpen(void*) {
    openScreen(owners::mainMenu<hot::Ref<void>>().get(), 0xB);
    u8* library = menuScreen<u8>(kLibrary);
    field<u32>(library, 0x94) = 4;
    field<u32>(library, 0x98) = 99;
}
void backgroundMovieDone(void*) { call(::game::exe::fn::mainMenuScreen::advanceBackgroundMovie, mainScreen()); }
void missionMovieDone(void*) { call(::game::exe::fn::mainMenu::startSelectedMission, mainScreen()); }
void textRequestDone(void*) { callVia<u32>(k3_00590A00, ::game::exe::fn::mainMenu::finishAsyncTextRequest, mainScreen(), {1}); }
void quitAnswer(s32 answer) { if (answer == kYes) global<u8>(::game::exe::var::menu::quitAnswerValue) = 1; }
void missionDetailAnswer(s32 answer) {
    if (!answer) return;
    mainScreen()[0x5C] = 0;
    call(::game::exe::fn::mainMenu::buildMissionDetailPage, mainScreen());
}
void playAnswer(s32 answer) { call(::game::exe::fn::mainMenu::onPlayMissionPromptResult, mainScreen(), {answer}); }
void mainExit(u8* s) {
    show(at(s, 0x2F0), false);
    s32& page = global<s32>(::game::exe::var::menu::menuState);
    if (missionState() != 0xA && (page < 1 || page > 3)) page = 1;
    call(::game::exe::fn::mainMenu::clearObjectiveRows, s);
    call(::game::exe::fn::mainMenuScreen::buildMissionMapIcons, s, {1});
}
void removeFile(const String* name) { call(exe::fn::menu::removeFile, call(exe::fn::menu::fileStore, call(exe::fn::menu::files, 0)), {name}); }
void speechDone(void*, const String* file, u32) {                         // a speech was played from a file made for it
    if (owners::mainMenu<hot::Ref<void>>().get() && mainScreen()) callVia<u32>(k3_00585C50, ::game::exe::fn::mainMenuScreen::playTestSpeech, mainScreen(), {file});
    removeFile(file);
}
void rewardsSpeechDone(void*, const String* file, u32) {
    callVia<u32>(k3_0061F9D0, ::game::exe::fn::rewardsScreen::playTestSpeech, menuScreen(kRewards), {file});
    removeFile(file);
}
void newProfileCancel(u8* s) {
    Widget* text = at(s, 0x24);
    setText(text, "FE.main_newprofile");
    call(::game::exe::fn::guiText::setCursorMode, text, {2});
    callVia<u32>(k3_00A966E0, ::game::exe::fn::textEditor::setActive, s, {0, 0});
    setActive(at(s, 0x1AC), true);
    at(s, 0x1AC)->isDisabled = 0;
}
void rewardsRecapture(u8* s) { for (const u32 scroller : {0x5Cu, 0x190u, 0x11Cu}) recaptureScroller(s, scroller); }
void briefingActivated(u8* s, u32, u32) {
    if (selectedRow(at(s, 0x10)) != field<s32>(s, 0x44) + field<s32>(s, 0x48)) return;
    if (isNetworkGame()) call(exe::fn::menu::popNetworkScreen, object<void>(::game::exe::var::menus::network));
    else openScreen(owners::mainMenu<hot::Ref<void>>().get(), 2);
}
void missionTreeUpdate(Screen*, float) {
    if (actionRepeats(0x4B)) openScreen(owners::mainMenu<hot::Ref<void>>().get(), 1);
    else call(::game::exe::fn::autoTest::step, call(::game::exe::fn::mission::hintsOwner, 0), {3});
}
s32 missionIndex(void* s, u32 name) {
    s32 found[2];
    callVia<u32>(k3_005C3470, ::game::exe::fn::missionTreeScreen::findMissionByName, s, {found, name});
    return found[0];
}
void unitLibraryExit(u8* s) {
    deleteWidget(field<Ref<Widget>>(s, 0xE0));
    call(exe::fn::menu::stopMovie, at(s, 0x94));
    call<u32>(::game::exe::fn::mainMenu::startTitleMusic, mainScreen());                                         // music of the menu again
    if (!s[0x104]) return;
    callVia<u32>(k3_007FA1B0, ::game::exe::fn::playerProfile::saveThenCall, &ofGame<u8>(0x650), {0, ::game::exe::fn::session::nothingToDo});
    s[0x104] = 0;
}
void libraryResetOrder(u8* s) {
    field<u32>(s, 0x134) = 0;
    auto* places = reinterpret_cast<s32*>(call<u8*>(::game::exe::fn::mission::unitClasses, 0) + 0x10);
    for (s32 i = 0; i < game::limits::kUnitClasses; ++i) places[i] = places[game::limits::kUnitClasses + i] = i;    // class -> place and back (shared/limits.h)
    call(::game::exe::fn::tacticalLibraryScreen::resetOrderState, s);
}

// ---- controls
void layoutSetPayload(u8* s, u8 a, u8 b, u8 c, u8 d) { s[0x28] = a; s[0x29] = b; s[0x2A] = c; s[0x2B] = d; s[0x2C] = 1; }
void layoutTakePayload(u8* s, u8* a, u8* b, u8* c, u8* d) {
    if (!s[0x2C]) return;
    *a = s[0x28]; *b = s[0x29]; *c = s[0x2A]; *d = s[0x2B];
    s[0x2C] = 0;
}
void layoutActivated(void*, u32, u32) { soundRequests()[0x1D] = 1; }
void layoutUpdate(Screen*, float) { if (actionRepeats(0x4B)) openScreen(owners::options<hot::Ref<u8>>().get(), 0xC); }
void layoutSelected(u8* s, u32, Widget* list) {                           // one picture per layout
    s32& layout = global<s32>(::game::exe::var::menu::layoutSelectedValue);
    layout = selectedRow(list);
    for (s32 i = 0; i < 3; ++i) show(at(s, 0x14 + 4 * static_cast<u32>(i)), i == layout);
}
void presetAnswer(s32 answer) {
    if (answer != kYes) return;
    callVia<u32>(k3_0055F710, ::game::exe::fn::controlBindingScreen::loadSelectedPreset, optionsPart(kControlScreen));
    saveSettings();
}
void revertAnswer(s32 answer) {
    if (answer == kYes || answer == kThird) {
        u8* s = optionsPart(kControlScreen);
        if (answer == kYes) saveSettings();
        else callVia<u32>(k3_006AA2D0, ::game::exe::fn::inputSettings::copyShadowToPrimary, call(exe::fn::mission::inputSettings, 0));                      // the controls as they were before
        ++field<s32>(s, 0x16C);
        call(::game::exe::fn::controlBindingScreen::refreshPage, s, {0});
    }
    field<float>(optionsPart(kControlScreen), 0x10) = 0.5f;
    call(::game::exe::fn::inputConfiguration::load, &ofGame<u8>(0x3C));
}
void sliderChanged(u8* s, Widget* slider) {
    if (field<s32>(s, 0x15C) == 3) return;
    const u32 row = slider->userData;
    if (!row || row >> 16) return;                                        // larger values are pointers
    if (static_cast<u32>(selectedRow(at(s, 0x14))) != (row & 0xFF)) return;
    if (const u32 value = call(::game::exe::fn::controlBindingScreen::sliderValueFromRow, slider)) callVia<u32>(k3_0055CCC0, ::game::exe::fn::controlBindingScreen::adjustSetting, s - 0xC, {value});
}

// ---- options
void defaultsAnswer(s32 answer) { if (owners::options<hot::Ref<u8>>().get() && answer == kNo) callVia<u32>(k3_005EFAB0, ::game::exe::fn::optionsScreen::resetToDefaults, optionsPart(kOptionsScreen)); }
void refreshOptionsHelp() { call(::game::exe::fn::optionsScreen::refreshHelpLine, optionsPart(kOptionsScreen)); }
void applyAnswer(s32 answer) {
    if (!owners::options<hot::Ref<u8>>().get()) return;
    refreshOptionsHelp();
    if (answer != kYes) return;
    u8* s = optionsPart(kOptionsScreen);
    applySettings();
    call(::game::exe::fn::optionsScreen::buildMainList, s);
}
void commitAnswer(s32 answer) {
    if (!owners::options<hot::Ref<u8>>().get()) return;
    refreshOptionsHelp();
    if (answer == kYes) call(::game::exe::fn::optionsScreen::commitSettings, optionsPart(kOptionsScreen));
}
struct VideoOptions { GAP(0, EC); u32 unknownEC, unknownF0; GAP(F4, F6); u8 unknownF6; GAP(F7, 150); u32 unknown150; };
AT_OFFSET(VideoOptions, unknown150, 0x150);
void revertVideo(VideoOptions* s) {
    s->unknownEC = global<u32>(::game::exe::var::menu::cam4ScreenH);
    s->unknownF0 = global<u32>(::game::exe::var::menu::screenHeight);
    s->unknown150 = global<u32>(::game::exe::var::menu::revertVideoValue);
    s->unknownF6 = global<u8>(::game::exe::var::menu::fullScreen);
    applySettings();
    if (!owners::view<hot::Ref<void>>().get()) call(::game::exe::fn::menu::revertVideoCall, 0, {owners::renderer<u32>() + 0x1A28});
}
void soundAnswer(s32 answer) {                                            // keep the new sound settings, or the four values from before
    if (answer != kYes) { for (u32 i = 0; i < 4; ++i) global<u8>(::game::exe::var::menu::soundAnswerValue + i) = global<u8>(::game::exe::var::menu::soundAnswerValue2 + i); return; }
    call(::game::exe::fn::menu::soundAnswerCall, call(::game::exe::fn::menu::soundAnswerCall2, 0), {answer});
    applySettings();
    saveSettings();
}
void optionsExit(void* s) {
    if (!ofGame<u8>(0x61F)) setHelpVariant(owners::helpBar<hot::Ref<u8>>().get(), false);
    callVia<u32>(k3_005F6EF0, ::game::exe::fn::optionsScreen::syncProfileValues, s);
}
String* rowLabel(String* to, const u32* labels, s32 row) {
    to->construct();
    if (labels[row]) to->assign(&global<char>(labels[row]));
    return to;
}
s32 wrapInto(s32 value, s32 low, s32 end) {                               // from the first to the last and back
    if (value < low) return end - 1;
    return value > end - 1 ? low : value;
}
bool cleanNameCharacter(void*, void*, u16* character) {                   // everything but letters, digits and blanks becomes a blank; true = changed
    const u16 c = *character;
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == ' ' || !c) return false;
    *character = ' ';
    return true;
}

// ---- network menus that also serve the game alone
void errorExit(u8* s) { field<u32>(s, 0x54) = 0; global<u32>(::game::exe::var::menu::errorExitValue) = 1; }
void errorSet(Screen* s, s32 error) {
    const bool online = callVirtual<bool>(object<void>(::game::exe::var::networkSession), 5);
    const s32 shown = online ? error : 5;
    field<s32>(s, 0x54) = shown;
    if (shown == 1) field<u32>(s, 0x58) = 0;
    if (s->isShown) call(::game::exe::fn::multiErrorScreen::showMessage, s);
}
void modeReset(u8* s) { global<u32>(::game::exe::var::menu::modeResetValue) = global<u32>(::game::exe::var::menu::modeResetValue2) = 0; field<u32>(s, 0xF4) = 0; }
void modeSelectorExit(void*) { owners::pleaseWait<hot::Ref<Screen>>().get()->isWanted = 0; }
void setMode(s32 mode) {
    global<s32>(::game::exe::var::menu::setModeValue) = mode;
    call(exe::fn::menu::setGameMode, owners::game<hot::Ref<void>>().get(), {mode < 0 || mode > 3 ? mode : global<s32>(::game::exe::var::menu::setModeValue2), 0});
}
void networkMenuShown(u8* part) { call(::game::exe::fn::multiMainMenuScreen::layoutAchievementLocks, part - 0xC); recaptureScroller(part, 0x60); }

// ---- questions: up to seven wait in a row
constexpr s32 kPrompts = 7;
u8* promptConstruct(u8* p) {
    for (const u32 offset : {0x00u, 0x04u, 0x08u, 0x0Cu, 0x10u, 0x14u, 0x20u, 0x24u, 0x2Cu, 0x30u, 0x38u, 0x3Cu}) field<u32>(p, offset) = 0;
    p[0x18] = 0;
    field<u32>(p, 0x28) = 1;
    p[0x40] = 1;
    field<u32>(p, 0x44) = kPrompts;                                       // its place: none
    return p;
}
void promptDismissAll(void* s) { for (s32 i = 0; i < kPrompts; ++i) call(exe::fn::menu::dismissPrompt, s, {i}); }
void promptComplete(u8* s, s32 answer) {
    u8* slot = s + 0x60 + 0x48 * field<s32>(s, 0x258);
    const u32 callback = field<u32>(slot, 0xC);
    field<u32>(slot, 0xC) = 0;
    slot[0x40] = 1;
    call(exe::fn::menu::dismissPrompt, s, {field<s32>(s, 0x258)});
    if (callback) call(callback, answer);
    call(exe::fn::input::update, input(), {0.0f});
    u8* devices = owners::inputDevices<hot::Ref<u8>>().get();
    devices[0xDD] = callRegistersVia<bool>(k3_00A91020, ::game::exe::fn::inputDeviceTable::anyDynamicDeviceButtonDown, devices, 0);            // the key that answered counts as pressed
}
void promptActivated(u8* part, u32 list, u32) {                           // four lists, four answers
    static constexpr s32 kAnswers[] = {1, 0, 2, 3};
    for (u32 i = 0; i < 4; ++i)
        if (list == field<u32>(part, 0x20 + 4 * i)) { promptComplete(part - 8, kAnswers[i]); return; }
}
void promptFocusLast(u8* s) {
    if (field<u32>(s, 0x264)) return;
    Widget* list = at(s, 0x24);
    selectRow(list, field<s32>(list, 0x104) - 1);
}

// ---- managers: each runs a family of screens
struct Manager { u32 table; u8 unknown04[0x38]; u8 isActive, gap3D[3]; };
static_assert(sizeof(Manager) == 0x40);
template <u32 TABLE> Manager* constructManager(Manager* m) { call(exe::fn::menu::managerBase, m); m->table = TABLE; return m; }
Manager* constructMainMenu(Manager* m) {
    constructManager<::game::exe::vtable::MainMenu>(m);
    for (u32 offset = 0x40; offset <= 0x70; offset += 4) field<u32>(m, offset) = 0;
    field<u8>(m, 0x74) = 0;
    return m;
}
Manager* constructTitle(Manager* m) {
    constructManager<::game::exe::var::menu::constructTitleValue>(m);
    global<u32>(::game::exe::var::menu::title) = addressOf(m);
    field<u32>(m, 0x40) = 0;
    return m;
}
Manager* constructHud(Manager* m) {
    constructManager<::game::exe::vtable::InGameInterface>(m);
    for (const u32 offset : {0x100u, 0x104u, 0xECu, 0x54u}) field<u32>(m, offset) = 0;
    field<u8>(m, 0xFD) = 0;
    return m;
}
void destroyAttract(Manager* m) {
    m->table = ::game::exe::vtable::AttractScreen;
    global<u32>(::game::exe::var::menu::destroyAttractValue) = 0;
    removePage(at(m, 0x40));
    call(exe::fn::menu::endManager, m);
}
void destroyTitle(Manager* m) {
    m->table = ::game::exe::vtable::DestroyTitleTable;
    global<u32>(::game::exe::var::menu::title) = 0;
    if (Screen* s = field<Ref<Screen>>(m, 0x40).get()) { callVirtual(s, 3, {1}); field<u32>(m, 0x40) = 0; }
    call(exe::fn::menu::endManager, m);
}
void deactivate(Manager* m) {
    m->isActive = 0;
    callRegisters(exe::fn::menu::level4, 0, 0, {0});
    call(exe::fn::menu::inputLevel4, 0, {owners::game<hot::Ref<void>>().get(), 0});
}
void titleActivate(Manager* m) { call(exe::fn::menu::activateManager, m); showNow(field<Ref<Screen>>(m, 0x40).get()); }
void titleUpdate(Manager* m, float seconds) {
    callVirtual(owners::inputDevices<hot::Ref<void>>().get(), 1, {seconds});
    updateScreen(field<Ref<Screen>>(m, 0x40).get(), seconds);
}
void titleSkip(void*) {
    callVia<u32>(k3_00BD3450, ::game::exe::fn::mission::storageCheckAgain, owners::storage<hot::Ref<void>>().get());
    if (ofGame<u32>(0x5E8)) return;
    call(exe::fn::menu::requestState, owners::game<hot::Ref<void>>().get(), {4});
    ofGame<u8>(0x5EC) = 0;
}
void storageDone(void*) {
    if (field<u32>(owners::storage<hot::Ref<void>>().get(), 8)) return;
    promptDismissAll(call<void*>(::game::exe::fn::mission::promptScreen, 0));
    titleSkip(nullptr);
}
s32 deviceButtonHeld(Screen* s) { return callVirtual<bool>(s, 8, {0}) || callVirtual<bool>(s, 8, {0xE}); }
void logoMovieDone(void*) { if (void* logos = owners::logoSequence<hot::Ref<void>>().get()) call(::game::exe::fn::logoSequence::advanceOrFinish, logos); }
void restoreLevel(s32 level, u32 saved) {
    global<u8>(::game::exe::var::screens::tableEnd) = 1;
    callVia<u32>(k3_004F81D0, ::game::exe::fn::screenList::assign, ::game::exe::var::menu::priorityLists + 0x10 * level, {saved});
    call(::game::exe::fn::frontEndScreens::recomputeRequests, 0);
}

x32::Rep rows[] = {
    MENU_ROW(0x4F89A0, moviePlays),
    MENU_ROW(0x4F8AC0, movieStop),
    MENU_ROW(0x4FAAB0, movieStopCurrent),
    MENU_ROW(0x4F8970, movieOnEnd),
    MENU_ROW(0x4F8BA0, moviePlaysFile),
    MENU_ROW(0x4F89D0, movieDefaultEnd),
    MENU_ROW(0x4C7ED0, finishMovie),
    MENU_ROW2(0x4F90D0, readNavigation),
    MENU_ROW2(0x6964B0, readSideKeys),
    MENU_ROW2(0x696540, readPageKeys),
    MENU_ROW(0x696430, readClick),
    MENU_ROW(0x696450, readClickRepeats),
    MENU_ROW(0x4B43B0, anyButtonEdge),
    MENU_ROW(0x518DA0, frameSelect),
    MENU_ROW2(0x518D60, frameSelectWithTitle),
    MENU_ROW2(0x517CB0, rankIcon),
    MENU_ROW(0x549620, setHelpVariant),
    MENU_ROW(0x5495E0, commandBarHideOthers),
    MENU_ROW(0x527D50, rowChanged),
    MENU_ROW(0x60DA40, rowChangedWithValue),
    MENU_ROW(0x52D6B0, rowChangedCredits),
    MENU_ROW(0x52D200, rowTouched),
    MENU_ROW(0x5886C0, libraryOpen),
    MENU_ROW(0x5861A0, backgroundMovieDone),
    MENU_ROW(0x58D9D0, missionMovieDone),
    MENU_ROW(0x590E40, textRequestDone),
    MENU_ROW(0x57D3B0, quitAnswer),
    MENU_ROW(0x58F540, missionDetailAnswer),
    MENU_ROW(0x592AD0, playAnswer),
    MENU_ROW(0x58F560, mainExit),
    MENU_ROW(0x588460, speechDone),
    MENU_ROW(0x622E00, rewardsSpeechDone),
    MENU_ROW(0x5807D0, newProfileCancel),
    MENU_ROW(0x626720, rewardsRecapture),
    MENU_ROW(0x51B8C0, briefingActivated),
    MENU_ROW(0x5C4040, missionTreeUpdate),
    MENU_ROW(0x5C3850, missionIndex),
    MENU_ROW(0x67DED0, unitLibraryExit),
    MENU_ROW(0x506510, libraryResetOrder),
    MENU_ROW(0x527C80, layoutSetPayload),
    MENU_ROW(0x527CB0, layoutTakePayload),
    MENU_ROW(0x527E30, layoutActivated),
    MENU_ROW(0x5289B0, layoutUpdate),
    MENU_ROW(0x527BE0, layoutSelected),
    MENU_ROW(0x55F9E0, presetAnswer),
    MENU_ROW(0x55FA10, revertAnswer),
    MENU_ROW(0x55D330, sliderChanged),
    MENU_ROW(0x5EFCB0, defaultsAnswer),
    MENU_ROW(0x5F5B90, applyAnswer),
    MENU_ROW(0x5F6FB0, commitAnswer),
    MENU_ROW(0x5EFCF0, revertVideo),
    MENU_ROW(0x5F01C0, soundAnswer),
    MENU_ROW(0x5F7020, optionsExit),
    MENU_ROW2(0x5F0220, rowLabel),
    MENU_ROW2(0x5EF4D0, wrapInto),
    MENU_ROW2(0x5EF500, cleanNameCharacter),
    MENU_ROW(0x5D1F90, errorExit),
    MENU_ROW(0x5D2E70, errorSet),
    MENU_ROW(0x5EA7F0, modeReset),
    MENU_ROW(0x5EA960, modeSelectorExit),
    MENU_ROW(0x5D5660, setMode),
    MENU_ROW(0x5EA700, networkMenuShown),
    MENU_ROW(0x509D70, recaptureScrollerAt<0x64>),
    MENU_ROW(0x5EA940, recaptureScrollerAt<0x30>),
    MENU_ROW(0x5FFAA0, recaptureScrollerAt<0x90>),
    MENU_ROW(0x530F40, promptConstruct),
    MENU_ROW(0x530650, promptDismissAll),
    MENU_ROW(0x532C50, promptComplete),
    MENU_ROW(0x532D70, promptActivated),
    MENU_ROW(0x530C20, promptFocusLast),
    MENU_ROW(0x689800, constructManager<0xCF78C4>),
    MENU_ROW(0x686170, constructMainMenu),
    MENU_ROW(0x68D760, constructTitle),
    MENU_ROW(0x68A990, constructHud),
    MENU_ROW(0x689C60, destroyAttract),
    MENU_ROW(0x68D7E0, destroyTitle),
    MENU_ROW(0x683AA0, deactivate),
    MENU_ROW(0x68D7B0, titleActivate),
    MENU_ROW(0x68D850, titleUpdate),
    MENU_ROW(0x68D8A0, titleSkip),
    MENU_ROW(0x67CA40, storageDone),
    MENU_ROW(0x67C880, deviceButtonHeld),
    MENU_ROW(0x685060, logoMovieDone),
    MENU_ROW2(0x4F8390, restoreLevel),
};
extern "C" const x32::Fn k3a_004F8390 = (game::entryOf<x32::CC_FASTCALL, &restoreLevel>()); extern "C" void k3_004F8390(x32::Cpu& c) { k3a_004F8390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B43B0 = (game::entryOf<x32::CC_THISCALL, &anyButtonEdge>()); extern "C" void k3_004B43B0(x32::Cpu& c) { k3a_004B43B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F8970 = (game::entryOf<x32::CC_THISCALL, &movieOnEnd>()); extern "C" void k3_004F8970(x32::Cpu& c) { k3a_004F8970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F89A0 = (game::entryOf<x32::CC_THISCALL, &moviePlays>()); extern "C" void k3_004F89A0(x32::Cpu& c) { k3a_004F89A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F8AC0 = (game::entryOf<x32::CC_THISCALL, &movieStop>()); extern "C" void k3_004F8AC0(x32::Cpu& c) { k3a_004F8AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F8BA0 = (game::entryOf<x32::CC_THISCALL, &moviePlaysFile>()); extern "C" void k3_004F8BA0(x32::Cpu& c) { k3a_004F8BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00517CB0 = (game::entryOf<x32::CC_FASTCALL, &rankIcon>()); extern "C" void k3_00517CB0(x32::Cpu& c) { k3a_00517CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00518D60 = (game::entryOf<x32::CC_FASTCALL, &frameSelectWithTitle>()); extern "C" void k3_00518D60(x32::Cpu& c) { k3a_00518D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00527C80 = (game::entryOf<x32::CC_THISCALL, &layoutSetPayload>()); extern "C" void k3_00527C80(x32::Cpu& c) { k3a_00527C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00527CB0 = (game::entryOf<x32::CC_THISCALL, &layoutTakePayload>()); extern "C" void k3_00527CB0(x32::Cpu& c) { k3a_00527CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00530650 = (game::entryOf<x32::CC_THISCALL, &promptDismissAll>()); extern "C" void k3_00530650(x32::Cpu& c) { k3a_00530650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00530C20 = (game::entryOf<x32::CC_THISCALL, &promptFocusLast>()); extern "C" void k3_00530C20(x32::Cpu& c) { k3a_00530C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00532C50 = (game::entryOf<x32::CC_THISCALL, &promptComplete>()); extern "C" void k3_00532C50(x32::Cpu& c) { k3a_00532C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005495E0 = (game::entryOf<x32::CC_THISCALL, &commandBarHideOthers>()); extern "C" void k3_005495E0(x32::Cpu& c) { k3a_005495E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00549620 = (game::entryOf<x32::CC_THISCALL, &setHelpVariant>()); extern "C" void k3_00549620(x32::Cpu& c) { k3a_00549620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005886C0 = (game::entryOf<x32::CC_THISCALL, &libraryOpen>()); extern "C" void k3_005886C0(x32::Cpu& c) { k3a_005886C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C3850 = (game::entryOf<x32::CC_THISCALL, &missionIndex>()); extern "C" void k3_005C3850(x32::Cpu& c) { k3a_005C3850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D2E70 = (game::entryOf<x32::CC_THISCALL, &errorSet>()); extern "C" void k3_005D2E70(x32::Cpu& c) { k3a_005D2E70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D5660 = (game::entryOf<x32::CC_THISCALL, &setMode>()); extern "C" void k3_005D5660(x32::Cpu& c) { k3a_005D5660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EA7F0 = (game::entryOf<x32::CC_THISCALL, &modeReset>()); extern "C" void k3_005EA7F0(x32::Cpu& c) { k3a_005EA7F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EF4D0 = (game::entryOf<x32::CC_FASTCALL, &wrapInto>()); extern "C" void k3_005EF4D0(x32::Cpu& c) { k3a_005EF4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005EF500 = (game::entryOf<x32::CC_FASTCALL, &cleanNameCharacter>()); extern "C" void k3_005EF500(x32::Cpu& c) { k3a_005EF500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0067C880 = (game::entryOf<x32::CC_THISCALL, &deviceButtonHeld>()); extern "C" void k3_0067C880(x32::Cpu& c) { k3a_0067C880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00683AA0 = (game::entryOf<x32::CC_THISCALL, &deactivate>()); extern "C" void k3_00683AA0(x32::Cpu& c) { k3a_00683AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00686170 = (game::entryOf<x32::CC_THISCALL, &constructMainMenu>()); extern "C" void k3_00686170(x32::Cpu& c) { k3a_00686170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00689800 = (game::entryOf<x32::CC_THISCALL, &constructManager<::game::exe::var::rdata::rdata_CF78C4>>()); extern "C" void k3_00689800(x32::Cpu& c) { k3a_00689800(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068A990 = (game::entryOf<x32::CC_THISCALL, &constructHud>()); extern "C" void k3_0068A990(x32::Cpu& c) { k3a_0068A990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068D760 = (game::entryOf<x32::CC_THISCALL, &constructTitle>()); extern "C" void k3_0068D760(x32::Cpu& c) { k3a_0068D760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0068D8A0 = (game::entryOf<x32::CC_THISCALL, &titleSkip>()); extern "C" void k3_0068D8A0(x32::Cpu& c) { k3a_0068D8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00696450 = (game::entryOf<x32::CC_THISCALL, &readClickRepeats>()); extern "C" void k3_00696450(x32::Cpu& c) { k3a_00696450(c); }   // K3 direct target
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
