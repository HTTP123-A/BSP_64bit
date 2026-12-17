// spectrum.cpp - the waves as frequencies: how strong each one is, the way back to heights, and heights and slopes at a place.
#include "ocean_types.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"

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
    float cosine = -1, sine = 0;
    for (int half = 1; half < kGrid; half *= 2) {
        float turnReal = 1, turnImaginary = 0;
        for (int first = 0; first < half; ++first) {
            for (int a = first; a < kGrid; a += 2 * half) {
                const int b = a + half;
                const float r = real[b] * turnReal - imaginary[b] * turnImaginary, i = imaginary[b] * turnReal + real[b] * turnImaginary;
                real[b] = real[a] - r;
                imaginary[b] = imaginary[a] - i;
                real[a] += r;
                imaginary[a] += i;
            }
            const float next = turnReal * cosine - turnImaginary * sine;
            turnImaginary = turnReal * sine + turnImaginary * cosine;
            turnReal = next;
        }
        sine = std::sqrt((1 - cosine) * 0.5f) * static_cast<float>(-direction);
        cosine = std::sqrt((1 + cosine) * 0.5f);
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
    const float along = (x * self->windCosine + z * self->windSine) / number;
    const float aligned = along == 0 ? 0 : std::pow(std::fabs(along), self->alignment);
    return self->amplitude * edges * aligned / (number * number * number * number);
}

// ---- heights at a place, 0 ... 1 over the whole grid
float sampleGrid(Spectrum* self, float x, float z) {
    if (self->height.size() < kCells) return 0;
    const float atX = x * (kGrid - 1), atZ = z * (kGrid - 1), cellX = std::floor(atX), cellZ = std::floor(atZ);
    const auto inside = [](s32 i) { return std::clamp(i, 0, kGrid - 1); };
    const int left = inside(static_cast<s32>(cellX)), upper = inside(static_cast<s32>(cellZ));
    const int right = (left + 1) % kGrid, lower = (upper + 1) % kGrid;
    const Complex* heights = self->height.begin();
    const auto at = [&](int row, int column) { return -heights[row * kGrid + column].real; };
    const float above = std::lerp(at(upper, left), at(upper, right), atX - cellX);
    const float below = std::lerp(at(lower, left), at(lower, right), atX - cellX);
    return std::lerp(above, below, atZ - cellZ);
}
// the grid repeats, so every place is inside
template <float Complex::*PART> float sampleSlopePart(const Spectrum* self, float x, float z) {
    if (self->slope.size() < kCells) return 0;
    const float atX = x * kGrid, atZ = z * kGrid;
    const s32 column = static_cast<s32>(atX), row = static_cast<s32>(atZ);
    const auto at = [&](s32 r, s32 c) { return self->slope[(r & (kGrid - 1)) * kGrid + (c & (kGrid - 1))].*PART; };
    const float restX = atX - static_cast<float>(column), restZ = atZ - static_cast<float>(row);
    const auto between = [](float a, float b, float t) { return a + (b - a) * t; };
    return between(between(at(row, column), at(row, column + 1), restX), between(at(row + 1, column), at(row + 1, column + 1), restX), restZ);
}

// ---- settings: every change makes the first spectrum again
void setAll(Spectrum* self, float windAngle, float windSpeed, float amplitude, float alignment, float smallHeight, float unknown) {
    self->windCosine = std::cos(windAngle);
    self->windSine = std::sin(windAngle);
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
