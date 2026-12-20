// field_life_bridge.cpp - the exe's side of OceanLife (ocean_life.h): the rows the game calls, the owners, and what the native sea asks of the 32-bit game.
// The one file of the pair that knows addresses of the exe. A row does nothing but find the owner of its shell and call the method.
#include "ocean_life.h"
#include "shadow_parts.h"
#include "../exe/addresses.h"
#include "own/native64/marshal_ocean_life.h"
#include "own/native64/marshal_ocean_settings.h"
#include "../shared/retired_watch.h"

namespace game::ocean {
OceanSettings& settings() { static OceanSettings one; return one; }
Owners<OceanLife>& seas() { static Owners<OceanLife> owners; return owners; }

namespace bridge {
void forgetSections(Geometry* geometry) { call(::game::exe::fn::mesh::forgetSections, geometry); }
void setNumbers(Geometry* geometry, IndexStream* numbers) { call(::game::exe::fn::menu::setNumbers, geometry, {numbers}); }
void appendSection(Geometry* geometry, Section* section) { call(::game::exe::fn::menu::appendSection, geometry, {section}); }
void setMaterial(Section* section, Material* material) { call(::game::exe::fn::section::setMaterial, section, {material}); }
void addStream(Section* section, VertexStream* stream) { call(::game::exe::fn::render::addStream, section, {stream}); }
void setLayout(Section* section, VertexLayout* layout) { call(::game::exe::fn::render::setLayout, section, {layout}); }
void resizeGenerator(HeightGenerator* generator, Size size) {
    constexpr int kResize = 3;
    callVirtual(generator, kResize, {size.width, size.height});
}
void toHalf(u16* out, const float* values, u32 count) { call(::game::exe::fn::effects::toHalf, 0, {out, values, count}); }
void clearFlags(Camera* camera, u32 flags) { call(::game::exe::fn::render::clearFlags, camera, {flags}); }
void clearColour(Camera* camera, u32 colour) { call(::game::exe::fn::render::clearColour, camera, {colour}); }
void setViewport(Camera* camera, Viewport* viewport) { call(::game::exe::fn::render::setViewport, camera, {viewport}); }
void viewportSize(Viewport* viewport, Size size) { call(::game::exe::fn::render::viewportSize, viewport, {&size}); }
void endNode(Node* node) { call(::game::exe::fn::effects::endNode, node); }
void forgetOwner(Material* above, Material* under) {
    for (Material* material : {above, under}) call(::game::exe::fn::menu::setOwner, material, {0, 0});
}
void setTables(Legacy32_OceanLife* sea, Tables tables) {
    sea->table = tables == Tables::kLife ? ::game::exe::vtable::FieldLife : ::game::exe::vtable::FieldLifeBase;
    sea->watched.table = tables == Tables::kLife ? ::game::exe::vtable::FieldLifeWatched : ::game::exe::vtable::FieldLifeBaseWatched;
}
void constructBase(Legacy32_OceanLife* sea, Scene* scene) { call(::game::exe::fn::ocean::fieldBase, sea, {scene}); }
void createPictures(Legacy32_OceanLife* sea, Format format, Size size) { call(::game::exe::fn::ocean::createPictures, sea, {format, &size}); }
void createMaterials(Legacy32_OceanLife* sea) { call(::game::exe::fn::ocean::fieldPictures, sea); }
void endWatched(Legacy32_OceanLife* sea) { call(::game::exe::fn::render::endLinked, &sea->watched); }
void takeSettings() { settings().hasHalfFloats = global<u8>(::game::exe::var::ocean::hasHalfFloats); }   // written by 73D410, which runs as the translated code (boot/hooks.cpp owns it)
}  // namespace bridge

namespace {
using native64::OceanLifeMarshal; using native64::shellAddress;
const bool retiredQuality = retire(::game::exe::var::ocean::quality, 4, "ocean::quality");   // the exe's word of OceanSettings::askedQuality: nothing touches it any more
const bool twinned = native64::registerFixed<OceanSettings, native64::OceanSettingsMarshal, &settings>() &&
                     native64::registerTwin<Legacy32_OceanLife, OceanLife, OceanLifeMarshal, &seas, native64::FixedTwin<OceanSettings, native64::OceanSettingsMarshal, &settings>>();

// the owner of a sea; a sea made before its owner could be (a captured state) is taken over: from then on the shell holds no second pointer to what the owner has
OceanLife& lifeOf(Legacy32_OceanLife* shell) {
    OceanLife& life = *seas().adopt(shellAddress(shell), [shell](OceanLife& taken) {
        native64::Check game;
        OceanLifeMarshal::importFrom(*shell, taken, game);
        OceanLifeMarshal::emptyPointers(*shell);
    });
    life.shell = shell;
    return life;
}

void build(Legacy32_OceanLife* self) { lifeOf(self).buildGrid(); }
void setQuality(Legacy32_OceanLife* self, s32 quality) { lifeOf(self).setQuality(quality); }
void uploadHeights(Legacy32_OceanLife* self) { lifeOf(self).uploadHeights(); }
Vec2* sampleSlopeOf(Legacy32_OceanLife* self, Vec2* out, float x, float z) { *out = sampleSlope(*self, x, z); return out; }   // only shared fields: no owner asked
s32 nothing(void*, u32, u32, u32) { return 0; }
Legacy32_OceanLife* construct(Legacy32_OceanLife* self, Scene* scene, bool isSimple) {
    seas().make(shellAddress(self), self)->construct(scene, isSimple);
    return self;
}
Legacy32_OceanLife* create(Scene* scene, bool isSimple) {
    return construct(static_cast<Legacy32_OceanLife*>(allocate(sizeof(Legacy32_OceanLife))), scene, isSimple);
}
void destruct(Legacy32_OceanLife* self) {
    lifeOf(self).end();
    OceanLifeMarshal::emptyPointers(*self);
    seas().drop(shellAddress(self));
}

x32::Rep rows[] = {
    {0xBA5240, "ocean_life", "buildGrid", GAME_MEMBER(build)},
    {0xBA6BD0, "ocean_life", "setQuality", GAME_MEMBER(setQuality)},
    {0xBA5030, "ocean_life", "uploadHeights", GAME_MEMBER(uploadHeights)},
    {0xBA2B50, "ocean_life", "sampleSlope", GAME_MEMBER(sampleSlopeOf)},
    {0xBA2470, "ocean_life", "nothing", GAME_MEMBER(nothing)},
    {0xBA6C40, "ocean_life", "construct", GAME_MEMBER(construct)},
    {0xBA6FB0, "ocean_life", "create", GAME_REGISTERS(create)},
    {0xBA24B0, "ocean_life", "destruct", GAME_MEMBER(destruct)},
    {0xB9A330, "ocean_life", "forgetQuality", GAME_STDCALL(forgetQuality)},
};
const bool installed = install(rows);
}  // namespace

void forgetQuality() { settings().askedQuality = 0; }
ShadowParts shadowPartsOf(void* sea) {
    const OceanLife& life = lifeOf(static_cast<Legacy32_OceanLife*>(sea));
    return {shellAddress(life.shadow), shellAddress(life.shadowCamera), shellAddress(life.shadowTargets)};
}
}  // namespace game::ocean
extern "C" const x32::Fn k3a_00BA5240 = GAME_MEMBER((game::ocean::build)); extern "C" void k3_00BA5240(x32::Cpu& c) { k3a_00BA5240(c); }   // K3 direct target
