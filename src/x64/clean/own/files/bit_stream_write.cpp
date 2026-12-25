// bit_stream_write.cpp - puts the values of a network message into the writer of a connection. bit_stream.h says how they lie.
// No function here asks for the end of the writer: a message may run over it, 783C80 sees that afterwards, takes the message back (rewind), sends what was before it and
// starts the next packet with the message. Bits that were dropped at the end would be missing in that packet.
#include "own/files/bit_stream.h"
#include "own/shared/working_precision.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
void writeBits(BitStream* s, const u8* from, u32 bits) {
    for (u32 whole = bits / kBitsOfByte; whole != 0; --whole, ++from) {
        *s->place.get() |= static_cast<u8>(*from << s->bit);
        ++s->place.address;
        *s->place.get() = static_cast<u8>(*from >> (kBitsOfByte - s->bit));                          // clears the bits that come next, too
    }
    const s32 rest = bits % kBitsOfByte;
    if (rest == 0) return;
    const u32 value = *from & ((1u << rest) - 1), shifted = value << s->bit;                         // may reach into the next byte
    *s->place.get() |= static_cast<u8>(shifted);
    s->bit += rest;
    if (s->bit >= kBitsOfByte) {
        ++s->place.address;
        s->bit -= kBitsOfByte;
        *s->place.get() = static_cast<u8>(shifted >> kBitsOfByte);
    }
}

