#pragma once
#include <array>
#include <memory>
#include "own/shared/handles.h"
#include <bit>
#include <cmath>
#include <cstdint>

namespace camera_input {
struct VehicleCameraLimits {
    static constexpr float pi = 3.14159274f;
    float leftmost = -pi, rightmost = pi, lowest = -pi / 2, highest = pi / 2;
};

struct VehicleCameraRow {
    std::array<std::uint32_t, 16> settings;
    VehicleCameraLimits limits;
    std::uint8_t pureCut;
};

struct FreeMotion {
    std::array<float, 5> speed{};
    bool ready{};
};

struct MoverPose {
    // The derived object dies with the base, including on address reuse.
    std::shared_ptr<void> derived;
    const void* derivedType{};
    template<class T> T& state() {
        static int tag;
        if (derivedType != &tag) {
            derived = std::allocate_shared<T>(game::OwnerMemory<T>{});
            derivedType = &tag;
        }
        return *static_cast<T*>(derived.get());
    }
    float shake{}, maximum{}, minimum{};
    using Vector3 = std::array<float, 3>;
    using Matrix = std::array<float, 16>;
    Matrix aim{};
    // The orbit flag shares a word with chase slide and weapon coordinates.
    float slide{};
    bool hasMode{};
    float distance{}, offset{};

    void setRaised(bool on) {
        slide = std::bit_cast<float>((std::bit_cast<std::uint32_t>(slide) & ~255u) | unsigned(on));
    }
    bool raised() const { return (std::bit_cast<std::uint32_t>(slide) & 255u) != 0; }

    void clamp(float floor) {
        if (floor > shake) shake = floor;
        else if (shake > maximum) shake = maximum;
    }

    template<class Normalize> std::uint32_t apply(bool movement, Normalize normalize) {
        constexpr double step = 20000.0;
        const float target = raised() && movement ? distance : 0.0f;
        const float difference = static_cast<float>(static_cast<double>(offset) - target);
        if (std::fabs(difference) < step) offset = target;
        else offset = static_cast<float>(target > offset ? offset + step : offset - step);

        Vector3 direction{aim[8], aim[9], aim[10]};
        if (direction[1] < -0.1f) direction[1] = -0.1f;
        const auto result = normalize(direction);
        Vector3 delta;
        for (unsigned i = 0; i < 3; ++i) delta[i] = offset * direction[i];
        for (unsigned i = 0; i < 3; ++i) aim[12 + i] += delta[i];
        return result;
    }
};
}
