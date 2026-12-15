// system.h - the computer player, Windows Live, Bink movies, text input
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::movcam_listbox {

// ---------------------------------------------------------------- the computer player

struct AiController {
    uint32_t vtable;
    uint8_t unknown004[0x150];
    NativeString name;               // +154
    uint8_t unknown15C[0x48];
    uint32_t value1A4;
};
static_assert(offsetof(AiController, name) == 0x154 && sizeof(AiController) == 0x1A8);
struct AiSlot {
    uint8_t active;
    uint8_t unknown01[3];
    float value04, value08;
    uint8_t unknown0C[0x10];
};
static_assert(sizeof(AiSlot) == 0x1C);

// makes the controller and places it at the origin
inline void __cdecl createAiController() {
    AiController* controller = game::allocateArray<AiController*>(static_cast<uint32_t>(sizeof(AiController)));
    std::memset(controller, 0, sizeof(AiController));
    if (controller != nullptr) controller = game::aiControllerConstruct(controller);
    const float identity[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
    vcall<void, 0x98>(controller, 0, theGame()->world, static_cast<const float*>(identity));
    vcall<void, 0xA0>(controller);
    game::aiClearTree00F8A744();
}

// which player slots the computer commands
inline void __fastcall initPartySlots(AiController* self) {
    self->value1A4 = 0;
    game::entityInheritRaceAndActivate(self);
    resizeString(&self->name, 9, false);
    if (self->name.text != nullptr) std::memcpy(self->name.text, "HighLvlAI", self->name.length);
    if (game::gameGetEffectiveGameMode<uint32_t>(theGame()) <= 3) {
        for (uint32_t side = 0; side < 2; ++side) {
            const uint32_t first = side * 4;
            bool hasHuman = false;
            for (uint32_t i = first; i < first + 4; ++i) hasHuman |= theGame()->players[i]->present != 0 && theGame()->players[i]->computer == 0;
            for (uint32_t i = first; i < first + 4; ++i) theGame()->players[i]->leadsForComputer = i == first && !hasHuman;
        }
    }
    AiSlot* const slots = ptr<AiSlot>(game::kSlots);
    for (uint32_t i = 0; i < 8; ++i) {
        const Player* const player = theGame()->players[i];
        const bool active = player->present != 0 && player->computer != 0 && player->leadsForComputer != 0;
        slots[i].active = active;
        if (active) slots[i].value08 = slots[i].value04 = 0.5f;
    }
    const bool oneSlotAlways = theGame()->oneSlotAlways != 0;
    global<uint8_t>(game::kSlotsChanged) = 0;
    if (oneSlotAlways) slots[0].active = 1;
}

// ---------------------------------------------------------------- Windows Live
struct LiveSystem {
    uint8_t unknown000[0x124];
    uint8_t updateRequired;          // +124 (guess)
    uint8_t unknown125[0x1BD8 - 0x125];
    uint32_t lastError;              // +1BD8
};
static_assert(offsetof(LiveSystem, lastError) == 0x1BD8);

// name of the text for the last error
inline LibraryString* __fastcall getLastErrorText(const LiveSystem* self, int /*edx*/, LibraryString* result) {
    const auto assign = [&](const char* text) { game::characterStringAssignCString(result, text); };
    const auto assignCounted = [&](const char* text, uint32_t length) { game::characterStringAssignCounted(result, text, length); };
    result->makeEmpty();
    assignCounted("Unknown", 7);
    if (self->updateRequired != 0 && self->lastError != 0) {
        assignCounted("live_err_update_required", 24);
        return result;
    }
    switch (self->lastError) {
    case 0: game::clearSessionResult(result); break;
    case 0x80151000:
    case 0x80151004: assign("live_err_connection_lost"); break;
    case 0x80151001: assign("live_err_cannot_access_service"); break;
    case 0x80151003: assign("live_err_servers_too_busy"); break;
    case 0x80151005: assign("live_err_duplicate_logon"); break;
    case 0x80151006: assign("live_err_invalid_user"); break;
    case 0x80155100: assignCounted("live_err_invalid_session_id", 27); break;
    case 0x80155109: assignCounted("Session Match overflow", 22); break;
    case 0x60192009: assign("sys_link_no_cable_err"); break;
    default: assignCounted("live_err_unknown", 16); break;
    }
    return result;
}

// ---------------------------------------------------------------- Bink movies
struct BinkMovie {
    uint32_t width, height;
    uint32_t frameCount, frame;      // +08, +0C
};
struct MovieDecoder {                // vtable: 0 = show the frame, 4 = set the volume, 10h = close
    uint32_t vtable;
    Ptr32<BinkMovie> movie;          // +04
    uint8_t playing;                 // +08
    uint8_t finished;                // +09
    uint8_t loops;                   // +0A
    uint8_t unknown0B;
    float volume;                    // +0C
    float wantedVolume;              // +10
    float volumeDelay;               // +14: seconds until the volume starts to change
    float clock;                     // +18
    float frameSeconds;              // +1C
    NativeString fileName;           // +20
};
static_assert(offsetof(MovieDecoder, volume) == 0xC && offsetof(MovieDecoder, fileName) == 0x20);

inline void logFileName(const MovieDecoder* decoder, const char* format) {
    const char* name = decoder->fileName.text;
    if (name == nullptr) name = "";
    game::logText(format, name);
}

// called with the second base class of the object, 10h behind its start
inline void* __fastcall scalarDelete(MovieDecoder* self, int /*edx*/, uint32_t flags) {
    void* const object = ptr<void>(addressOf(self) - 0x10);
    game::movieDecoderDestructBases(self);
    game::movieDecoderDestructState(self);
    if ((flags & 1) != 0) freeMemory(object);
    return object;
}

// shows the next frame when its time has come; false = there is no movie or it has ended
inline bool __fastcall updateMovie(MovieDecoder* self) {
    if (self->movie == nullptr) return false;
    game::movieDecoderEnsureFrameSeconds(self);
    if (callImport<int32_t>(game::kImportBinkWait, static_cast<BinkMovie*>(self->movie)) != 0 || self->playing == 0) return true;
    uint32_t realtime[14];
    callImport<void>(game::kImportBinkGetRealtime, static_cast<BinkMovie*>(self->movie), static_cast<uint32_t*>(realtime), 1);
    const uint32_t frame = realtime[0] == 0xFFFFFFFF ? 0 : realtime[0];
    double frames = static_cast<int32_t>(frame);
    if (static_cast<int32_t>(frame) < 0) frames = static_cast<float>(frames + 4294967296.0);
    const float now = static_cast<float>(frames * self->frameSeconds);
    const float passed = now - self->clock;
    self->clock = now;
    if (frame % 30 == 0) logFileName(self, "Playing movie %s");
    if (self->volume != self->wantedVolume) {
        if (self->volumeDelay > 0.0f) {
            self->volumeDelay = self->volumeDelay - passed;
        } else {
            self->volumeDelay = 0.0f;
            game::mathStepTowards(&self->volume, self->wantedVolume, passed + passed);
        }
        vcall<void, 4>(self, self->volume);
    }
    BinkMovie* const movie = self->movie;
    if (movie->frame == movie->frameCount) {
        if (self->loops == 0) {
            self->finished = 1;
            return false;
        }
        callImport<void>(game::kImportBinkGoto, movie, 0, 0);
    }
    vcall<void, 0>(self);
    return true;
}

inline void __fastcall destructMovieState(MovieDecoder* self) {
    self->vtable = game::kMovieDecoderVtable;
    logFileName(self, "Closing movie %s");
    BinkMovie* const movie = self->movie;
    self->finished = 1;
    if (movie != nullptr) {
        callImport<void>(game::kImportBinkClose, movie);
        self->movie = nullptr;
    }
    releaseString(self->fileName);
}

// closes the old movie and keeps the name of the new one; the caller opens it
inline bool __fastcall beginOpen(MovieDecoder* self, int /*edx*/, const NativeString* fileName, uint32_t /*flags*/, uint32_t /*value*/) {
    self->clock = 0.0f;
    self->finished = 0;
    if (self->movie != nullptr) vcall<void, 0x10>(self);
    assignString(&self->fileName, fileName);
    logFileName(self, "Opening movie %s");
    return false;
}

// ---------------------------------------------------------------- text input
struct TextOwner {
    uint32_t vtable;                 // 0 = bool handleKey(key, character)
    uint8_t hasFocus;                // +04
};

// gives the waiting keys to the text field while it has the focus
inline void __fastcall dispatchQueuedEvents(TextOwner* self, int /*edx*/, uint32_t /*time*/) {
    Display* const platform = global<Ptr32<Display>>(game::kDisplay);
    while (self->hasFocus != 0 && platform->waitingKeys != 0) {
        uint32_t key, character;
        game::platformPopTextEvent(platform, &key, &character);
        if (!vcall<bool, 0>(self, key, character)) game::textOwnerHandleKeyFallback(self, key, character);
    }
}

}  // namespace gui::movcam_listbox
