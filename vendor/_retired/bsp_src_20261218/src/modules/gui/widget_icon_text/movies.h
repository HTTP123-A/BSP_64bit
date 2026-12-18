// movies.h - movies
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::widget_icon_text {

// ==== movies

// writes the four corners of the picture again
inline void __fastcall setMovieSize(GuiMovie* self, int /*edx*/, const Vec2* size) {
    game::guiWidgetSetSize(self, size);
    VertexStream* const stream = vertexStream(geometry(self->sceneNode, 0), 0);
    vcall<void, 0x10>(stream, 4, 0, 0);                                                                                 // lock 4 vertices
    const auto setCorner = [stream](uint32_t index, float x, float y, float u, float v) {
        const uint32_t vertex = stream->memory + static_cast<uint32_t>(stream->vertexSize) * index;
        *ptr<Vec3>(vertex + stream->positionOffset) = {x, y, 0.0f};
        *ptr<Vec2>(vertex + stream->texCoordOffset) = {u, v};
    };
    const float width = self->size[0];
    const float height = global<float>(game::kHeight) * self->size[1];                                                       // the screen is 0.75 high when it is 1 wide
    setCorner(0, 0.0f, 0.0f, 0.0f, 0.0f);
    setCorner(1, width, 0.0f, 1.0f, 0.0f);
    setCorner(2, width, height, 1.0f, 1.0f);
    setCorner(3, 0.0f, height, 0.0f, 1.0f);
    vcall<void, 0x14>(stream);                                                                                          // unlock
}

// a 32-bit counter as the x87 loads it: exact below 2^31, above that the addition of 2^32 rounds to a float
inline double unsignedCounter(int32_t value) {
    if (value >= 0) return value;
    return static_cast<float>(static_cast<double>(value) + 4294967296.0);
}

struct BinkRealtime {
    int32_t frame;
    int32_t frameRate, frameRateDivisor;
    uint32_t more[16];
};

// the fade of a widget on the movie: 2 seconds in and 2 seconds out
inline float overlayAlpha(const MovieOverlay* overlay, float now) {
    float alpha = 1.0f;
    const float start = overlay->start, end = overlay->end;
    if (start + 2.0f > now) alpha = (now - start) * 0.5f;
    if (now + 2.0f > end) alpha = (end - now) * 0.5f;
    return alpha;
}

// shows the subtitle and the widgets that belong to the movie's time
inline void __fastcall updateSubtitles(GuiMovie* self, int /*edx*/) {
    if (self->subtitlesRunning == 0) return;
    BinkRealtime realtime;
    callImport<void>(game::kImportBinkGetRealtime, self->source->bink, &realtime, 0);
    const uint32_t frames = static_cast<uint32_t>(realtime.frameRateDivisor) * static_cast<uint32_t>(realtime.frame);
    const float now = static_cast<float>(unsignedCounter(static_cast<int32_t>(frames)) / unsignedCounter(realtime.frameRate));

    const auto subtitleAt = [self](uint32_t index) { return game::subtitleAt(&self->subtitles, index); };
    const auto clearText = [self] { game::guiTextSetLocalisedCString(self->subtitleText, game::kEmptyWideSource, 0); };
    if (self->nextSubtitle < self->subtitles.size() && now > subtitleAt(self->nextSubtitle)->end) {
        clearText();
        self->nextSubtitle += 1;
    }
    if (self->nextSubtitle < self->subtitles.size()) {
        const Subtitle* const subtitle = subtitleAt(self->nextSubtitle);
        if (now >= subtitle->start) {
            // the options object; its byte +14 switches the subtitles on (meaning from use)
            bool shown = subtitle->always != 0 || static_cast<const uint8_t*>(game::gameOptions())[0x14] != 0;
            if (shown && subtitle->notInEnglish != 0) {
                const void* const language = ptr<void>(global<uint32_t>(game::kLocalization) + 0x4018);
                shown = game::nativeStringEqualsCStringInsensitive<uint8_t>(language, "english") == 0;
            }
            if (shown) game::guiTextSetLocalisedSource(self->subtitleText, subtitle, 1);
            else clearText();
        }
    }

    for (uint32_t i = 0; i < self->overlays.size(); ++i) {
        const MovieOverlay* const overlay = self->overlays.first + i;
        const bool visible = now > overlay->start && overlay->end > now;
        vcall<void, 0x34>(overlay->widget, static_cast<uint32_t>(visible));                                             // SetVisible
        if (!visible) continue;
        const float alpha = overlayAlpha(overlay, now);
        Colour colour;
        vcall<void, 0x54>(overlay->widget, &colour);                                                                    // GetCurrentColor
        colour.a = alpha;
        vcall<void, 0x50>(overlay->widget, &colour);                                                                    // SetColor
    }
}

// copy constructor of Subtitle
inline Subtitle* __fastcall copyConstructSubtitle(Subtitle* self, int /*edx*/, const Subtitle* other) {
    copyConstruct(&self->text, &other->text);
    self->start = other->start;
    self->end = other->end;
    self->always = other->always;
    self->notInEnglish = other->notInEnglish;
    return self;
}

inline void __fastcall destroyMovie(GuiMovie* self, int /*edx*/) {
    self->vtable = game::kGuiMovieVtable;
    if (self->source != nullptr) {
        vcall<void, 8>(self->source, 1);                                                                                // delete
        self->source = nullptr;
    }
    if (MovieOverlay* const first = self->overlays.first) {
        game::destroyOverlays(first, self->overlays.last, &self->overlays, self);                         // destroys the elements
        freeMemory(self->overlays.first);
    }
    self->overlays.first = self->overlays.last = self->overlays.capacityEnd = nullptr;
    if (Subtitle* const first = self->subtitles.first) {
        game::destroySubtitles(first, self->subtitles.last, &self->subtitles, self);
        freeMemory(self->subtitles.first);
    }
    self->subtitles.first = self->subtitles.last = self->subtitles.capacityEnd = nullptr;
    freeString(self->fileName);
    destroyBase(self);
}

// only the widget part and the file name are copied
inline GuiMovie* __fastcall copyConstructMovie(GuiMovie* self, int /*edx*/, const GuiMovie* other) {
    copyConstructBase(self, other);
    self->vtable = game::kGuiMovieVtable;
    self->valueEC = 0;
    self->source = nullptr;
    self->valueF8 = 0;
    copyConstruct(&self->fileName, &other->fileName);
    self->subtitlesRunning = 0;
    self->subtitleText = nullptr;
    self->subtitles.first = self->subtitles.last = self->subtitles.capacityEnd = nullptr;
    self->overlays.first = self->overlays.last = self->overlays.capacityEnd = nullptr;
    return self;
}

}  // namespace gui::widget_icon_text
