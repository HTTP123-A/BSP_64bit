// particle_tracers.cpp - how a tracer begins: a bullet with a glowing tail, chosen by chance from what its kind allows.
#include "particle_model.h"

namespace effects {
void TraceLook::construct() {
    std::memset(static_cast<void*>(this), 0, sizeof(*this));
    table = exe::vtable::TraceLook;
    picturesRepeat = 1;
    pictureSpeed = 1.0f;
    width = 0.1f;
    mostPieces = 3;
    pieceLife = 3.40282347e38f;
    tileLength = 10.0f;
}
void TraceLook::setPictures(const u32* from, u32 count) {
    release(pictures.get());
    auto* own = static_cast<u32*>(allocate(count * sizeof(u32)));
    std::copy_n(from, count, own);
    setRef(pictures, own);
    pictureCount = pictureRoom = count;
}

namespace {
struct Chance { float red, green, blue; };
u32 colourAtStart(const Ref<Curve> (&curves)[3], Chance chance) {
    const auto byteOf = [](const Ref<Curve>& curve, float factor) { return static_cast<u32>(std::clamp(curve->at(0.0f) * factor * 255.0f, 0.0f, 255.0f)); };
    return 0xFF000000 | byteOf(curves[0], chance.red) << 16 | byteOf(curves[1], chance.green) << 8 | byteOf(curves[2], chance.blue);
}
u32 randomColour(const Ref<Curve> (&curves)[3]) {                         // the order in which the game asks for its random numbers: blue, green, red
    Chance chance;
    chance.blue = randomFactor(curves[2].get());
    chance.green = randomFactor(curves[1].get());
    chance.red = randomFactor(curves[0].get());
    return colourAtStart(curves, chance);
}
TraceLook* newLook(const TracerKind& kind) {
    auto* look = static_cast<TraceLook*>(allocate(sizeof(TraceLook)));
    const TracerResources& shared = *call<TracerResources*>(exe::fn::effects::tracerResourcesOf, 0);
    look->construct();
    look->width = randomValue(kind.width.get());
    look->widthSpeed = randomValue(kind.widthSpeed.get());
    look->widthSpeedAtEnd = randomValue(kind.widthSpeedAtEnd.get());
    look->mostPieces = static_cast<s32>(kind.mostPieces);
    look->shortestPiece = kind.shortestPiece;
    look->pieceLife = kind.pieceLife;
    static_cast<Counted<CountedObject>&>(look->material).set(shared.material.get());
    static_cast<Counted<CountedObject>&>(look->drawing).set(shared.drawing.get());
    look->outerColour = randomColour(kind.outer);
    if (kind.pictureCount) look->setPictures(&kind.pictureList->address, kind.pictureCount);
    else look->setPictures(&shared.trail.address, 1);
    look->isAnimated = kind.isAnimated;
    look->picturesRepeat = kind.picturesRepeat;
    look->firstPicture = kind.firstPicture;
    look->lastPicture = kind.lastPicture;
    look->pictureSpeed = kind.pictureSpeed->at(0.0f);
    look->showsBullet = kind.showsBullet;
    look->headPicture = kind.headPicture ? kind.headPicture.address : shared.glow.address;
    look->tailPicture = kind.tailPicture ? kind.tailPicture.address : shared.bullet.address;
    look->tailColour = randomColour(kind.tail);
    look->glowColour = randomColour(kind.glow);
    look->tailLength = kind.tailLength;
    look->bulletRadius = randomValue(kind.bulletRadius.get());
    look->bulletLife = kind.bulletLife;
    look->tileLength = kind.tileLength->at(0.0f);
    look->bulletFade = randomValue(kind.bulletFade.get());
    look->untilFade = look->bulletLife - look->bulletFade;
    return look;
}
Trace* newTrace() {
    void* memory = call<void*>(exe::fn::effects::newTrace, 0);
    if (!memory) return nullptr;
    const OwnedString name("Traceline");
    call(exe::fn::effects::traceConstruct, memory, {&name});
    *static_cast<u32*>(memory) = exe::vtable::EffectsTrace;
    return static_cast<Trace*>(memory);
}
void beginTracer(TracerKind* kind, Particle* p, FlyingEmitter* from) {
    constexpr int kShow = 23, kMove = 10;
    const SystemKind& system = *kind->system.get();
    if (kind->hasLight) setRef(p->light, newLight(system));
    p->life = randomValue(kind->life.get());
    p->angle = randomBetween(0.0f, kFullTurn);
    p->direction = p->direction * randomFactor(kind->speed.get());
    p->verticalShare = randomFactor(kind->verticalSpeed.get());
    p->windShare = randomFactor(kind->wind.get());
    TraceLook* look = newLook(*kind);
    setRef(p->bullet, reinterpret_cast<CountedObject*>(look));
    setRef(p->trace, newTrace());
    if (p->trace) callVirtual(p->trace.get(), kShow, {look, from->model->root});
    Matrix space = Matrix::of({{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}, {0, 0, 0}});
    if (!system.isLocal && !system.isFakeLocal) space = from->space();
    callVirtual(kind, kMove, {p, 0.0f, 0, &space, 0.0f});
}
x32::Rep rows[] = {{0xB0B6A0, "particle_tracers", "beginTracer", GAME_MEMBER(beginTracer)}};
const bool installed = install(rows);
}  // namespace
}  // namespace effects
