// calls_screens.h - the functions of the game behind screens.cpp: map, counters, widgets, keys, spoken messages.
#pragma once
#include "../shared/owners.h"
#include "calls.h"

namespace script {
// ---- map, markers and other screens
inline void showOnMap(MapScreen* map, const char* node, bool on) { const String s = passed(node); thiscall<void, ::game::exe::fn::hudMapScreen::setNodeVisibleByName>(map, s.length, s.characters, static_cast<uint32_t>(on)); }
inline void highlightOnMap(MapScreen* map, const Unit* unit, bool on) { thiscall<void, ::game::exe::fn::hudMapScreen::setUnitHighlight>(map, unit, static_cast<uint32_t>(on)); }
struct SetPlace { uint32_t set, node, isNew; };                                                           // where an entry of a set is
inline void addUnitToSet(void* set, const Unit* unit) { SetPlace at; const uint32_t key = game::addressOf(unit); thiscall<void, ::game::exe::fn::script::addUnitToSetCall>(set, &at, &key); }
inline void removeFromArrows(void* set, const Unit* unit) {
    SetPlace at, after;
    const uint32_t key = game::addressOf(unit);
    thiscall<void, ::game::exe::fn::script::removeFromArrowsCall>(set, &at, &key);
    if (at.node != field<uint32_t>(set, 4)) thiscall<void, ::game::exe::fn::script::unitSetErase>(set, &after, at.set, at.node);      // 4: the end
}
inline void allowInput(int32_t input) { SetPlace at; thiscall<void, ::game::exe::fn::stl::treeInsertUniqueIntKeyN14>(&owners::game<Ref<Game>>().get()->allowedInputs, &at, &input); }
inline void forbidInput(int32_t input) { thiscall<void, ::game::exe::fn::script::forbidInputCall>(owners::game<Ref<Game>>().get(), input); }
inline void expandObjectives(ObjectivesScreen* screen, bool on) { thiscall<void, ::game::exe::fn::hudObjectivesScreen::setExpanded>(screen, static_cast<uint32_t>(on)); }
inline void ping(int32_t player, float x, float z) { thiscall<void, ::game::exe::fn::mapPing::addLocal>(ptr<void>(static_cast<uint32_t>(player)), x, z); }
inline void blackBars(Hud* screens, bool on) {
    if (on) { thiscall<void, ::game::exe::fn::hudEngineMovieScreen::showBlackBars>(screens->movieBars.get()); thiscall<void, ::game::exe::fn::hudMovieScreen::showBlackBars>(screens->movieCameraNew.get()); }
    else { thiscall<void, ::game::exe::fn::hudEngineMovieScreen::hideBlackBars>(screens->movieBars.get()); thiscall<void, ::game::exe::fn::hudMovieScreen::hideBlackBars>(screens->movieCameraNew.get()); }
}
inline void showHealthOf(void* counters, int32_t slot, const game::Array<Ref<Unit>>& units, const char* text) { const String s = passed(text); thiscall<void, ::game::exe::fn::hudCounters::sendDisplayUnitHP>(counters, slot, &units, s.length, s.characters); }
inline void hideHealth(void* counters, int32_t slot) { thiscall<void, ::game::exe::fn::hudCounters::sendHideUnitHP>(counters, slot); }
inline void showScores(void* counters, int32_t slot, int32_t player, const char* a, const char* b, int32_t first, int32_t second) {
    const String s = passed(a), t = passed(b);
    thiscall<void, ::game::exe::fn::hudCounters::sendDisplayScorePair>(counters, slot, player, s.length, s.characters, t.length, t.characters, first, second);
}
inline void showScore(void* counters, int32_t slot, int32_t player, const char* a, const char* b) {
    const String s = passed(a), t = passed(b);
    thiscall<void, ::game::exe::fn::hudCounters::sendDisplayScore>(counters, slot, player, s.length, s.characters, t.length, t.characters);
}
inline void hideScore(void* counters, int32_t slot, int32_t player) { thiscall<void, ::game::exe::fn::hudCounters::sendHideScore>(counters, slot, player); }
inline void setCounter(void* counters, float value) { thiscall<void, ::game::exe::fn::hudCounter::setValue>(counters, value); }
struct SceneNode { union { FIELD(0x30, Ref<SceneNode>, parent); FIELD(0xAC, float, visibility); }; };
inline SceneNode* nodeByName(void* scene, const String& name) { return thiscall<SceneNode*, ::game::exe::fn::scene::findNodeByName>(scene, &name, 1); }
inline SceneNode* nodeByNameExcept(void* scene, const String& name, const String& group) { return thiscall<SceneNode*, ::game::exe::fn::scene::findNodeByNameExcludingProvisional>(scene, &name, &group); }
inline SceneNode* childByName(SceneNode* node, const String& name) { return thiscall<SceneNode*, ::game::exe::fn::scene::findChild>(node, &name, 1); }
inline const String& nameOf(const SceneNode* node) { return *thiscall<const String*, ::game::exe::fn::node::nameOf>(node); }
inline void setVisibility(SceneNode* node, float visibility) { thiscall<void, ::game::exe::fn::node::setVisibility>(node, visibility, 0); }
struct Widget { union { FIELD(0xF4, String, text); }; };
inline Widget* widgetNamed(const LuaObject* name) { return thiscall<Widget*, ::game::exe::fn::luaGui::findWidgetFromStringArg>(name); }
inline bool isShown(const Widget* widget) { return vcall<bool, 0x38>(widget); }
inline void highlight(const Widget* widget, bool a, bool b) { thiscall<void, ::game::exe::fn::markerManager::addGuiHighlight>(owners::game<Ref<Game>>().get()->markers.get(), widget, static_cast<uint32_t>(a), static_cast<uint32_t>(b)); }      // ? the two
inline void endHighlight(const Widget* widget) { thiscall<void, ::game::exe::fn::markerManager::removeGuiHighlight>(owners::game<Ref<Game>>().get()->markers.get(), widget); }
inline void darken(Hud* screens, float darkness, float seconds, const String& name) { thiscall<void, ::game::exe::fn::hudNarrativeScreen::armBlackoutFade>(screens->narrative.get(), darkness, seconds, &name); }
inline float usualFadeSeconds() { return field<float>(cdecl_<void*, ::game::exe::fn::score::settings>(), 0xE0); }
struct InputModifiers { uint8_t flag[4]; };                                                               // 0 = the two sticks are swapped. ? the others
inline InputModifiers& inputModifiers() { return global<InputModifiers>(::game::exe::var::menu::soundAnswerValue); }
inline InputModifiers& inputModifiersBefore() { return global<InputModifiers>(::game::exe::var::menu::soundAnswerValue2); }
inline float usualViewAngle() { return global<float>(::game::exe::var::settings::debugCameraValue); }
inline void saveInputModifiers() { cdecl_<void, ::game::exe::fn::optionsScreen::saveInputModifiers>(); }
struct InputContext { union { FIELD(0x24, float, weight); FIELD(0x28, uint8_t, isOn); uint8_t size[0x30]; }; };      // ? weight
inline const InputContext* inputContext(int32_t i) {                                                     // null: there is no such one
    void* const manager = cdecl_<void*, ::game::exe::fn::input::get>();
    return i >= 0 && i < field<int32_t>(manager, 8) ? &field<Ref<InputContext>>(manager, 4).get()[i] : nullptr;
}
inline void pressInput(int32_t input, float value, const String& name, float seconds) { thiscall<void, ::game::exe::fn::hackInput::queuePress>(owners::game<Ref<Game>>().get(), input, value, &name, seconds); }
inline void inputsOf(int32_t action, game::Vector<String>* keys, game::Vector<String>* pads) { thiscall<void, ::game::exe::fn::inputSettings::collectActionBindingTexts>(cdecl_<void*, ::game::exe::fn::mission::inputSettings>(), action, keys, pads); }      // ? which is which
inline void activeDialogs(game::Vector<String>* names) { thiscall<void, ::game::exe::fn::dialogRegistry::collectActiveIds>(owners::game<Ref<Game>>().get()->dialogs.get(), names); }
inline float angleBetween(const Vec3& direction, const Vec3& other, float* sideways) {                    // answers both parts in radians: ? sideways, up
    float part[2];
    thiscall<void, ::game::exe::fn::camera::directionAngleDelta>(part, direction.x, direction.y, direction.z, other.x, other.y, other.z);
    *sideways = part[0];
    return part[1];
}
inline void setPositionAndTurn(MovieCamera* camera, const Vec3& p, const Vec3& turn) { thiscall<void, ::game::exe::fn::movCam::setPosRotZoom>(camera, p.x, p.y, p.z, turn.x, turn.y, turn.z); }

// ---- spoken messages

inline void clearWaitingMessages() { thiscall<void, ::game::exe::fn::warningManager::clearWaitingQueue>(owners::missionEvents<Ref<Warnings>>().get()); }
inline void say(const game::Vector<String>& texts, const Unit* a, const Unit* b) { thiscall<void, ::game::exe::fn::warningManager::reportFirstString>(owners::missionEvents<Ref<Warnings>>().get(), &texts, a, b); }
inline void sayInstead(const game::Vector<String>& texts, const Unit* a, const Unit* b) { thiscall<void, ::game::exe::fn::warningManager::reportStringList>(owners::missionEvents<Ref<Warnings>>().get(), &texts, a, b); }
inline uint8_t& messagesOffFor(const Unit* unit) { const uint32_t key = game::addressOf(unit); return *thiscall<uint8_t*, ::game::exe::fn::role::toBeShown>(&owners::missionEvents<Ref<Warnings>>().get()->offFor, &key); }
inline void addListener(const String& channel, const String& name, const LuaObject& what) { callWithValue(::game::exe::fn::warningManager::addListener, owners::missionEvents<Ref<Warnings>>().get(), {&channel, &name}, what, {}); }
inline void removeListener(const String& channel, const String& name) {                                       // while a mission is left there may be no warnings any more: our patch at 8C6AE7
    if (Warnings* const all = owners::missionEvents<Ref<Warnings>>().get()) thiscall<void, ::game::exe::fn::warningManager::removeListener>(all, &channel, &name);
}
inline bool hasListener(const String& channel, const String& name) { return thiscall<bool, ::game::exe::fn::script::hasListenerCall>(owners::missionEvents<Ref<Warnings>>().get(), &channel, &name); }
struct SayMessage : Message {                                                                             // a message for another machine
    static constexpr uint8_t kKind = 231;
    explicit SayMessage(const String& text) : Message(kKind, ::game::exe::var::script::textWv) {
        String copy;
        copy.construct(text.view());
        std::memcpy(static_cast<void*>(&unitNumber), static_cast<const void*>(&copy), sizeof copy);       // its text lies in the place of the unit
    }
    ~SayMessage() { reinterpret_cast<String*>(&unitNumber)->destroy(); }
    uint32_t secondHalfOfText;
};
static_assert(offsetof(Message, unitNumber) == 0x18 && sizeof(SayMessage) >= 0x20);
}  // namespace script
