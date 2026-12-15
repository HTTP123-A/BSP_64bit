// prompt.h - prompt window
#pragma once
#include "../gui_common.h"
#include "edge_counter.h"

namespace gui::hud_panels {

// ================================================================ prompt window
struct PromptSlot {                  // 48h bytes
    NativeString text;
    uint8_t unknown08[0x10];
    uint8_t hasTimer;                // +18
    uint8_t unknown19[7];
    int64_t started[2];              // +20: counter, frequency
    float seconds;                   // +30
    int32_t answerAfter;             // +34
    NativeString variable;           // +38: global of the scripts that holds the seconds left (shown in the text)
    uint8_t unknown40[8];
};
static_assert(sizeof(PromptSlot) == 0x48 && offsetof(PromptSlot, started) == 0x20 && offsetof(PromptSlot, variable) == 0x38);
struct PromptScreen {
    uint8_t unknown000[0x10];
    uint32_t listener;               // +10: a base class with its own vtable
    uint32_t unknown014;
    Ptr32<GuiWidget> page;           // +18
    uint32_t unknown01C;
    Ptr32<GuiWidget> text;           // +20
    uint32_t unknown024;
    Ptr32<GuiWidget> buttons[4];     // +28
    uint32_t unknown038;
    uint8_t wanted;                  // +3C
    uint8_t unknown03D[0x23];
    PromptSlot slots[7];             // +60
    int32_t slot;                    // +258
    uint8_t unknown25C;
    uint8_t hasButton[4];            // +25D
    uint8_t unknown261[3];
    int32_t buttonCount;             // +264
};
static_assert(offsetof(PromptScreen, text) == 0x20 && offsetof(PromptScreen, buttons) == 0x28);
static_assert(offsetof(PromptScreen, slots) == 0x60 && offsetof(PromptScreen, hasButton) == 0x25D);
static_assert(offsetof(PromptScreen, slot) == 0x258 && offsetof(PromptScreen, buttonCount) == 0x264);

// time limit of the question, keys, buttons
inline void __fastcall updatePrompt(PromptScreen* self, int /*edx*/, float seconds) {
    const uint8_t wanted = self->wanted;
    if (wanted != vcall<uint8_t, 0x38>(static_cast<GuiWidget*>(self->page))) setVisible(self->page, wanted);
    const auto complete = [self](int32_t answer) { game::menuPromptScreenComplete(self, answer); };

    PromptSlot* const slot = &self->slots[self->slot];
    if (slot->hasTimer != 0) {
        int64_t now[2], passed[2];
        const void* const clock = vcall<const void*, 0x20>(static_cast<void*>(global<Ptr32<void>>(game::kClockSource)), static_cast<int64_t*>(now));
        const float elapsed = secondsOf(game::timestampSubtract(clock, static_cast<int64_t*>(passed), static_cast<const int64_t*>(slot->started)));
        if (elapsed > slot->seconds) return complete(slot->answerAfter);
        LuaObject globals;
        void* const table = game::luaStateOwnerGetGlobals<void*>(&theGame()->lua, &globals);
        const int32_t left = static_cast<int32_t>(floorOf(slot->seconds - elapsed));
        game::luaObjectSetNativeStringInteger(table, static_cast<const NativeString*>(&slot->variable), left);
        destructLua(&globals);
        setText(self->text, "");
        setText(self->text, static_cast<const NativeString*>(&slot->text));
    }

    if (self->hasButton[1] != 0 && (actionPressed(0xF7) || actionPressed(0x4B))) complete(0);
    else if (self->hasButton[2] != 0 && (actionPressed(0xF8) || actionPressed(0x4A) || actionPressed(0x4B))) complete(2);
    else if (self->hasButton[3] != 0 && actionPressed(0xF5)) complete(3);
    else if (self->buttonCount == 1 && self->hasButton[0] != 0 && (actionPressed(0xF6) || actionPressed(0x4A))) complete(1);
    for (int32_t i = 0; i < 4; ++i) if (self->hasButton[i] != 0) updateWidget(self->buttons[i], seconds);

    if (theGame()->state == 2) {
        const void* const pad = game::inputBackendGetDeviceByClassAndIndex(inputBackend(), 1, 0);
        if (pad != nullptr && vcall<bool, 0x20>(pad, 0)) {
            for (int32_t i = 0; i < 4; ++i) {
                GuiWidget* const button = self->buttons[i];
                if (self->hasButton[i] != 0 && button->valueD8 != 0) vcall<void, 4>(&self->listener, button);
            }
        }
    }
    game::autoTestStep<void>(game::profileHintsOwnerGetSingleton(), 2);                                // ProfileHintsOwner singleton, AutoTest_Step
}

}  // namespace gui::hud_panels
