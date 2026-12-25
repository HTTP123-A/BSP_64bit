// vertices.cpp - reading one point of a vertex stream, whatever way its numbers are packed.
#include "render_calls.h"
#include <array>
#include "own/shared/mesh_streams.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render {
namespace {
enum NumberType : s32 {                                                   // as Direct3D 9 counts them
    kFloat2 = 1, kFloat3 = 2, kColour = 4, kBytes = 5, kShort2 = 6, kShort4 = 7, kByteParts = 8, kShort2Parts = 9, kShort4Parts = 10,
    kWord2Parts = 11, kWord4Parts = 12, kThreeInOne = 13, kHalf2 = 15, kHalf4 = 16
};
struct Place { s32 offset, type, range; };
struct Range { Vec4 size, start; };                                       // packed numbers fill a range of their own
struct Stream {
    u32 table; s32 users; Ref<u8> bytes; u32 stride; Place position, normal, picture; s32 colourAt, partAt[4];
    u8 a[0x50 - 0x48]; Ref<Range> ranges;                                 // none: plain floats
};
AT(Stream, position, 0x10); AT(Stream, picture, 0x28); AT(Stream, colourAt, 0x34); AT(Stream, ranges, 0x50);

u32 placeOf(const Stream& s, const Place& place, u32 point) { return s.bytes.address + s.stride * point + static_cast<u32>(place.offset); }   // 32-bit, wraps like the exe
const u8* numbersAt(const Stream& s, const Place& place, u32 point) { return reinterpret_cast<const u8*>(static_cast<uintptr_t>(placeOf(s, place, point))); }
const Range& rangeOf(const Stream& s, s32 i) { return *reinterpret_cast<const Range*>(static_cast<uintptr_t>(s.ranges.address + static_cast<u32>(i) * 32u)); }
// DIFFS1219: 476ACF..476ADC (readNormal 70FFE9, readPicturePlace 710215): `fmul; fadd; fstp dword` on the x87: the product is rounded to its precision (24 bits on the game's
// thread, 53 on the workers) and only the sum to a float
bool roundsProducts() { return (game::cpu().cw & 0x300) == 0; }
float inRange(float size, float part, float start, bool rounds = roundsProducts()) {
    if (rounds) return size * part + start;
    return static_cast<float>(static_cast<double>(size) * part + start);
}
// half floats: the exe asks D3DX (D3DXFloat16To32Array through its import thunk A4C2AE, stdcall out, in, count; ecx = the numbers' address)
template <int N> std::array<float, N> halves(const Stream& s, const Place& place, u32 point) {
    std::array<float, N> out{}; const u32 at = placeOf(s, place, point);
    call(::game::exe::fn::script::function_A4C2AE, at, {out.data(), at, N});
    return out;
}
template <class T> T numberAt(const u8* bytes, int i) { T number; std::memcpy(&number, bytes + static_cast<size_t>(i) * sizeof(T), sizeof(T)); return number; }
template <class T> Vec3 three(const u8* bytes, float whole) {
    return {static_cast<float>(numberAt<T>(bytes, 0)) / whole, static_cast<float>(numberAt<T>(bytes, 1)) / whole, static_cast<float>(numberAt<T>(bytes, 2)) / whole};
}
Vec3 threeInOne(u32 packed) { return {static_cast<float>(packed & 0x1FF), static_cast<float>(packed >> 10 & 0x1FF), static_cast<float>(packed >> 20 & 0x1FF)}; }       // the game reads 9 of 10 bits
// readPosition (4768D0) knows its own packings (jump table 476B44): float3/float4, bytes, shorts, their parts, three-in-one (read at 4 x the
// byte place, 476991: [bytes + place * 4]) and half4 through D3DX; any other packing leaves the numbers unset in the exe (stack left-overs, here 0)
Vec3 unpackPosition(const Stream& s, u32 point) {
    constexpr float kByte = 255, kShort = 32767, kWord = 65535;
    const u8* bytes = numbersAt(s, s.position, point);
    switch (s.position.type) {
        case kFloat3: case kFloat3 + 1: return three<float>(bytes, 1);
        case kBytes: return three<u8>(bytes, 1);
        case kByteParts: return three<u8>(bytes, kByte);
        case kShort4: return three<s16>(bytes, 1);
        case kShort4Parts: return three<s16>(bytes, kShort);
        case kWord4Parts: return three<u16>(bytes, kWord);
        case kThreeInOne: return threeInOne(*reinterpret_cast<const u32*>(static_cast<uintptr_t>(s.bytes.address + (s.stride * point + static_cast<u32>(s.position.offset)) * 4u)));
        case kHalf4: { const auto h = halves<3>(s, s.position, point); return {h[0], h[1], h[2]}; }
        default: return {0, 0, 0};
    }
}
Vec3 positionAt(const Stream& s, u32 point, bool rounds) {
    if (!s.ranges) return numberAt<Vec3>(numbersAt(s, s.position, point), 0);
    const Range& range = rangeOf(s, s.position.range);
    const Vec3 part = unpackPosition(s, point);
    return {inRange(range.size.x, part.x, range.start.x, rounds), inRange(range.size.y, part.y, range.start.y, rounds), inRange(range.size.z, part.z, range.start.z, rounds)};
}
Vec3* readPosition(Stream* self, Vec3* out, u32 point) { *out = positionAt(*self, point, roundsProducts()); return out; }
// readNormal / readPicturePlace (70FDB0 / 7100A0) know fewer packings than readPosition, each its own: a packing they do not know leaves the numbers
// unset in the exe (stack left-overs, here 0) and reads nothing. readNormal reads the three-in-one word at 4 x the byte place (exe 70FEA7: [bytes + place * 4]).
Vec3 unpackNormal(const Stream& s, u32 point) {
    constexpr float kByte = 255, kShort = 32767, kWord = 65535;
    const u8* bytes = numbersAt(s, s.normal, point);
    switch (s.normal.type) {
        case kFloat3: return three<float>(bytes, 1);
        case kColour: case kByteParts: return three<u8>(bytes, kByte);
        case kBytes: return three<u8>(bytes, 1);
        case kShort4: return three<s16>(bytes, 1);
        case kShort4Parts: return three<s16>(bytes, kShort);
        case kWord4Parts: return three<u16>(bytes, kWord);
        case kThreeInOne: return threeInOne(*reinterpret_cast<const u32*>(static_cast<uintptr_t>(s.bytes.address + (s.stride * point + static_cast<u32>(s.normal.offset)) * 4u)));
        case kHalf4: { const auto h = halves<3>(s, s.normal, point); return {h[0], h[1], h[2]}; }
        default: return {0, 0, 0};
    }
}
Vec3* readNormal(Stream* self, Vec3* out, u32 point) {
    if (!self->ranges) { *out = numberAt<Vec3>(numbersAt(*self, self->normal, point), 0); return out; }
    const Range& range = rangeOf(*self, self->normal.range);
    const Vec3 part = unpackNormal(*self, point);
    *out = {inRange(range.size.x, part.x, range.start.x), inRange(range.size.y, part.y, range.start.y), inRange(range.size.z, part.z, range.start.z)};
    return out;
}
Vec2 unpackPicture(const Stream& s, const u8* bytes, s32 type, u32 point) {
    constexpr float kShort = 32767, kWord = 65535;
    switch (type) {
        case kFloat2: return numberAt<Vec2>(bytes, 0);
        case kShort2: return {static_cast<float>(numberAt<s16>(bytes, 0)), static_cast<float>(numberAt<s16>(bytes, 1))};
        case kShort2Parts: return {numberAt<s16>(bytes, 0) / kShort, numberAt<s16>(bytes, 1) / kShort};
        case kWord2Parts: return {numberAt<u16>(bytes, 0) / kWord, numberAt<u16>(bytes, 1) / kWord};
        case kHalf2: { const auto h = halves<2>(s, s.picture, point); return {h[0], h[1]}; }
        default: return {0, 0};
    }
}
Vec2* readPicturePlace(Stream* self, Vec2* out, u32 point) {
    const u8* bytes = numbersAt(*self, self->picture, point);
    if (!self->ranges) {
        *out = numberAt<Vec2>(bytes, 0);
    } else {
        const Range& range = rangeOf(*self, self->picture.range);
        const Vec2 part = unpackPicture(*self, bytes, self->picture.type, point);
        *out = {inRange(range.size.x, part.x, range.start.x), inRange(range.size.y, part.y, range.start.y)};
    }
    return out;
}
struct Colour { u8 blue, green, red, alpha; };
Colour* readColour(Stream* self, Colour* out, u32 point) {
    const u8* bytes = self->bytes.get() + self->stride * point;
    if (self->colourAt >= 0) { std::memcpy(out, bytes + self->colourAt, sizeof(Colour)); return out; }
    const auto part = [&](int i) { return static_cast<u8>(static_cast<int>(numberAt<float>(bytes + self->partAt[i], 0) * 255)); };                        // red, green, blue, alpha
    *out = {part(2), part(1), part(0), part(3)};
    return out;
}
void unpackThreeInOne(u32 packed, Vec3* out) { *out = threeInOne(packed); }

x32::Rep rows[] = {
    {0x4768D0, "render_vertices", "readPosition", GAME_MEMBER(readPosition)},
    {0x70FDB0, "render_vertices", "readNormal", GAME_MEMBER(readNormal)},
    {0x7100A0, "render_vertices", "readPicturePlace", GAME_MEMBER(readPicturePlace)},
    {0x476180, "render_vertices", "readColour", GAME_MEMBER(readColour)},
    {0x475F80, "render_vertices", "unpackThreeInOne", GAME_STDCALL(unpackThreeInOne)},
};
extern "C" const x32::Fn k3a_00476180 = GAME_MEMBER(readColour); extern "C" void k3_00476180(x32::Cpu& c) { k3a_00476180(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004768D0 = GAME_MEMBER(readPosition); extern "C" void k3_004768D0(x32::Cpu& c) { k3a_004768D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0070FDB0 = GAME_MEMBER(readNormal); extern "C" void k3_0070FDB0(x32::Cpu& c) { k3a_0070FDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007100A0 = GAME_MEMBER(readPicturePlace); extern "C" void k3_007100A0(x32::Cpu& c) { k3a_007100A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::render
void game::mesh_streams::positionsOf(const void* stream, u32 first, std::span<Vec3> to) {
    const bool rounds = render::roundsProducts();
    for (Vec3& position : to) position = render::positionAt(*static_cast<const render::Stream*>(stream), first++, rounds);
}
