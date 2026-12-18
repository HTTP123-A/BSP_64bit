// patched_spots.h (big8 13/12, class 7, CHUA THU in game): places where one of our features jumps into the MIDDLE of an exe function and
// back. A C++ version of the whole function can't follow that jump, so the feature publishes its function here and the C++ calls it.
#pragma once
namespace patched_spots {
// 7EB380 PlaneFxComponent_Step at 7EB6D2: [engine_fx] prop_air changes the rotor target (effect_guard.cpp); nullptr = not installed
using RotorTargetFn = void(__stdcall*)(const unsigned char* component, float* target);
inline RotorTargetFn rotorTarget = nullptr;
}
