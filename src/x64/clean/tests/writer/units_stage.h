// units_stage.h - the made-up unit with its surroundings for the tests of own/units.
#pragma once
#include "recorded.h"
#include "../../own/units/units.h"
#include "../../own/scene/world_state.h"

namespace test::stage_of_units {
using units::Entity; using units::Unit; using units::UnitClass; using units::Game; using units::Player; using units::World; using units::DevicePlace; using units::Matrix;
inline constexpr int kRounds = 200;
// objects in every case: 0 the unit, 1 its class, 2 the game, 3 the world, 4 + 5 parts of the unit, 6 warnings, 7 hud, 8 scene, 9 an effect, 10 + 11 players, 12 limbo screen
struct Stage {
    Unit* unit; UnitClass* type; Game* game; World* world; Entity* parts[2]; u32* warnings; u32* hud; units::Scene* scene; units::Effect* effect; Player* players[2];
};
inline void tableOf(void* object) { *static_cast<u32*>(object) = table(); }
inline void answerWith(void* object, int function, int other) { auto* words = x32::gp<u32>(*static_cast<u32*>(object)); words[function] = words[other]; }                  // function of the table := slot(other)
inline Stage stage(Random& r, u32 unitBytes = 0x1100) {
    Stage s{};
    s.unit = block<Unit>(0, unitBytes);
    noise(s.unit, unitBytes, r);
    s.type = block<UnitClass>(1, 0x600);
    noise(s.type, 0x600, r);
    s.game = block<Game>(2, 0x2200);
    s.world = block<World>(3, 0x800);
    for (int i = 0; i < 2; ++i) s.parts[i] = block<Entity>(4 + i, 0x500);
    s.warnings = block<u32>(6, 0x200);
    s.hud = block<u32>(7, 0x200);
    s.scene = block<units::Scene>(8);
    s.effect = block<units::Effect>(9, 0x40);
    for (int i = 0; i < 2; ++i) s.players[i] = block<Player>(10 + i, 0x40);
    for (void* object : {static_cast<void*>(s.unit), static_cast<void*>(s.type), static_cast<void*>(s.world), static_cast<void*>(s.parts[0]), static_cast<void*>(s.parts[1]), static_cast<void*>(s.hud), static_cast<void*>(s.effect)}) tableOf(object);
    s.effect->users = 50;
    s.type->users = 50;
    s.type->places = {};
    s.type->explosion.address = s.type->smoke.address = s.type->explosionSound.address = 0;
    s.type->smokePlaces = {};
    Unit& u = *s.unit;
    setRef(u.type, s.type);
    setRef(u.scene, s.scene);
    u.nextPart.address = 0;
    setRef(u.firstPart, s.parts[0]);
    setRef(s.parts[0]->nextPart, s.parts[1]);
    u.side = r.below(3);
    u.sessionNumber = static_cast<u32>(r.below(2));
    u.poseIsFresh = r.chance(60);
    u.inWorld = r.chance(85); u.dead = r.chance(10); u.removed = r.chance(10); u.dying = r.chance(10);
    u.cause = static_cast<units::Cause>(r.below(3));
    u.player = r.below(10);
    for (s32& role : u.roleOwners) role = r.below(10);
    setRef(s.game->world, s.world);
    s.game->players[0].address = addressOf(s.players[0]);
    for (int i = 0; i < 8; ++i) setRef(s.game->players[i], s.players[i & 1]);
    s.players[1]->side = 1;
    s.game->localPlayer = r.below(8);
    s.game->localSlot = r.below(8);
    s.game->sessionMode = r.below(3);
    ::world::stateOf(s.world).active = r.chance(80);                   // World +4AC lives in world::State
    s.scene->state = r.below(2);
    s.game->effectRoot.address = addressOf(s.world);
    s.game->scoring.address = addressOf(s.world);
    s.game->sounds.address = addressOf(s.world);
    global<u32>(::game::exe::var::theGame) = addressOf(s.game);
    global<u32>(::game::exe::var::view) = addressOf(s.hud);
    global<u32>(::game::exe::var::missionEvents) = addressOf(s.warnings);
    global<float>(::game::exe::var::gameTime) = r.chance(80) ? r.number(2.0f, 900.0f) : 0.5f;
    return s;
}
inline void functionsOfTheGame() {
    static bool isDone = false;
    if (isDone) return;
    isDone = true;
    stubs({{0x414DB0, "refresh", "v?:"}, {0x926D90, "leave_world", "v:x"}, {0x903860, "ground", "b:vF"}, {0x923810, "owner", "E?:x"}, {0x77F0E0, "activate", "v:"}, {0x955420, "initialize", "v:"},
           {0x878990, "tickable_destroyed", "v:"}, {0x951FB0, "handle_gone", "v:"}, {0x77D270, "script_killed", "v:"}, {0x923BE0, "health", "f?:"}, {0x4BCA50, "mode", "x?:"},
           {0x964790, "class_by_number", "1d?:"}, {0x443490, "device_class", "1n?:"}, {0x8685E0, "effect_at", "Od:hv.."}, {0x8687C0, "effect_on", "Od:hmbxx"}, {0x868420, "effect_matrix", "Od:hmxx"},
           {0x867B10, "stop_effect", "v:"}, {0x6E1510, "fall_on", "v:f"}, {0x6E3500, "rounds", "i?:"}, {0x470510, "hull_damage", "f:f"}, {0x4706D0, "worst_part", "f:.f"}, {0x7AB8C0, "construct_man", "C:x"},
           {0x6F34B0, "leave_garrison", "v:x"}, {0x4218E0, "zones", "2n?:"}, {0x4120D0, "zones_of", "3?:x"}, {0x41B840, "boundary", "4:.uff"}, {0x74DCC0, "construct_vehicle", "C:x"}, {0x742400, "place_convoy", "v:"},
           {0x864580, "gunners", "4n:"}, {0x6F4A00, "has_failed", "b?:x"}, {0x927E50, "reassign", "v:xxx"}, {0x9281C0, "set_role", "v:xx"}, {0x4B4B00, "players_unit", "An?:"}, {0x4C0890, "take_unit", "v:"},
           {0x565FB0, "limbo", "v:x"}, {0x68A120, "is_8c", "b?:"}, {0x4CC460, "ask_screen", "vn:xx"}, {0x9813A0, "warn_loss", "v:x"}, {0x91BDA0, "count_kill", "v:x"}, {0x77EDF0, "shown", "6:."},
           {0x942130, "cap", "f:"}, {0x946870, "points_of", "f?:x"}, {0x7B8AD0, "is_leader", "b?:"}, {0x9277E0, "activate_entity", "v:"}, {0x9287B0, "end_entity", "v:"}, {0x928630, "construct_entity", "v:xx"},
           {0x870CD0, "effect_by_name", "Od:x"}, {0x6AF3D0, "number_for", "x:T"}, {0x6E6210, "skill_of_crew", "i:"}, {0x4D7970, "end_scene", "v:x"}, {0x4D7920, "ask_state", "v:x"}, {0x425C20, "profiles", "2n:"},
           {0x437C70, "forget_checkpoint", "v:"}, {0x5FD440, "leave_pause", "v:"}, {0x4B1330, "soldier_classes", "2n?:"}, {0x4B12A0, "soldier_class", "8n?:"}, {0x489F30, "soldier_base", "vn:"}, {0x47B9E0, "set_class_of", "vn:x"},
           {0xB67980, "globals", "v:."}, {0xB67800, "value_at", "vn:.s"}, {0xB68100, "value_at_string", "vn:.S"}, {0xB67700, "value_end", "vn:"}, {0x887E50, "call_script", "v:xxxxx"},
           {0x694A60, "watch", "vd:"}, {0x6952A0, "forget", "vd:"}, {0x695870, "end_watcher", "v:"}, {0x77C2A0, "send", "v:.xx"}, {0x953DA0, "begin_failure", "b:Sx"}, {0x953EA0, "end_failure", "b:Sx"}, {0x953E60, "has_failure", "b:SxW"},
           {0x8E6230, "end_modifiers", "v:"}, {0x61B0F0, "rebuild_lists", "v:"}, {0x8ED4B0, "grant", "v:x"}, {0x8E4680, "is_for", "bn?:xx"}, {0x8E34F0, "load_plane_classes", "v:"}, {0x8E6E00, "power_message", "xn:xxxxx"}, {0x76A9F0, "send_to_all", "v:.x"}});
    slot(0, "delete", "v:x"); slot(1, "slot1", "v:x"); slot(2, "slot2", "v:x"); slot(3, "slot3", "v:"); slot(4, "slot4", "v:xx"); slot(6, "is_class", "b?:x"); slot(7, "exact_kind", "i?:"); slot(10, "create", "4:x");
    slot(23, "is", "b?:x"); slot(25, "headquarters", "E?:"); slot(38, "attach", "v:xxm"); slot(85, "open_role", "v:xx"); slot(109, "show_part", "v:x"); slot(111, "set_word", "v:x"); slot(112, "set_float", "v:f");
    slot(200, "own_name", "9?:"); slot(201, "watched", "5?:");
    slot(122, "stop_shooting", "v:x"); slot(132, "carries", "b?:xx");
}

}  // namespace test::stage_of_units
