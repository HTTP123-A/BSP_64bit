// frame_box.h - the frame box: a widget drawn as a frame of rectangles, and its memory pools
#pragma once
#include "../gui_common.h"

namespace gui::frame_font_scanner {

// ---- library of the game
inline void* allocate(uint32_t bytes) { return game::allocateArray<void*>(bytes); }                      // operator new (arrays here)
inline void* allocateObject(uint32_t bytes) { return game::allocate<void*>(bytes); }                // operator new (single objects here)
inline void releaseObject(void* memory) { game::freeObject(memory); }                           // operator delete
inline void releaseArray(void* memory) { game::freeArray(memory); }                            // operator delete[]
inline void initializeSection(void* section) { callImport<void>(game::kInitializeSection, section); }
inline void leaveSection(void* section) { callImport<void>(game::kImportLeaveCriticalSection, section); }
inline void deleteSection(void* section) { callImport<void>(game::kImportDeleteCriticalSection, section); }
inline void enterSection(void* section) { callImport<void>(game::kImportEnterCriticalSection, section); }

// copies a text with its closing 0, byte by byte as the game does
inline void copyText(char* to, const char* from) {
    char c;
    do { c = *from++; *to++ = c; } while (c != 0);
}

// ---- frame box: a widget drawn as a frame of rectangles, with several looks ("states")
struct FrameBoxState {
    uint8_t unknown00[0x14];
    Vec2 size;                       // +14
    uint8_t unknown1C[0x10];
};
static_assert(offsetof(FrameBoxState, size) == 0x14 && sizeof(FrameBoxState) == 0x2C);

struct FrameBox : GuiWidget {
    uint8_t unknownE4[8];
    int16_t stateIndex;              // +EC: the look shown now, -1 = none
    uint8_t unknownEE[2];
    Vector<FrameBoxState> states;    // +F0
    uint8_t flag100;
    uint8_t unknown101[3];
    uint32_t value104, value108;     // not copied with the box, start at 0
    float values10C[4];
    uint32_t blockIndex;             // +11C: block of the pool this box lies in
};
static_assert(offsetof(FrameBox, stateIndex) == 0xEC && offsetof(FrameBox, states) == 0xF0 && offsetof(FrameBox, flag100) == 0x100 && offsetof(FrameBox, value104) == 0x104);
static_assert(offsetof(FrameBox, values10C) == 0x10C && offsetof(FrameBox, blockIndex) == 0x11C && sizeof(FrameBox) == 0x120);

// shows a state: virtual function at 80h; the index travels as an unsigned word
inline void showState(FrameBox* box, int16_t state) { vcall<void, 0x80>(box, static_cast<uint32_t>(static_cast<uint16_t>(state))); }

// shows the present state anew
inline void __fastcall rebuildCurrentState(FrameBox* self) { showState(self, self->stateIndex); }

inline FrameBoxState* __fastcall stateAt(FrameBox* self, int /*edx*/, int16_t index) {
    return ptr<FrameBoxState>(addressOf(self->states.first) + static_cast<uint32_t>(index) * static_cast<uint32_t>(sizeof(FrameBoxState)));
}

// the widget and all its states get the size, then the mesh is updated (virtual 88h)
inline void __fastcall setSize(FrameBox* self, int /*edx*/, const Vec2* size) {
    game::guiWidgetSetSize(self, size);
    if (self->stateIndex == -1) return;
    for (uint32_t i = 0; i < self->states.size(); ++i) {
        Vec2& stateSize = (static_cast<FrameBoxState*>(self->states.first) + i)->size;
        stateSize.x = size->x;
        stateSize.y = size->y;
    }
    vcall<void, 0x88>(self);
}

inline FrameBox* __fastcall copyConstruct(FrameBox* self, int /*edx*/, const FrameBox* other) {
    game::guiWidgetCopyConstruct(self, other);
    self->vtable = game::kGuiFrameBoxCopyVtable;
    self->stateIndex = other->stateIndex;
    game::vectorCopyConstruct(&self->states, &other->states);                         // copy constructor of the vector
    self->flag100 = other->flag100;
    self->value104 = 0;
    self->value108 = 0;
    for (int i = 0; i < 4; ++i) self->values10C[i] = other->values10C[i];
    showState(self, self->stateIndex);
    self->flag74 = 0;
    game::guiFrameBoxConstructedHook(self);
    return self;
}

// the vertices a frame box writes: where the buffer is and where position and texture coordinate lie in a vertex
struct VertexWriter {
    uint8_t unknown00[8];
    uint32_t vertices;               // +08: address of the buffer
    int32_t stride;                  // +0C
    uint32_t positionOffset;         // +10
    uint8_t unknown14[0x14];
    uint32_t texcoordOffset;         // +28
};
static_assert(offsetof(VertexWriter, vertices) == 8 && offsetof(VertexWriter, positionOffset) == 0x10 && offsetof(VertexWriter, texcoordOffset) == 0x28);
struct Rectangle { float x, y, width, height; };

// one corner of a rectangle, then the next vertex
inline void writeCorner(const VertexWriter* out, int32_t* nextVertex, const Rectangle* box, const Rectangle* texture, bool right, bool bottom) {
    const float x = right ? box->width + box->x : box->x;
    const float y = bottom ? box->y + box->height : box->y;
    Vec3* const position = ptr<Vec3>(static_cast<uint32_t>(*nextVertex * out->stride) + out->positionOffset + out->vertices);
    position->x = x;
    position->y = y;
    position->z = 0.0f;
    const int32_t vertex = *nextVertex;
    *nextVertex = vertex + 1;
    const float u = right ? texture->width + texture->x : texture->x;
    const float v = bottom ? texture->y + texture->height : texture->y;
    Vec2* const texcoord = ptr<Vec2>(static_cast<uint32_t>(out->stride * vertex) + out->texcoordOffset + out->vertices);
    texcoord->x = u;
    texcoord->y = v;
}

// a rectangle as two triangles, six vertices
inline void __stdcall writeRectangleTriangles(const VertexWriter* out, int32_t* nextVertex, const Rectangle* box, const Rectangle* texture) {
    writeCorner(out, nextVertex, box, texture, false, false);
    writeCorner(out, nextVertex, box, texture, true, false);
    writeCorner(out, nextVertex, box, texture, true, true);
    writeCorner(out, nextVertex, box, texture, false, false);
    writeCorner(out, nextVertex, box, texture, true, true);
    writeCorner(out, nextVertex, box, texture, false, true);
}

// ---- pools: boxes are made in blocks of 16; all pools hang in one list of the game (so that their empty blocks can be given back)
inline constexpr uint16_t BOXES_PER_BLOCK = 16;
struct FrameBoxBlock {
    FrameBox boxes[BOXES_PER_BLOCK];
    uint16_t freeSlots[BOXES_PER_BLOCK];   // +1200: stack of the free places
    uint16_t freeCount;                    // +1220
    uint16_t unknown1222;
};
static_assert(offsetof(FrameBoxBlock, freeSlots) == 0x1200 && offsetof(FrameBoxBlock, freeCount) == 0x1220 && sizeof(FrameBoxBlock) == 0x1224);

inline constexpr uint32_t NO_BLOCK = 0xFFFFFFFF;
template <class Block> struct BoxPool {
    uint32_t vtable;
    Ptr32<BoxPool> previous, next;         // +04, +08: list of all pools
    uint8_t section[0x18];                 // +0C: CRITICAL_SECTION
    int32_t lockDepth;                     // +24
    Ptr32<Ptr32<Block>> blocks;            // +28
    uint32_t blockCount, blockCapacity;    // +2C, +30
    uint32_t firstFreeBlock;               // +34: lowest block with a free place, NO_BLOCK = none
};
struct ClipBoxBlock;                       // not needed here
using FrameBoxPool = BoxPool<FrameBoxBlock>;
using ClipBoxPool = BoxPool<ClipBoxBlock>;
static_assert(offsetof(FrameBoxPool, section) == 0xC && offsetof(FrameBoxPool, lockDepth) == 0x24 && offsetof(FrameBoxPool, blocks) == 0x28);
static_assert(offsetof(FrameBoxPool, blockCount) == 0x2C && offsetof(FrameBoxPool, firstFreeBlock) == 0x34 && sizeof(FrameBoxPool) == 0x38);

// place i of the table of blocks
template <class Block> inline Ptr32<Block>& blockAt(BoxPool<Block>* pool, uint32_t i) {
    return static_cast<Ptr32<Block>*>(pool->blocks)[static_cast<int32_t>(i)];        // signed: the same 32-bit address arithmetic in x64
}

template <class Block> inline void lockPool(BoxPool<Block>* pool) { enterSection(pool->section); ++pool->lockDepth; }
template <class Block> inline void unlockPool(BoxPool<Block>* pool) { --pool->lockDepth; leaveSection(pool->section); }

// moves the table of blocks into new memory
template <class Block> inline void growBlockTable(BoxPool<Block>* pool, uint32_t capacity) {
    pool->blockCapacity = capacity;
    auto* const table = static_cast<Ptr32<Block>*>(allocate(capacity * 4));
    for (uint32_t i = 0; i < pool->blockCount; ++i) table[i] = blockAt(pool, i);
    if (pool->blocks != nullptr) releaseArray(pool->blocks);
    pool->blocks = table;
}

template <class Block> inline BoxPool<Block>* constructPool(BoxPool<Block>* pool, uint32_t vtable) {
    auto& firstPool = global<Ptr32<BoxPool<Block>>>(game::kLastPool);
    pool->vtable = game::kPoolBaseVtable;
    pool->previous = nullptr;
    pool->next = firstPool;
    if (firstPool != nullptr) firstPool->previous = pool;
    firstPool = pool;
    pool->vtable = vtable;
    initializeSection(pool->section);
    pool->lockDepth = 0;
    pool->blocks = nullptr;
    pool->blockCount = 0;
    pool->blockCapacity = 0;
    pool->firstFreeBlock = NO_BLOCK;
    growBlockTable(pool, 32);
    return pool;
}

inline ClipBoxPool* __fastcall constructClipBoxPool(ClipBoxPool* self) { return constructPool(self, game::kConstructClipBoxPool); }

inline FrameBoxPool* __fastcall constructFrameBoxPool(FrameBoxPool* self) { return constructPool(self, game::kConstructFrameBoxPool); }

// sets firstFreeBlock to the first block from 'index' on that has a free place; leaves it alone when there is none
inline void findFreeBlock(FrameBoxPool* pool, uint32_t index) {
    for (; index < pool->blockCount; ++index) {
        if (blockAt(pool, index)->freeCount != 0) { pool->firstFreeBlock = index; return; }
    }
}

// gives the memory back, leaves the lock if it is held and takes the pool out of the list
inline void __fastcall destroyPool(FrameBoxPool* self) {
    self->vtable = game::kConstructFrameBoxPool;
    for (uint32_t i = 0; i < self->blockCount; ++i) releaseObject(blockAt(self, i));
    if (self->blocks != nullptr) releaseArray(self->blocks);
    while (self->lockDepth > 0) unlockPool(self);
    deleteSection(self->section);
    self->vtable = game::kPoolBaseVtable;
    if (self->previous != nullptr) self->previous->next = self->next;
    else global<Ptr32<FrameBoxPool>>(game::kLastPool) = self->next;
    if (self->next != nullptr) self->next->previous = self->previous;
}

// gives back the blocks without a used box; the last block takes the place of a removed one
inline void __fastcall trimPool(FrameBoxPool* self) {
    uint32_t i = 0;
    while (i < self->blockCount) {
        FrameBoxBlock* const block = blockAt(self, i);
        if (block->freeCount != BOXES_PER_BLOCK) { ++i; continue; }
        releaseObject(block);
        blockAt(self, i) = blockAt(self, self->blockCount - 1);
        --self->blockCount;
        if (i < self->blockCount) {
            for (FrameBox& box : blockAt(self, i)->boxes) box.blockIndex = i;
        }
    }
    self->firstFreeBlock = NO_BLOCK;
    findFreeBlock(self, 0);
}

// the place of a box is free again
inline void __fastcall freeBox(FrameBoxPool* self, int /*edx*/, FrameBox* box) {
    lockPool(self);
    const uint32_t blockIndex = box->blockIndex;
    FrameBoxBlock* const block = blockAt(self, blockIndex);
    const int32_t distance = static_cast<int32_t>(addressOf(box) - addressOf(block));
    block->freeSlots[block->freeCount] = static_cast<uint16_t>(distance / static_cast<int32_t>(sizeof(FrameBox)));
    ++block->freeCount;
    if (blockIndex < self->firstFreeBlock) self->firstFreeBlock = blockIndex;
    unlockPool(self);
}

// memory for a box (not constructed), from a new block when all places are used
inline FrameBox* __fastcall allocateBox(FrameBoxPool* self) {
    lockPool(self);
    if (self->firstFreeBlock == NO_BLOCK) {
        self->firstFreeBlock = self->blockCount;
        void* block = allocateObject(sizeof(FrameBoxBlock));
        if (block != nullptr) block = game::guiFrameBoxPoolInitBlock(block, self->firstFreeBlock);
        if (self->blockCount == self->blockCapacity) growBlockTable(self, self->blockCapacity * 2 + 2);
        blockAt(self, self->blockCount) = static_cast<FrameBoxBlock*>(block);
        ++self->blockCount;
    }
    FrameBoxBlock* const block = blockAt(self, self->firstFreeBlock);
    --block->freeCount;
    const uint32_t slot = block->freeSlots[block->freeCount];
    if (block->freeCount == 0) {
        const uint32_t nextBlock = self->firstFreeBlock + 1;
        self->firstFreeBlock = NO_BLOCK;
        findFreeBlock(self, nextBlock);
    }
    unlockPool(self);
    return ptr<FrameBox>(addressOf(block) + slot * static_cast<uint32_t>(sizeof(FrameBox)));   // &block->boxes[slot]
}

}  // namespace gui::frame_font_scanner
