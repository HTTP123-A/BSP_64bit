// part_kinds.cpp - the kinds of parts an effect can have: their beginning, their end, and the parts they make.
#include "effect_parts.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects {
void PartKind::construct(u32 itsTable) {
    table = itsTable;
    users = 1;
    name.construct();
    atStart = isNear = 0;
    startStep = 0;
    range = 0.0f;
}
void PartKind::destroy() {
    table = calls::kPartKindTable;
    name.destroy();
    call(calls::kEndCounted, this);
}

namespace {
constexpr u32 kModelKindTable = 0xD0D5B4, kShakeKindTable = 0xD0D5F4, kFlareKindTable = 0xD0D614, kDropsKindTable = 0xD0D634, kLightKindTable = 0xD0D654, kSplashKindTable = 0xD0D674;
constexpr u32 kConstantForceTable = 0xD0D76C, kAlternatingForceTable = 0xD0D7AC, kStormKindTable = 0xD0DA38, kTraceLineTable = 0xD0D4A4;

// ---- their own fields
struct ModelKind : PartKind { String file; Array<Counted<SystemKind>> systems; };
struct ShakeKind : PartKind { u8 isOff, unknown21[3]; float reach, strength; };
struct FlareKind : PartKind { u8 unknown20[8]; Array<Ref<void>> rays; };
struct DropsKind : PartKind { u8 unknown20[0x28]; Ref<CountedObject> texture; };
struct Lightning { float from, to; String name; u32 unknown10; };         // ?
struct StormKind : PartKind { u8 unknown20[0x20]; String sound; Array<Lightning> lightnings; u32 unknown54; };
struct TraceLineKind { u32 table; u8 unknown04[0x3C]; Ref<CountedObject> material, drawing; u32 unknown48; Ref<void> points; u8 unknown50[0x30]; PartKind part; };
static_assert(sizeof(Lightning) == 0x14 && sizeof(ModelKind) == 0x34);
FIELD_AT(ModelKind, systems, 0x28); FIELD_AT(DropsKind, texture, 0x48); FIELD_AT(StormKind, sound, 0x40); FIELD_AT(StormKind, lightnings, 0x48); FIELD_AT(TraceLineKind, part, 0x80);

// ---- beginning
template <u32 TABLE> PartKind* construct(PartKind* kind) { kind->construct(TABLE); return kind; }
ModelKind* constructModel(ModelKind* kind) {
    kind->construct(kModelKindTable);
    kind->file.construct();
    kind->systems = {};
    return kind;
}
FlareKind* constructFlare(FlareKind* kind) { kind->construct(kFlareKindTable); kind->rays = {}; return kind; }
StormKind* constructStorm(StormKind* kind) {
    kind->construct(kStormKindTable);
    kind->sound.construct();
    kind->lightnings = {};
    return kind;
}

// ---- lists of lightnings
Lightning* copyLightning(Lightning* to, const Lightning* from) {
    to->from = from->from;
    to->to = from->to;
    to->name.construct(from->name.view());
    to->unknown10 = from->unknown10;
    return to;
}
void resizeLightnings(Array<Lightning>* list, s32 wanted) {
    wanted = std::max(wanted, 0);
    if (wanted > list->capacity) list->reserve(wanted);
    for (s32 i = list->count; i < wanted; ++i) std::memset(static_cast<void*>(&(*list)[i]), 0, sizeof(Lightning));
    while (list->count > wanted) (*list)[--list->count].name.destroy();
    list->count = wanted;
}
void appendLightning(Array<Lightning>* list, const Lightning* one) {
    const Lightning copy = *one;                                          // it may stand in this list
    if (list->count == list->capacity) list->reserve(std::max(2 * list->capacity, 1));
    copyLightning(&(*list)[list->count++], &copy);
}
void appendKind(Array<Counted<PartKind>>* list, const Counted<PartKind>* one) {
    if (list->count == list->capacity) list->reserve(std::max(2 * list->capacity, 1));
    list->append(*one);
}

// ---- end
void destroyPartKind(PartKind* kind) { kind->destroy(); }
void destroyModelKind(ModelKind* kind) {
    kind->table = kModelKindTable;
    kind->systems.resize(0);
    release(kind->systems.items.get());
    kind->file.destroy();
    kind->destroy();
}
void destroyDropsKind(DropsKind* kind) {
    kind->table = kDropsKindTable;
    static_cast<Counted<CountedObject>&>(kind->texture).set(nullptr);
    kind->destroy();
}
struct StormFields { String sound; Array<Lightning> lightnings; };
void destroyStormFields(StormFields* fields) {
    resizeLightnings(&fields->lightnings, 0);
    release(fields->lightnings.items.get());
    fields->sound.destroy();
}
void destroyStormKind(StormKind* kind) {
    kind->table = kStormKindTable;
    destroyStormFields(reinterpret_cast<StormFields*>(&kind->sound));
    kind->destroy();
}
void destroyTraceLine(TraceLineKind* kind) {
    kind->table = kTraceLineTable;
    static_cast<Counted<CountedObject>&>(kind->material).set(nullptr);
    static_cast<Counted<CountedObject>&>(kind->drawing).set(nullptr);
    release(kind->points.get());
    kind->points.address = 0;
}
void destroyTraceLineKind(TraceLineKind* kind) {
    kind->part.destroy();
    destroyTraceLine(kind);
}

// ---- making the part
template <u32 CONSTRUCT, u32 BYTES> u32 createPart(PartKind* kind, Effect* effect) { return call(CONSTRUCT, allocate(BYTES), {kind, effect}); }
u32 createModelPart(PartKind* kind, Effect* effect) {                     // null when the options say: no models
    struct Options { u32 table; u8 hasNoModels; };
    return call<Options*>(calls::kModelOptions, 0)->hasNoModels ? 0 : createPart<calls::kModelPartConstruct, 0x20>(kind, effect);
}
u32 shakeCamera(ShakeKind* kind, Effect* effect) {                        // happens at once, there is no part
    Target* player = world()->player.get();
    if (kind->isOff || !player) return 0;
    if (!player->poseIsFresh) call(calls::kRefreshPose, player);
    const float strength = (1.0f - length(effect->place() - player->place) / kind->reach) * kind->strength;
    if (strength > 0.0f) call(calls::kShakeCamera, player, {strength});
    return 0;
}
bool isModelSeen(ModelKind* kind, const Vec3* place, SceneNode* camera) { // one that runs for ever counts as seen
    for (const Counted<SystemKind>& system : kind->systems) {
        if (system->isLooping) return true;
        float distance = 0.0f;
        if (callFloat(calls::kSystemFade, system, {place->x, place->y, place->z, camera, &distance}) > 0.0f && call<bool>(calls::kSystemIsSeen, system, {place->x, place->y, place->z, camera})) return true;
    }
    return false;
}

// ---- kinds of effects, found by number or by name
bool findPart(const EffectKind* kind, const String* name, Counted<PartKind>* part, s32* number) {
    const s32 found = kind->findPart(*name);
    if (found < 0) return false;
    part->set(kind->parts[found].get());
    *number = found;
    return true;
}
void setIdentity(EffectKind* kind, s32 number, const String* name) {
    kind->number = number;
    if (&kind->name != name) kind->name.assign(name->view());
}
void* effectKinds() { return call<void*>(calls::kEffectKinds, 0); }
u32 idOfEffect(const String* name) { return call(calls::kIdOfEffect, effectKinds(), {name}); }
Ref<EffectKind>* effectByNumber(Ref<EffectKind>* out, s32 number, u32 isSure) {
    call(calls::kEffectById, effectKinds(), {out, number, isSure});
    return out;
}
Ref<EffectKind>* findEffect(void* kinds, Ref<EffectKind>* out, const String* name, u32 isSure) {
    if (name->length == 0) out->address = 0;
    else call(calls::kEffectById, kinds, {out, call(calls::kIdOfEffect, kinds, {name}), isSure});
    return out;
}
Ref<EffectKind>* effectByName(Ref<EffectKind>* out, const String* name, u32 isSure) { return findEffect(effectKinds(), out, name, isSure); }

// ---- particle files that stay loaded
constexpr u32 kParticleFilesObject = 0xF87668, kLoadedSystemTable = 0xD0D418;
void forgetParticleFiles(u32* table) {
    global<u32>(kParticleFilesObject) = 0;
    *table = calls::kSingletonTable;
}
String* nameOfParticleFile(String* out, const String* name, u32) {
    out->construct(name->view());
    return out;
}
void destroyLoadedSystem(SystemKind* system) {
    system->table = kLoadedSystemTable;
    call(calls::kForgetFile, call<u8*>(calls::kParticleFiles, 0) + 4, {&system->name});
    system->destroy();
}

x32::Rep rows[] = {
    {0x868D70, "effect_part_kinds", "createWaterTracer", GAME_MEMBER((createPart<0x8744A0, 0x3C>))},
    {0x869370, "effect_part_kinds", "createStorm", GAME_MEMBER((createPart<calls::kStormPartConstruct, 0x24>))},
    {0x8693E0, "effect_part_kinds", "createDrops", GAME_MEMBER((createPart<calls::kDropsPartConstruct, 0x24>))},
    {0x869450, "effect_part_kinds", "createLight", GAME_MEMBER((createPart<0x8740E0, 0x24>))},
    {0x869D70, "effect_part_kinds", "isModelSeen", GAME_MEMBER(isModelSeen)},
    {0x86A200, "effect_part_kinds", "forgetParticleFiles", GAME_MEMBER(forgetParticleFiles)},
    {0x86A820, "effect_part_kinds", "shakeCamera", GAME_MEMBER(shakeCamera)},
    {0x86AD50, "effect_part_kinds", "destroyTraceLine", GAME_MEMBER(destroyTraceLine)},
    {0x86B100, "effect_part_kinds", "findPart", GAME_MEMBER(findPart)},
    {0x86B1C0, "effect_part_kinds", "createModelPart", GAME_MEMBER(createModelPart)},
    {0x86B7E0, "effect_part_kinds", "destroyPartKind", GAME_MEMBER(destroyPartKind)},
    {0x86B870, "effect_part_kinds", "setIdentity", GAME_MEMBER(setIdentity)},
    {0x86B9B0, "effect_part_kinds", "destroyTraceLineKind", GAME_MEMBER(destroyTraceLineKind)},
    {0x86BA10, "effect_part_kinds", "nameOfParticleFile", GAME_STDCALL(nameOfParticleFile)},
    {0x86BB80, "effect_part_kinds", "destroyModelKind", GAME_MEMBER(destroyModelKind)},
    {0x86BC80, "effect_part_kinds", "constructModel", GAME_MEMBER(constructModel)},
    {0x86BD30, "effect_part_kinds", "constructShake", GAME_MEMBER(construct<kShakeKindTable>)},
    {0x86BD70, "effect_part_kinds", "constructFlare", GAME_MEMBER(constructFlare)},
    {0x86BDC0, "effect_part_kinds", "constructDrops", GAME_MEMBER(construct<kDropsKindTable>)},
    {0x86BE00, "effect_part_kinds", "constructLight", GAME_MEMBER(construct<kLightKindTable>)},
    {0x86BE40, "effect_part_kinds", "constructSplash", GAME_MEMBER(construct<kSplashKindTable>)},
    {0x86CD40, "effect_part_kinds", "destroyDropsKind", GAME_MEMBER(destroyDropsKind)},
    {0x86CDB0, "effect_part_kinds", "copyLightning", GAME_MEMBER(copyLightning)},
    {0x86CF90, "effect_part_kinds", "constructConstantForce", GAME_MEMBER(construct<kConstantForceTable>)},
    {0x86D030, "effect_part_kinds", "constructAlternatingForce", GAME_MEMBER(construct<kAlternatingForceTable>)},
    {0x86E670, "effect_part_kinds", "appendLightning", GAME_MEMBER(appendLightning)},
    {0x86E6F0, "effect_part_kinds", "resizeLightnings", GAME_MEMBER(resizeLightnings)},
    {0x86EB60, "effect_part_kinds", "appendKind", GAME_MEMBER(appendKind)},
    {0x86FB40, "effect_part_kinds", "destroyStormFields", GAME_MEMBER(destroyStormFields)},
    {0x86FBC0, "effect_part_kinds", "destroyStormKind", GAME_MEMBER(destroyStormKind)},
    {0x86FEC0, "effect_part_kinds", "constructStorm", GAME_MEMBER(constructStorm)},
    {0x870CD0, "effect_part_kinds", "effectByNumber", GAME_REGISTERS(effectByNumber)},
    {0x871A90, "effect_part_kinds", "idOfEffect", GAME_MEMBER(idOfEffect)},
    {0x871B50, "effect_part_kinds", "findEffect", GAME_MEMBER(findEffect)},
    {0x871BA0, "effect_part_kinds", "effectByName", GAME_REGISTERS(effectByName)},
    {0x871CA0, "effect_part_kinds", "destroyLoadedSystem", GAME_MEMBER(destroyLoadedSystem)},
};
extern "C" const x32::Fn k3a_0086B7E0 = GAME_MEMBER(destroyPartKind); extern "C" void k3_0086B7E0(x32::Cpu& c) { k3a_0086B7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0086B870 = GAME_MEMBER(setIdentity); extern "C" void k3_0086B870(x32::Cpu& c) { k3a_0086B870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0086CDB0 = GAME_MEMBER(copyLightning); extern "C" void k3_0086CDB0(x32::Cpu& c) { k3a_0086CDB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00870CD0 = GAME_REGISTERS(effectByNumber); extern "C" void k3_00870CD0(x32::Cpu& c) { k3a_00870CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00871BA0 = GAME_REGISTERS(effectByName); extern "C" void k3_00871BA0(x32::Cpu& c) { k3a_00871BA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace effects
