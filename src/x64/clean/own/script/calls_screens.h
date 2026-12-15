// calls_screens.h - the functions of the game behind screens.cpp: map, counters, widgets, keys, spoken messages.
#pragma once
#include "calls.h"

namespace script {
// ---- map, markers and other screens
inline void showOnMap(MapScreen* map, const char* node, bool on) { const String s = passed(node); thiscall<void, 0x5A4020>(map, s.length, s.characters, static_cast<uint32_t>(on)); }
inline void highlightOnMap(MapScreen* map, const Unit* unit, bool on) { thiscall<void, 0x5AAAD0>(map, unit, static_cast<uint32_t>(on)); }
struct SetPlace { uint32_t set, node, isNew; };                                                           // where an entry of a set is
inline void addUnitToSet(void* set, const Unit* unit) { SetPlace at; const uint32_t key = game::addressOf(unit); thiscall<void, 0x8CAEE0>(set, &at, &key); }
inline void removeFromArrows(void* set, const Unit* unit) {
    SetPlace at, after;
    const uint32_t key = game::addressOf(unit);
    thiscall<void, 0x5A16F0>(set, &at, &key);
    if (at.node != field<uint32_t>(set, 4)) thiscall<void, 0x5A5070>(set, &after, at.set, at.node);      // 4: the end
}
inline void allowInput(int32_t input) { SetPlace at; thiscall<void, 0x69FA40>(&theGame()->allowedInputs, &at, &input); }
inline void forbidInput(int32_t input) { thiscall<void, 0x8CA7B0>(theGame(), input); }
inline void expandObjectives(ObjectivesScreen* screen, bool on) { thiscall<void, 0x5ED5D0>(screen, static_cast<uint32_t>(on)); }
inline void ping(int32_t player, float x, float z) { thiscall<void, 0x8E2E50>(ptr<void>(static_cast<uint32_t>(player)), x, z); }
inline void blackBars(Hud* screens, bool on) {
    if (on) { thiscall<void, 0x5CB0F0>(screens->movieBars.get()); thiscall<void, 0x5CBC30>(screens->movieCameraNew.get()); }
    else { thiscall<void, 0x5CB130>(screens->movieBars.get()); thiscall<void, 0x5CBCC0>(screens->movieCameraNew.get()); }
}
inline void showHealthOf(void* counters, int32_t slot, const game::Array<Ref<Unit>>& units, const char* text) { const String s = passed(text); thiscall<void, 0x52B400>(counters, slot, &units, s.length, s.characters); }
inline void hideHealth(void* counters, int32_t slot) { thiscall<void, 0x52B570>(counters, slot); }
inline void showScores(void* counters, int32_t slot, int32_t player, const char* a, const char* b, int32_t first, int32_t second) {
    const String s = passed(a), t = passed(b);
    thiscall<void, 0x52B780>(counters, slot, player, s.length, s.characters, t.length, t.characters, first, second);
}
inline void showScore(void* counters, int32_t slot, int32_t player, const char* a, const char* b) {
    const String s = passed(a), t = passed(b);
    thiscall<void, 0x52B620>(counters, slot, player, s.length, s.characters, t.length, t.characters);
}
inline void hideScore(void* counters, int32_t slot, int32_t player) { thiscall<void, 0x52B900>(counters, slot, player); }
inline void setCounter(void* counters, float value) { thiscall<void, 0x528BE0>(counters, value); }
struct SceneNode { union { FIELD(0x30, Ref<SceneNode>, parent); FIELD(0xAC, float, visibility); }; };
inline SceneNode* nodeByName(void* scene, const String& name) { return thiscall<SceneNode*, 0xB72270>(scene, &name, 1); }
inline SceneNode* nodeByNameExcept(void* scene, const String& name, const String& group) { return thiscall<SceneNode*, 0xB72300>(scene, &name, &group); }
inline SceneNode* childByName(SceneNode* node, const String& name) { return thiscall<SceneNode*, 0xB6E750>(node, &name, 1); }
inline const String& nameOf(const SceneNode* node) { return *thiscall<const String*, 0xB6D800>(node); }
inline void setVisibility(SceneNode* node, float visibility) { thiscall<void, 0xB6DA70>(node, visibility, 0); }
struct Widget { union { FIELD(0xF4, String, text); }; };
inline Widget* widgetNamed(const LuaObject* name) { return thiscall<Widget*, 0x8C9F80>(name); }
inline bool isShown(const Widget* widget) { return vcall<bool, 0x38>(widget); }
inline void highlight(const Widget* widget, bool a, bool b) { thiscall<void, 0x6DAE20>(theGame()->markers.get(), widget, static_cast<uint32_t>(a), static_cast<uint32_t>(b)); }      // ? the two
inline void endHighlight(const Widget* widget) { thiscall<void, 0x6DC5A0>(theGame()->markers.get(), widget); }
inline void darken(Hud* screens, float darkness, float seconds, const String& name) { thiscall<void, 0x5B9BA0>(screens->narrative.get(), darkness, seconds, &name); }
inline float usualFadeSeconds() { return field<float>(cdecl_<void*, 0x432650>(), 0xE0); }
struct InputModifiers { uint8_t flag[4]; };                                                               // 0 = the two sticks are swapped. ? the others
inline InputModifiers& inputModifiers() { return global<InputModifiers>(0xF889C1); }
inline InputModifiers& inputModifiersBefore() { return global<InputModifiers>(0xF889C5); }
inline float usualViewAngle() { return global<float>(0xF889B4); }
inline void saveInputModifiers() { cdecl_<void, 0x5F0B90>(); }
struct InputContext { union { FIELD(0x24, float, weight); FIELD(0x28, uint8_t, isOn); uint8_t size[0x30]; }; };      // ? weight
inline const InputContext& inputContext(int32_t i) { return field<Ref<InputContext>>(cdecl_<void*, 0x4BEC00>(), 4).get()[i]; }
inline void pressInput(int32_t input, float value, const String& name, float seconds) { thiscall<void, 0x8D0060>(theGame(), input, value, &name, seconds); }
inline void inputsOf(int32_t action, game::Vector<String>* keys, game::Vector<String>* pads) { thiscall<void, 0x6A33F0>(cdecl_<void*, 0x5547D0>(), action, keys, pads); }      // ? which is which
inline void activeDialogs(game::Vector<String>* names) { thiscall<void, 0x450750>(theGame()->dialogs.get(), names); }
inline float angleBetween(const Vec3& direction, const Vec3& other, float* sideways) {                    // answers both parts in radians: ? sideways, up
    float part[2];
    thiscall<void, 0x794750>(part, direction.x, direction.y, direction.z, other.x, other.y, other.z);
    *sideways = part[0];
    return part[1];
}
inline void setPositionAndTurn(MovieCamera* camera, const Vec3& p, const Vec3& turn) { thiscall<void, 0x7998C0>(camera, p.x, p.y, p.z, turn.x, turn.y, turn.z); }

// ---- spoken messages
inline Warnings* warnings() { return global<Ref<Warnings>>(0xF8A0C4).get(); }
inline void clearWaitingMessages() { thiscall<void, 0x96BF70>(warnings()); }
inline void say(const game::Vector<String>& texts, const Unit* a, const Unit* b) { thiscall<void, 0x976CB0>(warnings(), &texts, a, b); }
inline void sayInstead(const game::Vector<String>& texts, const Unit* a, const Unit* b) { thiscall<void, 0x979670>(warnings(), &texts, a, b); }
inline uint8_t& messagesOffFor(const Unit* unit) { const uint32_t key = game::addressOf(unit); return *thiscall<uint8_t*, 0x77EDF0>(&warnings()->offFor, &key); }
inline void addListener(const String& channel, const String& name, const LuaObject& what) { callWithValue(0x980C10, warnings(), {&channel, &name}, what, {}); }
inline void removeListener(const String& channel, const String& name) {                                       // while a mission is left there may be no warnings any more: our patch at 8C6AE7
    if (Warnings* const all = warnings()) thiscall<void, 0x980D30>(all, &channel, &name);
}
inline bool hasListener(const String& channel, const String& name) { return thiscall<bool, 0x980E00>(warnings(), &channel, &name); }
struct SayMessage : Message {                                                                             // a message for another machine
    static constexpr uint8_t kKind = 231;
    explicit SayMessage(const String& text) : Message(kKind, 0xD03658) {
        String copy;
        copy.construct(text.view());
        std::memcpy(static_cast<void*>(&unitNumber), static_cast<const void*>(&copy), sizeof copy);       // its text lies in the place of the unit
    }
    ~SayMessage() { reinterpret_cast<String*>(&unitNumber)->destroy(); }
    uint32_t secondHalfOfText;
};
static_assert(offsetof(Message, unitNumber) == 0x18 && sizeof(SayMessage) >= 0x20);
}  // namespace script
