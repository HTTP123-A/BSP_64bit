// calls_setup.h - the functions of the game behind setup.cpp: loading, classes, light and weather, message maps, powerups, saved scores.
#pragma once
#include "../shared/owners.h"
#include "calls_screens.h"
#include "../shared/limits.h"
#include "sky_look.h"

namespace x32 { void glog(const char* format, ...); }

namespace script {
// ---- loading
struct WaitScreen;

inline void showWait(WaitScreen* screen) { thiscall<void, ::game::exe::fn::pleaseWaitScreen::showWithWorker>(screen, 1); }
inline void hideWait(WaitScreen* screen) { thiscall<void, ::game::exe::fn::pleaseWaitScreen::hide>(screen); }
inline void takeControl(bool on) { thiscall<void, ::game::exe::fn::session::setCinematic>(owners::game<Ref<Game>>().get(), static_cast<uint32_t>(on), 0, 1); }
inline void updateEffects(float seconds, const SceneCamera* camera) { thiscall<void, ::game::exe::fn::effectManager::update>(cdecl_<void*, ::game::exe::fn::effects::allEffects>(), seconds, camera); }
struct Sound { union { FIELD(0x78, Ref<uint8_t>, rain); }; };

inline void placeListener() {                                                                             // hears from where the camera is
    Vec3 speed;
    float turn[16];                                                                                       // the whole matrix: 0x68A670 writes 64 bytes
    thiscall<void, ::game::exe::fn::gameInterface::getSoundListener>(owners::view<Ref<Hud>>().get(), turn, &speed);
    vcall<void, 0x4>(owners::sounds<Ref<Sound>>().get(), turn, speed.x, speed.y, speed.z);
}
inline void enterFileBlock(const String& name) { thiscall<void, ::game::exe::fn::vfs::enterFileBlock>(owners::fileSystem<Ref<void>>().get(), &name, 1); }
inline void registerTexts(const String& table) { thiscall<void, ::game::exe::fn::localization::registerTableName>(owners::translator<Ref<void>>().get(), &table); }
inline void reloadTexts() { thiscall<void, ::game::exe::fn::localization::reloadTables>(owners::translator<Ref<void>>().get(), 0); }
inline void showSafeZone() {
    const game::OwnedString page("SafeZoneGui");
    vcall<void, 0x34>(thiscall<void*, ::game::exe::fn::weaponGroups::loadPage>(cdecl_<void*, ::game::exe::fn::gui::managerOf>(), static_cast<const String*>(&page), 1, 0), 1);
}
inline const char* region() { return cdecl_<const char*, ::game::exe::fn::win32::getUserGeographyRegion>(); }

// ---- classes of units
using PerClass = int32_t[game::limits::kUnitClasses];                                                   // shared/limits.h
struct ClassList {                                                                                        // each loaded class has a place in the list
    union {
        FIELD(0x04, Ref<game::Counted<game::CountedObject>>, loaded);
        FIELD(0x08, int32_t, count);
        FIELD(0x10, PerClass, placeOf);                                                                     // by number of the class
        FIELD(0x2010, PerClass, usedInstead);                                                               // by number of the class: itself, or the class that replaces it
    };
};
static_assert(0x10 + sizeof(PerClass) == 0x2010, "ClassList layout of the game: limits::kUnitClasses is fixed by it");
inline ClassList* classList() { return cdecl_<ClassList*, ::game::exe::fn::mission::unitClasses>(); }
inline void growClassList(ClassList* list, int32_t count) { thiscall<void, ::game::exe::fn::vehicleClassRegistry::resizeCache>(&list->loaded, count); }
inline void needClassFor(int32_t number, int32_t side) { fastcall<void, ::game::exe::fn::mission::needUnitClass>(ptr<void>(static_cast<uint32_t>(number)), static_cast<uint32_t>(side)); }

// ---- light, sky, water
inline void ensureLight() { thiscall<void, ::game::exe::fn::scene::ensureDefaultLighting>(owners::game<Ref<Game>>().get()); }
// SetSky: what to give the new sky, the fog and the sea stands in sky_look.h
struct Colour4 { float x, y, z, w; };
struct WaterLook {                                                                                        // ocean_types.h WaveField
    union {
        FIELD(0x34, float, reflectionMultiplier);
        FIELD(0x350, Colour4, skyReflection);
        FIELD(0x36C, Colour4, localReflection);
        FIELD(0x37C, Colour4, reflection);
        FIELD(0x38C, Colour4, refraction);
        FIELD(0x3DC, Colour4, spray);
        FIELD(0x3FC, Colour4, refractionShine);
    };
};
struct FogSides { Colour4 of[4]; };
struct Sea { union { FIELD(0x34, Colour4, fog); FIELD(0x44, FogSides, sides); FIELD(0xA8, Ref<WaterLook>, water); FIELD(0xB4, Ref<void>, fogBelow); }; };        // the camera takes its fog from here at every picture (0x78CFF0)
struct SkyOfGame {
    void* atmosphere = owners::game<Ref<Game>>().get()->atmosphere.get();
    void* sky() const { return thiscall<void*, ::game::exe::fn::ocean::BSP_Atmosphere_GetSkyBox>(atmosphere); }
    void newSky(std::string_view name) const { const game::OwnedString text(name); thiscall<void, ::game::exe::fn::atmosphere::replaceSkyBox>(atmosphere, static_cast<const String*>(&text)); }
    void turn(float degrees) const { thiscall<void, ::game::exe::fn::ocean::BSP_SkyBox_SetRotationDegrees>(sky(), degrees); }
    void brightness(float b) const { thiscall<void, ::game::exe::fn::ocean::BSP_SkyBox_SetLuminance>(sky(), b); }
    void unknown(std::string_view name) const { x32::glog("script: SetSky(\"%.*s\"): no stock scene has this sky; brightness %.1f, fog and sea stay", static_cast<int>(name.size()), name.data(), sky_look::kDayBrightness); }
    static void put(Colour4& to, const sky_look::Colour& c) { to.x = c.r; to.y = c.g; to.z = c.b; }          // the fourth value stays
    void fogAndSea(const sky_look::Look& look) const {
        Sea* sea = owners::game<Ref<Game>>().get()->sea.get();
        if (sea == nullptr) return;
        sea->fog = {look.fog.r, look.fog.g, look.fog.b, look.fogLight};
        for (int i = 0; i < 4; ++i) sea->sides.of[i] = {look.fogSides[i].r, look.fogSides[i].g, look.fogSides[i].b, 1.0f};
        if (void* below = sea->fogBelow.get()) {
            thiscall<void, ::game::exe::fn::ocean::fogColour>(below, &sea->fog);
            for (int i = 0; i < 4; ++i) thiscall<void, ::game::exe::fn::ocean::fogDirection>(below, &sea->sides.of[i], i);
        }
        WaterLook* water = sea->water.get();
        if (water == nullptr) return;
        put(water->localReflection, look.localReflection);
        put(water->reflection, look.reflection);
        put(water->refraction, look.refraction);
        put(water->refractionShine, look.refractionShine);
        put(water->spray, look.spray);
        water->skyReflection = {look.skyReflection[0], look.skyReflection[1], look.skyReflection[2], look.skyReflection[3]};
        water->reflectionMultiplier = look.reflectionMultiplier;
    }
};
inline void setSky(const String& name) { const SkyOfGame game; sky_look::changeSky(game, name.view(), owners::linearLight()); }
inline void setShallowWater(void* water, const String& name) { thiscall<void, ::game::exe::fn::forward::handle>(water, &name); }
inline void setRainDrops(float share) { stdcall_<void, ::game::exe::fn::rain::setDropNumPercent>(share); }
inline uint32_t cloudKind() { return cdecl_<uint32_t, ::game::exe::fn::script::cloudKindCall>(); }
inline void setCloudAlpha(CloudNode* cloud, float alpha) { thiscall<void, ::game::exe::fn::cloudInstance::setAlpha>(cloud, alpha); }
inline void setAlphaOfAll(CloudNode* node, float alpha) { thiscall<void, ::game::exe::fn::scene::nodeSetAlphaRecursive>(node, alpha); }
inline void addFish(int32_t kind, const Vec3& place) { fastcall<void, ::game::exe::fn::fishSchool::createFromDesc>(ptr<void>(static_cast<uint32_t>(kind)), game::addressOf(&place)); }      // ? kind
inline void addFloatsam(const LuaObject& what) { callWithValue(::game::exe::fn::buoyField::tempAddFloatsam, owners::game<Ref<Game>>().get()->traffic.get(), {}, what, {}); }
inline void addTraffic(const LuaObject& what) { callWithValue(::game::exe::fn::trafficManager::tempAddAnim, owners::game<Ref<Game>>().get()->traffic.get(), {}, what, {}); }
inline void removeAdded(const String& name) { thiscall<void, ::game::exe::fn::trafficManager::removeTempAdded>(owners::game<Ref<Game>>().get()->traffic.get(), &name); }

// ---- message maps: which voice says what
inline void loadMessageMap(const String& name, int32_t number) { thiscall<void, ::game::exe::fn::messageManager::loadMessageMap>(owners::game<Ref<Game>>().get()->messageMaps.get(), &name, number); }
inline void unloadMessageMap(const String& name, int32_t number) { thiscall<void, ::game::exe::fn::messageManager::unloadMessageMap>(owners::game<Ref<Game>>().get()->messageMaps.get(), &name, number); }
struct MapMessage : SayMessage {
    int32_t number;
    uint32_t unload;
    MapMessage(const String& name, int32_t number_, bool unload_) : SayMessage(name), number(number_), unload(unload_) {
        kind = 226;
        vtable = ::game::exe::vtable::SessionMessage;
    }
};
static_assert(offsetof(MapMessage, unload) == 0x24);
inline void sendToAll(const Message& message) { thiscall<void, ::game::exe::fn::mission::sendToAll>(&owners::game<Ref<Game>>().get()->session, &message, 1); }

// ---- scores that are kept, powerups
inline void unlock(const String& name) { SetPlace at; thiscall<void, ::game::exe::fn::stl::nativeStringSetCIInsert>(&owners::game<Ref<Game>>().get()->unlocks, &at, &name); }
inline void addSideLoss(int32_t side, const String& kind, int32_t count) { thiscall<void, ::game::exe::fn::missionScoring::addPartyLoss>(owners::game<Ref<Game>>().get()->scoring.get(), side, &kind, count); }
struct ScoreNode { Ref<ScoreNode> left, root, right; };
struct ScoreSet { union { FIELD(0x04, Ref<ScoreNode>, end); FIELD(0x08, int32_t, count); }; };
inline void eraseAll(ScoreSet* set, ScoreNode* from) { thiscall<void, ::game::exe::fn::stl::missionScoreMapNodeEraseSubtree>(set, from); }
inline void resetRecords(Scoring* scoring) { thiscall<void, ::game::exe::fn::missionPlayerRecords::reset>(scoring); }
struct NameCount { String name; int32_t count; };
struct NameCountNode { Ref<NameCountNode> left, parent, right; NameCount value; uint8_t colour, isEnd; };
struct NameCounts {                                                                                       // sorted by name
    uint32_t unknown00;
    Ref<NameCountNode> end;
    int32_t size;
    int32_t at(const String& name) const {
        for (const NameCountNode* node = end ? end->parent.get() : nullptr; node != nullptr && node->isEnd == 0;) {
            const int order = game::compareNames(name.text(), node->value.name.text());
            if (order == 0) return node->value.count;
            node = (order < 0 ? node->left : node->right).get();
        }
        return 0;
    }
};
struct Powerups;

inline void preparePowerup(const LuaObject* what) { thiscall<void, ::game::exe::fn::powerUpManager::prepareFromLua>(owners::modifiers<Ref<Powerups>>().get(), what); }
inline void pushPowerupNames(int32_t player, const LuaObject* frame) { thiscall<void, ::game::exe::fn::powerUpManager::buildAvailableNamesTable>(owners::modifiers<Ref<Powerups>>().get(), player, frame); }
inline void grantPowerup(int32_t player, const LuaObject* what) { thiscall<void, ::game::exe::fn::powerUpManager::grantItem>(owners::modifiers<Ref<Powerups>>().get(), player, what); }
}  // namespace script
