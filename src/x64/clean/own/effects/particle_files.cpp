// particle_files.cpp - reading of a particle file: the system, its layers, and the emitters in each other. The words of the files are explained in particle_kinds.h.
#include "particle_kinds.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../exe/addresses.h"
#include "../weapons/scale_fire.h"
#include <atomic>

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
template <class KIND> KIND* newKind(u32 bytes = sizeof(KIND)) { return static_cast<KIND*>(std::memset(allocate(bytes), 0, bytes)); }
void letGo(CountedObject* object) { if (object && _InterlockedDecrement(reinterpret_cast<WinLong*>(&object->users)) == 0) callVirtual(object, 0); }
void end(CountedObject* object) { call(exe::fn::counted::end, object); }

constexpr CurveName<EmitterKind> kEmitterCurves[] = {
    {"Lifetime", &EmitterKind::life}, {"ParticleEmission", &EmitterKind::particleRate}, {"EmitterEmission", &EmitterKind::emitterRate}, {"Speed", &EmitterKind::speed},
    {"VerticalSpeed", &EmitterKind::verticalSpeed}, {"InheritedSpeed", &EmitterKind::inheritedSpeed}, {"WindSensitivity", &EmitterKind::wind}};
constexpr CurveName<ConeKind> kConeCurves[] = {{"InnerEmitSpeed", &ConeKind::innerSpeed}, {"OuterEmitSpeed", &ConeKind::outerSpeed}, {"MaxAngle", &ConeKind::angle},
    {"InnerDistance", &ConeKind::innerRadius}, {"OuterDistance", &ConeKind::outerRadius}};
constexpr CurveName<SphereKind> kSphereCurves[] = {{"EmittedSpeed", &SphereKind::newSpeed}, {"InnerRadius", &SphereKind::innerRadius}, {"OuterRadius", &SphereKind::outerRadius}};
constexpr CurveName<AreaKind> kAreaCurves[] = {{"EmittedSpeed", &AreaKind::newSpeed}, {"Radius", &AreaKind::radius}, {"RadiusSpeed", &AreaKind::speedOverRadius},
    {"RadiusAngle", &AreaKind::angleOverRadius}};

// AFA370 / AFA4E0: the whole text against each name (isWord)
void setPer(EmitterKind::Per& per, const char* word) {
    if (isWord(word, "PerSec")) per = EmitterKind::kPerSecond;
    else if (isWord(word, "PerMeter")) per = EmitterKind::kPerMeter;
}
// "Emitter NAME TYPE" / "Particle NAME TYPE": the two words become game strings for as long as the new kind is made
// (B027D4 / AF5306: word, string, word, string; given back the other way round)
template <class MAKE> auto makeNamed(const PoolText& line, int typeWord, MAKE make) {
    const PoolText nameText = wordOf(line, 1);
    const OwnedString name(nameText.view());
    const PoolText typeText = wordOf(line, typeWord);
    const OwnedString type(typeText.view());
    return make(name, type);
}
}  // namespace

Curve* makeCurve(CurveKeys& keys, float spread) {
    Curve* curve = keys.makeCurve();
    if (curve) curve->spread = spread;                                    // the game wrote to no curve too; it cannot happen with the kinds our readers set
    return curve;
}

