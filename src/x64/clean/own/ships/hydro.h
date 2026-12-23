// hydro.h - what hydro.cpp (the water forces, steering and engine of a ship) and heel.cpp (how a ship leans) share.
//
//   One step of a ship (stepShip 0x825F20): the force function of its controller (slot 0: water, then the turn heel of a torpedo boat or the dive of a
//   submarine), then the engine (drive 0x92D300) and the rudder (applySteering 0x92E8C0). All of them are in hydro.cpp.
//   The controller is HullBody (ship_types.h); its physics body and the speeds and forces of that body are game::physics::Body / Motion.
#pragma once
#include "ship_calls.h"
#include "../physics/physics_types.h"
#include "../shared/vectors.h"
#include "ship_memory.h"
#include "sinking.h"

namespace ships::hydro {
using game::physics::Body; using game::physics::Motion; using game::Pose; using game::Turn;
using game::addressOf; using game::global; using game::u64;
using game::operator+; using game::operator-; using game::operator*; using game::operator+=; using game::cross;

// one point of the hull where the water pushes (class +0x52C .. +0x530, in the ship's own axes)
struct HullElement {
    float strength;                                                          // buoyancy per metre of depth
    float waterline, deck, keel;                                             // heights in the ship's axes: floats at waterline, under water from deck down to keel
    float unknown10, draught;
    Vec3 place;
};
static_assert(sizeof(HullElement) == 0x24);
struct HullList { union { FIELD(0x52C, Ref<HullElement>, first); FIELD(0x530, Ref<HullElement>, end); }; };         // of BuildingClass

// unit kinds of the class tables (Unit::is), besides those script::Kind names
constexpr Kind kDestroyer{7}, kCruiser{10}, kCargo{11}, kLandingShip{12}, kBattleship{13}, kTorpedoBoat{14};

inline Body* bodyOf(const HullBody* controller) { return static_cast<Body*>(controller->physics.get()); }
inline Motion* motionOf(const HullBody* controller) { return bodyOf(controller)->motion.get(); }
inline Ship* shipOf(const HullBody* controller) { return controller->ship.get(); }
s32 kindOf(Unit* unit);                                                      // the first of the kinds above (8 = submarine), 0 = none of them

// ---- the hull in the water during one step: what the heel laws need
struct HullInWater {
    const Pose* pose;                                                        // of the body
    Vec3 speed, spin;                                                        // at the start of the step
    float mass, length, width, seconds;
    bool isSubmarine;
    const HullElement* elements;
    const float* waterHeights;                                               // one per element
    s32 count;
    float meanAbove, meanHeight;                                             // of the elements: deck above the water (below 0: under it), deck - keel
    float floodList = 0.0f, floodTrim = 0.0f;                                // [sinking] physics=1: the list and trim the water stands the hull at (rad,
    bool hasFlood = false;                                                   // signs of sinking.h); heel2 uses them only when hasFlood
};

// ---- heel.cpp
// HEEL and WAVEROLL are patches of the exe file (patches/file_groups.tsv); their numbers are named there.
Vec3 oldHeel(const HullInWater& hull);                                       // the first heel law: the same for every ship, at most 15 degrees
Vec3 waveRoll(const HullInWater& hull, u32 phase, bool fadeUnderWater);      // rolling and pitching in the waves of the mission
float submergedShare(float meanAbove, float meanHeight);                     // of a submarine: 0 on the water .. 1 under it
struct HeelLaw { bool isOn, subFade; bool sea = false; };
const HeelLaw& heelLaw();                                                    // [heel] model=1: HEEL2; sub_waveroll=1: the wave roll of a diving submarine fades;
                                                                             // sea=1 (with model=1): heel2 rolls and pitches by sea_motion.h, waveRoll is not used
Vec3 heel2(HullBody* controller, Ship* ship, const HullInWater& hull);       // HEEL2: the lean of a real ship in a turn, by kind
const sinking::Settings& sinkingSettings();                                  // [sinking] of bsp_ultra.ini, read once; isOn = physics=1 and [heel] model=1
sinking::Kind sinkingKindOf(s32 unitKind, bool isSubmarine, float length);  // heel2's kind of a ship (unitKind = kindOf), as sinking.h counts them
void setHeelLawForTest(const HeelLaw& law);                                  // tests/ships/hydro_test.cpp: the exe has the first law
void startBowSprays(float now);                                                       // [heel] spray=1: the bow sprays heel2 asked for in the physics jobs, made on the
                                                                             // main step (scene/step_jobs.cpp, after the buoyancy step)

inline u32 simulationStep() { return static_cast<u32>(stepNumber()); }
}  // namespace ships::hydro
