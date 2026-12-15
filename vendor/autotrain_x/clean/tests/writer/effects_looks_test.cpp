// effects_looks_test.cpp - own/effects/particle_looks.cpp against the exe: the kinds of particles that are seen.
#include "effects_world.h"

namespace effects {
namespace {
struct KindTest { const char *constructName, *readName, *destroyName; u32 construct, read, destroy; };
constexpr KindTest kKinds[] = {{"constructSprite", "readSprite", "destroySprite", 0xB08830, 0xB08AC0, 0xB088B0}, {"constructAxial", "readAxial", "destroyAxial", 0xB058E0, 0xB064A0, 0xB05940},
    {"constructFloatingBase", "readFloating", "destroyFloating", 0xB076F0, 0xB07D60, 0xB07730}, {"constructObject", "readObject", "destroyObject", 0xAF89E0, 0xAF8BD0, 0xAF8A40},
    {"constructTracer", "readTracer", "destroyTracer", 0xB0A0B0, 0xB0AD50, 0xB0A4E0}};
EmitterKind* newEmitter(Run& run, Random& r) {
    auto* e = fresh<AreaKind>(2);
    run.prepare(0xB02B90, e, {newText("emitter"), newSystem(run, r), 0, 0});
    return e;
}
ParticleKind* newParticle(Run& run, Random& r, int kind) {
    EmitterKind* e = newEmitter(run, r);
    auto* p = fresh<TracerKind>();
    run.prepare(kKinds[kind].construct, p, {newText("particle"), e->system, e});
    return p;
}
const char* pick(Random& r, std::initializer_list<const char*> from) { return newChars(from.begin()[r.below(static_cast<s32>(from.size()))]); }

void kinds() {
    closeness = 2e-5f;                                                    // steep curves lose a few digits
    for (int kind = 0; kind < 5; ++kind) {
        const KindTest& t = kKinds[kind];
        check(t.constructName, t.construct, 4, [&t](Run& run, Random& r) { auto* p = fresh<TracerKind>(); run(t.construct, p, {newText("particle"), newSystem(run, r), 0x1000}); return show(p) + say("%X", p->emitter.address); });
        check(t.readName, t.read, 200, [&t, kind](Run& run, Random& r) {
            ParticleKind* p = newParticle(run, r, kind);
            p->hasLight = static_cast<u8>(r.below(2));
            FileMaker m{r};
            m.particle(kind, false);
            TextFile* f = m.file();
            const bool answer = run(t.read, p, {f}) & 0xFF;
            return say("%d %d ", answer, f->place) + show(p);
        });
        check(t.destroyName, t.destroy, 30, [&t, kind](Run& run, Random& r) {
            ParticleKind* p = newParticle(run, r, kind);
            FileMaker m{r};
            m.particle(kind, false);
            run.prepare(t.read, p, {m.file()});
            run(t.destroy, p);
            return std::string("done");
        });
    }
    check("constructFloating", 0xB00770, 3, [](Run& run, Random& r) { auto* p = fresh<TracerKind>(); run(0xB00770, p, {newText("particle"), newSystem(run, r), 0x1000}); return show(p); });
    check("constructParticle", 0xB01150, 3, [](Run& run, Random& r) { auto* p = fresh<TracerKind>(); run(0xB01150, p, {newText("particle"), newSystem(run, r), 0x1000}); return show(p); });
    check("destroyParticle", 0xB00FB0, 10, [](Run& run, Random& r) { run(0xB00FB0, newParticle(run, r, 0)); return std::string("done"); });
    check("createParticle", 0xB00CE0, 80, [](Run& run, Random& r) {
        static const char* types[] = {"SpriteParticle", "AxialParticle", "floatingparticle", "ObjectParticle", "TracerParticle"};
        const int kind = r.below(5);
        EmitterKind* e = newEmitter(run, r);
        FileMaker m{r};
        m.particle(kind, false);
        return show(x32::gp<ParticleKind>(run(0xB00CE0, newText(types[kind]), {e, m.file()}, newText("name"))));
    });
}

void parts() {
    check("readParticleSwitch", 0xB015C0, 200, [](Run& run, Random& r) {
        ParticleKind* p = newParticle(run, r, r.below(5));
        std::string text;
        for (int i = 0; i < 4; ++i)
            text += say("%d ", run(0xB015C0, p, {newLine(pick(r, {"Texture smoke_a000.dds", "Texture a_fire.dds", "texture fire.dds", "Layer L1", "Layer L9", "Shader Additive", "Shader x", "Stops 1", "RandomRotationDirection 1",
                "EmitLight 1", "Distort 1", "AnimOnOff 1", "AnimRndStartFrame 3", "AnimRandomPlay 1", "AnimLoop 0", "AnimFade 1", "Size 1", "Model x.mdl", "Distort 0"}))}) & 0xFF);
        return text + show(p);
    });
    check("loadPictures", 0xB01350, 80, [](Run& run, Random& r) {
        ParticleKind* p = newParticle(run, r, 0);
        p->firstPicture = r.below(5);
        p->lastPicture = r.below(7);
        const u32 answer = run(0xB01350, p, {r.chance(5) ? nullptr : pick(r, {"smoke_a000.dds", "a_fire.dds", "fire.dds", "ab000.dds", "", "a_b_c000.tga", "x000.dds"})}) & 0xFF;
        return say("%d ", answer) + show(p);
    });
    check("readParticleCurve", 0xB00980, 150, [](Run& run, Random& r) {
        ParticleKind* p = newParticle(run, r, 0);
        static const char* names[] = {"BornRatio", "Lifetime", "TerminateAfter", "Speed", "VerticalSpeed", "InheritedSpeed", "WindSensitivity", "Alpha", "Color_R", "Color_G", "Color_B", "AnimPlaySpeed", "AnimStartFrame",
            "AnimEndFrame", "Size"};
        Ref<const char>* name = newLine(names[r.below(15)]);
        const u32 answer = run(0xB00980, p, {name, newKeys(run, r), r.number(0, 60)}) & 0xFF;
        return say("%d ", answer) + show(p);
    });
    check("setSpriteSize", 0xB08870, 60, [](Run& run, Random& r) { ParticleKind* p = newParticle(run, r, 0); run(0xB08870, p, {r.chance(10) ? nullptr : newCurve(run, r)}); return show(p); });
    check("setObjectSize", 0xAF80F0, 60, [](Run& run, Random& r) { ParticleKind* p = newParticle(run, r, 3); run(0xAF80F0, p, {r.chance(10) ? nullptr : newCurve(run, r)}); return show(p); });
    for (u32 f : {0xB06210u, 0xB07C80u, 0xB089E0u})
        check("setShader", f, 10, [f](Run& run, Random& r) { ParticleKind* p = newParticle(run, r, 0); p->isAdditive = 5; run(f, p, {pick(r, {"ADDitive", "", "Blend"})}); return show(p); });
    for (u32 f : {0xB07660u, 0xB087B0u, 0xB0A000u})
        check("nameMaterial", f, 6, [f](Run& run, Random& r) { ParticleKind* p = newParticle(run, r, 0); p->layer = r.below(p->system->layerCount); run(f, p); return show(p->system.get()); });
    check("findAxis", 0xB05D00, 60, [](Run& run, Random& r) { auto* p = static_cast<AxialKind*>(newParticle(run, r, 1)); p->elevation = r.number(-180, 180); p->heading = r.number(-180, 180); run(0xB05D00, p); return show(p); });
    check("setAlignment", 0xB062F0, 30, [](Run& run, Random& r) { ParticleKind* p = newParticle(run, r, 1); run(0xB062F0, p, {pick(r, {"Center", "Bottom", "top", "Left", "Right", "Else", ""})}); return show(p); });
    check("limitPictures", 0xB00920, 40, [](Run& run, Random& r) {
        ParticleKind* p = newParticle(run, r, 1);
        p->pictures.count = r.below(9); p->firstPicture = r.below(9) - 1; p->lastPicture = r.below(9);
        run(0xB00920, p);
        return say("%d %d", p->firstPicture, p->lastPicture);
    });
    check("pictureNumber", 0xB06A90, 60, [](Run& run, Random& r) {       // before the first picture ours differs on purpose
        ParticleKind* p = newParticle(run, r, 1);
        p->firstPicture = r.below(4); p->lastPicture = p->firstPicture + r.below(6); p->picturesRepeat = static_cast<u8>(r.below(2));
        return say("%d", run(0xB06A90, p, {(p->picturesRepeat ? p->firstPicture : 0) + r.below(40)}));
    });
    check("loadModels", 0xAF9660, 40, [](Run& run, Random& r) {
        ParticleKind* p = newParticle(run, r, 3);
        run(0xAF9660, p, {pick(r, {"debris1.mdl", "models/part.mdl", "a/b01.mdl", "no_dot2", "x7.mdl", "part9.mdl"})});
        std::string text = show(p);
        for (auto& m : static_cast<ObjectKind*>(p)->models) ++m->users;                                                       // so that nobody deletes the stand-ins
        if (r.chance(30)) { run(0xAF9660, p, {newChars("b2.mdl")}); text += show(p); }
        return text;
    });
    check("forgetModels", 0xAF8940, 6, [](Run& run, Random& r) {
        auto* p = static_cast<ObjectKind*>(newParticle(run, r, 3));
        run.prepare(0xAF9660, p, {newChars("debris1.mdl")});
        auto* first = p->models[0].get();
        for (auto& m : p->models) ++m->users;
        run(0xAF8940, p);
        return show(p) + say("%d", first->users);
    });
    check("loadTracerPictures", 0xB0A920, 40, [](Run& run, Random& r) {
        auto* p = static_cast<TracerKind*>(newParticle(run, r, 4));
        for (int i = 0; i < 2; ++i) run(0xB0A920, p, {pick(r, {"smoke_a000.dds", "a_fire.dds", "fire.dds", "ab000.dds"})});
        return show(p) + say("room %d", p->pictureRoom);
    });
    const auto newPictures = [](Run& run, Random& r) {
        auto* a = fresh<Array<Picture>>();
        auto* one = fresh<Picture>();
        for (int i = r.below(5); i > 0; --i) { one->from.u = r.number(0, 1); run.prepare(0xB00EE0, a, {one}); }
        return a;
    };
    check("constructPicture", 0xB00880, 60, [](Run& run, Random& r) {
        auto* c = fresh<float>(4);
        for (int i = 0; i < 4; ++i) c[i] = r.chance(10) ? 0 : r.chance(10) ? r.number(-1e-6f, 1e-6f) : r.number(-2, 2);
        auto* p = fresh<Picture>();
        run(0xB00880, p, {c, c + 2});
        return wordsOf(p, 0, 0x18);
    });
    check("appendPicture", 0xB00EE0, 20, [newPictures](Run& run, Random& r) {
        auto* a = newPictures(run, r);
        auto* one = fresh<Picture>();
        one->from.u = 5;
        run(0xB00EE0, a, {one});
        std::string text = say("%d %d ", a->count, a->capacity);
        for (auto& p : *a) text += about(p.from.u);
        return text;
    });
    check("clearPictures", 0xB00F30, 6, [newPictures](Run& run, Random& r) { auto* a = newPictures(run, r); run(0xB00F30, a); return say("%d %d", a->count, a->capacity); });
    check("destroyPictures", 0xB00F70, 6, [newPictures](Run& run, Random& r) { auto* a = newPictures(run, r); run(0xB00F70, a); return say("%d", a->count); });
}
Group g1("effect_kinds", kinds), g2("effect_parts", parts);
}  // namespace
}  // namespace effects
