// screens.cpp - script functions for what the player sees and hears: map, counters, markers, black screen, spoken messages, and for the keys he presses.
#include "own/camera_input/lens.h"
#include "../shared/owners.h"
#include "call.h"
#include "calls_screens.h"

namespace script {
namespace {
constexpr float kPi = 3.14159274f;
using Texts = game::Vector<String>;

struct TextList : Texts {                                                    // gives its texts back
    TextList() { construct(); }
    ~TextList() { destroy(); }
};
void pushTexts(Call& call, const Texts& texts) {
    lua_cpp::LuaTable table(call);
    for (int32_t i = 0; i < texts.size(); ++i) setText(&table.value, i + 1, texts[i]);
}

// ---- map
void getMapZoom(Call& call) { call.push(owners::view<Ref<Hud>>().get()->map->zoom); }
void mapHideNode(Call& call) { showOnMap(owners::view<Ref<Hud>>().get()->map.get(), call.text(0), call.boolean(1, false)); }       // MapHideNodeByName(name [, show it])
void mapUnitHighlight(Call& call) { highlightOnMap(owners::view<Ref<Hud>>().get()->map.get(), call.object(0), call.boolean(1)); }
void forceArrows(Call& call) {
    const Unit* const unit = call.object(0);
    void* const arrows = &owners::view<Ref<Hud>>().get()->map->arrows;
    if (call.boolean(1)) addUnitToSet(arrows, unit);
    else removeFromArrows(arrows, unit);
}
void fakePing(Call& call) {
    const Vec3 place = call.vector(1);
    ping(call.integer(0), place.x, place.z);
}
// SetVisibilityTerrainNode(name, on): the node, and the one of the same name in the "Terrain Visibility Group" beside it
void setTerrainNode(Call& call) {
    const Text name(call, 0);
    const float visibility = call.boolean(1) ? 1.0f : 0.0f;
    SceneNode* const node = nodeByNameExcept(owners::view<Ref<Hud>>().get()->map->scene.get(), name, game::OwnedString("Terrain Visibility Group"));
    if (node == nullptr) return;
    setVisibility(node, visibility);
    SceneNode* const parent = node->parent.get();
    SceneNode* const group = parent != nullptr ? childByName(parent, nameOf(parent)) : nullptr;
    if (SceneNode* const other = group != nullptr ? childByName(group, name) : nullptr) setVisibility(other, visibility);
}
void getTerrainNode(Call& call) {
    const SceneNode* const node = nodeByName(owners::view<Ref<Hud>>().get()->map->scene.get(), Text(call, 0));
    call.push(node != nullptr && node->visibility > 0.0f);
}

// ---- camera of the game
SceneCamera& sceneCamera() {
    SceneCamera& camera = *owners::game<Ref<Game>>().get()->sceneCamera.get();
    if ((camera.flags & 2) == 0) refreshWorld(&camera);
    return camera;
}
// GetCameraRelPosW(unit): from the unit to the camera in the directions of the world; GetCameraRelPosL(unit): in those of the unit
void cameraFromUnitWorld(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    // DIFFS1219: as 8BF355..8BF3F4: the camera is brought up to date and its place COPIED before the unit's place is (414DB0 at 8BF3A9 may write over it)
    const Vec3 to = sceneCamera().world.place;
    const Vec3& from = unit->place();
    call.pushVector({to.x - from.x, to.y - from.y, to.z - from.z});
}
void cameraFromUnitLocal(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const Matrix& to = inverseOf(unit);
    const Vec3& p = sceneCamera().world.place;
    const auto along = [&](int i) { return p.x * to.right[i] + p.y * to.up[i] + p.z * to.forward[i]; };
    call.pushVector({along(0) + to.place.x, along(1) + to.place.y, along(2) + to.place.z});
}
// GetCameraState() -> {Position, Rotation in degrees 0 .. 360, Zoom}
void getCameraState(Call& call) {
    SceneCamera& camera = sceneCamera();
    constexpr double kManyTurns = 131.9468994140625, kTurn = 6.2831854820251465;            // keeps the angle above 0
    float angle[3];
    turnsOf(camera.world, angle);
    // DIFFS1219: as 8BF870..8BF8AF: the remainder of BF857A is stored as a float (fstp dword 8BF88D) before `fdiv qword pi; fmul qword 180`, and those two
    // round at the x87 precision: at 24 bits each one to a float, at 53 bits to a double (fstp dword at the end)
    const bool float24 = (game::cpu().cw & 0x300) == 0;
    for (float& a : angle) {
        const float turned = static_cast<float>(std::fmod(static_cast<double>(static_cast<float>(a + kManyTurns)), kTurn));
        a = float24 ? static_cast<float>(static_cast<double>(static_cast<float>(turned / static_cast<double>(kPi))) * 180.0) : static_cast<float>(turned / static_cast<double>(kPi) * 180.0);
    }
    lua_cpp::LuaTable table(call);
    const auto add = [&](const char* name, const Vec3& v) {
        addTable(&table.value, game::OwnedString(name));
        LuaValue one;
        Call::fillVector(*lua_cpp::getByName(&table.value, &one, name), v);
    };
    add("Position", camera.world.place);
    add("Rotation", {angle[0], angle[1], angle[2]});
    const game::OwnedString zoom("Zoom");
    lua_cpp::setNumber(&table.value, reinterpret_cast<const lua_cpp::NativeString*>(static_cast<const String*>(&zoom)), usualViewAngle() / optics::camera(&camera).angle);
}
// the exe reads the three arguments first, in their order (8BFBA6, 8BFC05, 8BFC60), then places and zooms the camera
void movCamSetPosRotZoom(Call& call) {
    const Vec3 place = call.vector(0), turn = call.vector(1);
    const float zoom = call.number(2);
    setPositionAndTurn(movieCamera(), place, turn);
    setZoom(movieCamera(), zoom);
}
// GetDistFromCrosshair(unit): how far from the middle of the picture, 1 = one view angle
void getDistFromCrosshair(Call& call) {
    Unit* const unit = call.object(0);
    if (unit == nullptr) return;
    const SceneCamera& camera = sceneCamera();
    const Vec3 &to = unit->place(), &from = camera.world.place;
    float sideways;
    const float up = angleBetween(axis(camera.world.forward), {to.x - from.x, to.y - from.y, to.z - from.z}, &sideways);
    const float square = sideways * sideways + up * up;
    call.push((square > 1e-10f ? std::sqrt(square) : 0.0f) / optics::camera(&camera).angle);
}

// ---- counters. DisplayUnitHP([slot,] table of units [, text])
void displayUnitHp(Call& call) {
    int32_t next = 0, slot = 0;
    if (call.isInteger(0)) slot = call.integer(next++);
    game::Array<Ref<Unit>> units{};
    const char* text = "";
    if (call.isTable(next)) {
        call.read(next++, [&](const LuaObject* table) {
            Call::forEachEntry(table, [&](const LuaObject* entry) {
                LuaValue pointer;
                Ref<Unit> unit;
                unit.address = game::addressOf(lua_cpp::toPointer(lua_cpp::getByName(entry, &pointer, "Ptr")));
                units.append(unit);
            });
        });
        if (call.isString(next)) text = call.text(next);
    }
    showHealthOf(owners::view<Ref<Hud>>().get()->counters.get(), slot, units, text);
    units.destroy();
}
void hideUnitHp(Call& call) { hideHealth(owners::view<Ref<Hud>>().get()->counters.get(), call.integer(0, 0)); }
// DisplayScores(slot, player, text, text [, number, number]): only with four or six arguments
void displayScores(Call& call) {
    void* const counters = owners::view<Ref<Hud>>().get()->counters.get();
    if (call.count() == 6) showScores(counters, call.integer(0), call.integer(1), call.text(2), call.text(3), call.integer(4), call.integer(5));
    else if (call.count() == 4) showScore(counters, call.integer(0), call.integer(1), call.text(2), call.text(3));
}
void hideScoreDisplay(Call& call) { hideScore(owners::view<Ref<Hud>>().get()->counters.get(), call.integer(0), call.integer(1)); }
void setCounterTimer(Call& call) { setCounter(owners::view<Ref<Hud>>().get()->counters.get(), call.number(0)); }

// ---- other screens
void enableObjectivesToggle(Call& call) { owners::view<Ref<Hud>>().get()->objectives->toggleOff = call.boolean(0) ? 0 : 1; }
void activateObjectives(Call& call) { expandObjectives(owners::view<Ref<Hud>>().get()->objectives.get(), call.boolean(0)); }
void getTargetInfoTarget(Call& call) { call.pushUnit(owners::view<Ref<Hud>>().get()->target->unit.get()); }
void blackBarsOf(Call& call) { blackBars(owners::view<Ref<Hud>>().get(), call.boolean(0)); }
Widget* widgetArgument(const Call& call) {
    Widget* widget = nullptr;
    call.read(0, [&](const LuaObject* name) { widget = widgetNamed(name); });
    return widget;
}
void isGuiActive(Call& call) {
    const Widget* const widget = widgetArgument(call);
    call.push(widget != nullptr && isShown(widget));
}
// SetGUIHighlight(path of the widget, on [, flag [, flag]])
void setGuiHighlight(Call& call) {
    const Widget* const widget = widgetArgument(call);
    if (widget == nullptr) return;
    if (call.boolean(1)) highlight(widget, call.boolean(2, false), call.boolean(3, false));
    else endHighlight(widget);
}
void getRawText(Call& call) {
    if (const Widget* const widget = widgetArgument(call)) call.pushText(widget->text.text());
}
// Blackout(on [, function when it is dark [, seconds or true for at once [, how dark, 1 = black]]])
void blackout(Call& call) {
    const float darkness = call.boolean(0) ? call.number(3, 1.0f) : 0.0f;
    float seconds = usualFadeSeconds();
    if (call.isBoolean(2)) { if (call.boolean(2)) seconds = 0.0f; }
    else if (call.has(2)) seconds = call.number(2);
    darken(owners::view<Ref<Hud>>().get(), darkness, seconds, game::OwnedString(call.has(1) ? call.text(1) : ""));
}
void getActDialogIds(Call& call) {
    TextList names;
    activeDialogs(&names);
    pushTexts(call, names);
}

// ---- keys
void getInputOn(Call& call) {
    const InputContext& context = inputContext(call.integer(0));
    call.push(context.isOn != 0 && context.weight > 0.0f);
}
// SetInputModifiers(swapped sticks, flag, flag): the old ones are remembered. ? the other two, the fourth
void setInputModifiers(Call& call) {
    InputModifiers& now = inputModifiers();
    inputModifiersBefore() = now;
    for (int32_t i = 0; i < 3; ++i) now.flag[i] = call.boolean(i);
    saveInputModifiers();
}
void getInputModifiers(Call& call) { for (int32_t i = 0; i < 3; ++i) call.push(inputModifiers().flag[i] != 0); }
void isSwapSticksEnabled(Call& call) { call.push(inputModifiers().flag[0] != 0); }
void getConfiguredInput(Call& call) {
    TextList first, second;
    inputsOf(call.integer(0), &first, &second);
    pushTexts(call, first);
    pushTexts(call, second);
}
// HackPressInput(input [, value [, function [, seconds]]])
// the exe reads the arguments in their order (8D0534, 8D0582, 8D05D6, 8D0658); the name is copied while its argument is still held
void hackPressInput(Call& call) {
    const int32_t input = call.integer(0);
    const float value = call.number(1, 1.0f);
    game::OwnedString name;
    if (call.has(2)) call.read(2, [&name](const LuaObject* o) { const char* const text = lua_cpp::toText(o); name.assign(text != nullptr ? std::string_view(text) : std::string_view()); });
    const float seconds = call.number(3, 0.0f);
    pressInput(input, value, name, seconds);
}
// ForceEnableInput(input, forbid it again ?)
void forceEnableInput(Call& call) {
    if (call.boolean(1)) forbidInput(call.integer(0));
    else allowInput(call.integer(0));
}

// ---- spoken messages
void readTexts(const Call& call, int32_t k, Texts* out) {
    if (call.isString(k)) { out->append(Text(call, k)); return; }
    call.read(k, [&](const LuaObject* table) {
        if (thiscall<bool, ::game::exe::fn::luaObject::isTable>(table)) Call::forEachEntry(table, [&](const LuaObject* o) { const char* s = lua_cpp::toText(o); out->append(game::OwnedString(s != nullptr ? s : "")); });
    });
}
// DisplayMessage([player,] text or table of texts [, unit [, unit]])
void displayMessage(Call& call) {
    const Game* const game = owners::game<Ref<Game>>().get();
    const bool named = call.isInteger(0);
    const int32_t player = named ? call.integer(0) : game->localPlayer, first = named ? 1 : 0;
    TextList texts;
    readTexts(call, first, &texts);
    if (player == game->localPlayer) return say(texts, call.has(first + 1) ? call.object(first + 1) : nullptr, call.has(first + 2) ? call.object(first + 2) : nullptr);
    const Player* const other = player >= 0 && player < kPlayers ? game->players[player].get() : nullptr;
    if (other == nullptr || other->isUsed == 0 || (other->isComputer != 0 && other->isComputerShown == 0) || other->connection == 0 || texts.isEmpty()) return;
    sendToMachine(other->connection, SayMessage(texts[0]));
}
void overrideMessage(Call& call) {
    TextList texts;
    if (call.count() >= 1) readTexts(call, 0, &texts);
    sayInstead(texts, call.has(1) ? call.object(1) : nullptr, call.has(2) ? call.object(2) : nullptr);
}
// EnableMessages(on), EnableMessages(unit, on)
void enableMessages(Call& call) {
    const Unit* const unit = call.count() >= 2 ? call.object(0) : nullptr;
    const bool on = call.count() >= 2 ? call.boolean(1) : call.boolean(0, true);
    if (unit != nullptr) {
        messagesOffFor(unit) = !on;
        return;
    }
    owners::missionEvents<Ref<Warnings>>().get()->isOff = !on;
    if (!on) clearWaitingMessages();
}
void hackSensitiveUnit(Call& call) { addUnitToSet(&owners::missionEvents<Ref<Warnings>>().get()->sensitiveUnits, call.pointed(0)); }
// AddListener(channel, name, table), RemoveListener(channel, name), IsListenerActive(channel, name)
void addListenerOf(Call& call) {
    const Text channel(call, 0), name(call, 1);
    call.read(2, [&](const LuaObject* table) { addListener(channel, name, *table); });
}
void removeListenerOf(Call& call) { removeListener(Text(call, 0), Text(call, 1)); }
void isListenerActive(Call& call) { call.push(hasListener(Text(call, 0), Text(call, 1))); }
void nothing(Call&) {}                                                       // the publisher took the body out

const Row kRows[] = {
    ROW(0x8C0260, "GetMapZoom", getMapZoom),
    ROW(0x8C03B0, "MapHideNodeByName", mapHideNode),
    ROW(0x8C27C0, "MapUnitHighlight", mapUnitHighlight),
    ROW(0x8CBCB0, "ForceArrows", forceArrows),
    ROW(0x8C0F90, "FakePing", fakePing),
    ROW(0x8C3170, "SetVisibilityTerrainNode", setTerrainNode),
    ROW(0x8C3410, "GetVisibilityTerrainNode", getTerrainNode),
    ROW(0x8BF230, "GetCameraRelPosW", cameraFromUnitWorld),
    ROW(0x8BF460, "GetCameraRelPosL", cameraFromUnitLocal),
    ROW(0x8BF6A0, "GetCameraState", getCameraState),
    ROW(0x8BFA70, "MovCam_SetPosRotZoom", movCamSetPosRotZoom),
    ROW(0x8C0560, "GetDistFromCrosshair", getDistFromCrosshair),
    ROW(0x8C1B10, "DisplayUnitHP", displayUnitHp),
    ROW(0x8C1F50, "HideUnitHP", hideUnitHp),
    ROW(0x8C20D0, "DisplayScores", displayScores),
    ROW(0x8C24B0, "HideScoreDisplay", hideScoreDisplay),
    ROW(0x8C4200, "SetCounterTimer", setCounterTimer),
    ROW(0x8C0CA0, "EnableObjectivesToggle", enableObjectivesToggle),
    ROW(0x8C0E10, "ActivateObjectives", activateObjectives),
    ROW(0x8C2C50, "GetTargetInfoTarget", getTargetInfoTarget),
    ROW(0x8C7300, "BlackBars", blackBarsOf),
    ROW(0x8CA010, "IsGUIActive", isGuiActive),
    ROW(0x8CA1F0, "SetGUIHighlight", setGuiHighlight),
    ROW(0x8CA450, "GetRawText", getRawText),
    ROW(0x8D1340, "MissionLua_Blackout", blackout),
    ROW(0x8CB730, "GetActDialogIDs", getActDialogIds),
    ROW(0x8BFD50, "GetInputOn", getInputOn),
    ROW(0x8C1150, "SetInputModifiers", setInputModifiers),
    ROW(0x8C2660, "GetInputModifiers", getInputModifiers),
    ROW(0x8C4370, "IsSwapSticksEnabled", isSwapSticksEnabled),
    ROW(0x8CC030, "GetConfiguredInput", getConfiguredInput),
    ROW(0x8D0430, "HackPressInput", hackPressInput),
    ROW(0x8CBAD0, "ForceEnableInput", forceEnableInput),
    ROW(0x8D08B0, "DisplayMessage", displayMessage),
    ROW(0x8D0EA0, "OverrideMessage", overrideMessage),
    ROW(0x8CFE40, "EnableMessages", enableMessages),
    ROW(0x8CBEB0, "HackSensitiveUnit", hackSensitiveUnit),
    ROW(0x8C6760, "AddListener", addListenerOf),
    ROW(0x8C6990, "RemoveListener", removeListenerOf),
    ROW(0x8C6BB0, "IsListenerActive", isListenerActive),
    ROW(0x8C0B70, "SetMouseExclusiveRepairCategory", nothing),
};
}  // namespace
SCRIPT_MODULE(script_screens, kRows)
}  // namespace script
