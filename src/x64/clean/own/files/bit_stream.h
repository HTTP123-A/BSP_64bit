// bit_stream.h - the packed bits of a network message. A value takes just the bits it needs: a flag 1, a
// player 3, a height 16. The first value lies in the lowest bits of the first byte. Reader and writer must name the same number of bits, the stream itself holds no types.
//   The receiving side has a reader over a packet as it came (785xxx), each connection three writers of 1124 bytes: reliable, ordered and at once (783080).
#pragma once
#include "files.h"

namespace files {
constexpr s32 kBitsOfByte = 8;
constexpr u32 kBitsOfRawFloat = 32;                                       // with so many bits a float is copied as it is
constexpr float kNoRange = 3.4028235e38f;                                 // range of a float that is not scaled (the largest float)

struct BitStream {
    Ref<u8> bytes;
    u32 size;                                                             // in bytes: of the packet (reader) or of the block (writer)
    Ref<u8> place;                                                        // the byte the next bit belongs to
    s32 bit;                                                              // 0 lowest .. 7: how many bits of this byte are used already

    u8 at(u32 address) const { return address < bytes.address + size ? Ref<u8>{address}.get()[0] : 0; }                             // behind the end of the packet there are only zeros
};
AT_OFFSET(BitStream, place, 0x8); static_assert(sizeof(BitStream) == 0x10);

void readBits(BitStream* s, u8* to, u32 bits);                            // fills bits / 8 bytes and the low bits of one more
void writeBits(BitStream* s, const u8* from, u32 bits);
}  // namespace files
