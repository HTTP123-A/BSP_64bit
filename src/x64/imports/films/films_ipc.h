// films_ipc.h - imp_films.cpp (64 bits) <-> films32.exe. binkw32.dll exists only for 32 bits, so a small 32-bit process holds it; one call at a time, through shared memory and two events.
#pragma once
#include <cstdint>
namespace films {
enum Op : uint32_t { HELLO, OPEN, CLOSE, DOFRAME, COPY, NEXT, WAIT, GOTO, REALTIME, PAUSE, VOLUME };
struct Film { uint32_t width, height, frames, frameNum, rest[12]; };   // head of the BINK structure; the exe reads only the first four
constexpr uint32_t PIXELS = 32u << 20;
struct Block { uint32_t op, film, a[5], ret, flags; uint64_t file; uint32_t tracks; int32_t track[32]; Film head; uint32_t real[16]; wchar_t dll[520]; alignas(64) uint8_t px[PIXELS]; };   // file: handle already valid in the helper; film: the helper's BINK*
}
