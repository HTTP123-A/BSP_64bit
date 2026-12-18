// curves.h - curve and line
#pragma once
#include "../gui_common.h"
#include "common.h"

namespace gui::text_curve_layout {

// ---- curve and line

// inlined destructor of an array of 8-byte elements
inline void destroyPairs(RawArray* pairs) {
    if (pairs->capacity < 0) game::nativeQwordVectorReserve(pairs, 0);
    pairs->size = 0;
    freeArray(static_cast<void*>(pairs->data));
}

inline void __fastcall destroyCurve(GuiCurve* self, int /*edx*/) {
    self->vtable = game::kGuiCurveVtable;
    if (self->shared12C != nullptr) {
        releaseShared(self->shared12C);
        self->shared12C = nullptr;
    }
    if (self->vectorFirst != nullptr) freeMemory(static_cast<void*>(self->vectorFirst));
    self->vectorFirst = nullptr;
    self->vectorLast = nullptr;
    self->vectorEnd = nullptr;
    destroyPairs(&self->pairs10C);
    releaseString(self->name104);
    game::floatArrayResize(&self->floatsF8, 0);
    freeArray(static_cast<void*>(self->floatsF8.data));
    destroyPairs(&self->pairsEC);
    game::guiWidgetDestroyBase(self);                                     // GuiWidget's destructor
}

// new numbers; rebuilds (virtual 7Ch) only when one differs
inline void __fastcall setQuadFloats(QuadWidget* self, int /*edx*/, float a, float b, float c, float d) {
    if (b == self->firstPair[1] && a == self->firstPair[0] && c == self->secondPair[0] && d == self->secondPair[1]) return;
    self->firstPair[0] = a;
    self->firstPair[1] = b;
    self->secondPair[0] = c;
    self->secondPair[1] = d;
    vcall<void, 0x7C>(self);
}

// new vertex and index streams for 'points' points (at least 4), the drawn ones are copied
inline void __fastcall ensureLineCapacity(GuiLine* self, int /*edx*/, int32_t points) {
    const int32_t wanted = points > 4 ? points : 4;
    if (self->capacity == wanted) return;
    self->capacity = wanted;
    MeshObject* const mesh = static_cast<MeshObject*>(geometry(self->sceneNode, 0));

    VertexFormat* format;
    {
        const NamedString name(ptr<const char>(game::kSimpleColorFormat));
        format = vcall<VertexFormat*, 0x38>(renderer(), static_cast<const NativeString*>(&name));
    }
    Counted* const newVertices = vcall<Counted*, 0x5C>(renderer(), self->capacity * 2, 1, format);
    VertexStream* const oldVertices = vertexStream(mesh, 0);
    const int32_t kept = self->drawnCount < self->capacity ? self->drawnCount : self->capacity;
    const void* const vertexSource = vcall<const void*, 0x10>(oldVertices, kept, 0, 0);     // lock
    void* const vertexTarget = vcall<void*, 0x10>(newVertices, kept, 0, 0);
    std::memcpy(vertexTarget, vertexSource, static_cast<uint32_t>(format->vertexSize * kept));
    vcall<void, 0x14>(oldVertices);                                     // unlock
    vcall<void, 0x14>(newVertices);
    game::geometrySetVertexStream(mesh, 0, newVertices);

    Counted* const newIndices = vcall<Counted*, 0x60>(renderer(), self->capacity * 2, 1, 0x65);   // 65h = D3DFMT_INDEX16
    Counted* const oldIndices = mesh->indexStream;
    const int32_t indexCount = (self->drawnCount < self->capacity ? self->drawnCount : self->capacity) * 2;
    const void* const indexSource = vcall<const void*, 0xC>(oldIndices, indexCount, 0, 0);
    void* const indexTarget = vcall<void*, 0xC>(newIndices, indexCount, 0, 0);
    std::memcpy(indexTarget, indexSource, static_cast<uint32_t>(indexCount) * 2);
    vcall<void, 0x10>(oldIndices);
    vcall<void, 0x10>(newIndices);
    game::geometrySetIndexStream(mesh, newIndices);
    rebuildVertexLayout(firstElement(mesh), mesh);
    releaseShared(newIndices);
    releaseShared(newVertices);
    releaseShared(format);
}

// writes the points added since the last time to the streams of the line and forgets them
inline void __fastcall flushLine(GuiLine* self, int /*edx*/) {
    const int32_t count = static_cast<int32_t>(self->newPoints.size());
    if (count == 0) return;
    if (count >= self->capacity) game::guiLineEnsureCapacity(self, count);

    MeshObject* const mesh = static_cast<MeshObject*>(geometry(self->sceneNode, 0));
    VertexStream* const vertices = vertexStream(mesh, 0);
    Counted* const indexStream = mesh->indexStream;
    MeshElement* const element = firstElement(mesh);
    element->vertexCount = count;
    element->primitiveCount = count - 1;

    uint16_t* const indices = vcall<uint16_t*, 0xC>(indexStream, (count - self->drawnCount) * 2, self->drawnCount * 2, 0);
    vcall<void, 0x10>(vertices, count - self->drawnCount, self->drawnCount, 0);
    for (int32_t i = 0; i < count - self->drawnCount; ++i) {
        const int32_t vertex = self->drawnCount + i;
        if (vertex >= 1) {                                              // the piece from the point before to this one
            indices[2 * i - 2] = static_cast<uint16_t>(vertex - 1);
            indices[2 * i - 1] = static_cast<uint16_t>(self->drawnCount + i);
        }
        const Vec2* const point = self->newPoints.first + i;
        const float x = point->x - self->pivot[0];
        const float y = point->y * global<float>(game::kLineAspect) - self->pivot[1];
        Vec3* const position = ptr<Vec3>(vertices->vertexSize * i + vertices->positionOffset + vertices->memory);
        position->x = x;
        position->z = 0.0f;
        position->y = y;
        Vec2* const texCoord = ptr<Vec2>(vertices->vertexSize * i + vertices->memory + vertices->texCoordOffset);
        texCoord->x = 0.0f;
        texCoord->y = 0.0f;
        const int32_t packedOffset = vertices->packedColourOffset;
        const uint32_t start = vertices->vertexSize * i + vertices->memory;
        if (packedOffset >= 0) {
            global<uint32_t>(start + packedOffset) = 0xFFFFFFFF;        // white
        } else {
            for (uint32_t k = 0; k < 4; ++k) global<float>(start + vertices->colourOffset[k]) = 1.0f;
        }
    }
    vcall<void, 0x10>(indexStream);                                     // unlock
    vcall<void, 0x14>(vertices);
    self->drawnCount = count;
    if (self->newPoints.first != self->newPoints.last) self->newPoints.last = self->newPoints.first;    // clear()
    rebuildVertexLayout(element, mesh);
}

// destructor; bit 0 of the flags = free the memory too
inline void* __fastcall deleteAlphaTimedEntry(void* self, int /*edx*/, uint32_t flags) {
    game::guiTimedEntryBaseResetProfile(self);
    if ((flags & 1) != 0) freeMemory(self);
    return self;
}

// std::list<Font*> in the registry of fonts
struct FontNode {
    Ptr32<FontNode> next, previous;
    Ptr32<void> font;
};
struct FontRegistry {
    uint32_t vtable;
    uint32_t unknown04;
    Ptr32<FontNode> head;                                   // +08
    uint32_t count;
};
static_assert(offsetof(FontRegistry, head) == 8);

// destroys all fonts and their list
inline void __fastcall destroyFontRegistry(FontRegistry* self, int /*edx*/) {
    self->vtable = game::kFontRegistryVtable;
    for (FontNode* node = self->head->next; node != self->head; node = node->next) {
        void* const font = node->font;
        if (font != nullptr) {
            game::fontDestroy(font);
            freeMemory(font);
        }
    }
    FontNode* node = self->head->next;
    self->head->next = self->head;
    self->head->previous = self->head;
    self->count = 0;
    while (node != self->head) {
        FontNode* const next = node->next;
        freeMemory(node);
        node = next;
    }
    freeMemory(static_cast<FontNode*>(self->head));
    self->head = nullptr;
    global<uint32_t>(game::kRegistry) = 0;                                     // the registry's singleton pointer
    self->vtable = game::kSingletonBaseVtable;
}

}  // namespace gui::text_curve_layout