namespace {
constexpr char kModule[] = "files_bit_stream_write";
constexpr s32 kHighestBit = kBitsOfByte - 1;

// ---- whole numbers
void writeNumber(BitStream* s, u32 value, u32 bits) { writeBits(s, reinterpret_cast<const u8*>(&value), bits); }                       // signed or not: the low bits are the same
void writeFlag(BitStream* s, bool on) { writeNumber(s, on, 1); }
void writeWords(BitStream* s, const u16* from, u32 count, u32 bits) { for (u32 i = 0; i < count; ++i) writeNumber(s, from[i], bits); }
void writeQword(BitStream* s, u32 low, u32 high) {
    writeNumber(s, low, 32);
    writeNumber(s, high, 32);
}

// ---- text: a byte with the length, then the characters. Only the low byte of the length counts: of 260 characters the first 4 are sent, as in the game
void writeCharacters(BitStream* s, const char* text, u32 length) {
    length &= 0xFF;
    writeNumber(s, length, kBitsOfByte);
    writeBits(s, reinterpret_cast<const u8*>(text), length * kBitsOfByte);
}
void writeText(BitStream* s, const char* text) { writeCharacters(s, text, static_cast<u32>(std::strlen(text))); }
void writeString(BitStream* s, const String* text) { writeCharacters(s, text->text(), static_cast<u32>(text->length)); }

// ---- a float: raw, or as a whole number that stands for a share of its range
u32 nearestNumber(double share, s32 steps) {
    constexpr double kLimit = 9223372036854775808.0;                      // of a whole number of 64 bits, whose low 32 are sent
    const WorkingPrecision kept;                                          // without it a share close to the middle between two numbers goes to the wrong one
    const double value = kept(steps * share), whole = kept(value > 0 ? value + 0.5 : value - 0.5);
    return whole > -kLimit && whole < kLimit ? static_cast<u32>(static_cast<int64_t>(whole)) : 0;          // too large or not a number: the processor's answer has 0 in its low bits
}
void writeFloat(BitStream* s, float value, bool hasZeroFlag, bool isSigned, float range, u32 bits) {
    if (hasZeroFlag) {                                                    // a value that is mostly 0 costs one bit then
        writeFlag(s, value == 0);
        if (value == 0) return;
    }
    if (range != kNoRange) {
        value = static_cast<float>(WorkingPrecision()(static_cast<double>(value) / range));
        if (value < -1) value = -1;
        else if (value > 1) value = 1;
    }
    if (bits == kBitsOfRawFloat) writeBits(s, reinterpret_cast<const u8*>(&value), bits);
    else writeNumber(s, nearestNumber(value, static_cast<s32>((1u << (isSigned ? bits - 1 : bits)) - 1)), bits);
}

// ---- a message that did not fit goes into the next packet (783C80)
void rewind(BitStream* s, u32 bits) {                                     // the bits stay where they are, the next message is written over them
    s->place.address -= bits / kBitsOfByte;
    s->bit -= bits % kBitsOfByte;
    if (s->bit < 0) {
        --s->place.address;
        s->bit += kBitsOfByte;
    }
}
// Fault of the game: these two count the bits of a byte from the highest one down, all others from the lowest up. So the message that is moved arrives with the bits of its
// bytes the wrong way round, unless the packet was sent before it. Both programs of a match would have to change together: it stays as it is
void copyBitsOut(const BitStream* s, u8* to, u32 firstBit, u32 count) {
    for (u32 i = 0; i < count; ++i) {
        u8& target = to[i / kBitsOfByte];
        const u32 from = firstBit + i, targetBit = kHighestBit - i % kBitsOfByte;
        if (i % kBitsOfByte == 0) target = 0;
        target |= ((s->bytes.get()[from / kBitsOfByte] >> (kHighestBit - from % kBitsOfByte)) & 1) << targetBit;
    }
}
void appendBits(BitStream* s, const u8* from, u32 count) {
    for (u32 i = 0; i < count; ++i) writeNumber(s, from[i / kBitsOfByte] >> (kHighestBit - i % kBitsOfByte), 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_WriteBits), kModule, "writeBits", GAME_MEMBER(writeBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteByteBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedByteBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedWordBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteWordBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteUnsignedDwordBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteSignedDwordBits), kModule, "writeNumber", GAME_MEMBER(writeNumber)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteBoolean), kModule, "writeFlag", GAME_MEMBER(writeFlag)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteWordArray), kModule, "writeWords", GAME_MEMBER(writeWords)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteQword), kModule, "writeQword", GAME_MEMBER(writeQword)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteByteLengthString), kModule, "writeText", GAME_MEMBER(writeText)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteOwnedString), kModule, "writeString", GAME_MEMBER(writeString)},
    {EXE_ROW(fn::other::BSP_BitCursor_WriteNumericFloat), kModule, "writeFloat", GAME_MEMBER(writeFloat)},
    {EXE_ROW(fn::other::BSP_BitCursor_Rewind), kModule, "rewind", GAME_MEMBER(rewind)},
    {EXE_ROW(fn::other::BSP_BitCursor_CopyAbsoluteMsbSlice), kModule, "copyBitsOut", GAME_MEMBER(copyBitsOut)},
    {EXE_ROW(fn::other::BSP_BitCursor_AppendMsbPackedBits), kModule, "appendBits", GAME_MEMBER(appendBits)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00428F50 = GAME_MEMBER(::files::writeBits); extern "C" void k3_00428F50(x32::Cpu& c) { k3a_00428F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428FF0 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00428FF0(x32::Cpu& c) { k3a_00428FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429010 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00429010(x32::Cpu& c) { k3a_00429010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429030 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00429030(x32::Cpu& c) { k3a_00429030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429120 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00429120(x32::Cpu& c) { k3a_00429120(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429070 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00429070(x32::Cpu& c) { k3a_00429070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429090 = GAME_MEMBER(::files::writeNumber); extern "C" void k3_00429090(x32::Cpu& c) { k3a_00429090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004290B0 = GAME_MEMBER(::files::writeFlag); extern "C" void k3_004290B0(x32::Cpu& c) { k3a_004290B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429140 = GAME_MEMBER(::files::writeWords); extern "C" void k3_00429140(x32::Cpu& c) { k3a_00429140(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429180 = GAME_MEMBER(::files::writeQword); extern "C" void k3_00429180(x32::Cpu& c) { k3a_00429180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004290D0 = GAME_MEMBER(::files::writeText); extern "C" void k3_004290D0(x32::Cpu& c) { k3a_004290D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429AC0 = GAME_MEMBER(::files::writeString); extern "C" void k3_00429AC0(x32::Cpu& c) { k3a_00429AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004295C0 = GAME_MEMBER(::files::writeFloat); extern "C" void k3_004295C0(x32::Cpu& c) { k3a_004295C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428B80 = GAME_MEMBER(::files::rewind); extern "C" void k3_00428B80(x32::Cpu& c) { k3a_00428B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428EC0 = GAME_MEMBER(::files::copyBitsOut); extern "C" void k3_00428EC0(x32::Cpu& c) { k3a_00428EC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429540 = GAME_MEMBER(::files::appendBits); extern "C" void k3_00429540(x32::Cpu& c) { k3a_00429540(c); }   // K3 direct target
