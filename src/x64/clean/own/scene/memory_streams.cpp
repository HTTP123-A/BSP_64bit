// memory_streams.cpp - a file that lies in memory as a whole, read like any other stream.
//   MemoryBlock holds the bytes; any number of MemoryStreams may read the same block, each from its own position. The last one to go deletes the block.
#include "own/guest_field.h"
#include "own/shared/memory.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "stream_slots.h"

namespace scene_memory_streams {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct MemoryBlock {
    u32 table;
    s32 users;
    Ref<u8> bytes;
    s32 size;
};
static_assert(sizeof(MemoryBlock) == 0x10);
struct MemoryStream {
    u32 table;                                                            // rdata_D642C0
    s32 users;
    Ref<MemoryBlock> block;
    Ref<u8> end, position;
};
static_assert(sizeof(MemoryStream) == 0x14);

u32 usersOf(MemoryBlock* block) { return hot::guestField(addressOf(block), offsetof(MemoryBlock, users)); }
void hold(MemoryBlock* block) { call(global<u32>(exe::var::imports::interlockedIncrement), 0, {usersOf(block)}); }
void letGo(MemoryBlock* block) {
    if (call(global<u32>(exe::var::imports::interlockedDecrement), 0, {usersOf(block)}) == 0) callVirtual(block, stream::kDelete);
}
// The game's operator new throws when there is no memory: it never answers null.
MemoryBlock* newBlock(s32 size) {
    return callVia<MemoryBlock*>(k3_008D43C0, exe::fn::other::BSP_MemoryBacking_Construct, allocate(sizeof(MemoryBlock)), {size});
}

// ---- functions of the class table
// Reads what is left when more is wanted. Millions of calls in a battle, most of them for one word: the short copies stay without a call.
u32* read(MemoryStream* stream, void* to, u32 wanted, u32* bytesRead) {
    const u8* const from = stream->position.get();
    const u32 bytesLeft = stream->end.address - stream->position.address;
    const u32 bytes = wanted < bytesLeft ? wanted : bytesLeft;
    if (bytes == 4) std::memcpy(to, from, 4);
    else if (bytes == 2) std::memcpy(to, from, 2);
    else std::memcpy(to, from, bytes);
    stream->position.address += bytes;
    if (bytesRead) *bytesRead = bytes;
    return bytesRead;
}
int64_t sizeOf(const MemoryStream* stream) { return static_cast<s32>(stream->end.address - stream->block->bytes.address); }

void destroy(MemoryStream* stream) {
    if (stream->block) {
        letGo(stream->block.get());
        stream->block.address = 0;
    }
    stream->table = exe::vtable::CountedObject;
    callVia(k3_00BD30F0, exe::fn::counted::end, stream);
}

// ---- making one
u8* content(const MemoryStream* stream) { return stream->block->bytes.get(); }

MemoryStream* openBlock(MemoryBlock* block) {
    auto* const stream = static_cast<MemoryStream*>(allocate(sizeof(MemoryStream)));
    stream->table = exe::var::rdata::rdata_D642C0;
    stream->users = 1;
    setRef(stream->block, block);
    hold(block);
    stream->position = block->bytes;
    stream->end.address = block->bytes.address + block->size;
    return stream;
}
MemoryStream* openNewBlock(MemoryBlock* block) {                          // the stream is its only user
    MemoryStream* const stream = openBlock(block);
    letGo(block);
    return stream;
}
MemoryStream* readIntoMemory(void* source, s32 bytes) {                   // from where the source stands
    MemoryBlock* const block = newBlock(bytes);
    callVirtual(source, stream::kRead, {block->bytes, bytes, 0});
    return openNewBlock(block);
}

// the whole of any stream; one that lies in memory shares its block
MemoryStream* toMemory(MemoryStream* source) {
    if (!source) return nullptr;
    if (callVirtual<bool>(source, stream::kIsOfType, {global<u32>(exe::var::data::data_109DBA0)})) return openBlock(source->block.get());
    callVirtual(source, stream::kSeek, {0, 0, stream::kFromStart});
    return readIntoMemory(source, callVirtual<s32>(source, stream::kSize));
}
MemoryStream* rangeToMemory(void* source, u32 offsetLow, u32 offsetHigh, s32 bytes, u32 /*bytesHigh*/) {
    callVirtual(source, stream::kSeek, {offsetLow, offsetHigh, stream::kFromStart});
    return readIntoMemory(source, bytes);
}
MemoryStream* copyToStream(const void* from, s32 bytes, u32 /*bytesHigh*/) {
    if (!from) return nullptr;
    MemoryBlock* const block = newBlock(bytes);
    std::memcpy(block->bytes.get(), from, static_cast<u32>(bytes));
    return openNewBlock(block);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MemoryStream_Read), "scene_memory_streams", "read", GAME_MEMBER(read)},
    {EXE_ROW(fn::scene::MemoryStream_GetSize), "scene_memory_streams", "sizeOf", GAME_MEMBER(sizeOf)},
    {EXE_ROW(fn::scene::MemoryStream_Destroy), "scene_memory_streams", "destroy", GAME_MEMBER(destroy)},
    {EXE_ROW(fn::scene::content), "scene_memory_streams", "content", GAME_MEMBER(content)},
    {EXE_ROW(fn::files::BSP_MemoryStream_CreateFromBacking), "scene_memory_streams", "openBlock", GAME_MEMBER(openBlock)},
    {EXE_ROW(fn::scene::toMemory), "scene_memory_streams", "toMemory", GAME_MEMBER(toMemory)},
    {EXE_ROW(fn::files::BSP_Stream_CopyRangeToMemory), "scene_memory_streams", "rangeToMemory", GAME_MEMBER(rangeToMemory)},
    {EXE_ROW(fn::scene::MemoryStream_CreateFromCopy), "scene_memory_streams", "copyToStream", GAME_MEMBER(copyToStream)},
};
extern "C" const x32::Fn k3a_00BEF610 = GAME_MEMBER(content); extern "C" void k3_00BEF610(x32::Cpu& c) { k3a_00BEF610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF6D0 = GAME_MEMBER(openBlock); extern "C" void k3_00BEF6D0(x32::Cpu& c) { k3a_00BEF6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF750 = GAME_MEMBER(toMemory); extern "C" void k3_00BEF750(x32::Cpu& c) { k3a_00BEF750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF840 = GAME_MEMBER(rangeToMemory); extern "C" void k3_00BEF840(x32::Cpu& c) { k3a_00BEF840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace scene_memory_streams
