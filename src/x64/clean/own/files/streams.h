// streams.h - a stream of the game: a file on the disk, a block in memory or a part of an archive, all read through the same class table (own/scene/stream_slots.h).
// Streams are counted: who holds one adds 1 to users, the last one to let go deletes it.
#pragma once
#include "files.h"
#include "own/scene/stream_slots.h"

namespace files {
namespace stream = ::game::stream;
enum : s32 { kFromHere = 1 };                                             // the third way of a seek beside stream::kFromStart; all others count from the end

enum Opening : u32 { kForWriting = 0x1, kHowMask = 0xE };                 // the word that goes with a name: 0 = read. The mask picks what happens to a file that is there or is missing

struct Stream { u32 table; s32 users; };
struct StreamRef { Ref<Stream> stream; };                                 // a holder

inline void hold(Stream* s) { call(global<u32>(exe::var::imports::interlockedIncrement), 0, {&s->users}); }
inline void letGo(Stream* s) { if (call(global<u32>(exe::var::imports::interlockedDecrement), 0, {&s->users}) == 0) callVirtual(s, stream::kDelete); }

struct MemoryBlock { Stream counted; Ref<u8> bytes; s32 size; };
struct MemoryStream { Stream counted; Ref<MemoryBlock> block; Ref<u8> end, position; };
static_assert(sizeof(MemoryBlock) == 0x10 && sizeof(MemoryStream) == 0x14);

struct DiskStream {                                                       // a file of the disk
    Stream counted;
    u32 handle;                                                           // of Windows
    u8 gap0C[4];
    int64_t position, size;                                               // in bytes
};
constexpr u32 kNoHandle = 0xFFFFFFFF;                                     // the handle flag of Windows for "not open"
AT_OFFSET(DiskStream, position, 0x10); static_assert(sizeof(DiskStream) == 0x20);

struct DiskStreamPool { u32 table; Array<Ref<DiskStream>> unused; };      // closed streams, kept for the next file: a loading screen opens thousands
static_assert(sizeof(DiskStreamPool) == 0x10);

struct TextFile { u32 table; s32 depth; u32 unknown08; Ref<void> file; };   // an archive that is written as text; file = of the C library, depth = how many tables are open
static_assert(sizeof(TextFile) == 0x10);
}  // namespace files
