// particle_files.cpp - reading of a particle file: the system, its layers, and the emitters in each other. The words of the files are explained in particle_kinds.h.
#include "particle_kinds.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
template <class KIND> KIND* newKind(u32 bytes = sizeof(KIND)) { return static_cast<KIND*>(std::memset(allocate(bytes), 0, bytes)); }
void letGo(CountedObject* object) { if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->users)) == 0) callVirtual(object, 0); }
void end(CountedObject* object) { call(exe::fn::counted::end, object); }

constexpr CurveName<EmitterKind> kEmitterCurves[] = {
    {"Lifetime", &EmitterKind::life}, {"ParticleEmission", &EmitterKind::particleRate}, {"EmitterEmission", &EmitterKind::emitterRate}, {"Speed", &EmitterKind::speed},
    {"VerticalSpeed", &EmitterKind::verticalSpeed}, {"InheritedSpeed", &EmitterKind::inheritedSpeed}, {"WindSensitivity", &EmitterKind::wind}};
constexpr CurveName<ConeKind> kConeCurves[] = {{"InnerEmitSpeed", &ConeKind::innerSpeed}, {"OuterEmitSpeed", &ConeKind::outerSpeed}, {"MaxAngle", &ConeKind::angle},
    {"InnerDistance", &ConeKind::innerRadius}, {"OuterDistance", &ConeKind::outerRadius}};
constexpr CurveName<SphereKind> kSphereCurves[] = {{"EmittedSpeed", &SphereKind::newSpeed}, {"InnerRadius", &SphereKind::innerRadius}, {"OuterRadius", &SphereKind::outerRadius}};
constexpr CurveName<AreaKind> kAreaCurves[] = {{"EmittedSpeed", &AreaKind::newSpeed}, {"Radius", &AreaKind::radius}, {"RadiusSpeed", &AreaKind::speedOverRadius},
    {"RadiusAngle", &AreaKind::angleOverRadius}};

EmitterKind::Per perOf(const Word& word, EmitterKind::Per before) {
    return word.is("PerSec") ? EmitterKind::kPerSecond : word.is("PerMeter") ? EmitterKind::kPerMeter : before;
}
}  // namespace

Curve* makeCurve(CurveKeys& keys, float spread) {
    Curve* curve = keys.makeCurve();
    curve->spread = spread;
    return curve;
}

