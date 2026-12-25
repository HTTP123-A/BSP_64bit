// hints_loading_menu.h - update of the hints screen, loading screen, list of multiplayer sessions, pages of the main menu
// Field names come from use; names marked "guess" are not proven.
#pragma once
#include "gui_common.h"

namespace gui::hints_loading_menu {

// ---------------------------------------------------------------- calls typed once
inline void setActive(const GuiWidget* widget, int32_t active) { vcall<void, 0x60>(widget, active); }   // takes input or not (guess)
inline void setSwitchLook(const GuiWidget* widget, int32_t look) { vcall<void, 0x84>(widget, look); }
inline void setButtonLook(const GuiWidget* widget, int32_t look) { vcall<void, 0x88>(widget, look, 0, 1.0f); }
inline void setHintPause(int32_t pause) { game::gameSetHintPause(theGame(), pause); }

// ---------------------------------------------------------------- hints

inline const CalledString& fillActiveHint(CalledString* name) { return *game::awardTrackerCopyActiveHintName<const CalledString*>(awardTracker(), name); }
inline void finishActiveHint() { game::awardTrackerFinishActiveHint(awardTracker()); }
inline void stopCue(Ptr32<Counted>* playing) { game::soundReferenceAdopt(playing, 0); }
inline bool autoTestStep(int32_t step) { return game::autoTestStep<bool>(game::profileHintsOwnerGetSingleton(), step); }

// the hint starts with half of its size and grows to all of it
inline Vec2 growingSize(const Vec2& full, float grown, float growTime) {
    const float halfWidth = full.x * 0.5f, halfHeight = full.y * 0.5f;
    const float width = halfWidth * grown / growTime, height = halfHeight * grown / growTime;
    return {width + halfWidth, height + halfHeight};
}

inline void finishLargeHint(HudHintsScreen* self) {
    setSize(self->largeBack, &self->largeSize);
    self->grownTime = self->growTime;
    setVisible(self->largeText, 1);
    setVisible(self->widget3C, 1);
    setVisible(self->widget40, 1);
    CalledString press("hints.pressa");
    if (global<uint8_t>(game::kGamepadPresent) == 0) press.assign("hints.pressenter");      // no gamepad
    setText(self->buttonText, &press);
    setVisible(self->buttonText, 1);
    setVisible(self->largeTitle, 1);
    stopCue(&self->playing[1]);
}
inline void finishSmallHint(HudHintsScreen* self) {
    setVisible(self->smallText, 1);
    if (self->timeLeft != 0.0f) setVisible(self->widget44, 1);
    setSize(self->smallBack, &self->smallSize);
    stopCue(&self->playing[0]);
}

// the lesson that follows the one just read, "" = none
inline void chooseNextLesson(const CalledString& lesson, CalledString* next) {
    if (lesson.sameAs("BASICPLANE")) next->assign("BASICPLANE2");              // BASICPLANE -> BASICPLANE2
    else if (lesson.sameAs("BASICPLANE2")) next->assign("BASICPLANE3");         // BASICPLANE2 -> BASICPLANE3
    else if (lesson.sameAs("BASICSHIP")) next->assign("BASICSHIP2");         // BASICSHIP -> BASICSHIP2
    else if (lesson.sameAs("BASICSUB")) next->assign("BASICSUB2");         // BASICSUB -> BASICSUB2
}

// large hint in game mode 8 (naval academy, guess): waits for the key, closes the hint and starts the next lesson
inline void updateLesson(HudHintsScreen* self) {
    constexpr int32_t kInputLevel = 0x1B, kActionConfirm = 0x4A, kAutoTestHint = 14;                    // names are guesses
    if (theGame()->flag634 == 0 && self->grownTime == self->growTime) {
        game::gameSetCinematicMode(theGame(), 1, 1, 1);
        game::inputManagerSetContextLevel5(kInputLevel);
    }
    if (!game::inputActionWasReleasedThisFrame(kActionConfirm) && !autoTestStep(kAutoTestHint)) return;
    game::gameSetCinematicMode(theGame(), 0, 0, 1);
    setHintPause(1);
    game::inputManagerSetContextLevel(inputManager(), kInputLevel, 0);
    game::gameSetGuiLayersVisible(theGame(), 1);
    self->pausing = 0;
    self->flag09 = 0;
    setVisible(self->largeGroup, 0);
    setHintPause(0);
    self->timeLeft = 0.0f;
    CalledString next("");
    CalledString lesson;
    fillActiveHint(&lesson);
    chooseNextLesson(lesson, &next);
    finishActiveHint();
    if (next.length != 0) game::awardTrackerTriggerHint(awardTracker(), &next, 0);
}

struct PointerButtons {              // part of the input device at +DE0h (guess)
    uint8_t unknown00[0x1C];
    float firstTime;                 // +1C
    uint8_t firstDown;               // +20
    uint8_t unknown21[3];
    float secondTime;                // +24
    uint8_t secondDown;              // +28
};
static_assert(offsetof(PointerButtons, secondDown) == 0x28);
inline bool clicked(const PointerButtons& buttons) {                     // first button down without the second one
    if (buttons.secondDown != 0 && buttons.secondTime > 0.0f) return false;
    return buttons.firstDown != 0 && buttons.firstTime > 0.0f;
}

// opens the hint, waits for the key or for the end of its time
inline void __fastcall updateHintsScreen(HudHintsScreen* self, int /*edx*/, float elapsed) {
    constexpr int32_t kLessonMode = 8, kAutoTestHint = 14;
    bool noHint;
    {
        CalledString active;
        noHint = fillActiveHint(&active).length == 0;
    }
    if (noHint) return;

    const float grown = self->grownTime, growTime = self->growTime;
    if (grown >= growTime) {
        if (self->pausing != 0) finishLargeHint(self);
        else finishSmallHint(self);
    } else {
        const float grownNow = grown + elapsed;
        self->grownTime = grownNow;
        const bool large = self->pausing != 0;
        const Vec2 size = growingSize(large ? self->largeSize : self->smallSize, grownNow, growTime);
        setSize(large ? self->largeBack : self->smallBack, &size);
    }

    bool goOn = false;
    if (self->pausing != 0) {
        if (game::gameGetEffectiveGameMode<int32_t>(theGame()) == kLessonMode) {
            updateLesson(self);
            return;
        }
        if (self->pausing != 0) goOn = clicked(*reinterpret_cast<const PointerButtons*>(actionTable() + 0xDE0));
    }
    if (goOn || autoTestStep(kAutoTestHint)) game::tutorialHintAdvanceBasicStep(self);

    if (self->endless != 0) return;
    const float timeLeft = self->timeLeft;
    self->timeLeft = timeLeft > 0.0f ? timeLeft - elapsed : 0.0f;
    if (self->timeLeft != 0.0f) return;                                  // below 0 it is set to 0 the next time
    if (isVisible(self->largeGroup)) {
        setVisible(self->largeGroup, 0);
        setHintPause(0);
    } else if (isVisible(self->smallGroup)) {
        setVisible(self->smallGroup, 0);
    }
    finishActiveHint();
}

// ---------------------------------------------------------------- list of multiplayer sessions

inline bool flag85(const GuiWidget* widget) { return widget->flag85 != 0; }                // is drawn (guess)

struct SessionBrowserScreen;
inline void* screenOf(SessionBrowserListener* self) { return reinterpret_cast<uint8_t*>(self) - 0xC; }

enum ScrollDirection : int32_t { kScrollUp = 1, kScrollDown = 2 };       // names are guesses
inline void startAutoScroll(GuiScroller* scroller, ScrollDirection direction) { game::guiScrollerSetAutoScroll(scroller, static_cast<int32_t>(direction), 0.002f, 1); }
inline void beginThumbDrag(GuiScroller* scroller) { game::guiScrollerBeginThumbDrag(scroller); }

inline UserId selectedUser(const void* screen) {                         // GetSelectedXuid: answers in edx:eax
    const uint64_t id = game::multiSessionBrowserScreenGetSelectedXuid(screen);
    return {static_cast<uint32_t>(id), static_cast<uint32_t>(id >> 32)};
}

// the list of sessions gets the focus unless it has it or the filters are open
inline void chooseSessionTab(SessionBrowserListener* self) {
    if (self->sessionTabOn != 0 || flag85(self->filterPanel)) return;
    self->otherTabOn = 0;
    setSwitchLook(self->otherTab, 0);
    setSwitchLook(self->sessionTab, 1);
    self->sessionTabOn = 1;
    setActive(self->sessionPanel, 0);
}

// the texts of the command bar: their first letter is the picture of the button
inline void onSessionCommand(SessionBrowserListener* self, const GuiText* command) {
    constexpr uint8_t kButtonA = 0xA2, kButtonB = 0xA3, kButtonY = 0xA5, kButtonBack = 0xA7;            // names are guesses, except A and B ("select", "back")
    const uint16_t* const text = command->text.text;
    switch (text != nullptr ? *text & 0xFF : 0) {
    case kButtonA:
        if (isVisible(self->filterPanel)) {
            game::multiSessionBrowserScreenApplyFilterEdit(screenOf(self));
            setVisible(self->filterPanel, 0);
            setActive(self->filterPanel, 0);
            setActive(self->filterList, 0);
        } else if (self->sessionTabOn != 0 && !isVisible(self->filterPanel)) {
            game::multiSessionBrowserScreenBeginFilterEdit(screenOf(self));
            setVisible(self->filterPanel, 1);
            setActive(self->filterPanel, 1);
            setActive(self->filterList, 1);
            setVisible(self->widget40, 0);
            setVisible(self->sessionPanel, 1);
        } else {
            game::multiSessionBrowserScreenJoinSelected(screenOf(self));
        }
        return;
    case kButtonB:
        if (isVisible(self->filterPanel)) {
            game::multiSessionBrowserScreenBeginFilterEdit(screenOf(self));
            setVisible(self->filterPanel, 0);
            setActive(self->filterPanel, 0);
            setActive(self->filterList, 0);
        } else {
            game::multiSessionBrowserScreenBackFromResults(screenOf(self));
        }
        return;
    case kButtonBack:
        game::multiSessionBrowserScreenSetPage(screenOf(self), 0);
        return;
    case kButtonY:
        if (flag85(self->sessionPanel) && vcall<bool, 0x198>(global<Ptr32<void>>(game::kOnlineService))) {          // shows the card of the player (guess)
            void* const users = global<Ptr32<void>>(game::kUsers);
            const UserId user = selectedUser(screenOf(self));
            const int32_t slot = game::xenonSystemManagerGetActiveUserSlot<int32_t>(users);
            game::showGamerCard(slot, user.low, user.high);
        }
        return;
    default: return;
    }
}

// one of the arrows beside a filter changes its value
inline void onFilterArrow(SessionBrowserListener* self, const GuiWidget* widget) {
    if (!isVisible(self->filterPanel)) return;
    if (game::nativeStringEqualsCStringInsensitive<bool>(vcall<const NativeString*, 0x28>(widget), "scroll_right_Icon")) {
        game::guiListboxSelectIndexSilently(self->filterList, widget->valueD8);
        game::multiSessionBrowserScreenFilterValueUp(screenOf(self));
    } else if (game::nativeStringEqualsCStringInsensitive<bool>(vcall<const NativeString*, 0x28>(widget), "scroll_left_Icon")) {
        game::guiListboxSelectIndexSilently(self->filterList, widget->valueD8);
        game::multiSessionBrowserScreenFilterValueDown(screenOf(self));
    }
}

// something on the screen was pressed
inline void __fastcall onSessionWidgetPressed(SessionBrowserListener* self, int /*edx*/, const GuiWidget* widget) {
    if (widgetKind(widget) == kKindText) {
        onSessionCommand(self, static_cast<const GuiText*>(widget));
        return;
    }
    if (widget == self->otherTab) {
        if (self->otherTabOn != 0 || flag85(self->filterPanel)) return;
        setSwitchLook(self->otherTab, 1);
        self->sessionTabOn = 0;
        self->otherTabOn = 1;
        setSwitchLook(self->sessionTab, 0);
        setActive(self->sessionPanel, 0);
        return;
    }
    if (widget == self->sessionTab) {
        chooseSessionTab(self);
        return;
    }
    constexpr int32_t sortKeys[4] = {0, 1, 5, 4};
    for (int32_t k = 0; k < 4; ++k) {
        if (widget != self->sortButtons[k]) continue;
        game::multiSessionBrowserScreenBuildRows(screenOf(self), sortKeys[k]);
        return;
    }
    if (widget == self->firstThumb) {
        chooseSessionTab(self);
        beginThumbDrag(&self->firstScroller);
    } else if (widget == self->firstArrows[0]) {
        chooseSessionTab(self);
        startAutoScroll(&self->firstScroller, kScrollDown);
    } else if (widget == self->firstArrows[1]) {
        chooseSessionTab(self);
        startAutoScroll(&self->firstScroller, kScrollUp);
    } else if (widget == self->secondThumb) {
        beginThumbDrag(&self->secondScroller);
    } else if (widget == self->secondArrows[0]) {
        startAutoScroll(&self->secondScroller, kScrollDown);
    } else if (widget == self->secondArrows[1]) {
        startAutoScroll(&self->secondScroller, kScrollUp);
    } else if (widget == self->thirdThumb || widget == self->thirdArrows[1] || widget == self->thirdArrows[0]) {
        if (flag85(self->filterPanel)) return;
        const bool thumb = widget == self->thirdThumb;
        const ScrollDirection direction = widget == self->thirdArrows[1] ? kScrollDown : kScrollUp;
        game::multiSessionBrowserScreenReturnToList(screenOf(self));
        if (!flag85(self->sessionPanel)) return;
        if (thumb) beginThumbDrag(&self->thirdScroller);
        else startAutoScroll(&self->thirdScroller, direction);
        self->refreshIn = 10.0f;
    } else {
        onFilterArrow(self, widget);
        return;
    }
    constexpr int32_t kLookPressed = 2;
    if (widgetKind(widget) == kKindButton) setButtonLook(widget, kLookPressed);
    else if (widgetKind(widget) == kKindSwitch) setSwitchLook(widget, kLookPressed);
}

// ---------------------------------------------------------------- loading screen

// finds the child of `parent` (read after the name is made) with that name
inline void bindChild(Ptr32<GuiWidget>* child, const Ptr32<GuiWidget>& parent, const char* name) {
    const TempString childName(name);
    *child = findChild(parent, &childName);
}

// loads the page and finds its parts
inline void __fastcall bindLoadingElements(LoadingScreen* self) {
    game::frontEndScreenRegister(self);
    {
        const TempString pageName("FE_loading");
        self->page = game::guiManagerLoadPage<GuiWidget*>(guiManager(), &pageName, 0, 0);
    }
    bindChild(&self->hintText, self->page, "hint_Text");
    bindChild(&self->radarGroup, self->page, "radar_Group");
    bindChild(&self->waveIcon, self->radarGroup, "wave_Icon");
    Ptr32<GuiWidget> background;
    bindChild(&background, self->page, "bg_Group");
    bindChild(&self->titleLogo, background, "titleLogo_Icon");
    bindChild(&self->frameFlag, background, "frameFlag_Icon");
    bindChild(&self->titleText, background, "title_Text");
    bindChild(&self->logoFrame, background, "loadingLogo_FrameBox");
}

inline void loadAtlas(const NativeString* name) { game::textureAtlasLoad(global<Ptr32<void>>(game::kLoadAtlas), name); }
inline void selectLayoutSet(int32_t set) { game::frontEndFrameSelectLayoutSet(game::frontEndFrameGetOrCreate(), set, 1); }

enum LoadingKind : int32_t { kLoadMenu = 0, kLoadMission = 1 };

// the box around the title grows with the text
inline Vec2 titleFrameSize(const GuiWidget* frame, const GuiWidget* title) {
    constexpr double kBorder = 0.26666666666666666;                      // 256 / 960
    const float textWidth = gui::textWidth(title);
    const bool wide = static_cast<double>(textWidth) > kBorder;
    const float height = widgetSize(frame)->y;
    return {wide ? static_cast<float>(static_cast<double>(textWidth) + kBorder) : 0.53333336f, height};
}

// shows the loading screen and starts the thread that moves it
inline void __fastcall beginLoadingScreen(int32_t kind) {
    for (int32_t k = 0; k < 2; ++k) {                                    // both pictures of the renderer (guess)
        vcall<void, 0xC>(renderer());
        vcall<void, 0x14>(renderer());
    }
    if (theGame() != nullptr) game::sessionBroadcastLoadingBegin(&theGame()->session);
    game::guiManagerSetEnabled(guiManager(), 0);
    game::guiManagerUpdate(guiManager(), 0.0f, 0);
    game::moviePlayerStop(global<Ptr32<void>>(game::kMoviePlayer));
    if (Screen* const pleaseWait = global<Ptr32<Screen>>(game::kPleaseWait)) {
        if (pleaseWait->shown != 0) vcall<void, 0x1C>(pleaseWait);                                    // Exit
        pleaseWait->active = 0;
        pleaseWait->shown = 0;
        commitVisibility(pleaseWait);
    }
    {
        const TempString atlasName("interface/textures/allbutingame.ats");
        loadAtlas(&atlasName);
    }
    if (loadingScreen() == nullptr) {
        void* const memory = game::allocate<void*>(0x58);
        if (memory != nullptr) game::loadingScreenConstruct(memory);                                        // the constructor sets the singleton pointer
        vcall<void, 0x10>(loadingScreen());                                                             // BindElements
    }
    if (kind == kLoadMenu) {
        {
            const CalledString atlasName("interface/textures/menu.ats");
            loadAtlas(&atlasName);
        }
        selectLayoutSet(2);
        setButtonLook(loadingScreen()->frameFlag, 2);
        setVisible(loadingScreen()->titleLogo, 1);
        setVisible(loadingScreen()->titleText, 0);
        setVisible(loadingScreen()->logoFrame, 0);
    } else if (kind == kLoadMission) {
        selectLayoutSet(1);
        setButtonLook(loadingScreen()->frameFlag, global<uint8_t>(game::kSideFrameFlag) != 0);                      // flag of the side
        setVisible(loadingScreen()->titleLogo, 0);
        setText(loadingScreen()->titleText, ptr<const NativeString>(game::kMissionTitle));              // title of the mission
        const GuiWidget* const frame = loadingScreen()->logoFrame;
        const Vec2 size = titleFrameSize(frame, loadingScreen()->titleText);
        setSize(frame, &size);
        setVisible(loadingScreen()->titleText, 1);
        setVisible(loadingScreen()->logoFrame, 1);
    }
    game::loadingScreenResetHints(loadingScreen());
    LoadingScreen* const screen = loadingScreen();
    screen->active = 1;
    screen->shown = 1;
    commitVisibility(screen);
    vcall<void, 0x18>(screen);                                                                          // Enter
    vcall<void, 0x1C>(renderer());
    const LoadingScreen* const shown = loadingScreen();
    void* const manager = guiManager();
    game::renderModePrepareAndStartWorker(manager, shown->page, game::kLoadingScreenWorkerTick, shown->radarGroup, 25);
}

// ---------------------------------------------------------------- pages of the main menu

inline void selectIndex(const GuiListbox* list, int32_t index) { game::guiListboxSelectIndex(list, index); }
inline void enableSelection(const GuiListbox* list) { vcall<void, 0x80>(list, 1); }                      // guess

struct MainMenuScreen {
    uint8_t unknown000[8];
    uint32_t listListener;           // +008: base class told about the list
    uint8_t unknown00C[0x34];
    uint32_t pageListener;           // +040
    uint8_t unknown044[0x16C];
    uint8_t topLevelShown;           // +1B0
    uint8_t unknown1B1[7];
    Ptr32<GuiListbox> list;          // +1B8
    uint8_t unknown1BC[0x7C];
    Ptr32<GuiWidget> rowTemplate;    // +238
    uint8_t unknown23C[0xB4];
    Ptr32<GuiWidget> widget2F0;      // +2F0
    uint8_t unknown2F4[0xE8];
    Ptr32<GuiWidget> widget3DC;      // +3DC
    uint8_t unknown3E0[0x3C];
    Ptr32<GuiWidget> widget41C;      // +41C
    uint8_t unknown420[0x138];
    Vec3 listPosition;               // +558
};
static_assert(offsetof(MainMenuScreen, pageListener) == 0x40 && offsetof(MainMenuScreen, topLevelShown) == 0x1B0 && offsetof(MainMenuScreen, list) == 0x1B8);
static_assert(offsetof(MainMenuScreen, rowTemplate) == 0x238 && offsetof(MainMenuScreen, widget2F0) == 0x2F0 && offsetof(MainMenuScreen, widget3DC) == 0x3DC);
static_assert(offsetof(MainMenuScreen, widget41C) == 0x41C && offsetof(MainMenuScreen, listPosition) == 0x558);

inline void selectFrame(const char* title) {
    const TempString frameTitle(title);
    game::frontEndFrameSelect(ptr<void>(12), 0, 0, &frameTitle);
}
inline void setFrameFlag() { game::frontEndFrameSetFlag(ptr<void>(2)); }

// button pictures of the menu font, as signed characters
enum CommandGlyph : int32_t { kNoGlyph = 0, kGlyphA = -0x5E, kGlyphB = -0x5D, kGlyphNavigate = -0x4D };

// the five commands at the lower edge: select, navigate, (nothing), `fourth`, (nothing)
inline void showCommands(const char* fourth, CommandGlyph fourthGlyph, int32_t fourthColumn) {
    const TempString fifthText(""), fourthText(fourth), thirdText(""), navigate("globals.navigate"), select("globals.select");
    const NativeString *const s1 = &select, *const s2 = &navigate, *const s3 = &thirdText, *const s4 = &fourthText, *const s5 = &fifthText;
    game::mainMenuCommandBarRebuild(global<Ptr32<void>>(game::kCommandBar), static_cast<int32_t>(kGlyphA), s1, 0, static_cast<int32_t>(kGlyphNavigate), s2, 1,
                             static_cast<int32_t>(kNoGlyph), s3, 1, static_cast<int32_t>(fourthGlyph), s4, fourthColumn, static_cast<int32_t>(kNoGlyph), s5, 1);
}

// puts the list back to its place and gives it the listener of the page
inline void placeList(MainMenuScreen* self) {
    const Vec3 position = {self->listPosition.x + 0.0f, self->listPosition.y + 0.0f, self->listPosition.z + 0.0f};
    game::guiWidgetSetResolvedPosition(self->list, &position);
    game::guiWidgetSetListenerFields(self->list, &self->pageListener, 0);
}

// Rows carry logical keys. The listbox selects by position.
constexpr int32_t topKeys[] = {0, 2, 3, 6};
constexpr int32_t libraryKeys[] = {0, 1, 2, 3, 4, 6};

template <size_t N>
inline int32_t visibleIndex(const int32_t (&keys)[N], int32_t& saved) {
    for (int32_t i = 0; i < static_cast<int32_t>(N); ++i) {
        if (keys[i] == saved) return i;
    }
    saved = keys[0];
    return 0;
}

inline void __fastcall buildTopLevelPage(MainMenuScreen* self, int /*edx*/, uint8_t fromStart) {
    const uint8_t* const rowUsable = ptr<const uint8_t>(game::kRowUsable);
    const Ptr32<const char>* const rowTexts = ptr<const Ptr32<const char>>(game::kRowTexts);                   // "FE.main_singleplayer" ...
    selectFrame("FE.main_menu");
    setFrameFlag();
    setVisible(self->widget2F0, 0);
    game::streamedDialogManagerClearChannels(global<Ptr32<void>>(game::kStreamedDialogs));
    menuState() = 1;
    setListener(self->list, nullptr);
    clearRows(self->list);
    setActive(self->list, 1);
    for (int32_t k : topKeys) {
        GuiWidget* const row = cloneWidget(self->rowTemplate);
        insertRow(self->list, row);
        setVisible(row, 1);
        row->flag77 = rowUsable[k] == 0;
        setText(row, rowTexts[k]);
        row->valueD8 = static_cast<uint32_t>(k);
    }
    int32_t& saved = global<int32_t>(game::kLastTopRow);
    if (fromStart) saved = topKeys[0];
    selectIndex(self->list, visibleIndex(topKeys, saved));
    setListener(self->list, &self->listListener);
    enableSelection(self->list);
    showCommands("", kNoGlyph, 1);
    setVisible(self->widget3DC, 0);
    setVisible(self->list, 0);
    setVisible(self->widget41C, 0);
    setVisible(self->list, 1);
    self->list->flag149 = 1;
    self->list->flag14A = 1;
    resetHighlight(self->list);
    placeList(self);
    self->topLevelShown = 1;
    global<int32_t>(game::kRowOfPage1) = 0;                                       // rows selected on the pages below
    global<int32_t>(game::kRowOfPage2) = 0;
    global<int32_t>(game::kRowOfPage3) = 0;
}

inline const void* missionTree() { return frontEnd()->missionTree; }

// Rows of the Single Player page (B20.9 trainrow 22/12, CHUA THU trong game). The exe has 6 rows (texts E087F0, usable CEF784, help E08808);
// these tables have 8: key 6 "Training" is new, key 7 "Post-War Campaign" (B20.10 pwrow 23/12: group 6 of the newmis layer) too. A row's key is its valueD8, the listbox's selected data and what rowOfPage1 (E194C8) keeps;
// keys 0..5 are the exe's rows, so saved keys keep their meaning. What a key opens: mainmenu_map/main_menu.h chooseSinglePlayerRow;
// which mission group the list page shows: features/last3_list.h SelectCampaign (key 6 -> page 8 with group 5, key 7 -> page 8 with group 6, key 4 -> page 8 with group 0).
// Shown in kSinglePlayerKeys order: Training next to Challenges (the old "Training & Challenges" row), Post-War after the two side rows, Skirmish last.
// The help line of a row is chosen by its key in 5966F0 (generated_menu/xmenu5966f0c_01.cpp, keys 6 and 7 there too).
enum SinglePlayerKey : int32_t {
    kKeyIjnCampaign = 0, kKeyUsnCampaign = 1, kKeyIjnSide = 2, kKeyUsnSide = 3, kKeyChallenges = 4, kKeySkirmish = 5, kKeyTraining = 6, kKeyPostWar = 7
};
constexpr int32_t kSinglePlayerKeys[] = {0, 1, 2, 3, 7, 6, 4, 5};
constexpr const char* kSinglePlayerTexts[] = {"FE.main_ijn_campaign", "FE.main_usn_campaign", "FE.main_ijn_dlc", "FE.main_usn_dlc",
                                              "FE.main_training_grounds", "FE.main_skirmish", "FE.main_training",
                                              "FE.main_postwar"};   // the exe's 6 (E087F0) + 2
constexpr uint8_t kSinglePlayerUsable[] = {1, 1, 1, 1, 1, 1, 1, 1};       // the exe's 6 (CEF784, all 1) + 2
static_assert(sizeof kSinglePlayerTexts / sizeof kSinglePlayerTexts[0] == 8 && sizeof kSinglePlayerUsable == 8 && sizeof kSinglePlayerKeys / sizeof kSinglePlayerKeys[0] == 8);
constexpr int32_t kGroupChallenges = 0, kGroupTraining = 5, kGroupPostWar = 6;             // missionGroups of missiontree.lua (groups 3 / 4 are read by index: they stay)

// missions of group `group` of the mission tree (0 when the tree has no such group): groups at +18h / +1Ch (34h bytes each), missions at +28h / +2Ch (434h bytes)
struct MissionGroupList {
    uint8_t unknown00[0x18];
    uint32_t first, last;
};
inline uint32_t missionsOfGroup(uint32_t group) {
    const MissionGroupList* const tree = static_cast<const MissionGroupList*>(missionTree());
    if (tree == nullptr || tree->first == 0 || group >= (tree->last - tree->first) / 0x34) return 0;
    const uint32_t* const missions = ptr<const uint32_t>(tree->first + group * 0x34 + 0x28);
    return missions[0] == 0 ? 0 : (missions[1] - missions[0]) / 0x434;
}
// the row is there: bought missions (keys 2, 3) as the exe asks; Challenges / Training only when their group has missions
// (a missiontree.lua without group 5 = no Training row, without missions in group 6 = no Post-War row; an empty group would stop the game when its list is built)
inline bool singlePlayerRowShown(int32_t key) {
    switch (key) {
    case kKeyIjnSide: return game::missionTreeHasIjnDlcMissions(missionTree());
    case kKeyUsnSide: return game::missionTreeHasUsnDlcMissions(missionTree());
    case kKeyChallenges: return missionsOfGroup(kGroupChallenges) != 0;
    case kKeyTraining: return missionsOfGroup(kGroupTraining) != 0;
    case kKeyPostWar: return missionsOfGroup(kGroupPostWar) != 0;
    default: return true;
    }
}

// the rows of bought missions are only there when missions are installed, the Training row only when group 5 has missions
inline void __fastcall buildSinglePlayerPage(MainMenuScreen* self) {
    selectFrame("FE.main_singleplayer_title");
    setFrameFlag();
    menuState() = 2;
    setVisible(self->widget2F0, 0);
    setVisible(self->widget3DC, 0);
    setVisible(self->list, 0);
    setVisible(self->widget41C, 0);
    setListener(self->list, nullptr);
    clearRows(self->list);
    self->list->flag149 = 1;
    for (int32_t k : kSinglePlayerKeys) {
        if (!singlePlayerRowShown(k)) continue;
        GuiWidget* const row = cloneWidget(self->rowTemplate);
        insertRow(self->list, row);
        setText(row, kSinglePlayerTexts[k]);
        row->valueD8 = static_cast<uint32_t>(k);
        row->flag77 = kSinglePlayerUsable[k] == 0;
        if (k == global<int32_t>(game::kRowOfPage1)) selectIndex(self->list, self->list->rowCount - 1);
    }
    setListener(self->list, &self->listListener);
    enableSelection(self->list);
    setVisible(self->list, 1);
    setActive(self->list, 1);
    self->list->flag14A = 1;
    resetHighlight(self->list);
    placeList(self);
    showCommands("globals.back", kGlyphB, 2);
    global<int32_t>(game::kShownSession) = -1;
}

inline void __fastcall buildTacticalLibraryPage(MainMenuScreen* self) {
    const Ptr32<const char>* const rowTexts = ptr<const Ptr32<const char>>(game::kRowTextsE08830);                   // "FE.main_navalacademy" ...
    selectFrame("FE.main_tacticallibrary");
    menuState() = 11;
    setVisible(self->widget3DC, 0);
    setVisible(self->list, 0);
    setVisible(self->widget41C, 0);
    clearRows(self->list);
    game::mainMenuStartTitleMusic(self);
    for (int32_t k : libraryKeys) {
        GuiWidget* const row = cloneWidget(self->rowTemplate);
        insertRow(self->list, row);
        setText(row, rowTexts[k]);
        row->valueD8 = static_cast<uint32_t>(k);
    }
    selectIndex(self->list, visibleIndex(libraryKeys, global<int32_t>(game::kRowOfPage3)));
    setVisible(self->list, 1);
    setActive(self->list, 1);
    enableSelection(self->list);
    resetHighlight(self->list);
    showCommands("globals.back", kGlyphB, 2);
}

}  // namespace gui::hints_loading_menu
