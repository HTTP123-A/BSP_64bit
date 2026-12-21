// spectrum.cpp - the waves as frequencies: how strong each one is, the way back to heights, and heights and slopes at a place.
#include "ocean_types.h"
#include "../hot_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include "sea_state.h"

namespace game::ocean {
namespace {
constexpr float kShortestWave = 1e-8f;

// ---- transform of one line of 64 values; direction 1 also divides by 64, -1 is the way back
void transformLine(s32 direction, float* real, float* imaginary) {
    for (int i = 0, j = 0; i < kGrid - 1; ++i) {                          // j = i with its bits turned round
        if (i < j) { std::swap(real[i], real[j]); std::swap(imaginary[i], imaginary[j]); }
        int bit = kGrid / 2;
        for (; bit <= j; bit >>= 1) j -= bit;
        j += bit;
    }
    const float scale = 1.0f / std::sqrt(2.0f);   // CD8870 rounds the root before the reciprocal
    const bool bits24 = (cpu().cw & 0x300) == 0;
    const auto product = [bits24](double a, double b) {
        const double value = a * b;
        return bits24 ? hot::roundTo24Bits(value) : value;
    };
    float cosine = -1, sine = 0;
    for (int half = 1; half < kGrid; half *= 2) {
        float turnReal = 1, turnImaginary = 0;
        for (int first = 0; first < half; ++first) {
            for (int a = first; a < kGrid; a += 2 * half) {
                const int b = a + half;
                const double x = real[b], y = imaginary[b];
                const float r = static_cast<float>(product(x, turnReal) - product(y, turnImaginary));
                const float i = static_cast<float>(product(y, turnReal) + product(x, turnImaginary));
                real[b] = real[a] - r;
                imaginary[b] = imaginary[a] - i;
                real[a] += r;
                imaginary[a] += i;
            }
            const double x = turnReal, y = turnImaginary;
            const float next = static_cast<float>(product(x, cosine) - product(y, sine));
            turnImaginary = static_cast<float>(product(x, sine) + product(y, cosine));
            turnReal = next;
        }
        sine = std::sqrt(1 - cosine) * scale * static_cast<float>(static_cast<s32>(0u - direction));
        cosine = std::sqrt(1 + cosine) * scale;
    }
    if (direction != 1) return;
    for (int i = 0; i < kGrid; ++i) { real[i] *= 1.0f / kGrid; imaginary[i] *= 1.0f / kGrid; }
}
void transformLines(s32 direction, Complex* first, int step, int lineStep) {
    float real[kGrid], imaginary[kGrid];
    for (int line = 0; line < kGrid; ++line, first += lineStep) {
        for (int i = 0; i < kGrid; ++i) { real[i] = first[i * step].real; imaginary[i] = first[i * step].imaginary; }
        transformLine(direction, real, imaginary);
        for (int i = 0; i < kGrid; ++i) first[i * step] = {real[i], imaginary[i]};
    }
}
void transform(Spectrum*, s32 direction, Vector<Complex>* values) {
    if (values->size() < kCells) return;
    transformLines(direction, values->begin(), 1, kGrid);
    transformLines(direction, values->begin(), kGrid, 1);
}

// strength of one wave after Phillips: long ones are cut off by the wind, short ones smoothly, waves across the wind are weak
float strengthOf(Spectrum* self, float x, float z) {
    const float number = std::max(std::sqrt(x * x + z * z), kShortestWave);
    const float longEdge = number * self->longest, shortEdge = number * self->shortest;
    const float edges = std::exp(-1 / (longEdge * longEdge) - shortEdge * shortEdge);
    // Normalize each component before projecting it onto the wind.
    const float inverse = 1.0f / number;
    const float nx = x * inverse, nz = z * inverse;
    const bool bits24 = (cpu().cw & 0x300) == 0;
    const auto rounded = [bits24](double v) { return bits24 ? hot::roundTo24Bits(v) : v; };
    const float along = static_cast<float>(rounded(double(nx) * self->windCosine) + rounded(double(nz) * self->windSine));
    const float aligned = along == 0 ? 0 : std::pow(std::fabs(along), self->alignment);
    return self->amplitude * edges * aligned / (number * number * number * number);
}

// Round the difference and product before adding the first corner.
float blendCorners(float first, float last, double fraction) {
    const bool bits24 = (cpu().cw & 0x300) == 0;
    const auto rounded = [bits24](double v) { return bits24 ? hot::roundTo24Bits(v) : v; };
    const double difference = rounded(double(last) - first);
    return static_cast<float>(first + rounded(difference * rounded(fraction)));
}

// ---- heights at a place, 0 ... 1 over the whole grid
// B960C0 as the exe: corners clamped to the grid, every read through a check. Guard: a place without a height (a sea that is not made yet) counts 0, the exe ends there;
// the corners negated (the exe: -0 - height); the blends in x87 precision, each stored as a float.
float sampleGrid(Spectrum* self, float x, float z) {
    // A float product by 63 fits exactly before rounding in the old double product.
    const float atX = x * (kGrid - 1), atZ = z * (kGrid - 1);
    const float cellX = std::floor(atX), cellZ = std::floor(atZ);
    const float restX = atX - cellX, restZ = atZ - cellZ;
    const auto inside = [](float cell) {
        return std::clamp(_mm_cvttss_si32(_mm_set_ss(cell)), 0, kGrid - 1);
    };
    const s32 left = inside(cellX), upper = inside(cellZ);
    const s32 right = (left + 1) % kGrid, lower = (upper + 1) % kGrid;
    const auto at = [&](s32 row, s32 column) {
        const u32 index = static_cast<u32>(row * kGrid + column), first = self->height.first.address;
        if (first == 0 || index >= static_cast<u32>(static_cast<s32>(self->height.last.address - first) >> 3)) return 0.0f;
        return self->height.first.get()[index].real;
    };
    const float v00 = -at(upper, left), v01 = -at(upper, right), v10 = -at(lower, left), v11 = -at(lower, right);
    const float above = blendCorners(v00, v01, restX);
    const float below = blendCorners(v10, v11, restX);
    return blendCorners(above, below, restZ);
}
// the grid repeats, so every place is inside
// B962E0 / B96450 as the exe: every corner read through a check (guard: a place without a slope counts 0, the exe ends there),
// the steps between corners in x87 precision, each blend stored as a float.
template <float Complex::*PART> float sampleSlopePart(const Spectrum* self, float x, float z) {
    const auto truncated = [](float v) { return v > -2147483649.0 && v < 2147483648.0 ? static_cast<u32>(static_cast<s32>(v)) : 2147483648u; };   // cvttss2si
    const float atX = static_cast<float>(x * static_cast<double>(kGrid)), atZ = static_cast<float>(z * static_cast<double>(kGrid));
    const u32 column = truncated(atX), row = truncated(atZ), mask = kGrid - 1;
    const u32 c0 = column & mask, c1 = (column + 1) & mask, r0 = (row & mask) * kGrid, r1 = ((row + 1) & mask) * kGrid;
    const auto at = [&](u32 index) {
        const u32 first = self->slope.first.address;
        if (first == 0 || index >= static_cast<u32>(static_cast<s32>(self->slope.last.address - first) >> 3)) return 0.0f;
        return self->slope.first.get()[index].*PART;
    };
    const float v00 = at(r0 + c0), v01 = at(r0 + c1), v10 = at(r1 + c0), v11 = at(r1 + c1);
    const double restX = static_cast<double>(atX) - static_cast<s32>(column), restZ = static_cast<double>(atZ) - static_cast<s32>(row);
    const float upper = blendCorners(v00, v01, restX);
    const float lower = blendCorners(v10, v11, restX);
    return blendCorners(upper, lower, restZ);
}

// ---- settings: every change makes the first spectrum again
void setAll(Spectrum* self, float windAngle, float windSpeed, float amplitude, float alignment, float smallHeight, float unknown) {
    self->windCosine = std::cos(windAngle);
    self->windSine = std::sin(windAngle);
    sea_state::tellWind(self->windCosine, self->windSine);
    self->windSpeed = windSpeed;
    self->amplitude = amplitude;
    self->alignment = alignment;
    self->smallHeight = smallHeight;
    self->unknown8C = unknown;
    call(::game::exe::fn::ocean::buildSpectrum, self);
}
void setEverything(Spectrum* self, u32, float windAngle, float windSpeed, float amplitude, float alignment, float smallHeight, float unknown) {
    setAll(self, windAngle, windSpeed, amplitude, alignment, smallHeight, unknown);
}
void setWind(Spectrum* self, float angle, float speed) {
    self->windCosine = std::cos(angle);
    self->windSine = std::sin(angle);
    sea_state::tellWind(self->windCosine, self->windSine);
    self->windSpeed = speed;
    call(::game::exe::fn::ocean::buildSpectrum, self);
}
void setAmplitude(Spectrum* self, float amplitude, float smallHeight) {
    self->amplitude = amplitude;
    self->smallHeight = smallHeight;
    call(::game::exe::fn::ocean::buildSpectrum, self);
}

// ---- life
template <class T> void fill(Vector<T>* self, u32 count, const T* value) {
    self->construct();
    if (count == 0) return;
    self->reserve(static_cast<s32>(count));
    std::fill_n(self->begin(), count, *value);
    self->last = self->limit;
}
Spectrum* construct(Spectrum* self) {
    std::memset(static_cast<void*>(self), 0, sizeof(Spectrum));
    self->table = ::game::exe::vtable::Spectrum;
    self->users = 1;
    const Complex nothing{};
    const float zero = 0;
    fill(&self->initial, kEdge * kEdge, &nothing);
    for (auto* grid : {&self->height, &self->shift, &self->slope}) fill(grid, kCells, &nothing);
    for (auto* grid : {&self->frequency, &self->choppiness}) fill(grid, kCells, &zero);
    setAll(self, 1.57079601f, 32, 60, 2, 0.02f, 5e-05f);
    return self;
}
void destruct(Spectrum* self) {
    self->table = ::game::exe::vtable::Spectrum;
    for (auto* grid : {&self->choppiness, &self->frequency}) grid->destroy();
    for (auto* grid : {&self->slope, &self->shift, &self->height, &self->initial}) grid->destroy();
    call(::game::exe::fn::counted::end, self);
}

x32::Rep rows[] = {
    {0xB952D0, "ocean_spectrum", "transformLine", GAME_STDCALL(transformLine)},
    {0xB95AA0, "ocean_spectrum", "transform", GAME_MEMBER(transform)},
    {0xB94CA0, "ocean_spectrum", "strengthOf", GAME_MEMBER(strengthOf)},
    {0xB960C0, "ocean_spectrum", "sampleGrid", GAME_MEMBER(sampleGrid)},
    {0xB962E0, "ocean_spectrum", "sampleSlopeX", GAME_MEMBER(sampleSlopePart<&Complex::real>)},
    {0xB96450, "ocean_spectrum", "sampleSlopeZ", GAME_MEMBER(sampleSlopePart<&Complex::imaginary>)},
    {0xB96B90, "ocean_spectrum", "setEverything", GAME_MEMBER(setEverything)},
    {0xB96C10, "ocean_spectrum", "setWind", GAME_MEMBER(setWind)},
    {0xB96C50, "ocean_spectrum", "setAmplitude", GAME_MEMBER(setAmplitude)},
    {0xB96F80, "ocean_spectrum", "fillComplex", GAME_MEMBER(fill<Complex>)},
    {0xB97030, "ocean_spectrum", "fillFloat", GAME_MEMBER(fill<float>)},
    {0xB97100, "ocean_spectrum", "construct", GAME_MEMBER(construct)},
    {0xB96DA0, "ocean_spectrum", "destruct", GAME_MEMBER(destruct)},
};
extern "C" const x32::Fn k3a_00B94CA0 = GAME_MEMBER(strengthOf); extern "C" void k3_00B94CA0(x32::Cpu& c) { k3a_00B94CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace

float sampleHeight(WaveField* self, float x, float z) {                   // in metres; the sea repeats
    if (self->isSimple) return 0;
    const auto inPatch = [&](float at) { const float p = at * self->inversePatchSize; return p - std::floor(p); };
    return sampleGrid(self->spectrum.get(), inPatch(x), inPatch(z)) * self->sampleScale;
}
Vec2 sampleSlope(const WaveField& field, float x, float z) {
    const auto inPatch = [&](float at) { const float p = at * field.inversePatchSize; return p - std::floor(p); };
    const float atX = inPatch(x), atZ = inPatch(z);
    return {sampleSlopePart<&Complex::real>(field.spectrum.get(), atX, atZ), sampleSlopePart<&Complex::imaginary>(field.spectrum.get(), atX, atZ)};
}
}  // namespace game::ocean
