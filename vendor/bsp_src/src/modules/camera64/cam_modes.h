// cam_modes.h - the list of the camera steps and one entry point for all of them.
// X(name, number, State, In, Step): Step is template <class World> void(State&, const In&, World&, Published&).
#pragma once
#include "cam_mover.h"
#ifndef CAM64_GROUP                               // a test of one group sets it to its number and does not need the others
#define CAM64_GROUP 0
#endif
#define CAM64_HAS(n) (CAM64_GROUP == 0 || CAM64_GROUP == (n))
#if CAM64_HAS(2)
#include "cam_ship.h"
#else
#define CAM64_MODES_SHIP(X)
#endif
#if CAM64_HAS(3)
#include "cam_plane.h"
#else
#define CAM64_MODES_PLANE(X)
#endif
#if CAM64_HAS(4)
#include "cam_weapon.h"
#else
#define CAM64_MODES_WEAPON(X)
#endif
#if CAM64_HAS(5)
#include "cam_movie.h"
#else
#define CAM64_MODES_MOVIE(X)
#endif
#if CAM64_HAS(6)
#include "cam_input.h"
#else
#define CAM64_MODES_INPUT(X)
#endif
#if CAM64_HAS(7)
#include "cam_free.h"
#else
#define CAM64_MODES_FREE(X)
#endif
#if CAM64_HAS(8)
#include "cam_view.h"
#else
#define CAM64_MODES_VIEW(X)
#endif

#define CAM64_MODES(X) \
    CAM64_MODES_SHIP(X) \
    CAM64_MODES_PLANE(X) \
    CAM64_MODES_WEAPON(X) \
    CAM64_MODES_MOVIE(X) \
    CAM64_MODES_INPUT(X) \
    CAM64_MODES_FREE(X) \
    CAM64_MODES_VIEW(X) \
    X(Orbit, 1, Orbit, OrbitIn, OrbitStep) \
    X(Fixed, 2, Orbit, OrbitIn, FixedStep)

namespace cam64 {

enum ModeId : uint32_t {
#define X(name, number, State, In, Step) kMode##name = number,
    CAM64_MODES(X)
#undef X
};
constexpr uint32_t kMaxState = 2048, kMaxIn = 4096;

// state and in as the mode's own structs; false = unknown mode
template <class World> bool Run(uint32_t mode, void* state, const void* in, World& world, Published& out) {
    switch (mode) {
#define X(name, number, State, In, Step) case number: \
        static_assert(sizeof(State) <= kMaxState && sizeof(In) <= kMaxIn, #name); \
        Step(*static_cast<State*>(state), *static_cast<const In*>(in), world, out); \
        return true;
    CAM64_MODES(X)
#undef X
    default: return false;
    }
}

}  // namespace cam64
