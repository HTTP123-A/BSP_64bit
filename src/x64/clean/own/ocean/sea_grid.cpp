// sea_grid.cpp (module hot_sea) - the moving sea: wave spectrum at a moment -> heights and sideways shift of a 64 x 64 grid, and the smaller copies the height texture is made of.
// The transform itself is modules/ocean (AVX2, about 0.1 ms), fast enough to run where the game asks for it.
#include "../hot.h"
#include "bsp_ocean.h"
#include "../exe/addresses.h"

namespace {
using namespace hot;
constexpr u32 kGrid = 64;

struct FloatArray { u32 allocator; Ref<float> begin, end, capacity; };
struct SeaSpectrum {
    u8 unknown00[0x0C];
    FloatArray initial, height, shift, slope, frequency, choppiness;
};
AT(SeaSpectrum, initial, 0x0C); AT(SeaSpectrum, choppiness, 0x5C);

struct SeaCell { float shiftX, depth, shiftZ, normal[3]; };   // the normal is never read: the texture takes the first three
struct SeaLevel { u32 width, height; Ref<SeaCell> cells; };
struct SeaField {
    u8 unknown000[0xB8];
    float heightScale;
    Ref<SeaSpectrum> spectrum;
    u8 unknown0C0[0x44];
    float highestWave, largest[3];                            // since the sea was made: scaled height; shift x, height, shift z
    u8 unknown114[0x19C];
    Ref<SeaLevel> levels;
    u32 levelCount;
};
AT(SeaField, heightScale, 0xB8); AT(SeaField, highestWave, 0x104); AT(SeaField, levels, 0x2B0);
static_assert(sizeof(SeaCell) == 24 && sizeof(SeaLevel) == 12);

constexpr int kUploadSlot = 3;

void advance(Cpu& c) {
    SeaSpectrum& sea = *self<SeaSpectrum>(c);
    if (global<u8>(::game::exe::var::hotSea::seaMoves) != 0) {
        bspo::advance({sea.initial.begin.get(), sea.frequency.begin.get(), sea.choppiness.begin.get()}, argument<float>(c, 0),
                      {sea.height.begin.get(), sea.shift.begin.get(), sea.slope.begin.get()}, bspo::Fpu::Pc24);
    }
    leave(c, 1);
}

inline void storeCell(SeaCell& cell, __m128 v) { _mm_storeu_ps(&cell.shiftX, v); }
inline __m128 loadCell(const SeaCell& cell) { return _mm_loadu_ps(&cell.shiftX); }

// the pairs (8 bytes) a spectrum vector holds; 0 when it has no block, as the checked library counts
u32 pairsIn(const FloatArray& a) { return a.begin ? (a.end.address - a.begin.address) >> 3 : 0; }
void fillFirstLevel(Cpu& c, SeaField& field) {
    const FloatArray& heights = field.spectrum->height;
    const FloatArray& shifts = field.spectrum->shift;
    const float* height = heights.begin.get();
    const float* shift = shifts.begin.get();
    const SeaLevel& first = field.levels[0];
    SeaCell* cells = first.cells.get();
    const u32 shiftPairs = pairsIn(shifts), heightPairs = pairsIn(heights);
    __m128 largest = load3(field.largest);
    for (u32 y = 0; y < first.height; ++y) {                              // the level's own size; the grid repeats past 64 (index & 63), as the game
        for (u32 x = 0; x < first.width; ++x) {
            const u32 i = (y & (kGrid - 1)) * kGrid + (x & (kGrid - 1));
            if (i >= shiftPairs || i >= heightPairs) callGame(c, ::game::exe::fn::crt::invalidParameter, {});   // the checked vectors of the game complain
            const __m128 v = _mm_setr_ps(shift[2 * i], -height[2 * i], shift[2 * i + 1], 0.0f);
            largest = _mm_max_ps(largest, magnitude(v));
            const float wave = std::fabs(height[2 * i]) * field.heightScale;  // per cell, as the game: the highest scaled height so far
            field.highestWave = field.highestWave > wave ? field.highestWave : wave;
            storeCell(cells[y * first.width + x], v);
        }
    }
    store3(field.largest, largest);
}
void halve(const SeaLevel& from, const SeaLevel& to) {
    const __m128 quarter = splat(0.25f);
    for (u32 y = 0; y < to.height; ++y) {
        const SeaCell* upper = from.cells.get() + 2 * y * from.width;
        const SeaCell* lower = upper + from.width;
        SeaCell* out = to.cells.get() + y * to.width;
        for (u32 x = 0; x < to.width; ++x) {
            const __m128 top = _mm_add_ps(loadCell(upper[2 * x]), loadCell(upper[2 * x + 1]));
            const __m128 bottom = _mm_add_ps(loadCell(lower[2 * x]), loadCell(lower[2 * x + 1]));
            storeCell(out[x], _mm_mul_ps(_mm_add_ps(top, bottom), quarter));
        }
    }
}
void refreshTexture(Cpu& c) {
    SeaField& field = *self<SeaField>(c);
    fillFirstLevel(c, field);
    for (u32 i = 1; i < field.levelCount; ++i) halve(field.levels[i - 1], field.levels[i]);
    callVirtual(c, &field, kUploadSlot);
    leave(c, 0);
}

x32::Rep replaced[] = {
    {0xB95D30, "hot_sea", "advance", advance},
    {0xB9D7B0, "hot_sea", "refreshTexture", refreshTexture},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_sea() { return registered; }
