// effects_files_test.cpp - own/effects: curves, the text of particle files, systems, layers and emitters against the exe.
#include "effects_world.h"

namespace effects {
namespace {
void curves() {
    check("constructKeys", 0xAFBED0, 3, [](Run& run, Random&) { auto* k = fresh<CurveKeys>(); return say("%d ", run(0xAFBED0, k) == addressOf(k)) + show(*k) + say("room %d", k->keys.capacity); });
    check("startFlat", 0xAFC360, 50, [](Run& run, Random& r) { auto* k = fresh<CurveKeys>(); run(0xAFC360, k, {r.number(-200, 200), r.number(-200, 200)}); return show(*k); });
    check("readKeys", 0xAFC470, 300, [](Run& run, Random& r) {
        auto* k = fresh<CurveKeys>();
        run.prepare(0xAFBED0, k);
        run.prepare(0xAFC360, k, {0.0f, 0.0f});
        const bool answer = run(0xAFC470, k, {newLine(r.chance(5) ? "Linear 2 1 3 100 5" : r.chance(5) ? "Nothing 5" : curveText(r))}) & 0xFF;
        return say("%d ", answer) + (answer ? show(*k) : "");
    });
    check("makeCurve", 0xAFBF60, 300, [](Run& run, Random& r) { auto* c = x32::gp<Curve>(run(0xAFBF60, newKeys(run, r))); c->spread = 0; return show(c); });   // the caller sets the spread
    check("findPieces", 0xAFBF20, 100, [](Run& run, Random& r) {
        auto* k = newKeys(run, r);
        if (k->kind != Curve::kCubic) return std::string();
        run(0xAFBF20, k);
        std::string text;
        for (s32 i = 0; i + 1 < k->keys.count; ++i) text += about(k->keys[i].cubic) + about(k->keys[i].square) + about(k->keys[i].slope) + about(k->keys[i].start);
        return text;
    });
    check("findPiece", 0xAFB3A0, 200, [](Run& run, Random& r) {
        auto* k = fresh<CurveKey>(2);
        for (int i = 0; i < 2; ++i) k[i] = {r.number(1, 40) + 50 * i, r.number(-5, 5), {r.number(-9, -1), r.number(-9, 9)}, {r.number(1, 9), r.number(-9, 9)}, static_cast<CurveKey::Place>(r.below(3))};
        if (r.chance(10)) k[0].out.x = 0;
        if (r.chance(10)) k[1].in.x = 0;
        run(0xAFB3A0, k, {k + 1});
        return about(k->cubic) + about(k->square) + about(k->slope) + about(k->start);
    });
    check("constructKey", 0xAFB670, 2, [](Run& run, Random&) { auto* k = fresh<CurveKey>(); k->place = CurveKey::kLast; k->time = k->value = 5; run(0xAFB670, k); return about(k->time) + about(k->value) + say("%d", k->place); });
    check("setIncoming", 0xAFBC90, 60, [](Run& run, Random& r) { auto* d = fresh<float>(2); run(0xAFBC90, d, {r.number(-3, 3), r.number(-3, 3)}); return about(d[0]) + about(d[1]); });
    check("setOutgoing", 0xAFBD10, 60, [](Run& run, Random& r) { auto* d = fresh<float>(2); run(0xAFBD10, d, {r.number(-3, 3), r.number(-3, 3)}); return about(d[0]) + about(d[1]); });
    check("reserveKeys", 0xAFBDB0, 60, [](Run& run, Random& r) { auto* k = newKeys(run, r); run(0xAFBDB0, k, {r.below(90) - 9}); return show(*k) + say("room %d", k->keys.capacity); });
    check("copyKeys", 0xAFC1D0, 60, [](Run& run, Random& r) { auto *k = newKeys(run, r), *from = newKeys(run, r); k->kind = from->kind; run(0xAFC1D0, k, {from}); return show(*k) + say("room %d", k->keys.capacity); });
    check("insertKey", 0xAFC260, 200, [](Run& run, Random& r) {
        auto* k = newKeys(run, r);
        std::string text;
        for (int i = 0; i < 5; ++i) {
            auto* key = fresh<CurveKey>();
            *key = {r.chance(20) ? 100.0f : r.number(-5, 120), r.number(-5, 5), {1, 2}, {3, 4}, CurveKey::kMiddle};
            text += say("%d ", run(0xAFC260, k, {key}));
        }
        return text + show(*k) + say("room %d", k->keys.capacity);
    });
    check("firstValue", 0xAFC1B0, 30, [](Run& run, Random& r) { run(0xAFC1B0, newKeys(run, r)); return about(static_cast<float>(run.number)); });
    check("firstWhole", 0xAFC1C0, 30, [](Run& run, Random& r) { return say("%d", run(0xAFC1C0, newKeys(run, r))); });
    check("destroyKeys", 0xAF4060, 5, [](Run& run, Random& r) { run(0xAF4060, newKeys(run, r)); return std::string("done"); });
    check("highestValue", 0xB001A0, 300, [](Run& run, Random& r) { const Curve* c = newCurve(run, r); run(0xB001A0, c); return show(c) + about(static_cast<float>(run.number)); });
    check("highestOfPiece", 0xAFFE90, 300, [](Run& run, Random& r) {
        auto* p = fresh<CubicPiece>();
        *p = {r.number(0, 50), r.number(51, 100), 0, r.number(-0.001f, 0.001f), r.number(-0.05f, 0.05f), r.number(-1, 1), r.number(-9, 9)};
        run(0xAFFE90, p);
        return about(static_cast<float>(run.number));
    });
    check("appendCubic", 0xB000A0, 60, [](Run& run, Random& r) {
        auto* c = newCurve(run, r);
        if (c->kind != Curve::kCubic) return std::string();
        c->count = static_cast<u8>(r.below(c->room));
        auto* p = fresh<CubicPiece>();
        *p = {40, 60, 5, 1, 2, 3, 4};
        run(0xB000A0, c, {p});
        return show(c);
    });
    check("appendStraight", 0xB00120, 60, [](Run& run, Random& r) {
        auto* c = newCurve(run, r);
        if (c->kind != Curve::kStraight) return std::string();
        c->count = static_cast<u8>(r.below(c->room));
        auto* p = fresh<StraightPiece>();
        *p = {40, 60, 5, 1, 2};
        run(0xB00120, c, {p});
        return show(c);
    });
    check("constructCurve", 0xAFF9B0, 2, [](Run& run, Random&) { auto* c = fresh<u32>(3); c[0] = c[1] = c[2] = 0x55555555; const u32 answer = run(0xAFF9B0, c); return wordsOf(c, 0, 12) + say("%d", answer == addressOf(c)); });
    check("makeRoom", 0xAFFD70, 20, [](Run& run, Random& r) { auto* c = newCurve(run, r); run(0xAFFD70, c, {r.below(9) + 1}); return say("%d %d %d", c->count, c->room, c->kind); });
    check("destroyCurve", 0xAFFDF0, 20, [](Run& run, Random& r) { run(0xAFFDF0, newCurve(run, r)); return std::string("done"); });
    check("giveCurve", 0xB00090, 20, [](Run& run, Random& r) { Curve *a = newCurve(run, r), *b = newCurve(run, r); run(0xB00090, r.chance(50) ? a : b); return say("%d", run.prepare(0xB004A0, 0) == addressOf(a)); });
    check("takeCurve", 0xB004A0, 4, [](Run& run, Random&) {
        u32 first = run(0xB004A0, 0);
        std::string text;
        for (int i = 0; i < 300; ++i) { const u32 at = run(0xB004A0, 0); if (i % 50 < 3 && i < 126) text += say("%d ", at - first); }
        return text;
    });
    static u32 poolFunction;
    poolFunction = 0x9242F0;
    for (u32 f : {0x9242F0u, 0x924420u})
        check(f == 0x9242F0 ? "takeFrom" : "giveTo", f, 20, [f](Run& run, Random& r) {
            std::vector<u32> places;
            std::string text;
            for (int i = 0; i < 400; ++i) {
                if (places.empty() || r.chance(80)) places.push_back(run(0x9242F0, ::game::exe::var::effects::curvePool));
                else { const s32 n = r.below(static_cast<s32>(places.size())); run(0x924420, ::game::exe::var::effects::curvePool, {places[n]}); places.erase(places.begin() + n); }
                if (!places.empty()) text += say("%d ", x32::m32(places.back() + 12));
            }
            return text;
        });
    check("startSlots", 0x9236A0, 3, [](Run& run, Random& r) {                                                                     // the first 12 bytes of a place are left as they are
        auto* block = fresh<u8>(0x904);
        const u32 answer = run(0x9236A0, block, {r.below(9)});
        return wordsOf(block, 0, 0x900) + say("%d %d", *reinterpret_cast<u16*>(block + 0x900), answer == addressOf(block));
    });
}

void text() {
    const auto words = [](Random& r) { static const char* lines[] = {"", "one", "Param Size 10 Const 5", "a  b   c", "two words ", " 5 x", "-3.5e2", "12abc"}; return newLine(lines[r.below(8)]); };
    check("numberOf", 0xAEDF60, 30, [words](Run& run, Random& r) { run(0xAEDF60, words(r)); return about(static_cast<float>(run.number)); });
    check("countWords", 0xAF3E90, 40, [words](Run& run, Random& r) { return say("%d", run(0xAF3E90, words(r))); });
    check("destroyText", 0xAF5620, 3, [](Run& run, Random& r) { FileMaker m{r}; m.system(); TextFile* f = m.file(); f->name.assign("name"); run(0xAF5620, f); return std::string("done"); });
    check("countPictures", 0xAF3A20, 30, [](Run& run, Random& r) {
        static const char* names[] = {"smoke_a000.dds", "a_fire.dds", "x0000.dds", "000.dds", "ab000.tga", "no_dot000", "a.b000.dds"};
        return say("%d", run(0xAF3A20, newChars(names[r.below(7)])));
    });
    check("nameOfPicture", 0xAF3B50, 30, [](Run& run, Random& r) {
        static const char* names[] = {"smoke_a000.dds", "a_fire.dds", "x0000.dds", "0a0b0.dds", "ab000.tga", "a.b000.dds"};
        auto* to = fresh<String>();
        run(0xAF3B50, to, {r.below(120)}, newChars(names[r.below(6)]));
        return show(*to);
    });
}

void systems() {
    check("constructSystem", 0xAF45D0, 4, [](Run& run, Random&) { auto* s = static_cast<SystemKind*>(std::memset(static_cast<void*>(fresh<SystemKind>()), 0x55, sizeof(SystemKind))); run(0xAF45D0, s, {newText("name")}); return show(s); });
    check("readSystem", 0xAF4BA0, 150, [](Run& run, Random& r) {
        FileMaker m{r};
        if (r.chance(5)) m.line("SomethingElse");
        m.system();
        auto* s = fresh<SystemKind>();
        run.prepare(0xAF45D0, s, {newText("test")});
        TextFile* f = m.file();
        f->place = 5;
        const bool answer = run(0xAF4BA0, s, {f}) & 0xFF;
        return say("%d at %d ", answer, f->place) + show(s);
    });
    check("readBounds", 0xAF4700, 80, [](Run& run, Random& r) {
        FileMaker m{r};
        if (r.chance(50)) m.line("words here");
        m.bounds();
        SystemKind* s = newSystem(run, r);
        TextFile* f = m.file();
        run(0xAF4700, s, {f});
        return show(s) + say("%d", f->place);
    });
    const auto readNew = [](Run& run, Random& r) {
        FileMaker m{r};
        m.system();
        auto* s = fresh<SystemKind>();
        run.prepare(0xAF45D0, s, {newText("test")});
        run.prepare(0xAF4BA0, s, {m.file()});
        return s;
    };
    check("prepareSystem", 0xAF40E0, 20, [readNew](Run& run, Random& r) { auto* s = readNew(run, r); run(0xAF40E0, s); return show(s); });
    check("destroySystem", 0xAF4280, 40, [readNew](Run& run, Random& r) { auto* s = readNew(run, r); run(0xAF4280, s); return say("%d %d", s->emitterCount, s->layerCount); });
    check("copyBounds", 0xAF3F50, 5, [readNew](Run& run, Random& r) { auto* s = readNew(run, r); auto* out = fresh<float>(4); run(0xAF3F50, s, {out}); return about(out[0]) + about(out[1]) + about(out[2]) + about(out[3]); });
    check("findLayer", 0xAF4360, 40, [](Run& run, Random& r) {
        auto* s = newSystem(run, r);
        String* n = newText(r.chance(50) ? say("l%d", r.below(4)) : r.chance(50) ? "" : "L11");
        return say("%d", run(0xAF4360, s, {n->length, n->characters}));
    });
    check("constructLayer", 0xAFAB90, 4, [](Run& run, Random&) { auto* l = fresh<LayerKind>(); run(0xAFAB90, l, {newText("name"), 0x1000}); return show(l) + say("%X", l->system.address); });
    const auto layerOf = [](Run& run, Random& r) { auto* s = newSystem(run, r); s->layers[0]->material.assign("stuff"); return s->layers[0].get(); };
    check("destroyLayer", 0xAFAC50, 4, [layerOf](Run& run, Random& r) { run(0xAFAC50, layerOf(run, r)); return std::string("done"); });
    check("readLayer", 0xAFAD00, 80, [layerOf](Run& run, Random& r) { auto* l = layerOf(run, r); FileMaker m{r}; m.layer(1, false); TextFile* f = m.file(); run(0xAFAD00, l, {f}); return show(l) + say("%d", f->place); });
    check("visibleAt", 0xAFAA20, 300, [layerOf](Run& run, Random& r) {
        auto* l = layerOf(run, r);
        l->appearsAt = r.number(0, 50); l->appearsWithin = r.chance(20) ? 0 : r.number(0, 50);
        l->vanishesAt = r.number(100, 150); l->vanishesWithin = r.chance(20) ? 0 : r.number(0, 50);
        run(0xAFAA20, l, {r.chance(10) ? l->vanishesAt : r.number(-5, 210)});
        return about(static_cast<float>(run.number));
    });
    check("setLayerMaterial", 0xB075D0, 10, [layerOf](Run& run, Random& r) { auto* l = layerOf(run, r); String* n = newText(r.chance(30) ? "" : "other"); run(0xB075D0, l, {n->length, n->characters}); return show(l); });
}

struct EmitterTest { const char *constructName, *readName, *destroyName; u32 construct, read, destroy; };
constexpr EmitterTest kEmitters[] = {{"constructCone", "readCone", "", 0xB03940, 0xB03EC0, 0}, {"constructSphere", "readSphere", "destroySphere", 0xB02B90, 0xB02FD0, 0xB02C40},
    {"constructArea", "readArea", "destroyArea", 0xB01CB0, 0xB02210, 0xB01D60}};
EmitterKind* newEmitter(Run& run, Random& r, int kind) {
    auto* e = fresh<AreaKind>(2);
    run.prepare(kEmitters[kind].construct, e, {newText("emitter"), newSystem(run, r), 0, 0});
    return e;
}
EmitterKind* readEmitter(Run& run, Random& r, int kind) {
    EmitterKind* e = newEmitter(run, r, kind);
    FileMaker m{r};
    m.emitter(kind, 1, false);
    run.prepare(kEmitters[kind].read, e, {m.file()});
    return e;
}
void emitters() {
    for (int kind = 0; kind < 3; ++kind) {
        const EmitterTest& t = kEmitters[kind];
        check(t.constructName, t.construct, 4, [&t](Run& run, Random& r) { auto* e = fresh<AreaKind>(2); run(t.construct, e, {newText("emitter"), newSystem(run, r), 0x1000, r.below(3)}); return show(static_cast<EmitterKind*>(e)); });
        check(t.readName, t.read, 150, [&t, kind](Run& run, Random& r) {
            EmitterKind* e = newEmitter(run, r, kind);
            FileMaker m{r};
            m.emitter(kind, 1, false);
            TextFile* f = m.file();
            const bool answer = run(t.read, e, {f}) & 0xFF;
            return say("%d %d ", answer, f->place) + show(e) + show(e->system.get());
        });
        if (t.destroy) check(t.destroyName, t.destroy, 30, [&t, kind](Run& run, Random& r) { run(t.destroy, readEmitter(run, r, kind)); return std::string("done"); });
    }
    check("constructEmitter", 0xAFA280, 4, [](Run& run, Random& r) { auto* e = fresh<AreaKind>(2); run(0xAFA280, e, {newText("emitter"), newSystem(run, r), 0x1000, r.below(3)}); return show(static_cast<EmitterKind*>(e)); });
    check("destroyEmitter", 0xAFA100, 30, [](Run& run, Random& r) { run(0xAFA100, readEmitter(run, r, 1)); return std::string("done"); });
    check("readEmitterSwitch", 0xAFA650, 100, [](Run& run, Random& r) {
        EmitterKind* e = newEmitter(run, r, 1);
        static const char* lines[] = {"Looping 1", "Looping 0", "looping 5", "FollowDirection 2", "Stops 0", "PartEmissionType PerMeter", "EmitEmissionType PerMeter", "PartEmissionType What", "Lifetime 0 Const 5"};
        std::string text;
        for (int i = 0; i < 3; ++i) text += say("%d ", run(0xAFA650, e, {newLine(lines[r.below(9)])}) & 0xFF);
        return text + show(e) + say("%d", e->system->isLooping);
    });
    for (u32 f : {0xAFA370u, 0xAFA4E0u})
        check(f == 0xAFA370 ? "setParticlesPer" : "setEmittersPer", f, 20, [f](Run& run, Random& r) {
            EmitterKind* e = newEmitter(run, r, 0);
            e->particlesPer = e->emittersPer = r.chance(50) ? EmitterKind::kPerMeter : EmitterKind::kPerSecond;
            run(f, e, {newChars(r.chance(40) ? "persec" : r.chance(50) ? "PerMeter" : "x")});
            return show(e);
        });
    check("readEmitterCurve", 0xAF9D00, 100, [](Run& run, Random& r) {
        EmitterKind* e = newEmitter(run, r, 1);
        static const char* names[] = {"BornRatio", "Lifetime", "ParticleEmission", "EmitterEmission", "Speed", "VerticalSpeed", "InheritedSpeed", "WindSensitivity", "Radius"};
        Ref<const char>* name = newLine(names[r.below(9)]);
        const u32 answer = run(0xAF9D00, e, {name, newKeys(run, r), r.number(0, 60)}) & 0xFF;
        return say("%d ", answer) + show(e);
    });
    check("addEmitter", 0xAF9F00, 10, [](Run& run, Random& r) { EmitterKind *e = newEmitter(run, r, 1), *f = newEmitter(run, r, 2); f->share = r.number(0, 5); run(0xAF9F00, e, {r.chance(20) ? nullptr : f}); run(0xAF9F00, e, {f}); return show(e); });
    check("addParticle", 0xAF9F20, 10, [](Run& run, Random& r) {
        EmitterKind* e = newEmitter(run, r, 1);
        auto* p = fresh<SpriteKind>();
        run.prepare(0xB08830, p, {newText("p"), e->system, e});
        p->share = r.number(0, 5);
        run(0xAF9F20, e, {p});
        return show(e);
    });
    check("prepareEmitter", 0xAF9F50, 30, [](Run& run, Random& r) { EmitterKind* e = readEmitter(run, r, 1); run(0xAF9F50, e); return show(e) + show(e->system.get()); });
    check("createEmitter", 0xAF9FB0, 60, [](Run& run, Random& r) {
        static const char* names[] = {"ConeEmitter", "sphereemitter", "SmartAreaEmitter"};
        const int kind = r.below(3);
        FileMaker m{r};
        m.emitter(kind, 0, false);
        SystemKind* s = newSystem(run, r);
        return show(x32::gp<EmitterKind>(run(0xAF9FB0, newText(names[kind]), {s, 0, m.file()}, newText("name"))));
    });
}
Group g1("effect_curves", curves), g2("effect_text", text), g3("effect_systems", systems), g4("effect_emitters", emitters);
}  // namespace
}  // namespace effects
