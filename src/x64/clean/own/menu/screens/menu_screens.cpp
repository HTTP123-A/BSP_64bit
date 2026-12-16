// menu_screens.cpp - the short functions of the screens outside a battle: main menu, options, controls, library, questions, errors; and the managers that run them.
#include "../menu.h"
#include "../../shared/limits.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace menu {
namespace {
constexpr char kModule[] = "menu_menu_screens";
namespace fn {
constexpr u32 kPushNetworkScreen = 0x688AD0, kPopNetworkScreen = 0x6881F0, kSetSession = 0x76FAD0, kSetGameMode = 0x4BC890;
constexpr u32 kStopMovie = 0xAAC870, kMoviePlays = 0xAAC8E0, kFrameOwner = 0x4C1AC0, kApplyFrame = 0x518C80;
constexpr u32 kApplySettings = 0x8D5B50, kControls = 0x5547D0, kFiles = 0x4FC150, kFileStore = 0xBE80B0, kRemoveFile = 0xBE7130;
constexpr u32 kManagerBase = 0x684E10, kEndManager = 0x684FA0, kActivateManager = 0x684700, kLevel4 = 0x4F8710, kInputLevel4 = 0x4D8C00;
constexpr u32 kFinishPrompt = 0x532C50, kDismissPrompt = 0x532A20, kPrompts = 0x425D10, kRequestState = 0x4D7920;
}  // namespace fn
// screens of the main menu by their place in its manager
constexpr u32 kMainScreen = 0x58, kRewards = 0x60, kLibrary = 0x70;
constexpr u32 kOptionsScreen = 0x40, kControlScreen = 0x48;               // in the manager of the options
enum Answer : s32 { kYes = 1, kNo = 2, kThird = 3 };                      // what a question hands to its callback ?

Widget* at(void* s, u32 offset) { return field<Ref<Widget>>(s, offset).get(); }
u8* mainScreen() { return menuScreen<u8>(kMainScreen); }
u8* optionsManager() { return object<u8>(calls::kOptionsMenu); }
u8* optionsPart(u32 offset) { return field<Ref<u8>>(optionsManager(), offset).get(); }
void saveSettings() { call(calls::kSaveSettings, exe::var::settingsObject, {calls::kNothingToDo}); }
void applySettings() { call(fn::kApplySettings, exe::var::settingsObject); }
void recaptureScroller(u8* s, u32 offset) { call(calls::kRecaptureScroller, s + offset); }
template <u32 OFFSET> void recaptureScrollerAt(u8* s) { recaptureScroller(s, OFFSET); }

// ---- film player
struct MoviePlayer : Screen { GAP(08, 20); Ref<Widget> movie, completion[2], page; };
AT_OFFSET(MoviePlayer, page, 0x2C);
u32 moviePlays(MoviePlayer* p) { return p->movie ? call(fn::kMoviePlays, p->movie) : 0; }
void movieStop(MoviePlayer* p) {
    if (p->movie) call(fn::kStopMovie, p->movie);
    show(p->page, false);
    p->isWanted = 0;
}
void movieStopCurrent(void*) { movieStop(object<MoviePlayer>(calls::kMoviePlayer)); }
void movieOnEnd(MoviePlayer* p, u32 callback) { for (const Ref<Widget>& m : p->completion) callVirtual(m.get(), 31, {callback}); }
bool moviePlaysFile(MoviePlayer* p, const String* name) {
    return p->movie && callVia<bool>(k3_00435C40, 0x435C40, &field<String>(p->movie.get(), 0xFC), {name}) && moviePlays(p) != 0;
}
void finishMovie(void* game) {                                            // the game goes on after a film
    field<u8>(game, 0x7184) = 0;
    setInputContext(0x10, 0);
    auto* player = object<MoviePlayer>(calls::kMoviePlayer);
    movieStop(player);
    player->isWanted = 0;
    field<u8>(game, 0x5EC) = 0;
}
void movieDefaultEnd(void*) {
    const s32 state = missionState();
    if (state == 1 || state == 2 || state == 4) return;
    finishMovie(theGame());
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
    const bool down = callRegistersVia<bool>(k3_00A91020, 0xA91020, devices, 0);
    const bool edge = down && !devices[0xDD];
    devices[0xDD] = down;
    return edge;
}

// ---- frame around the menus: title, selected entry
void frameSelect(u32 page) { global<u32>(0xE18D84) = page; call(fn::kApplyFrame, call(fn::kFrameOwner, 0)); }
void frameSelectWithTitle(u32 page, u32 entry, u32 variant, const String* title) {
    global<u32>(0xE18D84) = page;
    global<u32>(0xE18D88) = entry;
    global<u32>(0xE18D8C) = variant;
    call(fn::kApplyFrame, call(fn::kFrameOwner, 0));
    if (!title->isEmpty()) call(0x5189B0, title);
}
void rankIcon(Widget* icon, s32 rank) { setFrame(icon, std::clamp(rank - 1, 0, 0x13)); }
void setHelpVariant(u8* s, bool other) {
    show(at(s, 0x2C), !other);
    show(at(s, 0x30), other);
    s[0x20] = other;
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
    openScreen(mainMenu(), 0xB);
    u8* library = menuScreen<u8>(kLibrary);
    field<u32>(library, 0x94) = 4;
    field<u32>(library, 0x98) = 99;
}
void backgroundMovieDone(void*) { call(0x5845D0, mainScreen()); }
void missionMovieDone(void*) { call(0x58BDF0, mainScreen()); }
void textRequestDone(void*) { callVia<u32>(k3_00590A00, 0x590A00, mainScreen(), {1}); }
void quitAnswer(s32 answer) { if (answer == kYes) global<u8>(0xE1AE75) = 1; }
void missionDetailAnswer(s32 answer) {
    if (!answer) return;
    mainScreen()[0x5C] = 0;
    call(0x58C010, mainScreen());
}
void playAnswer(s32 answer) { call(0x592640, mainScreen(), {answer}); }
void mainExit(u8* s) {
    show(at(s, 0x2F0), false);
    s32& page = global<s32>(0xE08874);
    if (missionState() != 0xA && (page < 1 || page > 3)) page = 1;
    call(0x583E50, s);
    call(0x58D9E0, s, {1});
}
void removeFile(const String* name) { call(fn::kRemoveFile, call(fn::kFileStore, call(fn::kFiles, 0)), {name}); }
void speechDone(void*, const String* file, u32) {                         // a speech was played from a file made for it
    if (mainMenu() && mainScreen()) callVia<u32>(k3_00585C50, 0x585C50, mainScreen(), {file});
    removeFile(file);
}
void rewardsSpeechDone(void*, const String* file, u32) {
    callVia<u32>(k3_0061F9D0, 0x61F9D0, menuScreen(kRewards), {file});
    removeFile(file);
}
void newProfileCancel(u8* s) {
    Widget* text = at(s, 0x24);
    setText(text, "FE.main_newprofile");
    call(0xAB95F0, text, {2});
    callVia<u32>(k3_00A966E0, 0xA966E0, s, {0, 0});
    setActive(at(s, 0x1AC), true);
    at(s, 0x1AC)->isDisabled = 0;
}
void rewardsRecapture(u8* s) { for (const u32 scroller : {0x5Cu, 0x190u, 0x11Cu}) recaptureScroller(s, scroller); }
void briefingActivated(u8* s, u32, u32) {
    if (selectedRow(at(s, 0x10)) != field<s32>(s, 0x44) + field<s32>(s, 0x48)) return;
    if (isNetworkGame()) call(fn::kPopNetworkScreen, object<void>(calls::kNetworkMenu));
    else openScreen(mainMenu(), 2);
}
void missionTreeUpdate(Screen*, float) {
    if (actionRepeats(0x4B)) openScreen(mainMenu(), 1);
    else call(0x427190, call(0x4C1E90, 0), {3});
}
s32 missionIndex(void* s, u32 name) {
    s32 found[2];
    callVia<u32>(k3_005C3470, 0x5C3470, s, {found, name});
    return found[0];
}
void unitLibraryExit(u8* s) {
    deleteWidget(field<Ref<Widget>>(s, 0xE0));
    call(fn::kStopMovie, at(s, 0x94));
    call<u32>(0x5884A0, mainScreen());                                         // music of the menu again
    if (!s[0x104]) return;
    callVia<u32>(k3_007FA1B0, 0x7FA1B0, &ofGame<u8>(0x650), {0, calls::kNothingToDo});
    s[0x104] = 0;
}
void libraryResetOrder(u8* s) {
    field<u32>(s, 0x134) = 0;
    auto* places = reinterpret_cast<s32*>(call<u8*>(0x437F50, 0) + 0x10);
    for (s32 i = 0; i < game::limits::kUnitClasses; ++i) places[i] = places[game::limits::kUnitClasses + i] = i;    // class -> place and back (shared/limits.h)
    call(0x4F8FA0, s);
}

// ---- controls
void layoutSetPayload(u8* s, u8 a, u8 b, u8 c, u8 d) { s[0x28] = a; s[0x29] = b; s[0x2A] = c; s[0x2B] = d; s[0x2C] = 1; }
void layoutTakePayload(u8* s, u8* a, u8* b, u8* c, u8* d) {
    if (!s[0x2C]) return;
    *a = s[0x28]; *b = s[0x29]; *c = s[0x2A]; *d = s[0x2B];
    s[0x2C] = 0;
}
void layoutActivated(void*, u32, u32) { soundRequests()[0x1D] = 1; }
void layoutUpdate(Screen*, float) { if (actionRepeats(0x4B)) openScreen(optionsManager(), 0xC); }
void layoutSelected(u8* s, u32, Widget* list) {                           // one picture per layout
    s32& layout = global<s32>(0xE08670);
    layout = selectedRow(list);
    for (s32 i = 0; i < 3; ++i) show(at(s, 0x14 + 4 * static_cast<u32>(i)), i == layout);
}
void presetAnswer(s32 answer) {
    if (answer != kYes) return;
    callVia<u32>(k3_0055F710, 0x55F710, optionsPart(kControlScreen));
    saveSettings();
}
void revertAnswer(s32 answer) {
    if (answer == kYes || answer == kThird) {
        u8* s = optionsPart(kControlScreen);
        if (answer == kYes) saveSettings();
        else callVia<u32>(k3_006AA2D0, 0x6AA2D0, call(fn::kControls, 0));                      // the controls as they were before
        ++field<s32>(s, 0x16C);
        call(0x55E3A0, s, {0});
    }
    field<float>(optionsPart(kControlScreen), 0x10) = 0.5f;
    call(0x698A10, &ofGame<u8>(0x3C));
}
void sliderChanged(u8* s, Widget* slider) {
    if (field<s32>(s, 0x15C) == 3) return;
    const u32 row = slider->userData;
    if (!row || row >> 16) return;                                        // larger values are pointers
    if (static_cast<u32>(selectedRow(at(s, 0x14))) != (row & 0xFF)) return;
    if (const u32 value = call(0x5F2290, slider)) callVia<u32>(k3_0055CCC0, 0x55CCC0, s - 0xC, {value});
}

// ---- options
void defaultsAnswer(s32 answer) { if (optionsManager() && answer == kNo) callVia<u32>(k3_005EFAB0, 0x5EFAB0, optionsPart(kOptionsScreen)); }
void refreshOptionsHelp() { call(0x5F0CD0, optionsPart(kOptionsScreen)); }
void applyAnswer(s32 answer) {
    if (!optionsManager()) return;
    refreshOptionsHelp();
    if (answer != kYes) return;
    u8* s = optionsPart(kOptionsScreen);
    applySettings();
    call(0x5F54F0, s);
}
void commitAnswer(s32 answer) {
    if (!optionsManager()) return;
    refreshOptionsHelp();
    if (answer == kYes) call(0x5F65C0, optionsPart(kOptionsScreen));
}
struct VideoOptions { GAP(0, EC); u32 unknownEC, unknownF0; GAP(F4, F6); u8 unknownF6; GAP(F7, 150); u32 unknown150; };
AT_OFFSET(VideoOptions, unknown150, 0x150);
void revertVideo(VideoOptions* s) {
    s->unknownEC = global<u32>(0xF88994);
    s->unknownF0 = global<u32>(0xF88998);
    s->unknown150 = global<u32>(0xF889F8);
    s->unknownF6 = global<u8>(0xF8899E);
    applySettings();
    if (!hud()) call(0xA4D46A, 0, {global<u32>(0xF8D394) + 0x1A28});
}
void soundAnswer(s32 answer) {                                            // keep the new sound settings, or the four values from before
    if (answer != kYes) { for (u32 i = 0; i < 4; ++i) global<u8>(0xF889C1 + i) = global<u8>(0xF889C5 + i); return; }
    call(0xA4C2D0, call(0x4C1710, 0), {answer});
    applySettings();
    saveSettings();
}
void optionsExit(void* s) {
    if (!ofGame<u8>(0x61F)) setHelpVariant(object<u8>(calls::kHelpBar), false);
    callVia<u32>(k3_005F6EF0, 0x5F6EF0, s);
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
void errorExit(u8* s) { field<u32>(s, 0x54) = 0; global<u32>(0xE08898) = 1; }
void errorSet(Screen* s, s32 error) {
    const bool online = callVirtual<bool>(object<void>(calls::kNetworkSession), 5);
    const s32 shown = online ? error : 5;
    field<s32>(s, 0x54) = shown;
    if (shown == 1) field<u32>(s, 0x58) = 0;
    if (s->isShown) call(0x5D24F0, s);
}
void modeReset(u8* s) { global<u32>(0xE19610) = global<u32>(0xE19614) = 0; field<u32>(s, 0xF4) = 0; }
void modeSelectorExit(void*) { object<Screen>(0xE19698)->isWanted = 0; }
void setMode(s32 mode) {
    global<s32>(0xE19564) = mode;
    call(fn::kSetGameMode, theGame(), {mode < 0 || mode > 3 ? mode : global<s32>(0xE19568), 0});
}
void networkMenuShown(u8* part) { call(0x5EA030, part - 0xC); recaptureScroller(part, 0x60); }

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
void promptDismissAll(void* s) { for (s32 i = 0; i < kPrompts; ++i) call(fn::kDismissPrompt, s, {i}); }
void promptComplete(u8* s, s32 answer) {
    u8* slot = s + 0x60 + 0x48 * field<s32>(s, 0x258);
    const u32 callback = field<u32>(slot, 0xC);
    field<u32>(slot, 0xC) = 0;
    slot[0x40] = 1;
    call(fn::kDismissPrompt, s, {field<s32>(s, 0x258)});
    if (callback) call(callback, answer);
    call(exe::fn::input::update, input(), {0.0f});
    u8* devices = object<u8>(calls::kInputDevices);
    devices[0xDD] = callRegistersVia<bool>(k3_00A91020, 0xA91020, devices, 0);            // the key that answered counts as pressed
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
template <u32 TABLE> Manager* constructManager(Manager* m) { call(fn::kManagerBase, m); m->table = TABLE; return m; }
Manager* constructMainMenu(Manager* m) {
    constructManager<0xCF774C>(m);
    for (u32 offset = 0x40; offset <= 0x70; offset += 4) field<u32>(m, offset) = 0;
    field<u8>(m, 0x74) = 0;
    return m;
}
Manager* constructTitle(Manager* m) {
    constructManager<0xCF7A98>(m);
    global<u32>(0xE198C8) = addressOf(m);
    field<u32>(m, 0x40) = 0;
    return m;
}
Manager* constructHud(Manager* m) {
    constructManager<0xCF7A60>(m);
    for (const u32 offset : {0x100u, 0x104u, 0xECu, 0x54u}) field<u32>(m, offset) = 0;
    field<u8>(m, 0xFD) = 0;
    return m;
}
void destroyAttract(Manager* m) {
    m->table = 0xCF78E8;
    global<u32>(0xE198BC) = 0;
    removePage(at(m, 0x40));
    call(fn::kEndManager, m);
}
void destroyTitle(Manager* m) {
    m->table = 0xCF7A98;
    global<u32>(0xE198C8) = 0;
    if (Screen* s = field<Ref<Screen>>(m, 0x40).get()) { callVirtual(s, 3, {1}); field<u32>(m, 0x40) = 0; }
    call(fn::kEndManager, m);
}
void deactivate(Manager* m) {
    m->isActive = 0;
    callRegisters(fn::kLevel4, 0, 0, {0});
    call(fn::kInputLevel4, 0, {theGame(), 0});
}
void titleActivate(Manager* m) { call(fn::kActivateManager, m); showNow(field<Ref<Screen>>(m, 0x40).get()); }
void titleUpdate(Manager* m, float seconds) {
    callVirtual(object<void>(calls::kInputDevices), 1, {seconds});
    updateScreen(field<Ref<Screen>>(m, 0x40).get(), seconds);
}
void titleSkip(void*) {
    callVia<u32>(k3_00BD3450, 0xBD3450, object<void>(0x109CECC));
    if (ofGame<u32>(0x5E8)) return;
    call(fn::kRequestState, theGame(), {4});
    ofGame<u8>(0x5EC) = 0;
}
void storageDone(void*) {
    if (field<u32>(object<void>(0x109CECC), 8)) return;
    promptDismissAll(call<void*>(fn::kPrompts, 0));
    titleSkip(nullptr);
}
s32 deviceButtonHeld(Screen* s) { return callVirtual<bool>(s, 8, {0}) || callVirtual<bool>(s, 8, {0xE}); }
void logoMovieDone(void*) { if (void* logos = object<void>(0xE198A4)) call(0x685070, logos); }
void restoreLevel(s32 level, u32 saved) {
    global<u8>(0xE18CDC) = 1;
    callVia<u32>(k3_004F81D0, 0x4F81D0, 0xE18CE8 + 0x10 * level, {saved});
    call(0x4F7620, 0);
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
const bool installed = game::install(rows);
}  // namespace
}  // namespace menu
