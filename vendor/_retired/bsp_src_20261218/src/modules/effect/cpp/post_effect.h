// post_effect.h - small control functions of the full screen effects (glow, brightness, blur) and of what else draws effects: rectangles, shaders, decals.
#pragma once
#include "effect_objects.h"

namespace effect::post_effect {
struct Pass {
    uint32_t unknown000[2];
    Ptr32<RefCounted> target;
    Ptr32<void> source, destination;
    uint8_t enabled;
    uint8_t unknown015[0x1FB];
    float parameters[5];
    uint8_t unknown224[0x18];
    uint32_t value23C;
};
AT(Pass, enabled, 0x14); AT(Pass, parameters, 0x210); AT(Pass, value23C, 0x23C);

inline void __fastcall copyIfEnabled(const Pass* self, Edx) { if (self->enabled) copyTexture(self->destination, self->source); }
inline void __fastcall setFirstColourSurface(const Pass* self, Edx, void* surface) { setColourSurface(self->target, 0, surface); }
inline void __fastcall drawPass(const Pass* self, Edx) { drawFullscreen(self->target); }
inline uint32_t __fastcall getValue23C(const Pass* self, Edx) { return self->value23C; }
inline void __fastcall assignTarget(Pass* self, Edx, RefCounted* target) { assignReference(self->target, target); }
inline void __fastcall setParametersAndDraw(Pass* self, Edx, const void* textureHolder, float a, float b, float c, float d, float e) {
    const float values[5] = {a, b, c, d, e};
    for (int i = 0; i < 5; ++i) self->parameters[i] = values[i];
    void* const texture = textureIn(textureHolder);
    setTexture(materialOf(self->target), 1, texture);
    drawFullscreen(self->target);
}

// ---- positions of the texture samples of a pixel, in parts of the texture
inline void __stdcall offsetsDownscale4x4(uint32_t width, uint32_t height, Vec4* out) {
    const float texelX = 1.0f / static_cast<float>(width), texelY = 1.0f / static_cast<float>(height);
    for (int32_t row = 0; row < 4; ++row)
        for (int32_t column = 0; column < 4; ++column, ++out) {
            out->x = (static_cast<float>(column) - 1.5f) * texelX;
            out->y = (static_cast<float>(row) - 1.5f) * texelY;
        }
}
inline void __stdcall offsetsAverage3x3(uint32_t width, uint32_t height, Vec4* out) {
    const float stepX = 1.0f / (static_cast<float>(width) * 3.0f), stepY = 1.0f / (static_cast<float>(height) * 3.0f);
    for (int32_t x = -1; x <= 1; ++x)
        for (int32_t y = -1; y <= 1; ++y, ++out) {
            out->x = static_cast<float>(x) * stepX;
            out->y = static_cast<float>(y) * stepY;
        }
}

// ---- rectangles: two triangles each
struct ScreenRect { float x0, y0, x1, y1, u0, v0, u1, v1; uint32_t colour; };
struct ScreenVertex { float x, y, z, w, u, v; uint32_t colour; };
static_assert(sizeof(ScreenRect) == 0x24 && sizeof(ScreenVertex) == 0x1C);
inline void __stdcall writeRectangles(ScreenVertex* vertices, int32_t first, uint32_t count, const ScreenRect* rect) {
    ScreenVertex* to = vertices + first * 6;
    for (; count != 0; --count, ++rect, to += 6) {
        const auto corner = [rect](bool right, bool low) {
            return ScreenVertex{right ? rect->x1 : rect->x0, low ? rect->y1 : rect->y0, 0.5f, 1.0f, right ? rect->u1 : rect->u0, low ? rect->v1 : rect->v0, rect->colour};
        };
        to[0] = corner(false, true);
        to[1] = to[4] = corner(false, false);
        to[2] = to[3] = corner(true, true);
        to[5] = corner(true, false);
    }
}
struct RectangleGeometry { uint8_t unknown00[0x18]; Ptr32<void> vertexBuffer; uint32_t unknown1C, triangles; };
AT(RectangleGeometry, triangles, 0x20);
inline void __fastcall fillVertices(const RectangleGeometry* self, Edx, const ScreenRect* rects) {
    void* const memory = lockVertices(self->vertexBuffer, self->triangles * 3);
    if (memory != nullptr) writeRectangleCorners(memory, 0, self->triangles / 2, rects);
    unlockVertices(self->vertexBuffer);
}
struct Mesh { uint8_t unknown00[0x80]; uint8_t hasBounds, unknown81[3]; Sphere bounds; };
AT(Mesh, bounds, 0x84);
inline void __fastcall setBounds(Mesh* self, Edx, const Sphere* sphere) {
    self->hasBounds = 1;
    self->bounds = *sphere;
}

// ---- shaders
struct ShaderParameter { uint8_t unknown00[0x20]; uint8_t data[0x40]; };
struct ShaderEffect {
    uint32_t vtable;
    int32_t references;
    uint8_t unknown008[0x134];
    uint8_t value13C, unknown13D[3];
    float values[17];                                                        // ? how many
    Ptr32<ShaderParameter> parameters;
};
AT(ShaderEffect, values, 0x140); AT(ShaderEffect, parameters, 0x184);
inline ShaderEffect* __stdcall retain(ShaderEffect* effect) {
    interlockedIncrement(&effect->references);
    return effect;
}
inline uint8_t __fastcall getByte13C(const ShaderEffect* self, Edx) { return self->value13C; }
inline void __fastcall setShaderValue(ShaderEffect* self, Edx, int32_t index, float value) { self->values[index] = value; }
inline uint8_t* __fastcall getParameterData(const ShaderEffect* self, Edx, int32_t index) { return self->parameters[index].data; }

// ---- the lock for lights of particles
inline LockOwner* __fastcall constructLightLock(LockOwner* self, Edx) {
    self->vtable = kLightLockVtable;
    self->lock = newCountedLock();
    return self;
}
inline void* __cdecl getLightLock() {
    return singleton<kLightLockSlot>([] { void* const p = allocate(sizeof(LockOwner)); return p ? effect::constructLightLock(p) : nullptr; });
}
inline LockOwner* __fastcall deleteLightLock(LockOwner* self, Edx, uint32_t flags) {
    deleteCountedLock(&self->lock);
    global<uint32_t>(kLightLockSlot) = 0;
    self->vtable = kSingletonBaseVtable;
    if (flags & 1) freeObject(self);
    return self;
}

// ---- decals
struct DecalList { uint32_t vtable; int32_t references; Array<uint32_t> decals; };
static_assert(sizeof(DecalList) == 0x14);
struct DecalManager { uint32_t vtable; Array<Ptr32<DecalList>> lists; };
inline DecalList* __fastcall createDecalList(DecalManager* self, Edx) {
    DecalList* const list = allocate<DecalList>();
    if (list == nullptr) return nullptr;
    *list = {kDecalListVtable, 1, {nullptr, 0, 0}};
    Array<Ptr32<DecalList>>& lists = self->lists;
    if (lists.count == lists.capacity) reserveDecalLists(&lists, lists.capacity > 0 ? lists.capacity * 2 : 1);
    lists[lists.count] = list;
    lists.count += 1;
    return list;
}
}  // namespace effect::post_effect
