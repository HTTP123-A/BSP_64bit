// streams.h - what vertices are made of, and the buffers of the graphics card that hold them.
#pragma once
#include "card.h"

namespace game::render {
struct Part {
    s32 offset = -1, type = 17, method = 0, meaning = 14, which = -1;     // as they are before something is known
};
static_assert(sizeof(Part) == 0x14);
constexpr int kMeanings = 15;
struct Declaration : CountedObject { u32 size; Array<Part> parts, byMeaning[kMeanings]; u32 stride; };
AT(Declaration, byMeaning, 0x18); AT(Declaration, stride, 0xCC);
struct LayoutStream { Counted<Declaration> declaration; u32 repeats, unknown8; };
struct Layout : CountedObject { LayoutStream streams[4]; s32 count; u32 stride; Ref<void> made; };
AT(Layout, count, 0x38);

// ---- a buffer on the card, shared by the streams in it
struct Buffer : CountedObject { Array<Ref<void>> streams; u32 usage, size, used, locks, isFull; Ref<void> made; };
AT(Buffer, usage, 0x14); AT(Buffer, made, 0x28);
constexpr u32 kForOneFrame = 0x1000;
namespace buffer { constexpr int kLock = 2, kUnlock = 3, kTake = 5, kSizeOf = 6, kMadeOf = 7; }
inline void* lockWhole(Buffer* self) {
    u32 place = 0;
    return callVirtual<void*>(self, buffer::kLock, {callVirtual(self, buffer::kSizeOf), 0, 1, &place, 1});
}

// ---- streams: a part of a buffer, and where each value is in a vertex
struct PartPlace { s32 offset, type, part; };
struct VertexData : CountedObject {                                       // the base of every stream of vertices
    Ref<void> bytes; u32 stride; PartPlace place, normal, picture; s32 colour, unknown38[4]; u32 number; Counted<CountedObject> unknown4C; Ref<void> ranges; float unknown54;
};
struct CardVertices : VertexData { Counted<Buffer> buffer; s32 start; u32 usage, count; Counted<Declaration> declaration; Ref<u8> kept; u32 room; };
struct CardIndexes : CountedObject { Counted<Buffer> buffer; u32 unknownC, usage, count, format; Ref<u8> kept; u32 unknown20; };
AT(VertexData, number, 0x48); AT(CardVertices, buffer, 0x58); AT(CardVertices, kept, 0x6C); AT(CardIndexes, kept, 0x1C);

}  // namespace game::render
