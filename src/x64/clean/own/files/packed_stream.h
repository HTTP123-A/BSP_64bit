// packed_stream.h - a file inside a zip-like archive of the game (.mpak, .mpkg), unpacked while it is read. Moving back further than what is still in memory unpacks it from its start again.
#pragma once
#include "own/files/streams.h"

namespace files {
struct Window { Ref<u8> bytes; u32 filledTo, end, place; };               // a block of memory: filled up to an address, used up to place
struct PackedPlace { u32 start, packedSize, size; };                      // of the file in the archive, in bytes

struct PackedStream {
    Stream counted;
    u8 unknown08, isOpen, unknown0A[2];
    Ref<Stream> archive;
    PackedPlace file;
    Ref<Window> packed, unpacked;
    u32 position;                                                         // in the unpacked file
    Ref<u8> unpacker;                                                     // the state of zlib: z_stream of its version 1.2.1
    u32 packedLeft, left;                                                 // bytes that are not read / not unpacked yet
};
AT_OFFSET(PackedStream, archive, 0xC); AT_OFFSET(PackedStream, packed, 0x1C); AT_OFFSET(PackedStream, unpacker, 0x28); static_assert(sizeof(PackedStream) == 0x34 && sizeof(Window) == 0x10);
}  // namespace files
