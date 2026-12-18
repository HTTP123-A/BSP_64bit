// texts.h - texts
#pragma once
#include "../gui_common.h"
#include "common.h"
#include "movies.h"

namespace gui::widget_icon_text {

// ==== texts

// a node's first mesh element, nullptr when there is none
inline const MeshElement* firstElement(const Ptr32<SceneNode>& node) {
    if (node == nullptr || hasGeometry(node) == 0) return nullptr;
    if (meshElementCount(geometry(node, 0)) == 0) return nullptr;
    return static_cast<const MeshElement*>(meshElement(geometry(node, 0), 0));
}

inline void __fastcall setTextAlpha(GuiText* self, int /*edx*/, float alpha) {
    game::guiWidgetSetAlpha(self, alpha);
    if (const MeshElement* const element = firstElement(self->secondNode)) {
        const float secondAlpha = self->alphaFactor * alpha;
        materialDiffuse(element->material, 0)->a = secondAlpha;
    }
}

// the second node takes only the alpha
inline void __fastcall setTextColour(GuiText* self, int /*edx*/, const Colour* colour) {
    game::guiWidgetSetColor(self, colour);
    if (const MeshElement* const element = firstElement(self->secondNode)) {
        const float secondAlpha = self->alphaFactor * colour->a;
        materialDiffuse(element->material, 0)->a = secondAlpha;
    }
}

inline void __fastcall destroyText(GuiText* self, int /*edx*/) {
    self->vtable = game::kGuiTextVtable;
    if (Counted* const shared = self->shared1EC) {
        releaseReference(shared);
        self->shared1EC = nullptr;
    }
    if (self->secondNode != nullptr) {
        game::nodeUnlinkAndRelease(self->secondNode);
        self->secondNode = nullptr;
    }
    game::textContextClearGlyphChildren(self);
    freeString(self->name1C8);
    freeString(self->name1C0);
    freeString(self->wide1A4);
    if (self->vector194.first != nullptr) freeMemory(self->vector194.first);
    self->vector194.first = self->vector194.last = self->vector194.capacityEnd = nullptr;
    freeString(self->source);
    freeString(self->text);
    destroyBase(self);
}

// vertex and index buffer for so many letters, 4 vertices and 6 indices each
inline void __stdcall createGlyphBuffers(uint32_t glyphCount, void* mesh) {
    const auto device = [] { return static_cast<void*>(global<Ptr32<void>>(game::kRenderDevice)); };
    Counted* format;
    {
        const TempString name("simplecolor.mvfm");
        format = vcall<Counted*, 0x38>(device(), &name);
    }
    auto* const vertices = vcall<Counted*, 0x5C>(device(), glyphCount * 4, 1, format);
    game::geometrySetVertexStream(mesh, 0, vertices);
    releaseReference(vertices);
    releaseReference(format);
    auto* const indices = vcall<Counted*, 0x60>(device(), glyphCount * 6, 1, 0x65);                                  // 65h = 16 bit indices (D3DFMT_INDEX16)
    game::geometrySetIndexStream(mesh, indices);
    releaseReference(indices);
}

// widths are kept as 16 bit pixels of a 960 wide screen
inline uint16_t pixels(float width) { return static_cast<uint16_t>(static_cast<int32_t>(width)); }

// the text, shortened with "..." when it is wider than maxWidth (fraction of the screen)
inline WideString* __fastcall ellipsizeToWidth(const GuiText* self, int /*edx*/, WideString* out, const WideString* text, float maxWidth) {
    uint16_t limit = pixels(maxWidth * 960.0f);
    game::wideStringCopyConstruct(out, text);
    if (self->font->upperCaseOnly != 0) game::localizationUppercaseWideStringInPlace(global<Ptr32<void>>(game::kLocalization), out);

    uint16_t width = 0;
    for (const uint16_t* letter = wideTextOf(*out); *letter != 0; ++letter) {
        const Glyph* const glyph = selectGlyph(self->font, *letter);
        width = pixels(glyph->advance * self->glyphScale + width);
    }
    if (width <= limit) return out;

    limit = pixels(limit - selectGlyph(self->font, '.')->advance * self->glyphScale * 3.0f);
    int32_t kept = static_cast<int32_t>(out->length);
    const uint16_t* last = wideTextOf(*out) + kept - 1;
    while (kept > 0 && width > limit) {
        const Glyph* const glyph = selectGlyph(self->font, *last);
        --kept;
        --last;
        width = pixels(width - glyph->advance * self->glyphScale);
    }

    WideString dots;
    dots.length = 0;
    dots.text = nullptr;
    resizeString(&dots, 3);
    if (uint16_t* const to = dots.text) {
        for (int i = 0; i < 3; ++i) to[i] = '.';
        to[3] = 0;
    }
    WideString start, joined;
    const void* const startResult = game::wideStringSubstring(out, &start, 0, kept);
    const auto* const result = game::wideStringConcat<const WideString*>(startResult, &joined, &dots);
    if (out != result) {
        resizeString(out, result->length);
        if (result->length != 0) {
            const uint16_t* from = result->text;
            uint16_t* to = out->text;
            uint16_t letter;
            do {
                letter = *from++;
                *to++ = letter;
            } while (letter != 0);
        }
    }
    freeString(joined);
    freeString(start);
    freeString(dots);
    return out;
}

// one quad per letter, aligned in the widget's width
inline void __fastcall buildSingleLine(GuiText* self, int /*edx*/, uint32_t /*unused*/, MeshElement* element) {
    self->value110 = 0;
    const void* const mesh = geometry(self->sceneNode, 0);
    VertexStream* const vertices = vertexStream(mesh, 0);
    vcall<void, 0x10>(vertices, self->text.length * 4, 0, 0);                                                           // lock
    const void* const indexStream = static_cast<const MeshObject*>(mesh)->indexStream;
    uint32_t indices = vcall<uint32_t, 0xC>(indexStream, self->text.length * 6, 0, 0);                                  // lock: address of the indices
    element->vertexCount = self->text.length * 4;
    element->primitiveCount = self->text.length * 2;

    self->width = 0.0f;
    const uint32_t lineHeight = self->font->lineHeight;
    const int32_t widgetWidth = static_cast<int32_t>(self->size[0] * 960.0f);                                           // pixels
    for (const uint16_t* letter = wideTextOf(self->text); *letter != 0; ++letter) {
        const Glyph* const glyph = selectGlyph(self->font, *letter);
        self->width = glyph->advance * self->glyphScale + self->width;
    }
    float x = 0.0f;
    if (self->alignment == 2) x = static_cast<float>(unsignedCounter(widgetWidth) - self->width);
    else if (self->alignment == 1) x = static_cast<float>(unsignedCounter(widgetWidth) - self->width) * 0.5f;

    Vec3 position = {0.0f, 0.0f, 0.0f};
    uint32_t count = 0;
    for (const uint16_t* letter = wideTextOf(self->text); *letter != 0; ++letter) {
        const Glyph* const glyph = selectGlyph(self->font, *letter);
        if (count == 0) {                                                                                               // the whole line uses the textures of its first letter
            const uint32_t texture = glyph->textures[0];
            game::materialSetTextureSlot(element->material, 0, texture);
            const uint32_t secondTexture = glyph->textures[1];
            game::materialSetTextureSlot(element->material, 1, secondTexture);
            self->firstGlyphX = x;
        }
        position.x = x;
        game::textContextWriteGlyphQuad(self, glyph, &position, vertices, indices, &position, &position, count, lineHeight, count * 4,
            static_cast<uint32_t>(*letter));
        indices += 12;
        ++count;
        x = glyph->advance * self->glyphScale + x;
    }
    vcall<void, 0x10>(indexStream);                                                                                     // unlock
    vcall<void, 0x14>(vertices);
    game::drawSectionRebuildVertexLayout(element, mesh);
}

}  // namespace gui::widget_icon_text
