// aa_hooks.h - where other files of the game ask the module "aa_aids" (own/menu/aids/aa_aids.cpp). Null = the module is off or not in this program: the
// caller does what it did before. Function pointers, so that a test that links the caller alone needs nothing of the module.
#pragma once
#include <cstddef>
#include <cstdint>

namespace detection { struct Pair; }
namespace aa_aids {
struct Hooks {
    bool (*altitude)(const void* unit, char* to, std::size_t size) = nullptr;                 // the altitude behind the distance of a plane's label (hud/markers.cpp)
    bool (*colour)(const void* unit, float* rgb) = nullptr;                                   // colour of that text: do the guns in hand reach it (hud/marker_drawing.cpp)
    void (*burst)(const float* place) = nullptr;                                              // a flak burst was drawn (weapons/shells.h)
    void (*sensed)(const detection::Pair& pair, std::uint32_t senses) = nullptr;               // the recon pass: these senses hold the target (ships/detection.cpp); any thread
};
inline Hooks hooks;
}  // namespace aa_aids
