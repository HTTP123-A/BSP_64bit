// menu_sounds.h - sounds of the menus
#pragma once
#include "../gui_common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- sounds of the menus
struct SoundSet {
    uint32_t vtable;
    Ptr32<Counted> samples[5];       // +04
    uint32_t value18;
    uint16_t value1C;
    uint8_t unknown1E[2];
    uint32_t value20;
    uint32_t soundClass;             // +24
};
static_assert(offsetof(SoundSet, value18) == 0x18 && offsetof(SoundSet, soundClass) == 0x24);

inline SoundSet* __fastcall constructSoundSet(SoundSet* self) {
    self->vtable = game::kGuiSoundSetVtable;
    // the library constructs the 5 pointers
    game::constructElements(static_cast<Ptr32<Counted>*>(self->samples), 4, 5, game::kConstructSoundSample, game::kDestroySoundSample);
    self->value18 = 0;
    self->value1C = 0;
    self->value20 = 6;
    return self;
}

// finds the sound class and loads the five samples of the menu
inline void __fastcall initSoundSet(SoundSet* self) {
    {
        const TempString className("InPauseGUI");
        self->soundClass = game::soundManagerFindClassByName<uint32_t>(global<Ptr32<void>>(game::kSoundManager), static_cast<const NativeString*>(&className));
    }
    for (uint32_t i = 0; i < 5; ++i) {
        const TempString fileName(global<Ptr32<const char>>(game::kFileName + 4 * i));
        Ptr32<Counted> loaded;
        Counted* const sample = *game::soundSampleCacheAcquireByName<const Ptr32<Counted>*>(global<Ptr32<void>>(game::kSoundSamples), &loaded,
            static_cast<const NativeString*>(&fileName));
        Counted* const old = self->samples[i];
        if (old != sample) {
            self->samples[i] = sample;
            addReference(sample);
            dropReference(old);
        }
        dropReference(loaded);
    }
}

// both answers come in registers
inline void __fastcall requestSelectionFlags(uint32_t moved, uint32_t chosen) {
    if (isSet(chosen)) requestSound(0x1A);
    else if (isSet(moved)) requestSound(0x19);
}

}  // namespace gui::movcam_listbox