// ---- system
void SystemKind::construct(const String& newName) {
    table = exe::vtable::EffectsSystem;
    users = 1;
    name.construct(newName.view());
    emitterCount = layerCount = 0;
    mostEmitters = 1;
    stepsPerSecond = 30;
    largestParticle = 100.0f;
    innerDistance = outerDistance = 3000.0f;
    colourBurn = 60.0f;
    isLocal = isFakeLocal = isLooping = isUnderWater = lightsPixels = isSoft = isReflected = 0;
    centre = {0.0f, 0.0f, 0.0f};
    radius = extraRadius = 0.0f;
}
void SystemKind::destroy() {
    table = exe::vtable::EffectsSystem;
    for (s32 i = 0; i < emitterCount; ++i) letGo(emitters[i].get());
    for (s32 i = 0; i < layerCount; ++i) letGo(layers[i].get());
    emitterCount = layerCount = 0;
    name.destroy();
    end(this);
}
void SystemKind::readParam(const Param& param) {
    const Word value = param.value();
    if (param.is("LocalSpace")) isLocal = value.isOn();
    else if (param.is("FakeLocalSpace")) isFakeLocal = value.isOn();
    else if (param.is("UnderWater")) isUnderWater = value.isOn();
    else if (param.is("ColorBurn")) colourBurn = value.number();
    else if (param.is("PerPixelNormal")) lightsPixels = 0;                // switched off by the makers of the game
    else if (param.is("SoftParticle")) isSoft = value.isOn();
    else if (param.is("HasReflection")) isReflected = value.isOn();
    else if (param.is("MaxParticleSize")) largestParticle = value.number();
    else {
        const CurveParam curve(param.words);
        if (param.is("MaxEmitters")) mostEmitters = curve.firstWhole();
        else if (param.is("FrameRate")) stepsPerSecond = curve.firstWhole();
        else if (param.is("LODInnerDistance")) innerDistance = curve.first();
        else if (param.is("LODOuterDistance")) outerDistance = curve.first();
    }
}
bool SystemKind::read(TextFile& file) {
    file.rewind();
    Line line;
    if (!file.next(line) || !Words(line.text)[0].is("ParticleSystem")) return false;
    file.readBlock([&](const Words& words) {
        const Word what = words[0];
        if (what.is("Param")) readParam(Param(words));
        else if (what.is("Emitter")) {
            EmitterKind* emitter = createEmitter(OwnedString(words[1].text), OwnedString(words[std::max(words.count() - 1, 0)].text), this, nullptr, file);
            if (!emitter) return;
            if (emitterCount < kMostEmitters) setRef(emitters[emitterCount++], emitter);
            else letGo(emitter);                                          // the game wrote over the next fields
        } else if (what.is("Layer")) {
            auto* layer = newKind<LayerKind>();
            layer->construct(OwnedString(words[1].text), this);
            layer->read(file);
            if (layerCount < kMostLayers) setRef(layers[layerCount++], layer);
            else letGo(layer);
        }
    });
    readBounds(file);
    prepare();
    return true;
}
void SystemKind::readBounds(TextFile& file) {
    Line line;
    while (file.next(line) && line.text[0] != 0 && !Words(line.text)[0].is("BoundSphere")) {}
    file.readBlock([&](const Words& words) {
        if (!words[0].is("Param") || !words[1].is("Coords")) return;
        centre = {words[2].number(), words[3].number(), words[4].number()};
        radius = words[5].number();
        extraRadius = words[6].number();
    });
}
void SystemKind::prepare() { for (s32 i = 0; i < emitterCount; ++i) emitters[i]->prepare(); }
s32 SystemKind::findLayer(const char* wanted, s32 length) const {        // as AF4360: the same length, then the texts without case (_stricmp; a null text is never equal)
    for (s32 i = 0; i < layerCount; ++i) {
        const String& name = layers[i]->name;
        const char* own = name.characters.get();
        if (name.length == length && (length == 0 || (own && wanted && compareNames(own, wanted) == 0))) return i;
    }
    return 0;
}

// ---- layer
void LayerKind::construct(const String& newName, SystemKind* owner) {
    table = exe::vtable::EffectsLayer;
    users = 1;
    name.construct(newName.view());
    material.construct();
    setRef(system, owner);
    unknown2C = 1;
    appearsAt = appearsWithin = vanishesWithin = 0.0f;
    vanishesAt = 5000.0f;
}
void LayerKind::destroy() {
    table = exe::vtable::EffectsLayer;
    material.destroy();
    name.destroy();
    end(this);
}
void LayerKind::read(TextFile& file) {
    file.readBlock([&](const Words& words) {
        if (!words[0].is("Param")) return;
        const Param param(words);
        if (param.is("Sort")) { isSorted = param.value().isOn(); return; }
        const CurveParam curve(words);
        if (param.is("MaxParticles")) mostParticles = curve.firstWhole();
        else if (param.is("RenderPriority")) priority = curve.firstWhole();
        else if (param.is("LODFadeIn")) appearsAt = curve.first();
        else if (param.is("LODFadeInWidth")) appearsWithin = curve.first();
        else if (param.is("LODFadeOut")) vanishesAt = curve.first();
        else if (param.is("LODFadeOutWidth")) vanishesWithin = curve.first();
    });
}
float LayerKind::visibleAt(float distance) const {
    if (distance <= appearsAt || distance >= vanishesAt + vanishesWithin) return 0.0f;
    if (distance < appearsAt + appearsWithin) return (distance - appearsAt) / appearsWithin;
    if (distance > vanishesAt) return std::clamp(1.0f - (distance - vanishesAt) / vanishesWithin, 0.0f, 1.0f);
    return 1.0f;
}

