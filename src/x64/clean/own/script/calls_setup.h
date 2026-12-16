// calls_setup.h - the functions of the game behind setup.cpp: loading, classes, light and weather, message maps, powerups, saved scores.
#pragma once
#include "calls_screens.h"
#include "../shared/limits.h"

namespace script {
// ---- loading
struct WaitScreen;
inline WaitScreen* waitScreen() { return global<Ref<WaitScreen>>(0xE19698).get(); }
inline void showWait(WaitScreen* screen) { thiscall<void, 0x60D6E0>(screen, 1); }
inline void hideWait(WaitScreen* screen) { thiscall<void, 0x60D3E0>(screen); }
inline void takeControl(bool on) { thiscall<void, 0x4CD0F0>(theGame(), static_cast<uint32_t>(on), 0, 1); }
inline void updateEffects(float seconds, const SceneCamera* camera) { thiscall<void, 0x867EE0>(cdecl_<void*, 0x4D1100>(), seconds, camera); }
struct Sound { union { FIELD(0x78, Ref<uint8_t>, rain); }; };
inline Sound* sound() { return global<Ref<Sound>>(0xF8BBD8).get(); }
inline void placeListener() {                                                                             // hears from where the camera is
    Vec3 speed;
    float turn[16];                                                                                       // the whole matrix: 0x68A670 writes 64 bytes
    thiscall<void, 0x68A670>(hud(), turn, &speed);
    vcall<void, 0x4>(sound(), turn, speed.x, speed.y, speed.z);
}
inline void enterFileBlock(const String& name) { thiscall<void, 0xBE0980>(global<Ref<void>>(0x109CEEC).get(), &name, 1); }
inline void registerTexts(const String& table) { thiscall<void, 0xAA0D30>(global<Ref<void>>(0xF8BC4C).get(), &table); }
inline void reloadTexts() { thiscall<void, 0xAA06D0>(global<Ref<void>>(0xF8BC4C).get(), 0); }
inline void showSafeZone() {
    const game::OwnedString page("SafeZoneGui");
    vcall<void, 0x34>(thiscall<void*, 0xAA5840>(cdecl_<void*, 0x4C12B0>(), static_cast<const String*>(&page), 1, 0), 1);
}
inline const char* region() { return cdecl_<const char*, 0x439100>(); }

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
inline ClassList* classList() { return cdecl_<ClassList*, 0x437F50>(); }
inline void growClassList(ClassList* list, int32_t count) { thiscall<void, 0x437BD0>(&list->loaded, count); }
inline void needClassFor(int32_t number, int32_t side) { fastcall<void, 0x95BA60>(ptr<void>(static_cast<uint32_t>(number)), static_cast<uint32_t>(side)); }

// ---- light, sky, water
inline void ensureLight() { thiscall<void, 0x4C9EC0>(theGame()); }
inline void setSky(const String& name) { thiscall<void, 0xBBDF60>(theGame()->atmosphere.get(), &name); }
inline void setShallowWater(void* water, const String& name) { thiscall<void, 0x880220>(water, &name); }
inline void setRainDrops(float share) { stdcall_<void, 0x8003B0>(share); }
inline uint32_t cloudKind() { return cdecl_<uint32_t, 0xBBE290>(); }
inline void setCloudAlpha(CloudNode* cloud, float alpha) { thiscall<void, 0xBBE490>(cloud, alpha); }
inline void setAlphaOfAll(CloudNode* node, float alpha) { thiscall<void, 0x888FC0>(node, alpha); }
inline void addFish(int32_t kind, const Vec3& place) { fastcall<void, 0x709620>(ptr<void>(static_cast<uint32_t>(kind)), game::addressOf(&place)); }      // ? kind
inline void addFloatsam(const LuaObject& what) { callWithValue(0x4A5F30, theGame()->traffic.get(), {}, what, {}); }
inline void addTraffic(const LuaObject& what) { callWithValue(0x49DC00, theGame()->traffic.get(), {}, what, {}); }
inline void removeAdded(const String& name) { thiscall<void, 0x49DE90>(theGame()->traffic.get(), &name); }

// ---- message maps: which voice says what
inline void loadMessageMap(const String& name, int32_t number) { thiscall<void, 0x706760>(theGame()->messageMaps.get(), &name, number); }
inline void unloadMessageMap(const String& name, int32_t number) { thiscall<void, 0x706FC0>(theGame()->messageMaps.get(), &name, number); }
struct MapMessage : SayMessage {
    int32_t number;
    uint32_t unload;
    MapMessage(const String& name, int32_t number_, bool unload_) : SayMessage(name), number(number_), unload(unload_) {
        kind = 226;
        vtable = 0xD03644;
    }
};
static_assert(offsetof(MapMessage, unload) == 0x24);
inline void sendToAll(const Message& message) { thiscall<void, 0x76A9F0>(&theGame()->session, &message, 1); }

// ---- scores that are kept, powerups
inline void unlock(const String& name) { SetPlace at; thiscall<void, 0x4D0640>(&theGame()->unlocks, &at, &name); }
inline void addSideLoss(int32_t side, const String& kind, int32_t count) { thiscall<void, 0x90ED90>(theGame()->scoring.get(), side, &kind, count); }
struct ScoreNode { Ref<ScoreNode> left, root, right; };
struct ScoreSet { union { FIELD(0x04, Ref<ScoreNode>, end); FIELD(0x08, int32_t, count); }; };
inline void eraseAll(ScoreSet* set, ScoreNode* from) { thiscall<void, 0x7FD510>(set, from); }
inline void resetRecords(Scoring* scoring) { thiscall<void, 0x916980>(scoring); }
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
inline Powerups* powerups() { return global<Ref<Powerups>>(0xF88C30).get(); }
inline void preparePowerup(const LuaObject* what) { thiscall<void, 0x8E9FD0>(powerups(), what); }
inline void pushPowerupNames(int32_t player, const LuaObject* frame) { thiscall<void, 0x8EAB00>(powerups(), player, frame); }
inline void grantPowerup(int32_t player, const LuaObject* what) { thiscall<void, 0x8EDDC0>(powerups(), player, what); }
}  // namespace script
