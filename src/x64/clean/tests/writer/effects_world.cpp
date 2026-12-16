// effects_world.cpp - see effects_world.h.
#include "effects_world.h"

namespace effects {
std::string show(const Curve* c) {
    if (!c) return "- ";
    if (c->kind == Curve::kConstant) return "const " + about(c->spread) + about(c->constant);
    std::string text = say("%d*%u/%u ", c->kind, c->count, c->room) + about(c->spread);
    const int words = c->kind == Curve::kStraight ? 5 : 7;
    for (int i = 0; i < c->count * words; ++i) text += about(c->piecesAs<float>()[i] + (i % words == 2 ? 1000.0f : 0.0f));          // the third is a difference of large numbers: only its absolute error counts
    return text;
}
std::string show(const CurveKeys& k) {
    std::string text = say("keys %d kind %d: ", k.keys.count, k.kind);
    for (const CurveKey& key : k.keys) {
        text += "[" + about(key.time) + about(key.value) + say("%d ", key.place);
        if (key.place != CurveKey::kFirst) text += about(key.in.x) + about(key.in.y);
        if (key.place != CurveKey::kLast) text += about(key.out.x) + about(key.out.y);
        text += "]";
    }
    return text;
}
static std::string curvesOf(const void* object, std::initializer_list<int> places) {
    std::string text;
    for (int at : places) text += show(reinterpret_cast<const Ref<Curve>*>(static_cast<const u8*>(object) + at)->get());
    return text;
}
std::string show(const ParticleKind* p) {
    if (!p) return "none ";
    std::string text = say("\n   particle %X users %d shape %d ", p->table, p->users, p->shape) + show(p->name) + about(p->longestLife) + about(p->share);
    text += say("%d%d frames %d %d ", p->stops, p->turnsEitherWay, p->firstPicture, p->lastPicture) + about(p->unknown58);
    text += say("%d%d%d%d%d%d%d layer %d %d add %d ", p->isAnimated, p->startsAnywhere, p->randomPictures, p->picturesRepeat, p->picturesFade, p->hasLight, p->distorts, p->layer, p->unknown78, p->isAdditive);
    text += curvesOf(p, {0x1C, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x40, 0x44, 0x48, 0x5C});
    for (const Picture& one : p->pictures) text += about(one.from.u) + about(one.from.v) + about(one.to.u) + about(one.to.v) + say("%X %X %X %X|", one.half[0], one.half[1], one.half[2], one.half[3]);
    if (p->table == ::game::exe::vtable::EffectsSprite || p->table == ::game::exe::vtable::SpriteBase) text += curvesOf(p, {0x80, 0x84, 0x88}) + about(static_cast<const SpriteKind*>(p)->largestSize);
    if (p->table == ::game::exe::vtable::EffectsFloating || p->table == ::game::exe::vtable::FloatingBase) text += curvesOf(p, {0x80, 0x84, 0x88});
    if (p->table == ::game::exe::vtable::EffectsAxial || p->table == ::game::exe::vtable::AxialBase) {
        const auto& a = *static_cast<const AxialKind*>(p);
        text += say("%d %d ", a.followsWay, a.alignment) + about(a.elevation) + about(a.heading) + about(a.axis) + curvesOf(p, {0x8C, 0x90});
    }
    if (p->table == ::game::exe::vtable::EffectsObject) {
        const auto& o = *static_cast<const ObjectKind*>(p);
        text += curvesOf(p, {0x80, 0x84}) + about(o.sizeAtStart) + say("models %d ", o.models.count);
    }
    if (p->table == ::game::exe::vtable::EffectsTracer) {
        const auto& t = *static_cast<const TracerKind*>(p);
        text += about(t.mostPieces) + about(t.shortestPiece) + about(t.pieceLife) + about(t.bulletLife) + about(t.tailLength) + say("%d head %X tail %X ", t.showsBullet, t.headPicture.address, t.tailPicture.address);
        for (u32 i = 0; i < t.pictureCount; ++i) text += say("%X ", t.pictureList.get()[i].address);
        text += curvesOf(p, {0x8C, 0x94, 0xB4, 0xB8, 0xBC, 0xC0, 0xC4, 0xC8, 0xCC, 0xD0, 0xD4, 0xD8, 0xDC, 0xE0, 0xE4});
    }
    return text;
}
std::string show(const EmitterKind* e) {
    if (!e) return "none ";
    std::string text = say("\n  emitter %X users %d ", e->table, e->users) + show(e->name) +
        say("%d %d %d %d per %d %d parent %d ", e->unknown14, e->restarts, e->stops, e->followsWay, e->particlesPer, e->emittersPer, e->parent.address != 0);
    text += about(e->share) + about(e->emitterShares) + about(e->particleShares) + curvesOf(e, {0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38});
    if (e->table == ::game::exe::vtable::EffectsCone) text += curvesOf(e, {0x80, 0x84, 0x88, 0x8C, 0x90});
    if (e->table == ::game::exe::vtable::EffectsSphere) text += curvesOf(e, {0x80, 0x84, 0x88});
    if (e->table == ::game::exe::vtable::EffectsArea) text += curvesOf(e, {0x80, 0x84, 0x88, 0x8C});
    for (s32 i = 0; i < e->emitterCount; ++i) text += show(e->emitters[i].get());
    for (s32 i = 0; i < e->particleCount; ++i) text += show(e->particles[i].get());
    return text;
}
std::string show(const LayerKind* l) {
    return say("\n  layer %X %d ", l->table, l->users) + show(l->name) + show(l->material) + say("most %d sort %d priority %d %d ", l->mostParticles, l->isSorted, l->priority, l->unknown2C) +
        about(l->appearsAt) + about(l->appearsWithin) + about(l->vanishesAt) + about(l->vanishesWithin);
}
std::string show(const SystemKind* s) {
    std::string text = say("system %X %d ", s->table, s->users) + show(s->name) + say("%d %d ", s->mostEmitters, s->stepsPerSecond) + about(s->largestParticle) + about(s->innerDistance) + about(s->outerDistance);
    text += say("%d%d%d%d%d%d%d ", s->isLocal, s->isFakeLocal, s->isLooping, s->isUnderWater, s->lightsPixels, s->isSoft, s->isReflected) + about(s->colourBurn) + about(s->centre) + about(s->radius) + about(s->extraRadius);
    for (s32 i = 0; i < s->layerCount; ++i) text += show(s->layers[i].get());
    for (s32 i = 0; i < s->emitterCount; ++i) text += show(s->emitters[i].get());
    return text;
}
std::string showPool() {
    auto& pool = global<Pool<PoolBlock<12, 128>>>(::game::exe::var::effects::curvePool);
    std::string text = say("pool %d first %d: ", pool.blocks.count, pool.firstWithSpace);
    for (auto& block : pool.blocks) text += say("%d ", block->freeCount);
    return text;
}

// ---- made-up files
std::string number(Random& r, float low, float high) { return say(r.chance(20) ? "%.0f" : r.chance(10) ? "%.3e" : "%.4f", r.number(low, high)); }
std::string curveText(Random& r) {
    const int count = 2 + r.below(4), kind = r.below(3);
    if (kind == 0) return "Const " + number(r, -3, 9);
    std::string text = say(kind == 1 ? "Linear %d" : "Hermite %d", count);
    for (int i = 0; i < count; ++i) {
        text += " " + (i == 0 ? std::string("0") : i == count - 1 ? std::string("100") : say("%.3f", 100.0f * i / (count - 1) + r.number(-5, 5))) + " " + number(r, -3, 9);
        if (kind == 2) text += " " + say("%.2f", r.number(-9, -1)) + " " + number(r, -4, 4) + " " + say("%.2f", r.number(1, 9)) + " " + number(r, -4, 4);
    }
    return text;
}
void FileMaker::particle(int kind, bool open) {
    static const char* names[] = {"SpriteParticle", "AxialParticle", "FloatingParticle", "ObjectParticle", "TracerParticle"};
    if (open) line(say("Particle P%d %s", r.below(100), names[kind]));
    line("{");
    if (r.chance(70)) line(say("Param Texture %s", r.chance(40) ? "smoke_a000.dds" : r.chance(50) ? "fire.dds" : "a_fire.dds"));
    if (r.chance(60)) line(r.chance(50) ? "Param Shader Additive" : "Param Shader Blend");
    if (r.chance(60)) line(say("Param Layer L%d", r.below(3)));
    for (const char* n : {"Stops", "RandomRotationDirection", "EmitLight", "Distort", "AnimOnOff", "AnimRndStartFrame", "AnimRandomPlay", "AnimLoop", "AnimFade"}) onOff(n);
    for (const char* n : {"Lifetime", "Speed", "VerticalSpeed", "InheritedSpeed", "WindSensitivity", "Alpha", "Color_R", "Color_G", "Color_B", "AnimPlaySpeed", "BornRatio", "TerminateAfter", "AnimStartFrame",
                          "AnimEndFrame", "NobodyKnowsThis"}) curve(n);
    if (kind == 0 || kind == 2) for (const char* n : {"InitialRotation", "RotationSpeed", "Size"}) curve(n);
    if (kind == 1) {
        onOff("FollowDirection");
        static const char* sides[] = {"Center", "Bottom", "top", "Left", "Right", "Else"};
        line(say("Param AxialScaleType %s", sides[r.below(6)]));
        for (const char* n : {"AngleElevation", "AngleHeading", "Length", "Width"}) curve(n);
    }
    if (kind == 3) {
        if (r.chance(60)) line(r.chance(50) ? "Param Model debris1.mdl" : "Param Model models/part.mdl");
        for (const char* n : {"RotationSpeed", "Size"}) curve(n);
    }
    if (kind == 4) {
        onOff("ShowBullet");
        line("Param BulletHeadTexture a_head.dds");
        line("Param BulletTailTexture a_tail_.dds");
        if (r.chance(70)) line(r.chance(50) ? "Param TracerTexture trail000.dds" : "Param TracerTexture a_bullet.dds");
        for (const char* n : {"MaxSegmentNum", "MinSegmentLength", "SegmentLifeTime", "BulletRadius", "BulletLifeTime", "BulletFadeBegin", "BulletTailLength", "OuterColor_R", "OuterColor_G", "OuterColor_B", "Glow_R",
                              "Glow_G", "Glow_B", "Tail_R", "Tail_G", "Tail_B", "Width", "TileLength", "WidthSpeed", "WidthSpeedEnd"}) curve(n);
    }
    line("}");
}
void FileMaker::emitter(int kind, int depth, bool open) {
    static const char* names[] = {"ConeEmitter", "SphereEmitter", "SmartAreaEmitter"};
    if (open) line(say("Emitter E%d %s", r.below(100), names[kind]));
    line("{");
    for (const char* n : {"Looping", "FollowDirection", "Stops"}) onOff(n);
    for (const char* n : {"PartEmissionType", "EmitEmissionType"}) if (r.chance(50)) line(say("Param %s %s", n, r.chance(50) ? "PerMeter" : r.chance(50) ? "PerSec" : "Never"));
    for (const char* n : {"BornRatio", "Lifetime", "ParticleEmission", "EmitterEmission", "Speed", "VerticalSpeed", "InheritedSpeed", "WindSensitivity"}) curve(n);
    static const std::vector<const char*> own[] = {{"InnerEmitSpeed", "OuterEmitSpeed", "MaxAngle", "InnerDistance", "OuterDistance"}, {"EmittedSpeed", "InnerRadius", "OuterRadius"},
        {"EmittedSpeed", "Radius", "RadiusSpeed", "RadiusAngle"}};
    for (const char* n : own[kind]) curve(n);
    for (int i = r.below(3); i > 0; --i) particle(r.below(5));
    if (depth > 0) for (int i = r.below(3); i > 0; --i) emitter(r.below(3), depth - 1);
    line("}");
}
void FileMaker::layer(int number, bool open) {
    if (open) line(say("Layer L%d", number));
    line("{");
    onOff("Sort");
    for (const char* n : {"MaxParticles", "RenderPriority", "LODFadeIn", "LODFadeInWidth", "LODFadeOut", "LODFadeOutWidth"}) curve(n);
    line("}");
}
void FileMaker::system() {
    line("ParticleSystem");
    line("{");
    for (const char* n : {"LocalSpace", "FakeLocalSpace", "UnderWater", "PerPixelNormal", "SoftParticle", "HasReflection"}) onOff(n);
    if (r.chance(50)) line("Param ColorBurn " + number(r, 0, 99));
    if (r.chance(50)) line("Param MaxParticleSize " + number(r, 0, 99));
    for (const char* n : {"MaxEmitters", "FrameRate", "LODInnerDistance", "LODOuterDistance"}) curve(n);
    for (int i = 0; i < 3; ++i) layer(i);
    for (int i = r.below(3); i >= 0; --i) emitter(r.below(3), 1);
    line("}");
    bounds();
}
void FileMaker::bounds() {
    if (r.chance(80)) line("BoundSphere");
    line("{");
    if (r.chance(80)) line("Param Coords " + number(r, -9, 9) + " " + number(r, -9, 9) + " " + number(r, -9, 9) + " " + number(r, 0, 9) + " " + number(r, 0, 9));
    line("}");
}
TextFile* FileMaker::file() {
    auto* f = fresh<TextFile>();
    f->bytes = f->end = static_cast<s32>(text.size());
    setRef(f->data, static_cast<char*>(std::memcpy(fresh<char>(f->end + 1), text.data(), text.size())));
    return f;
}
SystemKind* newSystem(Run& run, Random& r) {
    auto* s = fresh<SystemKind>();
    run.prepare(0xAF45D0, s, {newText("test")});
    for (int i = 0; i < 3; ++i) {
        auto* l = fresh<LayerKind>();
        run.prepare(0xAFAB90, l, {newText(say("L%d", i)), s});
        setRef(s->layers[i], l);
    }
    s->layerCount = 1 + r.below(3);
    return s;
}
CurveKeys* newKeys(Run& run, Random& r) {
    auto* k = fresh<CurveKeys>();
    run.prepare(0xAFBED0, k);
    run.prepare(0xAFC360, k, {0.0f, 0.0f});
    run.prepare(0xAFC470, k, {newLine(curveText(r))});
    return k;
}
Curve* newCurve(Run& run, Random& r) {
    auto* c = x32::gp<Curve>(run.prepare(0xAFBF60, newKeys(run, r)));
    c->spread = r.chance(30) ? 0.0f : r.number(0, 20);
    return c;
}
void check(const char* name, u32 function, int rounds, Make make) {
    compare(name, function, rounds, [make](Run& run, Random& r) {
        prepareWorld(r);
        const std::string text = make(run, r);
        return text + showPool() + notesOfCase + say(" texture %u", loadedTexture[1]);
    });
}
}  // namespace effects
