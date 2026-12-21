#pragma once
#include <cmath>
#include <cstdint>

namespace ships {
struct WakePoint {
    float x, y, z, heading, distance, turn;
};
struct Wake {
    std::uint8_t shortening;
    float x, y, z;
    WakePoint points[40];
    int current;
    void* lock;

    static int previous(int i) { return i > 0 ? i - 1 : 39; }
    static int next(int i) { return i < 39 ? i + 1 : 0; }
    static float heading(float angle) {
        const float result = float(double(1.5707964f) - angle);
        return result < 0 ? float(double(result) + 6.2831855f) : result;
    }
    void fill(float px, float py, float pz, float angle) {
        shortening = 0;
        current = 39;
        const float t = heading(angle);
        const float dx = float(std::cos(double(t))) * 50;
        const float dz = float(std::sin(double(t))) * 50;
        for (int i = current; i >= 0; --i) {
            auto& p = points[i];
            p.heading = angle;
            p.distance = i == current ? 0.0f : 50.0f;
            p.x = px; p.y = py; p.z = pz;
            px -= dx; py -= 0.0f; pz -= dz;
        }
    }
    template<class Position, class Length, class Span, class Copy>
    void append(const Position& place, float angle, float turn,
                const Position& zero, Length length, Span span, Copy copy) {
        WakePoint p{place.x + x, y + place.y, z + place.z, angle, 0, turn};
        const float dx = p.x - points[current].x, dz = p.z - points[current].z;
        const float squared = float(double(dx) * dx + 0.0 + double(dz) * dz);
        if (squared < 16) return;
        if (x != zero.x || y != zero.y || z != zero.z) {
            const float size = length(x, y, z);
            const float step = float(std::sqrt(double(squared))) * 0.25f;
            if (step >= size) {
                x = zero.x; y = zero.y; z = zero.z;
            } else {
                const float factor = float((double(size) - step) / size);
                x *= factor; y *= factor; z *= factor;
            }
            p.x = place.x + x; p.y = y + place.y; p.z = z + place.z;
        }
        const int last = previous(current);
        auto& tail = points[last];
        auto& before = points[previous(last)];
        points[current] = p;
        const float distance = length(p.x - tail.x, 0, p.z - tail.z);
        const float rise = p.z - before.z, run = p.x - before.x;
        tail.heading = heading(float(std::atan2(double(rise), double(run))));
        if (tail.distance > distance) {
            shortening = 1;
            tail.distance = distance;
        } else if (!shortening) {
            tail.distance = distance;
        } else {
            const float gap = span(before.x - p.x, before.z - p.z);
            if (gap < 55) {
                before.distance = gap;
                tail = p;
                copy(points[current], points[next(current)]);
                current = last;
            } else {
                tail.distance = distance;
                shortening = 0;
            }
        }
        if (tail.distance > 50 && !shortening) {
            current = next(current);
            points[current] = p;
        }
    }
};
Wake& wakeAt(const void* shell);
Wake& vehicleWake(const void* vehicle);
std::uint32_t wakeLock(std::uint32_t vehicle);
void endWake(void* shell);
}