Curve* curveOf(float value) {
    Curve* curve = newCurve();
    curve->constant = value;
    return curve;
}
void tellMissing(const String& kind, const char* curve) {
    static std::atomic<int> told{0};
    if (told.fetch_add(1, std::memory_order_relaxed) < 40) x32::glog("particles: \"%s\" has no %s, it gets %g", kind.characters ? kind.characters.get() : "", curve, missingValue(curve));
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
    isLocal = isFakeLocal = isLooping = isUnderWater = lightsPixels = isSoft = isReflected = takesSceneLight = 0;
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
void SystemKind::readParam(const PoolText& line) {
    // AF4D91: the value word is asked for by each name that fits
    const PoolText name = wordOf(line, 1);
    const auto isOn = [&line] { return wordOf(line, 2).whole() > 0; };
    const auto number = [&line] { return wordOf(line, 2).number(); };
    if (name.is("LocalSpace")) isLocal = isOn();
    else if (name.is("FakeLocalSpace")) isFakeLocal = isOn();
    else if (name.is("UnderWater")) isUnderWater = isOn();
    else if (name.is("ColorBurn")) colourBurn = number();
    else if (name.is("PerPixelNormal")) { isOn(); lightsPixels = 0; }    // read, then switched off by the makers of the game
    else if (name.is("SoftParticle")) isSoft = isOn();
    else if (name.is("HasReflection")) isReflected = isOn();
    else if (name.is("SceneLight")) takesSceneLight = isOn();            // ours: no file of the game has it (particle_draw.cpp sceneLight)
    else if (name.is("MaxParticleSize")) largestParticle = number();
    else {
        const CurveParam curve(line);                                     // its chance is not used
        if (name.is("MaxEmitters")) mostEmitters = std::clamp(curve.firstWhole(), 1, 256);           // memreview: the size of two arrays; the order of them is kept in bytes
        else if (name.is("FrameRate")) stepsPerSecond = std::max(curve.firstWhole(), 1);          // memreview: the length of a step is 1 / this
        else if (name.is("LODInnerDistance")) innerDistance = curve.first();
        else if (name.is("LODOuterDistance")) outerDistance = curve.first();
    }
}
bool SystemKind::read(TextFile& file) {
    // AF4BA0: one line for the whole reading; its text goes back to the pool when the next line comes
    file.rewind();
    PoolText line;
    if (!file.next(line) || !wordOf(line, 0).is("ParticleSystem")) return false;
    file.forEachLine(line, [&](const PoolText& text) {
        if (wordOf(text, 0).is("Param")) readParam(text);
        else if (wordOf(text, 0).is("Emitter")) {
            // the type is the last word of the line
            EmitterKind* emitter = makeNamed(text, Words(text.get()).count() - 1,
                [&](const String& name, const String& type) { return createEmitter(name, type, this, nullptr, file); });
            if (!emitter) return;
            if (emitterCount < kMostEmitters) setRef(emitters[emitterCount++], emitter);
            else letGo(emitter);                                          // the game wrote over the next fields
        } else if (wordOf(text, 0).is("Layer")) {
            auto* layer = newKind<LayerKind>();
            {
                const PoolText nameText = wordOf(text, 1);
                const OwnedString name(nameText.view());
                layer->construct(name, this);
            }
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
    // AF4700: on to the line "BoundSphere" (a line without a first word ends the search too), then its block
    PoolText line;
    for (bool more = true; more;) {
        more = false;
        if (!file.next(line)) break;
        const PoolText first = wordOf(line, 0);
        if (first.get()) more = !wordOf(line, 0).is("BoundSphere");
    }
    file.forEachLine(line, [&](const PoolText& text) {
        if (!wordOf(text, 0).is("Param") || Words(text.get()).count() < 3) return;
        const PoolText name = wordOf(text, 1), values = restOf(text, 2);
        if (!name.is("Coords")) return;
        centre.x = wordOf(values, 0).number();
        centre.y = wordOf(values, 1).number();
        centre.z = wordOf(values, 2).number();
        radius = wordOf(values, 3).number();
        extraRadius = wordOf(values, 4).number();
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
    vanishesAt = ::scale_fire::settings().fxFade;                       // the game's 5000 m; ours [scale_fire] fx_fade: splashes of shells at 10+ km stay seen
}
void LayerKind::destroy() {
    table = exe::vtable::EffectsLayer;
    material.destroy();
    name.destroy();
    end(this);
}
void LayerKind::read(TextFile& file) {                                    // AFAD00
    PoolText line;
    file.forEachLine(line, [&](const PoolText& text) {
        if (!wordOf(text, 0).is("Param")) return;
        const PoolText name = wordOf(text, 1);
        if (name.is("Sort")) { isSorted = wordOf(text, 2).whole() > 0; return; }
        const CurveParam curve(text);                                     // its chance is not used
        if (name.is("MaxParticles")) mostParticles = curve.firstWhole();
        else if (name.is("RenderPriority")) priority = curve.firstWhole();
        else if (name.is("LODFadeIn")) appearsAt = curve.first();
        else if (name.is("LODFadeInWidth")) appearsWithin = curve.first();
        else if (name.is("LODFadeOut")) vanishesAt = curve.first();
        else if (name.is("LODFadeOutWidth")) vanishesWithin = curve.first();
    });
}
float LayerKind::visibleAt(float distance) const {
    // AFAA20, with the game's tests as written (a test that fails on a NaN goes the way the game's jumps go)
    const float x = distance, gone = vanishesAt + vanishesWithin, seen = appearsAt + appearsWithin;
    if (appearsAt >= x || x >= gone) return 0.0f;
    const bool appearing = !(x >= seen) || !(vanishesAt >= x);
    if (!appearing) return 1.0f;
    if (x > appearsAt && seen > x) return appearsWithin > 0.0f ? (x - appearsAt) / appearsWithin : 0.0f;
    if (!(x > vanishesAt) || !(gone > x) || !(vanishesWithin > 0.0f)) return 0.0f;   // AFAAFC..AFAB13
    const float left = 1.0f - (x - vanishesAt) / vanishesWithin;
    if (0.0f > left) return 0.0f;                                          // 4155B0: a NaN stays
    return left > 1.0f ? 1.0f : left;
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
    // DIFFS1219: as AFA100: +24 +28 +2C, then Lifetime +20, then +30 +34 +38, each cleared (the pool's free list keeps this order)
    for (Ref<Curve>* c : {&particleRate, &emitterRate, &speed, &life, &verticalSpeed, &inheritedSpeed, &wind}) endCurve(*c);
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
bool EmitterKind::readSwitch(const char* line) {
    // AFA650: the first word is taken again for each name, the value word after a name that fits
    if (wordOf(line, 0).is("PartEmissionType")) {
        const PoolText value(wordOf(line, 1).get());
        setPer(particlesPer, value.get());
    } else if (wordOf(line, 0).is("EmitEmissionType")) {
        const PoolText value(wordOf(line, 1).get());
        setPer(emittersPer, value.get());
    } else if (wordOf(line, 0).is("Looping")) {
        restarts = wordOf(line, 1).whole() > 0;
        if (restarts) system->isLooping = 1;
    } else if (wordOf(line, 0).is("FollowDirection")) followsWay = wordOf(line, 1).whole() > 0;
    else if (wordOf(line, 0).is("Stops")) stops = wordOf(line, 1).whole() > 0;
    else return false;
    return true;
}
bool EmitterKind::readCurve(const char* param, CurveKeys& keys, float spread) {
    if (compareNames(param, "BornRatio") == 0) { share = keys.first(); return true; }
    return takeCurve(this, kEmitterCurves, param, keys, spread);
}
void EmitterKind::readBlock(TextFile& file, void* kind, bool (*readOwn)(void*, const char*, CurveKeys&, float)) {
    PoolText line;
    file.forEachLine(line, [&](const PoolText& text) {
        if (wordOf(text, 0).is("Param")) {
            if (readSwitch(restOf(text, 1).get())) return;
            const PoolText name = wordOf(text, 1);
            CurveParam curve(text);
            if (!readCurve(name.get(), curve.keys, curve.spread())) readOwn(kind, name.get(), curve.keys, curve.spread());
        } else if (wordOf(text, 0).is("Emitter"))
            add(makeNamed(text, 2, [&](const String& name, const String& type) { return createEmitter(name, type, system.get(), this, file); }));
        else if (wordOf(text, 0).is("Particle"))
            add(makeNamed(text, 2, [&](const String& name, const String& type) { return createParticle(name, type, this, file); }));
    });
}

// ---- the three ways to set particles free
namespace {
template <class KIND> struct Description;
template <> struct Description<ConeKind> { static constexpr u32 table() { return exe::vtable::EffectsCone; } static constexpr const auto& kCurves = kConeCurves; static constexpr u32 kCleared = 0x1F; };
template <> struct Description<SphereKind> { static constexpr u32 table() { return exe::vtable::EffectsSphere; } static constexpr const auto& kCurves = kSphereCurves; static constexpr u32 kCleared = 0; };          // B02C40: none cleared
template <> struct Description<AreaKind> { static constexpr u32 table() { return exe::vtable::EffectsArea; } static constexpr const auto& kCurves = kAreaCurves; static constexpr u32 kCleared = 0xC; };          // B01D60: +88, +8C cleared

template <class KIND> KIND* constructKind(KIND* kind, const String* name, SystemKind* system, EmitterKind* parent, u8 flag) {
    kind->construct(*name, system, parent, flag);
    kind->table = Description<KIND>::table();
    for (const CurveName<KIND>& c : Description<KIND>::kCurves) (kind->*c.place).address = 0;
    return kind;
}
// DIFFS1219: the curves go back in the order of the fields; kCleared = those whose field the exe clears after (bit = place in kCurves), the others keep their word
template <class KIND> void destroyKind(KIND* kind) {
    kind->table = Description<KIND>::table();
    u32 bit = 1;
    for (const CurveName<KIND>& c : Description<KIND>::kCurves) {
        if (Description<KIND>::kCleared & bit) endCurve(kind->*c.place);
        else giveBackCurve(kind->*c.place);
        bit <<= 1;
    }
    kind->destroy();
}
template <class KIND> bool readOwnCurve(void* kind, const char* name, CurveKeys& keys, float spread) {
    return takeCurve(static_cast<KIND*>(kind), Description<KIND>::kCurves, name, keys, spread);
}
template <class KIND> bool readKind(KIND* kind, TextFile* file) {
    kind->readBlock(*file, kind, readOwnCurve<KIND>);
    giveMissing(kind, kEmitterCurves);
    giveMissing(kind, Description<KIND>::kCurves);
    return true;
}
template <class KIND> EmitterKind* makeKind(const String& name, SystemKind* system, EmitterKind* parent) { return constructKind(newKind<KIND>(), &name, system, parent, 0); }
}  // namespace

EmitterKind* createEmitter(const String& name, const String& type, SystemKind* system, EmitterKind* parent, TextFile& file) {
    EmitterKind* kind = sameName(type, "ConeEmitter") ? makeKind<ConeKind>(name, system, parent)
        : sameName(type, "SphereEmitter") ? makeKind<SphereKind>(name, system, parent)
        : sameName(type, "SmartAreaEmitter") ? makeKind<AreaKind>(name, system, parent)
        : nullptr;
    if (!kind) {                                                          // memreview: a type nobody knows. AF9FB0 answered the parent: it was put into its own list, prepare() then called itself without end
        x32::glog("particles: \"%s\" is left out, there is no emitter \"%s\"", name.characters ? name.characters.get() : "", type.characters ? type.characters.get() : "");
        file.skipBlock();
        return nullptr;
    }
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
bool readEmitterCurve(EmitterKind* emitter, const Ref<const char>* name, CurveKeys* keys, float percent) { return emitter->readCurve(name->get(), *keys, spreadOf(percent)); }
void setParticlesPer(EmitterKind* emitter, const char* word) { setPer(emitter->particlesPer, word); }
void setEmittersPer(EmitterKind* emitter, const char* word) { setPer(emitter->emittersPer, word); }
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
