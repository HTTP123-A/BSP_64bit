// bit_stream_read.cpp - takes the values out of a network message. Each function names how many bits the value has; bit_stream.h says how they lie.
#include "own/files/bit_stream.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
void readBits(BitStream* s, u8* to, u32 bits) {
    for (u32 whole = bits / kBitsOfByte; whole != 0; --whole, ++to) {
        *to = static_cast<u8>(s->at(s->place.address) >> s->bit);
        ++s->place.address;
        if (s->bit > 0) *to |= static_cast<u8>(s->at(s->place.address) << (kBitsOfByte - s->bit));
    }
    const s32 rest = bits % kBitsOfByte;
    if (rest == 0) return;
    const u32 both = s->at(s->place.address) | s->at(s->place.address + 1) << kBitsOfByte;                                         // the rest may reach into the next byte
    *to = static_cast<u8>((both >> s->bit) & ((1u << rest) - 1));
    s->bit += rest;
    if (s->bit >= kBitsOfByte) {
        ++s->place.address;
        s->bit -= kBitsOfByte;
    }
}

namespace {
constexpr char kModule[] = "files_bit_stream_read";
constexpr u32 kMostText = 255;                                            // the length of a text is one byte

// ---- whole numbers
template <class T> T readNumber(BitStream* s, u32 bits) {
    T value = 0;
    readBits(s, reinterpret_cast<u8*>(&value), bits);
    return value;
}
template <class T> void readUnsigned(BitStream* s, T* to, u32 bits) {
    *to = 0;                                                              // the bits above those of the message
    readBits(s, reinterpret_cast<u8*>(to), bits);
}
template <class T> void readSigned(BitStream* s, T* to, s32 bits) {
    readUnsigned(s, to, bits);
    const T sign = static_cast<T>(~0u << ((bits - 1) & 31));              // the highest bit of the value and all above it; none is above a value that fills its type
    if (*to & sign) *to |= sign;
}
void readByte(BitStream* s, u8* to, u32 bits) { readUnsigned(s, to, bits); }
void readSignedByte(BitStream* s, u8* to, s32 bits) { readSigned(s, to, bits); }
void readWord(BitStream* s, u16* to, u32 bits) { readUnsigned(s, to, bits); }
void readDword(BitStream* s, u32* to, u32 bits) { readUnsigned(s, to, bits); }
void readSignedDword(BitStream* s, u32* to, s32 bits) { readSigned(s, to, bits); }
void readFlag(BitStream* s, u8* to) { *to = readNumber<u8>(s, 1); }
void readWords(BitStream* s, u16* to, u32 count, u32 bits) { for (u32 i = 0; i < count; ++i) readWord(s, &to[i], bits); }
u64* readQword(BitStream* s, u64* to) {                                   // to = where the caller wants its result: the game gives it back
    *to = readNumber<u64>(s, 64);
    return to;
}

// ---- text: a byte with the length, then the characters
void readTextInto(BitStream* s, u8* to) {                                 // to must have room for 256 characters: the length comes from the other side
    const u32 length = readNumber<u8>(s, kBitsOfByte);
    readBits(s, to, length * kBitsOfByte);
    to[length] = 0;
}
void readNewText(BitStream* s, Ref<u8>* to) {                             // in a block of its own, the caller gives it back
    const u32 length = readNumber<u8>(s, kBitsOfByte);
    setRef(*to, static_cast<u8*>(allocate(length + 1)));
    readBits(s, to->get(), length * kBitsOfByte);
    to->get()[length] = 0;
}
void readString(BitStream* s, String* to) {
    u8 text[kMostText + 1];
    readTextInto(s, text);
    to->assign(std::string_view(reinterpret_cast<const char*>(text)));    // ends at the first 0, whatever length was sent
}

// ---- a float: raw, or as a whole number that stands for a share of its range
double shareOf(BitStream* s, bool isSigned, u32 bits) {
    if (!isSigned) return static_cast<double>(readNumber<u32>(s, bits)) / static_cast<double>((1u << bits) - 1);                    // 0 .. 1
    u32 value;
    readSignedDword(s, &value, static_cast<s32>(bits));
    return static_cast<double>(static_cast<s32>(value)) / static_cast<double>(static_cast<s32>((1u << (bits - 1)) - 1));             // -1 .. 1
}
void readFloat(BitStream* s, float* to, bool hasZeroFlag, bool isSigned, float range, u32 bits) {
    if (hasZeroFlag && readNumber<u8>(s, 1) == 1) {                       // a value that is mostly 0 costs one bit then
        *to = 0;
        return;
    }
    if (bits == kBitsOfRawFloat) readBits(s, reinterpret_cast<u8*>(to), bits);
    else *to = static_cast<float>(shareOf(s, isSigned, bits));
    if (range != kNoRange) *to *= range;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BitCursor_ReadBits), kModule, "readBits", GAME_MEMBER(readBits)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadUnsignedByte), kModule, "readByte", GAME_MEMBER(readByte)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadSignedByte), kModule, "readSignedByte", GAME_MEMBER(readSignedByte)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadUnsignedWord), kModule, "readWord", GAME_MEMBER(readWord)},
    {EXE_ROW(fn::reader::bits), kModule, "readWord", GAME_MEMBER(readWord)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadUnsignedDword), kModule, "readDword", GAME_MEMBER(readDword)},
    {EXE_ROW(fn::reader::word), kModule, "readSignedDword", GAME_MEMBER(readSignedDword)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadBoolean), kModule, "readFlag", GAME_MEMBER(readFlag)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadWordArray), kModule, "readWords", GAME_MEMBER(readWords)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadQword), kModule, "readQword", GAME_MEMBER(readQword)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadByteLengthString), kModule, "readTextInto", GAME_MEMBER(readTextInto)},
    {EXE_ROW(fn::other::BSP_BitCursor_AllocateByteLengthString), kModule, "readNewText", GAME_MEMBER(readNewText)},
    {EXE_ROW(fn::other::BSP_BitCursor_ReadOwnedString), kModule, "readString", GAME_MEMBER(readString)},
    {EXE_ROW(fn::reader::float32), kModule, "readFloat", GAME_MEMBER(readFloat)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00428BB0 = GAME_MEMBER(::files::readBits); extern "C" void k3_00428BB0(x32::Cpu& c) { k3a_00428BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428C70 = GAME_MEMBER(::files::readByte); extern "C" void k3_00428C70(x32::Cpu& c) { k3a_00428C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428C80 = GAME_MEMBER(::files::readSignedByte); extern "C" void k3_00428C80(x32::Cpu& c) { k3a_00428C80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428CB0 = GAME_MEMBER(::files::readWord); extern "C" void k3_00428CB0(x32::Cpu& c) { k3a_00428CB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428E30 = GAME_MEMBER(::files::readWord); extern "C" void k3_00428E30(x32::Cpu& c) { k3a_00428E30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428D10 = GAME_MEMBER(::files::readDword); extern "C" void k3_00428D10(x32::Cpu& c) { k3a_00428D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428D30 = GAME_MEMBER(::files::readSignedDword); extern "C" void k3_00428D30(x32::Cpu& c) { k3a_00428D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428D70 = GAME_MEMBER(::files::readFlag); extern "C" void k3_00428D70(x32::Cpu& c) { k3a_00428D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428E50 = GAME_MEMBER(::files::readWords); extern "C" void k3_00428E50(x32::Cpu& c) { k3a_00428E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428E90 = GAME_MEMBER(::files::readQword); extern "C" void k3_00428E90(x32::Cpu& c) { k3a_00428E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428DF0 = GAME_MEMBER(::files::readTextInto); extern "C" void k3_00428DF0(x32::Cpu& c) { k3a_00428DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00428DA0 = GAME_MEMBER(::files::readNewText); extern "C" void k3_00428DA0(x32::Cpu& c) { k3a_00428DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00429F20 = GAME_MEMBER(::files::readString); extern "C" void k3_00429F20(x32::Cpu& c) { k3a_00429F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004293F0 = GAME_MEMBER(::files::readFloat); extern "C" void k3_004293F0(x32::Cpu& c) { k3a_004293F0(c); }   // K3 direct target
