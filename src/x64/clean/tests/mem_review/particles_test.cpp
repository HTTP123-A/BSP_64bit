// flags: -fno-sanitize=address -D_GLIBCXX_ASSERTIONS
// particles_test.cpp - particle files (.par) with a type or a curve that is spelt wrong or left out, a series of pictures that begins below 0 or runs backwards, and
// numbers of emitters and steps that are no numbers of such things (effects/particle_files.cpp, particle_looks.cpp, particle_kinds.h, sprite_jobs.h).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/effects/curve_pool.h"
namespace game { void* PlacePool::take(Handle*) { return x32::gp<void>(guest_test::take(16)); } bool PlacePool::give(void* p) { guest_test::give(u32(uintptr_t(p))); return true; } bool retire(uint32_t, uint32_t, const char*) { return true; } }   // the pool itself lives above 4 GB
namespace effects { EffectsOwner& effectsOwner() { alignas(EffectsOwner) static char room[sizeof(EffectsOwner)]; return *reinterpret_cast<EffectsOwner*>(room); } }
namespace ultra { int IniInt(const char*, const char*, int v) { return v; } float IniFloat(const char*, const char*, float v) { return v; } }
#define rows rows2
#define installed installed2
#include "../../own/effects/particle_text.cpp"
#undef rows
#undef installed
#define rows rows3
#define installed installed3
#include "../../own/effects/curves.cpp"
#undef rows
#undef installed
#define rows rows4
#define installed installed4
#include "../../own/effects/particle_files.cpp"
#undef rows
#undef installed
#define rows rows5
#define installed installed5
#define kDegree kDegree5
#define readKind readKind5
#define makeKind makeKind5
#define createKind createKind5
#define constructKind constructKind5
#include "../../own/effects/particle_looks.cpp"
#undef kDegree
#undef readKind
#undef makeKind
#undef createKind
#undef constructKind
#undef rows
#undef installed
namespace game { Turn turnFromAngles(float, float, float) { return {}; } }
namespace fn = ::game::exe::fn; namespace vt = ::game::exe::vtable; using namespace effects;
static SystemKind* read(const char* file) {
    guest_test::lenient = true;
    for (const auto [table, slot, row] : {std::array<u32, 3>{vt::EffectsCone, 5, 0xB03EC0}, {vt::EffectsSphere, 5, 0xB02FD0}, {vt::EffectsArea, 5, 0xB02210}, {vt::EffectsSprite, 2, 0xB08AC0}, {vt::EffectsAxial, 2, 0xB064A0}, {vt::EffectsFloating, 2, 0xB07D60}, {vt::EffectsObject, 2, 0xAF8BD0}, {vt::EffectsTracer, 2, 0xB0AD50}}) word(table + 4 * slot) = row;
    for (const u32 table : {vt::EffectsSprite, vt::EffectsAxial, vt::EffectsFloating, vt::EffectsObject, vt::EffectsTracer}) word(table + 12) = 0xB01000;
    for (const auto& r : effects::rows5) if (std::string(r.name) == "limitPictures") for (const u32 table : {vt::EffectsSprite, vt::EffectsAxial, vt::EffectsFloating, vt::EffectsObject, vt::EffectsTracer}) word(table + 12) = r.va;
    auto* text = x32::gp<TextFile>(block(sizeof(TextFile))); setRef(text->data, chars(guest_test::text(file))); text->bytes = text->end = s32(strlen(file));
    auto* system = x32::gp<SystemKind>(block(sizeof(SystemKind))); const OwnedString name("test"); system->construct(name); CHECK(system->read(*text)); return system;
}
TEST("a type nobody knows") {
    auto* s = read("ParticleSystem test\n{\nEmitter a ConeEmitter\n{\nEmitter b ConeEmiter\n{\nParam Lifetime 0 Const 3\n}\nParticle c SpritePartcle\n{\nParam Lifetime 0 Const 4\n}\nParam Lifetime 0 Const 5\nParticle d SpriteParticle\n{\n}\n}\nEmitter e Cone\n{\n}\n}\n");
    CHECK(s->emitterCount == 1); EmitterKind* a = s->emitters[0].get(); CHECK(a->emitterCount == 0); CHECK(a->particleCount == 1); CHECK(a->life->at(0) == 5);
}
template <class KIND> static void all(KIND* kind, std::initializer_list<Ref<Curve> KIND::*> places) { for (const auto place : places) { CHECK(bool(kind->*place)); if (kind->*place) CHECK(std::isfinite((kind->*place)->at(50))); } }
TEST("a kind without its curves") {
    auto* s = read("ParticleSystem test\n{\nEmitter a ConeEmitter\n{\nParticle b SpriteParticle\n{\nParam Colr_R 0 Const 1\n}\nParticle c AxialParticle\n{\n}\nParticle d FloatingParticle\n{\n}\nParticle e ObjectParticle\n{\n}\nParticle f TracerParticle\n{\n}\n}\nEmitter g SphereEmitter\n{\n}\nEmitter h SmartAreaEmitter\n{\n}\n}\n");
    CHECK(s->emitterCount == 3); for (s32 i = 0; i < 3; ++i) { EmitterKind* e = s->emitters[i].get(); all(e, {&EmitterKind::life, &EmitterKind::particleRate, &EmitterKind::emitterRate, &EmitterKind::speed, &EmitterKind::verticalSpeed, &EmitterKind::inheritedSpeed, &EmitterKind::wind}); CHECK(e->life->at(0) == 1); }
    EmitterKind* a = s->emitters[0].get(); all(static_cast<ConeKind*>(a), {&ConeKind::innerSpeed, &ConeKind::outerSpeed, &ConeKind::angle, &ConeKind::innerRadius, &ConeKind::outerRadius}); all(static_cast<SphereKind*>(s->emitters[1].get()), {&SphereKind::newSpeed, &SphereKind::innerRadius, &SphereKind::outerRadius}); all(static_cast<AreaKind*>(s->emitters[2].get()), {&AreaKind::newSpeed, &AreaKind::radius, &AreaKind::speedOverRadius, &AreaKind::angleOverRadius});
    CHECK(a->particleCount == 5); for (s32 i = 0; i < a->particleCount; ++i) { ParticleKind* p = a->particles[i].get(); all(p, {&ParticleKind::life, &ParticleKind::speed, &ParticleKind::verticalSpeed, &ParticleKind::wind, &ParticleKind::opacity, &ParticleKind::red, &ParticleKind::green, &ParticleKind::blue, &ParticleKind::pictureSpeed}); CHECK(p->opacity->at(0) == 1); CHECK(!p->inheritedSpeed); }
    all(static_cast<SpriteKind*>(a->particles[0].get()), {&SpriteKind::angle, &SpriteKind::turning, &SpriteKind::size}); all(static_cast<AxialKind*>(a->particles[1].get()), {&AxialKind::length, &AxialKind::width}); all(static_cast<FloatingKind*>(a->particles[2].get()), {&FloatingKind::angle, &FloatingKind::turning, &FloatingKind::size}); all(static_cast<ObjectKind*>(a->particles[3].get()), {&ObjectKind::turning, &ObjectKind::size});
    auto* f = static_cast<TracerKind*>(a->particles[4].get()); all(f, {&TracerKind::width, &TracerKind::widthSpeed, &TracerKind::widthSpeedAtEnd, &TracerKind::tileLength, &TracerKind::bulletRadius, &TracerKind::bulletFade}); for (const auto* colours : {&f->outer, &f->glow, &f->tail}) for (const auto& c : *colours) CHECK(bool(c)); CHECK(f->tileLength->at(0) == 1);
}
TEST("numbers that are none") {
    for (const auto [emitters, rate, wantedEmitters, wantedRate] : {std::array{-1, 0, 1, 1}, {0, -5, 1, 1}, {300, 60, 256, 60}, {12, 30, 12, 30}}) {
        auto* s = read(("ParticleSystem test\n{\nParam MaxEmitters 0 Const " + std::to_string(emitters) + "\nParam FrameRate 0 Const " + std::to_string(rate) + "\nEmitter a ConeEmitter\n{\nParticle b SpriteParticle\n{\nParam AnimStartFrame 0 Const -7\nParam AnimEndFrame 0 Const -3\n}\n}\n}\n").c_str());
        CHECK(s->mostEmitters == wantedEmitters); CHECK(s->stepsPerSecond == wantedRate); const ParticleKind* p = s->emitters[0]->particles[0].get(); CHECK(p->firstPicture == 0); CHECK(p->lastPicture == 0);
    }
}