// ---- emitters
void EmitterKind::construct(const String& newName, SystemKind* owner, EmitterKind* from, u8 flag) {
    table = exe::vtable::EffectsEmitter;
    users = 1;
    name.construct(newName.view());
    setRef(system, owner);
    setRef(parent, from);
    unknown14 = flag;
    restarts = followsWay = 0;
    stops = isListed = 1;
    for (const CurveName<EmitterKind>& c : kEmitterCurves) (this->*c.place).address = 0;
    emitterCount = particleCount = 0;
    emitterShares = particleShares = 0.0f;
}
void EmitterKind::destroy() {
    table = exe::vtable::EffectsEmitter;
    endCurves(this, kEmitterCurves);
    for (s32 i = 0; i < emitterCount; ++i) letGo(emitters[i].get());
    for (s32 i = 0; i < particleCount; ++i) letGo(particles[i].get());
    name.destroy();
    end(this);
}
void EmitterKind::add(EmitterKind* kind) {
    if (!kind) return;
    // overflow guard (the one deliberate difference of 0xAF9F00): the exe stores emitters[emitterCount] with no check. The array has 4 slots
    // (+3Ch..+48h); a 5th store lands on emitterCount (+4Ch) itself, a 6th on emitterShares, then on particles[]: the list is then garbage.
    // A file with up to 4 child emitters (all the shipped ones) gives the same result as the exe.
    if (emitterCount >= kMostEmitters) { letGo(kind); return; }
    emitterShares += kind->share;
    setRef(emitters[emitterCount++], kind);
}
void EmitterKind::add(ParticleKind* kind) {
    if (!kind) return;
    if (particleCount >= kMostParticles) { letGo(kind); return; }       // the same guard: 5 slots (+54h..+64h), the 6th store would land on particleCount
    particleShares += kind->share;
    setRef(particles[particleCount++], kind);
}
void EmitterKind::prepare() {
    for (s32 i = 0; i < emitterCount; ++i) emitters[i]->prepare();
    for (s32 i = 0; i < particleCount; ++i) {
        callVirtual(particles[i].get(), 5);                               // tells the layer its material
        callVirtual(particles[i].get(), 3);                               // limitPictures
    }
}
bool EmitterKind::readSwitch(const char* text) {
    const Words words(text);
    const Word name = words[0], value = words[1];
    if (name.is("PartEmissionType")) particlesPer = perOf(value, particlesPer);
    else if (name.is("EmitEmissionType")) emittersPer = perOf(value, emittersPer);
    else if (name.is("Looping")) {
        restarts = value.isOn();
        if (restarts) system->isLooping = 1;
    } else if (name.is("FollowDirection")) followsWay = value.isOn();
    else if (name.is("Stops")) stops = value.isOn();
    else return false;
    return true;
}
bool EmitterKind::readCurve(const char* param, CurveKeys& keys, float spread) {
    if (compareNames(param, "BornRatio") == 0) { share = keys.first(); return true; }
    return takeCurve(this, kEmitterCurves, param, keys, spread);
}
void EmitterKind::readBlock(TextFile& file, void* kind, bool (*readOwn)(void*, const char*, CurveKeys&, float)) {
    file.readBlock([&](const Words& words) {
        const Word what = words[0];
        if (what.is("Param")) {
            const Param param(words);
            if (readSwitch(param.text())) return;
            CurveParam curve(words);
            if (!readCurve(param.name.text, curve.keys, curve.spread)) readOwn(kind, param.name.text, curve.keys, curve.spread);
        } else if (what.is("Emitter")) add(createEmitter(OwnedString(words[1].text), OwnedString(words[2].text), system.get(), this, file));
        else if (what.is("Particle")) add(createParticle(OwnedString(words[1].text), OwnedString(words[2].text), this, file));
    });
}

