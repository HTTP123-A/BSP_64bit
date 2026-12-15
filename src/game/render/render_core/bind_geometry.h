#pragma once
#include "../render_misc/state_cache.h"
#include <cstdint>

namespace bindgeom {
using Word = std::uint32_t;
// Object fields contain PE32 handles. resolve maps one to the live object.
struct Host {
    virtual unsigned char* resolve(Word handle) = 0;
    virtual Word renderer() = 0;
    virtual Word& lastMaterial() = 0;
    virtual Word streamStatus(Word stream) = 0;
    virtual Word vertexCount(Word) { return ~Word(0); }   // vertices of a stream (its vtable +20h)
    virtual void bindStream(Word renderer, Word slot, Word stream) = 0;
    virtual void frequency(Word renderer, Word slot, Word frequency) = 0;
    virtual Word sceneManager() = 0; // 0x4C11F0, including lazy construction
    virtual void disablePlane(Word renderer) = 0;
    virtual void enablePlane(Word renderer, const float plane[4]) = 0;
    virtual void bindLayout(Word renderer, Word layout) = 0;
    virtual void bindIndices(Word renderer, Word indices, Word base) = 0;
    virtual void applyDraw(Word self, Word packet, Word arg, Word indexed,
                           Word indices, Word count, Word base) = 0;
};
void bindGeometryAndDraw(Host& host, Word self, Word packet, Word arg);
void applyClip(Host& host, Word self, Word packet);
Word bindMesh(Host& host, Word packet);
}

