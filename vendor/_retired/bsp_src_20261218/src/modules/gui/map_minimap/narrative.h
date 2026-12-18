// narrative.h - subtitles, narrator panel, blackout
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::map_minimap {

// ================================================================ narrative screen: subtitles, narrator panel, blackout (the voice manager is the same object)

struct NarrativeScreen {
    uint8_t unknown00[0x30];
    Ptr32<GuiWidget> panel;              // +30
    Ptr32<GuiText> text, shadow;   // +34: the same text twice (guess: text and its shadow)
    Ptr32<GuiWidget> background, icon;   // +3C
    uint8_t unknown44[0x10];
    int32_t activeLines;                 // +54 (guess)
    uint8_t unknown58[0x54];
    Ptr32<GuiWidget> hintPanel;          // +AC
    Ptr32<GuiText> hintText;       // +B0
    Ptr32<GuiWidget> hintBackground;     // +B4
    uint8_t unknownB8[4];
    Ptr32<GuiWidget> blackout;           // +BC: full-screen widget
    float blackoutAlpha, blackoutTarget, blackoutTime;    // +C0: now, at the end, seconds left
    NativeString blackoutCallback;       // +CC: Lua function called when the fade is over
};
static_assert(offsetof(NarrativeScreen, panel) == 0x30 && offsetof(NarrativeScreen, background) == 0x3C && offsetof(NarrativeScreen, activeLines) == 0x54);
static_assert(offsetof(NarrativeScreen, hintPanel) == 0xAC && offsetof(NarrativeScreen, blackout) == 0xBC && offsetof(NarrativeScreen, blackoutCallback) == 0xCC);

inline void __fastcall hideNarrativeText(NarrativeScreen* self, int /*edx*/) { setVisible(self->hintPanel, false); }

// the blackout covers something (the old name is wrong: it reads the alpha of the blackout)
inline bool __fastcall isBlackoutVisible(const NarrativeScreen* self, int /*edx*/) { return self->blackoutAlpha != 0.0f; }

inline bool __fastcall isNarrativeSelfManaged(const NarrativeScreen* /*self*/, int /*edx*/) { return true; }

inline void showPanel(const NarrativeScreen* self, bool visible) {
    setVisible(self->panel, visible);
    setVisible(self->background, visible);
    setVisible(self->icon, visible);
}

// shows the panel with a text and fits the background and the icon to it; no text (or subtitles off) hides it
inline void __fastcall setPanelText(NarrativeScreen* self, int /*edx*/, const NativeString* text, uint8_t always) {
    const bool subtitlesOn = text->length > 0 && global<uint8_t>(game::kSubtitlesOn) != 0;
    if (!subtitlesOn && always == 0) {
        showPanel(self, false);
        setText(self->text, "");
        setText(self->shadow, "");
        return;
    }
    showPanel(self, true);
    setText(self->text, text, 1);
    setText(self->shadow, text, 1);
    Vec2 size;
    const float shownWidth = self->text->width / 960.0f;
    size.y = plus(textHeight(self->text), 0.008333333333333333);
    size.x = shownWidth + 0.0625f;
    setSize(self->background, &size);
    const float halfWidth = plus(self->text->width / 960.0f * 0.5f, 0.029166666666666667);
    Vec3 scratch;
    const Vec3* const centre = resolvedPosition(self->background, &scratch);
    const Vec3 iconPosition = {centre->x - halfWidth, centre->y - 0.0f, centre->z - 1.0f};
    game::guiWidgetSetResolvedPosition(self->icon, &iconPosition);
}

// shows a hint text, fits its background, and tells the caller the place it needs
inline void __fastcall showNarrativeText(NarrativeScreen* self, int /*edx*/, const NativeString* text, float* halfMargin, float* height, float* margin) {
    setVisible(self->hintPanel, true);
    setText(self->hintText, "");
    setText(self->hintText, text, 1);
    Vec2 size;
    const float shownWidth = self->hintText->width / 960.0f;
    size.y = plus(textHeight(self->hintText), 0.011111111111111112);
    size.x = plus(shownWidth, 0.13333333333333333);
    setSize(self->hintBackground, &size);
    Colour unused;
    currentColour(self->hintText, &unused);
    const NarrativeLayout* const layout = interfaceManager()->narrativeLayout;
    const GuiText* const shown = self->hintText;
    *halfMargin = layout->margin * 0.5f;
    *height = static_cast<float>(static_cast<double>(shown->text.length) * layout->lineHeight) + layout->baseHeight;
    *margin = layout->margin;
}

// the fade has ended: full value; a black screen opens the screen 20h for the steered unit unless a change of screens is running already
inline void finishBlackoutFade(NarrativeScreen* self) {
    self->blackoutTime = 0.0f;
    self->blackoutAlpha = self->blackoutTarget;
    if (!(self->blackoutTarget > 0.0f) || controlledUnit() == nullptr) return;
    const InGameInterfaceManager* const manager = interfaceManager();
    if (game::inGameInterfaceManagerTransitionPending(manager)) return;
    game::inGameInterfaceStoreField1C(ptr<void>(manager->inGameInterface), 0);
    pushInterfaceRequest(interfaceManager(), 0x20, addressOf(controlledUnit()));
}

// one frame after the end of a fade: its Lua function is called once and forgotten
inline void callBlackoutCallback(NarrativeScreen* self) {
    NativeString text;
    makeString(&text, "");
    const bool hasCallback = game::nativeStringNotEqualCaseInsensitive(&self->blackoutCallback, &text);   // differs from ""
    releaseString(text);
    if (!hasCallback) return;
    NativeString functionName;
    game::nativeStringCopyConstruct<NativeString*>(&functionName, &self->blackoutCallback);           // copy constructor
    game::nativeStringAssignCString(&self->blackoutCallback, "");
    game::missionLuaHostCallNamedThreadSafe(theGame()->scriptHost, 0, &functionName, 0, 0, -1);
    releaseString(functionName);
}

// moves the blackout towards its target and draws it; true while time is left
inline uint32_t __fastcall updateBlackoutFade(NarrativeScreen* self, int /*edx*/, float seconds) {
    const float left = self->blackoutTime;
    if (!(left > 0.0f)) {
        self->blackoutAlpha = self->blackoutTarget;
        callBlackoutCallback(self);
    } else if (seconds >= left) {
        finishBlackoutFade(self);
    } else {
        const float alpha = self->blackoutAlpha;
        self->blackoutAlpha = (self->blackoutTarget - alpha) * seconds / left + alpha;
        self->blackoutTime = left - seconds;
    }
    if (self->blackoutAlpha > 0.0f) {
        setVisible(self->blackout, true);
        Colour colour;
        currentColour(self->blackout, &colour);
        const float alpha = self->blackoutAlpha;
        colour.a = alpha;
        if (theGame()->session.role != 0) {                                      // guess: a second view shares the screen
            colour.a = alpha * 0.5f;
            if (alpha > 0.75f) {
                uint8_t* const screen = global<Ptr32<uint8_t>>(game::kPleaseWait);
                screen[4] = screen[5] = 1;
                game::frontEndScreenCommitVisibility(screen);
                vcall<void, 0x18>(screen);
            }
        }
        setColour(self->blackout, &colour);
    } else {
        setVisible(self->blackout, false);
    }
    return self->blackoutTime > 0.0f ? 1 : 0;
}

// the panel is shown while something is spoken; then one step of all narrative parts by the game's time step
inline void __fastcall updateNarrativeScreen(NarrativeScreen* self, int /*edx*/, float /*seconds, unused*/) {
    bool speaking = self->activeLines > 0;
    if (!speaking) {
        const Dialogue* const dialogue = theGame()->dialogue;
        speaking = dialogue->playing34 != 0 || dialogue->playing24 != 0;
    }
    setVisible(self->text, speaking);
    setVisible(self->shadow, speaking);
    setVisible(self->background, speaking);
    setVisible(self->icon, speaking);
    if (!speaking) {
        setText(self->text, "");
        setText(self->shadow, "");
    }
    const float step = theGame()->stepTime;
    if (step <= 0.0f) return;
    game::voiceManagerUpdateTimedSequence(self, step);
    game::voiceManagerUpdate(self, step);
    game::missionNarrativeUpdate(theGame()->subtitles, step);
    game::hudNarrativeScreenUpdateBlackoutFade(self, step);
    game::voiceManagerUpdateSoundFade(self, step);
}

}  // namespace gui::map_minimap
