// drawn_shape.h - what a widget is drawn with: a buffer of corners, a buffer of corner numbers, and the element that says how much of them is used.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "widget_parts.h"

namespace menu {
// The buffer is filled between lock() and unlock(). Where a value lies in a corner depends on the format; a negative place = not there.
struct CornerStream {
    u32 table, users;
    Ref<u8> memory;                                                       // while locked
    s32 stride, atPosition, positionFormat, positionScale;
    GAP(1C, 28);
    s32 atPicture;                                                        // u, v
    GAP(2C, 34);
    s32 atColour;                                                         // four bytes; if negative: four floats, each with its own place
    s32 atColourPart[4];
    GAP(48, 50);
    Ref<void> scales;                                                     // only packed formats have them

    void lock(s32 corners) { callVirtual(this, 4, {corners, 0, 0}); }
    void unlock() { callVirtual(this, 5); }
    u8* corner(s32 i) const { return memory.get() + stride * i; }
    Vec3& position(s32 i) const { return *reinterpret_cast<Vec3*>(corner(i) + atPosition); }
    Vec2& picture(s32 i) const { return *reinterpret_cast<Vec2*>(corner(i) + atPicture); }
    void setWhite(s32 i) const {
        if (atColour >= 0) { *reinterpret_cast<u32*>(corner(i) + atColour) = 0xFFFFFFFF; return; }
        for (const s32 at : atColourPart) *reinterpret_cast<float*>(corner(i) + at) = 1.0f;
    }
    Vec3 readPosition(s32 i) {
        if (!scales) return position(i);
        alignas(16) Vec3 unpacked;
        call(0x4768D0, this, {&unpacked, i});
        return unpacked;
    }
};
AT_OFFSET(CornerStream, atPicture, 0x28); AT_OFFSET(CornerStream, atColour, 0x34); AT_OFFSET(CornerStream, scales, 0x50);
struct CornerNumbers {
    u32 table;
    u16* lock(s32 count) { return callVirtual<u16*>(this, 3, {count, 0, 0}); }
    void unlock() { callVirtual(this, 4); }
};
struct Geometry { GAP(0, 60); Ref<CornerNumbers> numbers; Ref<CornerStream> streams[4]; };
struct Material { GAP(0, 10); Ref<void> picture; GAP(14, 34); s16 pictures; GAP(36, 7C); Ref<void> shader; };
struct DrawnElement { GAP(0, 8); s32 kind, firstNumber, corners, firstCorner, triangles; GAP(1C, 20); Ref<Material> material; };
AT_OFFSET(Geometry, streams, 0x64); AT_OFFSET(Material, pictures, 0x34); AT_OFFSET(Material, shader, 0x7C); AT_OFFSET(DrawnElement, triangles, 0x18);
constexpr s32 kTriangleList = 4;

inline Geometry* geometryOfNode(const void* node) { return call<Geometry*>(kGeometry, node, {0}); }
inline DrawnElement* elementOf(Geometry* g) { return call<DrawnElement*>(kElement, g, {0}); }
inline void setPicture(Material* m, s32 slot, const void* texture) { call(kSetTexture, m, {slot, texture}); }
inline void setShader(Material* m, const void* shader) { callVia<u32>(k3_00B19210, 0xB19210, m, {shader}); }
inline void layoutChanged(DrawnElement* e, Geometry* g) { call(0xB865A0, e, {g}); }
// shader constants: the material remembers where the value lies and reads it whenever it is drawn
inline void linkConstant(u32 function, Material* m, const char* name, const void* value) { const OwnedString key(name); call(function, m, {&key, value}); }
inline void linkNumber(Material* m, const char* name, const void* value) { linkConstant(0xB18B20, m, name, value); }
inline void linkPair(Material* m, const char* name, const void* value) { linkConstant(0xB18B00, m, name, value); }
inline void linkColour(Material* m, const char* name, const void* value) { linkConstant(0xB18AA0, m, name, value); }
// Links that all pictures have. The widget is the owner of the constants: its colour is changed without touching the material.
inline void linkWidgetConstants(Widget* w, Material* m) {
    linkNumber(m, "cOverbrightFactor", &field<float>(w, 0x94));
    linkColour(m, "cLowColor", &field<Colour>(w, 0xA4));
    linkColour(m, "cHighColor", &field<Colour>(w, 0xB4));
    linkNumber(m, "cBlendFactor", &field<float>(w, 0xC4));
    call(0xAA9F10, w, {m});                                               // limits of a list or a clip box
    call(0xB18A40, m, {w, 1});
}

// ---- counted objects: what a function of the game makes for us is ours until drop()
inline void drop(void* counted) { Counted<CountedObject> last; setRef(last, static_cast<CountedObject*>(counted)); last.set(nullptr); }
template <class T> T* keep(T* counted) { Counted<CountedObject> one; one.address = 0; one.set(reinterpret_cast<CountedObject*>(counted)); return counted; }
inline Material* newMaterial(const String* file) { return call<Material*>(0x535320, file); }
inline Material* newMaterial(const char* file) { const OwnedString name(file); return newMaterial(&name); }

// The buffers of a widget are made when it is drawn for the first time. numbers = 0: the corners are used in the order they have
inline CornerStream* cornersOf(Geometry* g, s32 corners, s32 numbers = 0) {
    if (!call(0xB72B20, g)) {
        void* device = object<void>(0xF8D394);
        void* format;
        { const OwnedString name("SimpleColor.mvfm"); format = callVirtual<void*>(device, 14, {&name}); }
        void* stream = callVirtual<void*>(device, 23, {corners, 1, format});
        call(0xB73BB0, g, {0, stream});
        drop(stream);
        drop(format);
        if (numbers) {
            constexpr u32 kShort = 0x65;
            void* made = callVirtual<void*>(device, 24, {numbers, 1, kShort});
            call(0xB73B70, g, {made});
            drop(made);
        }
    }
    return call<CornerStream*>(0xB73260, g, {0});
}
// hands material and element over to the geometry
inline void finishElement(Geometry* g, DrawnElement* e, Material* m, bool isNew) {
    call(0xB864C0, e, {m});
    drop(m);
    layoutChanged(e, g);
    if (isNew) call(0xB73C60, g, {e});
    drop(e);
}
}  // namespace menu
