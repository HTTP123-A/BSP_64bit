// text.h - text
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::text_curve_layout {

// ---- text

// shows a new text; localise: the text is a list of keys to look up
inline void __fastcall setLocalisedSource(GuiText* self, int /*edx*/, const NativeString* source, bool localise) {
    if (game::nativeStringEqualsInsensitive(&self->source, source)) return;        // the same but for capitals
    assignString(&self->source, source);
    if (localise) {
        WideString resolved{0, nullptr};
        game::localizationResolveKeyList(global<Ptr32<void>>(game::kLocalization), &resolved, source);
        game::textContextUpdateUtf16Geometry(self, &resolved);
        releaseWide(resolved);
    } else {
        WideString wide;
        WideString* const made = wideFromText(&wide, textOrEmpty(source));
        game::textContextUpdateUtf16Geometry(self, made);
        releaseWide(wide);
    }
    vcall<void, 0x50>(self, &self->colour);                             // SetColor with its own colour
}

// the same, shortened with ... to a width (-1 = the width of the widget)
inline void __fastcall setEllipsizedSource(GuiText* self, int /*edx*/, const NativeString* source, float width, bool localise) {
    if (game::nativeStringEqualsInsensitive(&self->source, source)) return;
    assignString(&self->source, source);
    if (width == -1.0f) width = self->size[0];
    WideString full, shortened;
    WideString* made = &full;
    if (localise) {
        full = WideString{0, nullptr};
        game::localizationResolveKeyList(global<Ptr32<void>>(game::kLocalization), &full, source);
    } else {
        made = wideFromText(&full, textOrEmpty(source));
    }
    made = game::textContextEllipsizeUtf16ToWidth<WideString*>(self, &shortened, made, width);
    game::textContextUpdateUtf16Geometry(self, made);
    releaseWide(shortened);
    releaseWide(full);
    vcall<void, 0x50>(self, &self->colour);
}

// empties the shown text and sets it again, so that its letters are placed anew
inline void __fastcall rebuildCurrentText(GuiText* self, int /*edx*/) {
    WideString current, empty;
    game::wideStringCopyConstruct(&current, &self->text);
    wideFromText(&empty, "");
    game::wideStringResize(&self->text, empty.length, 1);
    if (empty.length != 0) {
        uint16_t* to = self->text.text;
        const uint16_t* from = empty.text;
        while ((*to++ = *from++) != 0) {}
    }
    releaseWide(empty);
    game::textContextUpdateUtf16Geometry(self, &current);
    releaseWide(current);
}

inline void __fastcall setSizeAndRebuild(GuiText* self, int /*edx*/, const Vec2* size) {
    game::guiWidgetSetSize(self, size);
    game::textContextRebuildCurrentText(self);
}

// SetLocalisedSource from a C text, nothing to do when it is the same
inline void __fastcall setLocalisedCString(GuiText* self, int /*edx*/, const char* text, uint32_t localise) {
    const char* const current = self->source.text;
    if (current == nullptr) {
        if (text == nullptr || text[0] == 0) return;
    } else if (text == nullptr) {
        if (self->source.length == 0) return;
    } else if (game::stricmp(current, text) == 0) return;
    const NamedString source(text);
    game::guiTextSetLocalisedSource(self, source.made, localise);
}

// the copy makes its own cursor model, draw sections and letters
inline GuiText* __fastcall copyConstructText(GuiText* self, int /*edx*/, const GuiText* from) {
    game::guiWidgetCopyConstruct(self, from);                               // GuiWidget's copy constructor
    self->vtable = game::kGuiTextVtable;
    game::wideStringCopyConstruct(&self->text, &from->text);
    constructString(&self->source, &from->source);
    self->flagFC = from->flagFC;
    self->alignment = from->alignment;
    self->value104 = from->value104;
    self->font = from->font;
    self->value10C = from->value10C;
    self->value110 = from->value110;
    self->width = from->width;
    self->flag118 = from->flag118;
    self->flag15C = from->flag15C;
    self->value160 = from->value160;
    self->value164 = from->value164;
    self->value168 = from->value168;
    self->value16C = from->value16C;
    self->value170 = from->value170;
    self->alphaFactor = from->alphaFactor;
    self->value178 = from->value178;
    self->value17C = from->value17C;
    self->value180 = from->value180;
    self->value184 = 0;
    self->secondNode = nullptr;
    self->firstGlyphX = from->firstGlyphX;
    self->value190 = from->value190;
    self->vector194.first = self->vector194.last = self->vector194.capacityEnd = nullptr;
    self->wide1A4 = {0, nullptr};
    self->values1AC[0] = self->values1AC[1] = 0;
    self->flag1B4 = from->flag1B4;
    constructString(&self->name1C0, &from->name1C0);
    constructString(&self->name1C8, &from->name1C8);
    self->value1D0 = from->value1D0;
    self->glyphScale = from->glyphScale;
    self->shared1EC = nullptr;
    self->flag1F0 = from->flag1F0;
    for (uint32_t i = 0; i < 12; ++i) self->values11C[i] = from->values11C[i];
    self->colour14C = from->colour14C;
    game::guiTextEnsureCursorModel(self);
    game::textContextEnsureDrawSections(self);
    game::textContextRebuildCurrentText(self);
    return self;
}

}  // namespace gui::text_curve_layout
