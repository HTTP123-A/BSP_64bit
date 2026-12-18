// hints.h - hints
#pragma once
#include "../gui_common.h"
#include "credits.h"

namespace gui::menu_parts {

// ---------------------------------------------------------------- hints

// loads the two sounds
inline HudHintsScreen* __fastcall constructHintsScreen(HudHintsScreen* self) {
    game::frontEndScreenConstruct(self);
    self->vtable = game::kHudHintsScreenVtable;
    game::constructElements(&self->samples[0], 4, 2, game::kConstructSoundSample, game::kDestroySoundSample);                            // constructor of every element
    game::constructElements(&self->playing[0], 4, 2, game::kConstructPlayingSound, game::kDestroyPlayingSound);
    const Ptr32<const char>* const sampleNames = ptr<const Ptr32<const char>>(game::kSampleNames);                // "environment/environment_warning..." ...
    for (int32_t k = 0; k < 2; ++k) {
        const char* const name = sampleNames[k];
        if (name == nullptr) {
            if (self->samples[k] != nullptr) dropReference(self->samples[k]);
            self->samples[k] = nullptr;
            continue;
        }
        const TempString sampleName(name);
        Ptr32<Counted> found;
        const Ptr32<Counted>* const answer = game::soundSampleCacheAcquireByName<const Ptr32<Counted>*>(global<Ptr32<void>>(game::kSoundSamples), &found, &sampleName);
        assignCounted(&self->samples[k], *answer);
        if (found != nullptr) dropReference(found);
    }
    return self;
}

// loads the page and keeps the sizes it was drawn with
inline void __fastcall registerHintsScreen(HudHintsScreen* self) {
    game::frontEndScreenRegister(self);
    {
        const TempString pageName("GUI_hints");
        self->page = game::guiManagerLoadPage<GuiWidget*>(guiManager(), &pageName, 1, 0);
    }
    self->pausing = 0;
    self->flag09 = 0;
    self->timeLeft = 0.0f;
    self->growTime = 0.15f;
    self->endless = 0;
    vcall<void, 0x14>(self);                                                                            // BindElements
    const Vec2* const largeSize = widgetSize(self->largeBack);
    self->largeSize.x = largeSize->x;
    self->largeSize.y = largeSize->y;
    const Vec2* const smallSize = widgetSize(self->smallBack);
    self->smallSize.x = smallSize->x;
    self->smallSize.y = smallSize->y;
    const Vec3* const smallPosition = localPosition(self->smallText);
    self->smallPosition.x = smallPosition->x;
    self->smallPosition.y = smallPosition->y;
    self->smallPosition.z = smallPosition->z;
    self->active = 1;
}

// plays the sound of the small (0) or large (1) hint unless it is playing
inline void __fastcall playCue(HudHintsScreen* self, int /*edx*/, int32_t which) {
    uint32_t& classFound = global<uint32_t>(game::kClassFound);
    uint32_t& soundClass = global<uint32_t>(game::kSoundClass);                   // static local of the game
    if (self->playing[which] != nullptr) return;
    if ((classFound & 1) == 0) {
        classFound |= 1;
        const CalledString className("InGameGUI");
        soundClass = game::soundManagerFindClassByName<uint32_t>(global<Ptr32<void>>(game::kSoundManager), &className);
    }
    const CalledString typeName("Normal");
    void* const soundManager = global<Ptr32<void>>(game::kSoundManager);
    Counted* const sample = self->samples[which];
    const uint32_t soundType = game::soundManagerFindTypeByName<uint32_t>(soundManager, &typeName);
    Ptr32<Counted> made;
    const Ptr32<Counted>* const answer = game::soundManagerCreateTrackedSound<const Ptr32<Counted>*>(soundManager, &made, sample, soundClass, soundType, 1);
    assignCounted(&self->playing[which], *answer);
    if (made != nullptr) dropReference(made);
}

// seconds a hint stays: as given, or (-1) by the length of its text
inline float hintTime(const GuiWidget* text, int32_t seconds) {
    if (seconds != -1) return static_cast<float>(seconds);
    const HintWindow* const timing = inGame()->hint;
    const float time = static_cast<float>(static_cast<const GuiText*>(text)->text.length) * timing->secondsPerLetter + timing->secondsMore;
    return time + time;
}

// seconds 0 = until it is taken away, -1 = by the length of the text
inline void __fastcall showHint(HudHintsScreen* self, int /*edx*/, uint8_t pausing, const NativeString* text, const NativeString* title, int32_t seconds) {
    if (theGame()->session.role != 0 && theGame()->paused == 0 && theGame()->hudOff != 0) return;
    self->endless = seconds == 0;
    self->growTime = 0.15f;
    self->pausing = pausing;
    self->flag09 = 0;
    self->grownTime = 0.0f;
    if (pausing != 0) {
        setText(self->largeText, text);
        self->timeLeft = hintTime(self->largeText, seconds);
        setText(self->largeTitle, title);
        setVisible(self->largeGroup, 1);
        game::gameSetHintPause(theGame(), 1);
        setVisible(self->largeText, 0);
        setVisible(self->widget3C, 0);
        setVisible(self->widget40, 0);
        setVisible(self->buttonText, 0);
        setVisible(self->largeTitle, 0);
        const float width = self->largeSize.x;
        const float height = textHeight(self->largeText) + 0.15f;
        self->largeSize.x = width;
        self->largeSize.y = height;
        const Vec2 grownSize = {self->grownTime * self->largeSize.x / self->growTime, self->grownTime * self->largeSize.y / self->growTime};
        setSize(self->largeBack, &grownSize);
        const Vec3* const centre = localPosition(self->largeBack);
        const float x = centre->x, y = centre->y;
        const float above = textHeight(self->largeText) * 0.5f + 0.027f;
        setLocalXY(self->largeTitle, x, y - above);
        const float below = textHeight(self->largeText) * 0.5f + y + 0.037f;
        setLocalXY(self->buttonText, x, below);
        game::hudHintsScreenPlayCue(self, 1);
        return;
    }
    setText(self->smallText, text);
    setVisible(self->smallText, 1);
    self->timeLeft = hintTime(self->smallText, seconds);
    const bool noTime = self->timeLeft == 0.0f;
    const float border = noTime ? 0.25f : 0.3f;
    setLocalXY(self->smallText, noTime ? self->smallPosition.x - 0.025f : self->smallPosition.x, self->smallPosition.y);
    const float width = textWidth(self->smallText) + border;
    const float height = static_cast<float>(static_cast<double>(textHeight(self->smallText)) + 0.006);
    self->smallSize.x = width;
    self->smallSize.y = height;
    setSize(self->smallBack, &self->smallSize);
    localPosition(self->smallBack);
    setVisible(self->smallGroup, 1);
    setVisible(self->widget44, 0);
    if (seconds != 0) game::hudHintsScreenPlayCue(self, 0);
}

}  // namespace gui::menu_parts
