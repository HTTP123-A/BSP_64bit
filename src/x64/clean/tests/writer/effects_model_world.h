// effects_model_world.h - a made-up running particle system for the tests: model, layers, store and particles, with stand-ins for scene nodes, lights and chance.
#pragma once
#include "effects_world.h"
#include "../../own/effects/particle_model.h"

namespace effects {
std::string show(const Vec3& v);
std::string show(const Matrix& m);
std::string showFlight(const Particle& p);                                // without the fields that mean different things
std::string showPicture(const Particle& p);
std::string show(const FlyingEmitter& e);

struct ModelWorld {
    Run& run;
    Random& r;
    ParticleModel* model;
    Layer* layer;
    SystemKind* system;
    ModelWorld(Run& newRun, Random& random);
    Matrix matrix();                                                      // any turn and place
    Curve* positive(float low, float high);
    ParticleKind* kind(int shape);                                        // 0 sprite, 1 axial, 2 floating, 3 object, 4 tracer; all curves are there
    EmitterKind* emitterKind(int way);                                    // 0 cone, 1 sphere, 2 area
    Particle* particle(ParticleKind* of);
    FlyingEmitter* emitter(EmitterKind* of);
};
// a table of functions that write down their arguments: slot -> words
u32 noteTable(std::initializer_list<std::pair<int, x32::Fn>> slots);
}  // namespace effects