// ---- the three ways to set particles free
namespace {
template <class KIND> struct Description;
template <> struct Description<ConeKind> { static constexpr u32 table() { return exe::vtable::EffectsCone; } static constexpr const auto& kCurves = kConeCurves; };
template <> struct Description<SphereKind> { static constexpr u32 table() { return exe::vtable::EffectsSphere; } static constexpr const auto& kCurves = kSphereCurves; };
template <> struct Description<AreaKind> { static constexpr u32 table() { return exe::vtable::EffectsArea; } static constexpr const auto& kCurves = kAreaCurves; };

template <class KIND> KIND* constructKind(KIND* kind, const String* name, SystemKind* system, EmitterKind* parent, u8 flag) {
    kind->construct(*name, system, parent, flag);
    kind->table = Description<KIND>::table();
    for (const CurveName<KIND>& c : Description<KIND>::kCurves) (kind->*c.place).address = 0;
    return kind;
}
template <class KIND> void destroyKind(KIND* kind) {
    kind->table = Description<KIND>::table();
    endCurves(kind, Description<KIND>::kCurves);
    kind->destroy();
}
template <class KIND> bool readOwnCurve(void* kind, const char* name, CurveKeys& keys, float spread) {
    return takeCurve(static_cast<KIND*>(kind), Description<KIND>::kCurves, name, keys, spread);
}
template <class KIND> bool readKind(KIND* kind, TextFile* file) {
    kind->readBlock(*file, kind, readOwnCurve<KIND>);
    return true;
}
template <class KIND> EmitterKind* makeKind(const String& name, SystemKind* system, EmitterKind* parent) { return constructKind(newKind<KIND>(), &name, system, parent, 0); }
}  // namespace

EmitterKind* createEmitter(const String& name, const String& type, SystemKind* system, EmitterKind* parent, TextFile& file) {
    EmitterKind* kind = sameName(type, "ConeEmitter") ? makeKind<ConeKind>(name, system, parent)
        : sameName(type, "SphereEmitter") ? makeKind<SphereKind>(name, system, parent)
        : sameName(type, "SmartAreaEmitter") ? makeKind<AreaKind>(name, system, parent)
        : parent;                                                         // a type nobody knows: as AF9FB0, the parent reads the block and is the answer
    if (!kind) { file.skipBlock(); return nullptr; }                      // no parent either: the game crashed
    callVirtual(kind, 5, {&file});
    return kind;
}

