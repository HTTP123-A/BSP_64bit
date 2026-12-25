// text_blocks.cpp - plain texts in the pool of small blocks, and a long text that is written piece by piece into chunks (the writer of scene files).
#include "own/text/string_lists.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
struct PooledText { Ref<char> characters; };                              // no length: it is counted
struct Chunk {
    u32 table;
    char text[0x800];
    u32 used;
    Ref<Chunk> next;
};
struct ChunkList { u8 unknown00[0x14]; Ref<Chunk> first, last; u32 length; };                                            // length: of all chunks together
static_assert(sizeof(Chunk) == 0x80C && sizeof(ChunkList) == 0x20);

namespace {
constexpr char kModule[] = "text_text_blocks";

u32 bytesOf(const char* text) { return static_cast<u32>(std::strlen(text)) + 1; }
void releaseText(void*, char* text) { poolRelease(text, bytesOf(text)); }
PooledText* construct(PooledText* t, const char* from) {
    t->characters.address = 0;
    if (from) setRef(t->characters, static_cast<char*>(std::memcpy(poolAllocate(bytesOf(from)), from, bytesOf(from))));
    return t;
}
PooledText* assign(PooledText* t, const PooledText* from) {               // from nothing: the text is given back, but its address stays (a fault of the game)
    if (char* before = t->characters.get()) poolRelease(before, bytesOf(before));
    if (from->characters) construct(t, from->characters.get());
    return t;
}

void beginChunks(ChunkList* l) {
    auto* chunk = static_cast<Chunk*>(allocate(sizeof(Chunk)));
    chunk->table = exe::var::text::textChunkTable;
    chunk->used = 0;
    chunk->next.address = 0;
    setRef(l->first, chunk);
    setRef(l->last, chunk);
    l->length = 0;
}
void clearChunks(ChunkList* l) {                                          // a chunk deletes the ones behind it
    if (l->first) callVirtual(l->first.get(), 0, {1});
    l->first.address = l->last.address = 0;
    l->length = 0;
}
char* joinChunks(const ChunkList* l) {                                    // to one text on the heap
    char* const whole = static_cast<char*>(allocate(l->length + 1));
    char* to = whole;
    for (const Chunk* chunk = l->first.get(); chunk; chunk = chunk->next.get()) {
        std::memcpy(to, chunk->text, chunk->used);
        to += chunk->used;
    }
    *to = 0;
    return whole;
}

x32::Rep rows[] = {
    MENU_ROW(exe::fn::text::releasePooledText, releaseText),
    MENU_ROW(exe::fn::text::constructPooledText, construct),
    MENU_ROW(exe::fn::text::assignPooledText, assign),
    MENU_ROW(exe::fn::text::beginChunks, beginChunks),
    MENU_ROW(exe::fn::text::clearChunks, clearChunks),
    MENU_ROW(exe::fn::text::joinChunks, joinChunks),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00AF5660 = game::entryOf<x32::CC_THISCALL, &::text::construct>(); extern "C" void k3_00AF5660(x32::Cpu& c) { k3a_00AF5660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF56C0 = game::entryOf<x32::CC_THISCALL, &::text::assign>(); extern "C" void k3_00AF56C0(x32::Cpu& c) { k3a_00AF56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00950320 = game::entryOf<x32::CC_THISCALL, &::text::clearChunks>(); extern "C" void k3_00950320(x32::Cpu& c) { k3a_00950320(c); }   // K3 direct target
