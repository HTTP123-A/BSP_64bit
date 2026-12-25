// particle_looks.cpp - the kinds of particles that are seen, as the particle files describe them: what all have in common, then sprites, streaks (axial), floating ones, models, tracers.
#include "../shared/owners.h"
#include "particle_kinds.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../shared/geometry.h"
#include <cstdio>
#include "../exe/addresses.h"

namespace effects { namespace exe = ::game::exe; }   // names of src/game/exe/exe.tsv
namespace effects {
namespace {
constexpr float kDegree = 0.017453289f;
constexpr CurveName<ParticleKind> kCurves[] = {
    {"Lifetime", &ParticleKind::life}, {"Speed", &ParticleKind::speed}, {"VerticalSpeed", &ParticleKind::verticalSpeed}, {"InheritedSpeed", &ParticleKind::inheritedSpeed},
    {"WindSensitivity", &ParticleKind::wind}, {"Alpha", &ParticleKind::opacity}, {"Color_R", &ParticleKind::red}, {"Color_G", &ParticleKind::green},
    {"Color_B", &ParticleKind::blue}, {"AnimPlaySpeed", &ParticleKind::pictureSpeed}};
struct SwitchName { const char* name; u8 ParticleKind::* place; };
constexpr SwitchName kSwitches[] = {
    {"Stops", &ParticleKind::stops}, {"RandomRotationDirection", &ParticleKind::turnsEitherWay}, {"EmitLight", &ParticleKind::hasLight}, {"Distort", &ParticleKind::distorts},
    {"AnimOnOff", &ParticleKind::isAnimated}, {"AnimRndStartFrame", &ParticleKind::startsAnywhere}, {"AnimRandomPlay", &ParticleKind::randomPictures},
    {"AnimLoop", &ParticleKind::picturesRepeat}, {"AnimFade", &ParticleKind::picturesFade}};
constexpr CurveName<SpriteKind> kSpriteCurves[] = {{"InitialRotation", &SpriteKind::angle}, {"RotationSpeed", &SpriteKind::turning}};
constexpr CurveName<FloatingKind> kFloatingCurves[] = {{"InitialRotation", &FloatingKind::angle}, {"RotationSpeed", &FloatingKind::turning}, {"Size", &FloatingKind::size}};
constexpr CurveName<AxialKind> kAxialCurves[] = {{"Length", &AxialKind::length}, {"Width", &AxialKind::width}};
constexpr CurveName<ObjectKind> kObjectCurves[] = {{"RotationSpeed", &ObjectKind::turning}};
constexpr CurveName<TracerKind> kTracerCurves[] = {{"BulletRadius", &TracerKind::bulletRadius}, {"BulletFadeBegin", &TracerKind::bulletFade}, {"Width", &TracerKind::width},
    {"TileLength", &TracerKind::tileLength}, {"WidthSpeed", &TracerKind::widthSpeed}, {"WidthSpeedEnd", &TracerKind::widthSpeedAtEnd}};
struct ColourName { const char* name; Ref<Curve> (TracerKind::* colour)[3]; int part; };
constexpr ColourName kTracerColours[] = {
    {"OuterColor_R", &TracerKind::outer, 0}, {"OuterColor_G", &TracerKind::outer, 1}, {"OuterColor_B", &TracerKind::outer, 2},
    {"Glow_R", &TracerKind::glow, 0}, {"Glow_G", &TracerKind::glow, 1}, {"Glow_B", &TracerKind::glow, 2},
    {"Tail_R", &TracerKind::tail, 0}, {"Tail_G", &TracerKind::tail, 1}, {"Tail_B", &TracerKind::tail, 2}};

u16 halfOf(float number) {                                                // 16-bit float, rounded to the nearest
    const u32 bits = std::bit_cast<u32>(number), sign = bits >> 16 & 0x8000;
    u32 size = bits & 0x7FFFFFFF;
    if (size > 0x47FFEFFF) return static_cast<u16>(sign | 0x7FFF);
    if (size < 0x38800000) {
        const u32 shift = 113 - (size >> 23);
        size = shift < 24 ? (0x800000 | (size & 0x7FFFFF)) >> shift : 0;
    } else size += 0xC8000000;
    return static_cast<u16>(sign | ((size + 0xFFF + (size >> 13 & 1)) >> 13 & 0x7FFF));
}
// B00880: the corners and their half floats; the last two words are not set
void setPicture(Picture& picture, const Picture::Corner& from, const Picture::Corner& to) {
    picture.from = from;
    picture.to = to;
    for (int i = 0; i < 4; ++i) picture.half[i] = halfOf(reinterpret_cast<const float*>(&picture.from)[i]);
}
Picture pictureOf(const Picture::Corner& from, const Picture::Corner& to) {
    Picture picture{};
    setPicture(picture, from, to);
    return picture;
}
}  // namespace

// ---- pictures
Picture pictureFrom(const void* found) { return pictureOf(cornersOf(found)[0], cornersOf(found)[1]); }
void* findPicture(const char* name) { return call<void*>(exe::fn::effects::findPicture, owners::atlas<Ref<void>>(), {name}); }
PictureSeries::PictureSeries(const char* texture) : prefix(Words(texture)[0]), extension(prefix), isSeries(false) {
    // names with spaces are not cut
    std::snprintf(prefix.text, sizeof(prefix.text), "%s", texture ? texture : "");
    char* dot = std::strrchr(prefix.text, '.');
    std::snprintf(extension.text, sizeof(extension.text), "%s", dot && dot != prefix.text ? dot : prefix.text);
    if (dot) *dot = 0;
    const size_t length = std::strlen(prefix.text);
    isSeries = length > 3 && std::strcmp(prefix.text + length - 3, "000") == 0;
    int zeros = 0;                                                        // cut at the third zero from the end, wherever it stands
    for (size_t i = length; i-- > 1;)
        if (prefix.text[i] == '0' && ++zeros == 3) { prefix.text[i] = 0; break; }
}
Word PictureSeries::operator[](int number) const {
    Word name;
    std::snprintf(name.text, sizeof(name.text), "%s%03d%s", prefix.text, number, extension.text);
    return name;
}
int PictureSeries::count() const {
    if (!isSeries) return 0;
    int number = 0;
    for (Word name;; ++number) {
        std::snprintf(name.text, sizeof(name.text), "%s%03d", prefix.text, number);
        if (!findPicture(name.text)) return number;
    }
}

// ---- what all kinds have in common
void ParticleKind::construct(const String& newName, SystemKind* owner, EmitterKind* from) {
    table = exe::vtable::EffectsParticle;
    users = 1;
    name.construct(newName.view());
    setRef(system, owner);
    setRef(emitter, from);
    pictures = {};
    share = 1.0f;
    longestLife = 1000.0f;
    unknown58 = 0.0f;
    unknown78 = 1;
    for (const CurveName<ParticleKind>& c : kCurves) (this->*c.place).address = 0;
    for (const SwitchName& s : kSwitches) this->*s.place = 0;              // also EmitLight, which B01150 left to old memory
    picturesRepeat = 1;
    layer = firstPicture = lastPicture = 0;
    addPicture({0.0f, 0.0f}, {0.98f, 0.98f});
}
void ParticleKind::destroy() {
    table = exe::vtable::EffectsParticle;
    // DIFFS1219: as B00FB0: the curves go back in the order of kCurves and only InheritedSpeed (+48) is cleared after; the pictures as B010B5..B010E6
    // (the block freed) with items / room left as they are (a cleared +68 / +70 was the zero-case diff)
    for (const CurveName<ParticleKind>& n : kCurves) {
        if (n.place == &ParticleKind::inheritedSpeed) endCurve(this->*n.place);
        else giveBackCurve(this->*n.place);
    }
    if (pictures.capacity < 0) pictures.reserve(0);                       // B010B5: a room below 0 gets one place
    pictures.count = 0;                                                   // B010CC..B010DC: only counts down; Array::resize(0) would clear places of a count below 0
    release(pictures.items.get());
    name.destroy();
    call(exe::fn::counted::end, this);
}
void ParticleKind::addPicture(const Picture::Corner& from, const Picture::Corner& to) { pictures.append(pictureOf(from, to)); }
void ParticleKind::limitPictures() {
    lastPicture = std::max(std::min(lastPicture, pictures.count - 1), 0);
    firstPicture = std::clamp(firstPicture, 0, lastPicture);              // memreview: AnimStartFrame may be below 0
}
bool ParticleKind::loadPictures(const char* texture) {
    if (!texture || texture[0] == 0) return false;
    pictures.count = 0;
    if (const void* picture = findPicture(texture)) addPicture(cornersOf(picture)[0], cornersOf(picture)[1]);
    else {                                                                // a texture of its own; loaded now so that it is there later
        const OwnedString file(texture);
        auto* loaded = callVirtual<CountedObject*>(owners::renderer<Ref<void>>().get(), 25, {&file, 0});
        addPicture({0.0f, 0.0f}, {1.0f, 1.0f});
        if (loaded && _InterlockedDecrement(reinterpret_cast<WinLong*>(&loaded->users)) == 0) callVirtual(loaded, 0);
    }
    const PictureSeries series(texture);
    const int count = series.count();
    for (int i = 1; i < count; ++i) {
        const void* picture = findPicture(series[i].text);
        if (!picture) break;
        addPicture(cornersOf(picture)[0], cornersOf(picture)[1]);
    }
    limitPictures();
    return true;
}
s32 ParticleKind::pictureNumber(s32 wanted) const {
    const s32 count = lastPicture - firstPicture + 1;
    if (picturesRepeat) return count > 0 ? (wanted - firstPicture) % count + firstPicture : firstPicture;                                          // B06A90: idiv, the rest keeps its sign (below the first one it ends below it)
    return wanted < firstPicture ? firstPicture : std::min(wanted, lastPicture);
}
void ParticleKind::setShader(const char* shader) { isAdditive = isWord(shader, "Additive"); }      // B07C80 and its twins
void ParticleKind::nameMaterial(const char* file) {                    // B07660 and its twins
    LayerKind* target = layer >= 0 && layer < SystemKind::kMostLayers ? system->layers[layer].get() : nullptr;
    if (!target) return;                                                  // guard: a file without a layer before its particles; the exe writes to address 0
    String name;                                                          // a text by value, as B075D0 takes it (and ends it)
    name.construct(file);
    target->material.assign(name.view());
    name.destroy();
}
bool ParticleKind::readSwitch(const char* line) {
    // B015C0: the first word is taken again for each name, the value word after a name that fits (readEmitterSwitch's way)
    if (wordOf(line, 0).is("Texture")) loadPictures(wordOf(line, 1).get());
    else if (wordOf(line, 0).is("Layer")) {
        const PoolText value(wordOf(line, 1).get());
        const OwnedString name(value.get());                              // the game passes the layer's name as a text by value (AF4360)
        layer = system->findLayer(name.characters.get(), name.length);
    } else if (wordOf(line, 0).is("Shader")) callVirtual(this, 4, {wordOf(line, 1).get()});   // setShader; models and tracers have none
    else {
        for (const SwitchName& s : kSwitches)
            if (wordOf(line, 0).is(s.name)) { this->*s.place = wordOf(line, 1).whole() > 0; return true; }
        return false;
    }
    return true;
}
bool ParticleKind::readCurve(const char* param, CurveKeys& keys, float spread) {
    const auto is = [param](const char* other) { return compareNames(param, other) == 0; };
    if (is("BornRatio")) share = keys.first();
    else if (is("TerminateAfter")) longestLife = keys.first();
    else if (is("AnimStartFrame")) firstPicture = static_cast<s32>(keys.first());
    else if (is("AnimEndFrame")) lastPicture = static_cast<s32>(keys.first());
    else return takeCurve(this, kCurves, param, keys, spread);
    return true;
}

// ---- the kinds one by one
void SpriteKind::setSize(Curve* curve) {
    setRef(size, curve);                                                  // as B08870 / AF80F0: the reader sets it once on a new kind, an old curve is not ended here
    largestSize = curve ? curve->highest() : 0.0f;
}
void ObjectKind::setSize(Curve* curve) {
    setRef(size, curve);                                                  // as B08870 / AF80F0: the reader sets it once on a new kind, an old curve is not ended here
    sizeAtStart = curve ? curve->at(0.0f) : 0.0f;
}
void AxialKind::findAxis() { axis = turnFromAngles(1.5707964f - elevation * kDegree, heading * kDegree, 0.0f).up; }
void AxialKind::setAlignment(const char* name) {                          // as B062F0: the name is copied into a game String first (41E870), then compared
    namespace texts = exe::var::text;                                     // the exe's own texts; "Center" is asked with stricmp
    String text;
    call(exe::fn::other::BSP_NativeString_Assign, &text, {name});
    const auto is = [&text](u32 literal) { return call<bool>(exe::fn::nativeString::equalsCStringInsensitive, &text, {literal}); };
    if (text.characters && compareNames(text.characters.get(), "Center") == 0) alignment = kCentre;
    else if (is(texts::Bottom)) alignment = kBottom;
    else if (is(texts::Top)) alignment = kTop;
    else if (is(texts::Left)) alignment = kLeft;
    else if (is(texts::Right)) alignment = kRight;
    else alignment = kCentre;
    call(exe::fn::other::BSP_NativeString_DestroyStorage, &text);
}
// AF8940: from the last one down: let go of it (the last user deletes it), then the place is 0 and the count one less. The capacity is not looked at.
static void forgetModelsOf(ObjectKind* kind) {
    while (kind->models.count != 0) {
        Ref<Counted<CountedObject>> place;
        place.address = kind->models.items.address + static_cast<u32>(kind->models.count) * 4u - 4u;
        if (CountedObject* model = place->get()) {
            if (_InterlockedDecrement(reinterpret_cast<WinLong*>(&model->users)) == 0) callVirtual(model, 0);
            place->address = 0;
        }
        if (kind->models.count != 0) --kind->models.count;                            // read again: the deleted model may have changed it
    }
}
// NAME.mdl, or NAME01.mdl: then all numbers from there on
void ObjectKind::loadModels(const char* file) {
    forgetModelsOf(this);
    void* files = owners::fileSystem<Ref<void>>().get();
    OwnedString resolved(file ? file : "");
    call(exe::fn::effects::resolveName, files, {&resolved});
    const std::string path(resolved.view());
    const size_t dot = path.rfind('.');
    const std::string stem = path.substr(0, dot), extension = dot == std::string::npos ? std::string() : path.substr(dot);
    const auto load = [&](const std::string& name) {
        OwnedString wanted(name);
        if (!call<bool>(exe::fn::effects::resolveName, files, {&wanted})) return false;
        const u32 manager = call(exe::fn::effects::resources, 0), kind = global<u32>(exe::var::effects::resourceKind);
        Counted<CountedObject> model;                                     // ours already: the manager counted it
        model.address = kind ? call(exe::fn::effects::loadResource, manager, {&wanted, kind}) : call(exe::fn::effects::loadDefaultResource, manager, {&wanted});
        if (models.count == models.capacity) models.reserve(std::max(models.capacity * 2, 1));   // AF8350: only when full, to twice
        if (Counted<CountedObject>* to = models.place(models.count)) to->address = model.address;
        ++models.count;
        return true;
    };
    size_t digits = 0;
    while (digits + 1 < stem.size() && stem[stem.size() - 1 - digits] >= '0' && stem[stem.size() - 1 - digits] <= '9') ++digits;
    if (digits == 0) { load(stem + extension); return; }
    const std::string front = stem.substr(0, stem.size() - digits);
    char number[32];
    const long long first = std::strtoll(stem.c_str() + stem.size() - digits, nullptr, 10);   // strtol of Windows: 32 bits, saturating
    for (int32_t n = first > INT32_MAX ? INT32_MAX : static_cast<int32_t>(first);; ++n) {
        std::snprintf(number, sizeof(number), "%0*d", static_cast<int>(std::min<size_t>(digits, 20)), n);
        if (!load(front + number + extension)) return;
    }
}
void TracerKind::addPicture(void* picture) {
    if (pictureCount == pictureRoom) {
        pictureRoom = pictureRoom * 2 + 2;
        auto* larger = allocateArray<Ref<void>>(static_cast<s32>(pictureRoom));
        if (pictureCount) std::memcpy(larger, pictureList.get(), pictureCount * sizeof(Ref<void>));
        release(pictureList.get());
        setRef(pictureList, larger);
    }
    setRef(pictureList.get()[pictureCount++], picture);
}
void TracerKind::loadTracerPictures(const char* texture) {
    pictureCount = 0;
    const PictureSeries series(texture);
    const int count = series.count();
    if (count == 0) {
        if (void* picture = findPicture(texture)) addPicture(picture);
        return;
    }
    for (int i = 0; i < count; ++i) {
        void* picture = findPicture(series[i].text);
        if (!picture) return;
        addPicture(picture);
    }
}

// ---- reading: the lines that only one kind knows. name: the line's second word; a value word is asked for by the name that fits
namespace {
bool readOwnLine(ParticleKind*, const PoolText&, const PoolText&) { return false; }                                                                    // a line without a curve
bool readOwnLine(AxialKind* kind, const PoolText& name, const PoolText& line) {
    if (name.is("FollowDirection")) kind->followsWay = wordOf(line, 2).whole() > 0;
    else if (name.is("AxialScaleType")) kind->setAlignment(wordOf(line, 2).get());
    else return false;
    return true;
}
bool readOwnLine(ObjectKind* kind, const PoolText& name, const PoolText& line) {
    if (!name.is("Model")) return false;
    callVirtual(kind, 8, {wordOf(line, 2).get()});                        // loadModels
    return true;
}
bool readOwnLine(TracerKind* kind, const PoolText& name, const PoolText& line) {
    if (name.is("ShowBullet")) kind->showsBullet = wordOf(line, 2).whole() > 0;
    else if (name.is("BulletHeadTexture")) setRef(kind->headPicture, findPicture(wordOf(line, 2).get()));
    else if (name.is("BulletTailTexture")) setRef(kind->tailPicture, findPicture(wordOf(line, 2).get()));
    else if (name.is("TracerTexture")) kind->loadTracerPictures(wordOf(line, 2).get());
    else return false;
    return true;
}
// the curves only one kind has; as the game, a curve named twice loses the first one (not ended)
void readOwnCurve(SpriteKind* kind, const PoolText& name, CurveParam& curve) {
    if (name.is("Size")) kind->setSize(makeCurve(curve.keys, curve.spread()));
    else takeCurve(kind, kSpriteCurves, name.get(), curve.keys, curve.spread());
}
void readOwnCurve(FloatingKind* kind, const PoolText& name, CurveParam& curve) { takeCurve(kind, kFloatingCurves, name.get(), curve.keys, curve.spread()); }
void readOwnCurve(AxialKind* kind, const PoolText& name, CurveParam& curve) {
    if (name.is("AngleElevation")) kind->elevation = curve.first();
    else if (name.is("AngleHeading")) kind->heading = curve.first();
    else { takeCurve(kind, kAxialCurves, name.get(), curve.keys, curve.spread()); return; }
    kind->findAxis();
}
void readOwnCurve(ObjectKind* kind, const PoolText& name, CurveParam& curve) {
    if (name.is("Size")) kind->setSize(makeCurve(curve.keys, curve.spread()));
    else takeCurve(kind, kObjectCurves, name.get(), curve.keys, curve.spread());
}
void readOwnCurve(TracerKind* kind, const PoolText& name, CurveParam& curve) {
    if (name.is("MaxSegmentNum")) kind->mostPieces = curve.first();
    else if (name.is("MinSegmentLength")) kind->shortestPiece = curve.first();
    else if (name.is("SegmentLifeTime")) kind->pieceLife = curve.first();
    else if (name.is("BulletLifeTime")) kind->bulletLife = curve.first();
    else if (name.is("BulletTailLength")) kind->tailLength = curve.first();
    else if (name.is("TileLength")) takeCurve(kind, kTracerCurves, name.get(), curve.keys, 0.0f);                                                                  // no chance part; the game left it to the pool's old memory
    else if (!takeCurve(kind, kTracerCurves, name.get(), curve.keys, curve.spread()))
        for (const ColourName& c : kTracerColours)
            if (name.is(c.name)) setRef((kind->*c.colour)[c.part], makeCurve(curve.keys, curve.spread()));
}
void giveOwnMissing(SpriteKind* kind) { giveMissing(kind, kSpriteCurves); giveMissing(kind, kind->size, "Size"); }
void giveOwnMissing(FloatingKind* kind) { giveMissing(kind, kFloatingCurves); }
void giveOwnMissing(AxialKind* kind) { giveMissing(kind, kAxialCurves); }
void giveOwnMissing(ObjectKind* kind) { giveMissing(kind, kObjectCurves); giveMissing(kind, kind->size, "Size"); }
void giveOwnMissing(TracerKind* kind) {
    giveMissing(kind, kTracerCurves);
    for (const ColourName& c : kTracerColours) giveMissing(kind, (kind->*c.colour)[c.part], c.name);
}
// B08AC0 and its twins: the lines of the block, each one taken apart word by word in the game's order
template <class KIND> bool readKind(KIND* kind, TextFile* file) {
    if constexpr (!std::is_same_v<KIND, FloatingKind> && !std::is_same_v<KIND, AxialKind>) kind->hasLight = 0;
    PoolText line;
    file->forEachLine(line, [&](const PoolText& text) {
        if (!wordOf(text, 0).is("Param")) return;
        if (kind->readSwitch(restOf(text, 1).get())) return;
        const PoolText name = wordOf(text, 1);
        if (readOwnLine(kind, name, text)) return;
        CurveParam curve(text);
        if (!kind->readCurve(name.get(), curve.keys, curve.spread())) readOwnCurve(kind, name, curve);
    });
    for (const CurveName<ParticleKind>& c : kCurves)
        if (c.place != &ParticleKind::inheritedSpeed) giveMissing(kind, kind->*c.place, c.name);   // InheritedSpeed: the one that may be missing, its users ask
    giveOwnMissing(kind);
    return true;
}

// ---- beginning and end. TABLE: of the kind that is used; the game has a second one for an empty base class of three kinds
template <class KIND, u32 TABLE, ParticleKind::Shape SHAPE> KIND* constructKind(KIND* kind, const String* name, SystemKind* system, EmitterKind* emitter) {
    kind->construct(*name, system, emitter);
    // the own fields start at 0. The game's constructors set only some of them and its readers then wrote the curves over the
    // rest; its blocks came from a heap that was still clean. Ours are not: a reader or destroy would end curves of old memory
    // (B10.71: crash in readTracer at mission load)
    std::memset(static_cast<void*>(reinterpret_cast<u8*>(kind) + sizeof(ParticleKind)), 0, sizeof(KIND) - sizeof(ParticleKind));
    kind->table = TABLE;
    kind->shape = SHAPE;
    return kind;
}
void destroySprite(SpriteKind* kind) {
    kind->table = exe::vtable::SpriteBase;
    giveBackCurve(kind->turning);                                         // DIFFS1219: as B088B0: +84, +80, +88, none cleared
    giveBackCurve(kind->angle);
    giveBackCurve(kind->size);
    kind->destroy();
}
void destroyFloating(FloatingKind* kind) {
    kind->table = exe::vtable::FloatingBase;
    giveBackCurve(kind->turning);                                         // DIFFS1219: as B07730: +84, +80, +88, none cleared
    giveBackCurve(kind->angle);
    giveBackCurve(kind->size);
    kind->destroy();
}
void destroyAxial(AxialKind* kind) {
    kind->table = exe::vtable::AxialBase;
    giveBackCurve(kind->length);                                          // DIFFS1219: as B05940: +8C, +90, not cleared
    giveBackCurve(kind->width);
    kind->destroy();
}
void destroyObject(ObjectKind* kind) {
    kind->table = exe::vtable::EffectsObject;
    endCurves(kind, kObjectCurves);
    endCurve(kind->size);
    forgetModelsOf(kind);                                                 // DIFFS1219: as AF8AB2: AF8940 (count read again, each place cleared), then AF83B0(0) and the block freed
    if (kind->models.capacity < 0) kind->models.reserve(0);
    kind->models.count = 0;
    release(kind->models.items.get());
    kind->destroy();
}
void destroyTracer(TracerKind* kind) {
    kind->table = exe::vtable::EffectsTracer;
    // DIFFS1219: as B0A4E0: every curve cleared, in the order of the fields from +B4 (outer, glow, tail, width, widthSpeed, widthSpeedAtEnd, tileLength),
    // then BulletRadius +8C and BulletFadeBegin +94; the picture list freed and cleared only when it is there
    for (const ColourName& c : kTracerColours) endCurve((kind->*c.colour)[c.part]);
    endCurve(kind->width);
    endCurve(kind->widthSpeed);
    endCurve(kind->widthSpeedAtEnd);
    endCurve(kind->tileLength);
    endCurve(kind->bulletRadius);
    endCurve(kind->bulletFade);
    if (kind->pictureList) {
        release(kind->pictureList.get());
        kind->pictureList.address = 0;
    }
    kind->destroy();
}
template <class KIND, u32 TABLE, ParticleKind::Shape SHAPE> ParticleKind* makeKind(const String& name, EmitterKind* emitter) {
    return constructKind<KIND, TABLE, SHAPE>(static_cast<KIND*>(allocate(sizeof(KIND))), &name, emitter->system.get(), emitter);
}
}  // namespace

ParticleKind* createParticle(const String& name, const String& type, EmitterKind* emitter, TextFile& file) {
    ParticleKind* kind = sameName(type, "SpriteParticle") ? makeKind<SpriteKind, exe::vtable::EffectsSprite, ParticleKind::kSprite>(name, emitter)
        : sameName(type, "AxialParticle") ? makeKind<AxialKind, exe::vtable::EffectsAxial, ParticleKind::kSprite>(name, emitter)
        : sameName(type, "FloatingParticle") ? makeKind<FloatingKind, exe::vtable::EffectsFloating, ParticleKind::kFloating>(name, emitter)
        : sameName(type, "ObjectParticle") ? makeKind<ObjectKind, exe::vtable::EffectsObject, ParticleKind::kObject>(name, emitter)
        : sameName(type, "TracerParticle") ? makeKind<TracerKind, exe::vtable::EffectsTracer, ParticleKind::kTracer>(name, emitter)
        : nullptr;
    if (!kind) {                                                          // memreview: a type nobody knows. B00CE0 answered the emitter, which then stood in its own list of particles
        x32::glog("particles: \"%s\" is left out, there is no particle \"%s\"", name.characters ? name.characters.get() : "", type.characters ? type.characters.get() : "");
        file.skipBlock();
        return nullptr;
    }
    callVirtual(kind, 2, {&file});
    return kind;
}

// ---- the functions of the game
namespace {
ParticleKind* constructParticle(ParticleKind* kind, const String* name, SystemKind* system, EmitterKind* emitter) { kind->construct(*name, system, emitter); return kind; }
void destroyParticle(ParticleKind* kind) { kind->destroy(); }
bool readParticleSwitch(ParticleKind* kind, const Ref<const char>* line) { return kind->readSwitch(line->get()); }
bool readParticleCurve(ParticleKind* kind, const Ref<const char>* name, CurveKeys* keys, float percent) { return kind->readCurve(name->get(), *keys, spreadOf(percent)); }
bool loadPictures(ParticleKind* kind, const char* texture) { return kind->loadPictures(texture); }
void limitPictures(ParticleKind* kind) { kind->limitPictures(); }
s32 pictureNumber(const ParticleKind* kind, s32 wanted) { return kind->pictureNumber(wanted); }
void setShader(ParticleKind* kind, const char* shader) { kind->setShader(shader); }
void nameSpriteMaterial(ParticleKind* kind) { kind->nameMaterial("ParticleSprite.mvfm"); }
void nameAxialMaterial(ParticleKind* kind) { kind->nameMaterial("ParticleAxial.mvfm"); }
void nameFloatingMaterial(ParticleKind* kind) { kind->nameMaterial("ParticleFloating.mvfm"); }
void findAxis(AxialKind* kind) { kind->findAxis(); }
void setAlignment(AxialKind* kind, const char* name) { kind->setAlignment(name); }
void setSpriteSize(SpriteKind* kind, Curve* curve) { kind->setSize(curve); }
void setObjectSize(ObjectKind* kind, Curve* curve) { kind->setSize(curve); }
void forgetModels(ObjectKind* kind) { forgetModelsOf(kind); }
void loadModels(ObjectKind* kind, const char* file) { kind->loadModels(file); }
void loadTracerPictures(TracerKind* kind, const char* texture) { kind->loadTracerPictures(texture); }
ParticleKind* createKind(const String* type, const String* name, EmitterKind* emitter, TextFile* file) { return createParticle(*name, *type, emitter, *file); }
Picture* constructPicture(Picture* picture, const Picture::Corner* from, const Picture::Corner* to) { setPicture(*picture, *from, *to); return picture; }
void appendPicture(Array<Picture>* pictures, const Picture* picture) { pictures->append(*picture); }
// B00F30 / B00F70: resize(0) of plain values (a capacity below 0 first takes a block of one; the places are not touched), then the free
void clearPictures(Array<Picture>* pictures) {
    if (pictures->capacity < 0) pictures->reserve(0);
    pictures->count = 0;
}
void destroyPictures(Array<Picture>* pictures) {
    clearPictures(pictures);
    release(pictures->items.get());
}
int countPictures(const char* texture) { return PictureSeries(texture).count(); }
String* nameOfPicture(String* to, const char* texture, s32 number) { to->construct(PictureSeries(texture)[number].text); return to; }

x32::Rep rows[] = {
    {0xAF3A20, "particle_looks", "countPictures", GAME_MEMBER(countPictures)},
    {0xAF3B50, "particle_looks", "nameOfPicture", GAME_REGISTERS(nameOfPicture)},
    {0xAF80F0, "particle_looks", "setObjectSize", GAME_MEMBER(setObjectSize)},
    {0xAF8940, "particle_looks", "forgetModels", GAME_MEMBER(forgetModels)},
    {0xAF89E0, "particle_looks", "constructObject", GAME_MEMBER((constructKind<ObjectKind, exe::vtable::EffectsObject, ParticleKind::kObject>))},
    {0xAF8A40, "particle_looks", "destroyObject", GAME_MEMBER(destroyObject)},
    {0xAF8BD0, "particle_looks", "readObject", GAME_MEMBER(readKind<ObjectKind>)},
    {0xAF9660, "particle_looks", "loadModels", GAME_MEMBER(loadModels)},
    {0xB00770, "particle_looks", "constructFloating", GAME_MEMBER((constructKind<FloatingKind, exe::vtable::EffectsFloating, ParticleKind::kFloating>))},
    {0xB00880, "particle_looks", "constructPicture", GAME_MEMBER(constructPicture)},
    {0xB00920, "particle_looks", "limitPictures", GAME_MEMBER(limitPictures)},
    {0xB00980, "particle_looks", "readParticleCurve", GAME_MEMBER(readParticleCurve)},
    {0xB00CE0, "particle_looks", "createParticle", GAME_REGISTERS(createKind)},
    {0xB00EE0, "particle_looks", "appendPicture", GAME_MEMBER(appendPicture)},
    {0xB00F30, "particle_looks", "clearPictures", GAME_MEMBER(clearPictures)},
    {0xB00F70, "particle_looks", "destroyPictures", GAME_MEMBER(destroyPictures)},
    {0xB00FB0, "particle_looks", "destroyParticle", GAME_MEMBER(destroyParticle)},
    {0xB01150, "particle_looks", "constructParticle", GAME_MEMBER(constructParticle)},
    {0xB01350, "particle_looks", "loadPictures", GAME_MEMBER(loadPictures)},
    {0xB015C0, "particle_looks", "readParticleSwitch", GAME_MEMBER(readParticleSwitch)},
    {0xB058E0, "particle_looks", "constructAxial", GAME_MEMBER((constructKind<AxialKind, exe::vtable::AxialBase, ParticleKind::kSprite>))},
    {0xB05940, "particle_looks", "destroyAxial", GAME_MEMBER(destroyAxial)},
    {0xB05D00, "particle_looks", "findAxis", GAME_MEMBER(findAxis)},
    {0xB06210, "particle_looks", "setAxialShader", GAME_MEMBER(setShader)},
    {0xB062F0, "particle_looks", "setAlignment", GAME_MEMBER(setAlignment)},
    {0xB064A0, "particle_looks", "readAxial", GAME_MEMBER(readKind<AxialKind>)},
    {0xB06A90, "particle_looks", "pictureNumber", GAME_MEMBER(pictureNumber)},
    {0xB07660, "particle_looks", "nameAxialMaterial", GAME_MEMBER(nameAxialMaterial)},
    {0xB076F0, "particle_looks", "constructFloatingBase", GAME_MEMBER((constructKind<FloatingKind, exe::vtable::FloatingBase, ParticleKind::kFloating>))},
    {0xB07730, "particle_looks", "destroyFloating", GAME_MEMBER(destroyFloating)},
    {0xB07C80, "particle_looks", "setFloatingShader", GAME_MEMBER(setShader)},
    {0xB07D60, "particle_looks", "readFloating", GAME_MEMBER(readKind<FloatingKind>)},
    {0xB087B0, "particle_looks", "nameFloatingMaterial", GAME_MEMBER(nameFloatingMaterial)},
    {0xB08830, "particle_looks", "constructSprite", GAME_MEMBER((constructKind<SpriteKind, exe::vtable::SpriteBase, ParticleKind::kSprite>))},
    {0xB08870, "particle_looks", "setSpriteSize", GAME_MEMBER(setSpriteSize)},
    {0xB088B0, "particle_looks", "destroySprite", GAME_MEMBER(destroySprite)},
    {0xB089E0, "particle_looks", "setSpriteShader", GAME_MEMBER(setShader)},
    {0xB08AC0, "particle_looks", "readSprite", GAME_MEMBER(readKind<SpriteKind>)},
    {0xB0A000, "particle_looks", "nameSpriteMaterial", GAME_MEMBER(nameSpriteMaterial)},
    {0xB0A0B0, "particle_looks", "constructTracer", GAME_MEMBER((constructKind<TracerKind, exe::vtable::EffectsTracer, ParticleKind::kTracer>))},
    {0xB0A4E0, "particle_looks", "destroyTracer", GAME_MEMBER(destroyTracer)},
    {0xB0A920, "particle_looks", "loadTracerPictures", GAME_MEMBER(loadTracerPictures)},
    {0xB0AD50, "particle_looks", "readTracer", GAME_MEMBER(readKind<TracerKind>)},
};
extern "C" const x32::Fn k3a_00AF3B50 = GAME_REGISTERS(nameOfPicture); extern "C" void k3_00AF3B50(x32::Cpu& c) { k3a_00AF3B50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B00880 = GAME_MEMBER(constructPicture); extern "C" void k3_00B00880(x32::Cpu& c) { k3a_00B00880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B00EE0 = GAME_MEMBER(appendPicture); extern "C" void k3_00B00EE0(x32::Cpu& c) { k3a_00B00EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B00F30 = GAME_MEMBER(clearPictures); extern "C" void k3_00B00F30(x32::Cpu& c) { k3a_00B00F30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