// ---- the functions of the game
namespace {
SystemKind* constructSystem(SystemKind* system, const String* name) { system->construct(*name); return system; }
void destroySystem(SystemKind* system) { system->destroy(); }
bool readSystem(SystemKind* system, TextFile* file) { return system->read(*file); }
void readSystemBounds(SystemKind* system, TextFile* file) { system->readBounds(*file); }
void prepareSystem(SystemKind* system) { system->prepare(); }
struct FullSphere { Vec3 centre; float radius; };
FullSphere* copyBounds(const SystemKind* system, FullSphere* to) { *to = {system->centre, system->radius + system->extraRadius}; return to; }
s32 findLayer(const SystemKind* system, String& name) {
    const s32 number = system->findLayer(name.characters.get(), name.length);
    name.destroy();
    return number;
}
LayerKind* constructLayer(LayerKind* layer, const String* name, SystemKind* system) { layer->construct(*name, system); return layer; }
void destroyLayer(LayerKind* layer) { layer->destroy(); }
bool readLayer(LayerKind* layer, TextFile* file) { layer->read(*file); return true; }
void setLayerMaterial(LayerKind* layer, String& name) {
    layer->material.assign(name.view());
    name.destroy();
}
float visibleAt(const LayerKind* layer, float distance) { return layer->visibleAt(distance); }
EmitterKind* constructEmitter(EmitterKind* emitter, const String* name, SystemKind* system, EmitterKind* parent, u8 flag) {
    emitter->construct(*name, system, parent, flag);
    return emitter;
}
void destroyEmitter(EmitterKind* emitter) { emitter->destroy(); }
void addEmitter(EmitterKind* emitter, EmitterKind* kind) { emitter->add(kind); }
ParticleKind* addParticle(EmitterKind* emitter, ParticleKind* kind) {   // 0xAF9F20 answers the last particle kind of the list (eax)
    emitter->add(kind);
    return emitter->particleCount > 0 ? emitter->particles[emitter->particleCount - 1].get() : nullptr;
}
void prepareEmitter(EmitterKind* emitter) { emitter->prepare(); }
bool readEmitterSwitch(EmitterKind* emitter, const Ref<const char>* line) { return emitter->readSwitch(line->get()); }
bool readEmitterCurve(EmitterKind* emitter, const Ref<const char>* name, CurveKeys* keys, float percent) { return emitter->readCurve(name->get(), *keys, percent * 0.01f); }
void setParticlesPer(EmitterKind* emitter, const char* word) { emitter->particlesPer = perOf(Words(word)[0], emitter->particlesPer); }
void setEmittersPer(EmitterKind* emitter, const char* word) { emitter->emittersPer = perOf(Words(word)[0], emitter->emittersPer); }
EmitterKind* createKind(const String* type, const String* name, SystemKind* system, EmitterKind* parent, TextFile* file) { return createEmitter(*name, *type, system, parent, *file); }

x32::Rep rows[] = {
    {0xAF3F50, "particle_files", "copyBounds", GAME_MEMBER(copyBounds)},
    {0xAF40E0, "particle_files", "prepareSystem", GAME_MEMBER(prepareSystem)},
    {0xAF4280, "particle_files", "destroySystem", GAME_MEMBER(destroySystem)},
    {0xAF4360, "particle_files", "findLayer", GAME_MEMBER(findLayer)},
    {0xAF45D0, "particle_files", "constructSystem", GAME_MEMBER(constructSystem)},
    {0xAF4700, "particle_files", "readBounds", GAME_MEMBER(readSystemBounds)},
    {0xAF4BA0, "particle_files", "readSystem", GAME_MEMBER(readSystem)},
    {0xAF9D00, "particle_files", "readEmitterCurve", GAME_MEMBER(readEmitterCurve)},
    {0xAF9F00, "particle_files", "addEmitter", GAME_MEMBER(addEmitter)},
    {0xAF9F20, "particle_files", "addParticle", GAME_MEMBER(addParticle)},
    {0xAF9F50, "particle_files", "prepareEmitter", GAME_MEMBER(prepareEmitter)},
    {0xAF9FB0, "particle_files", "createEmitter", GAME_REGISTERS(createKind)},
    {0xAFA100, "particle_files", "destroyEmitter", GAME_MEMBER(destroyEmitter)},
    {0xAFA280, "particle_files", "constructEmitter", GAME_MEMBER(constructEmitter)},
    {0xAFA370, "particle_files", "setParticlesPer", GAME_MEMBER(setParticlesPer)},
    {0xAFA4E0, "particle_files", "setEmittersPer", GAME_MEMBER(setEmittersPer)},
    {0xAFA650, "particle_files", "readEmitterSwitch", GAME_MEMBER(readEmitterSwitch)},
    {0xAFAA20, "particle_files", "visibleAt", GAME_MEMBER(visibleAt)},
    {0xAFAB90, "particle_files", "constructLayer", GAME_MEMBER(constructLayer)},
    {0xAFAC50, "particle_files", "destroyLayer", GAME_MEMBER(destroyLayer)},
    {0xAFAD00, "particle_files", "readLayer", GAME_MEMBER(readLayer)},
    {0xB075D0, "particle_files", "setLayerMaterial", GAME_MEMBER(setLayerMaterial)},
    {0xB01CB0, "particle_files", "constructArea", GAME_MEMBER(constructKind<AreaKind>)},
    {0xB01D60, "particle_files", "destroyArea", GAME_MEMBER(destroyKind<AreaKind>)},
    {0xB02210, "particle_files", "readArea", GAME_MEMBER(readKind<AreaKind>)},
    {0xB02B90, "particle_files", "constructSphere", GAME_MEMBER(constructKind<SphereKind>)},
    {0xB02C40, "particle_files", "destroySphere", GAME_MEMBER(destroyKind<SphereKind>)},
    {0xB02FD0, "particle_files", "readSphere", GAME_MEMBER(readKind<SphereKind>)},
    {0xB03940, "particle_files", "constructCone", GAME_MEMBER(constructKind<ConeKind>)},
    {0xB03EC0, "particle_files", "readCone", GAME_MEMBER(readKind<ConeKind>)},
};
extern "C" const x32::Fn k3a_00AF40E0 = GAME_MEMBER(prepareSystem); extern "C" void k3_00AF40E0(x32::Cpu& c) { k3a_00AF40E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
