// attack_ctl_bomb_choice.cpp - attack_ctl, the bomb choice (attack_ctl_level.h): our row round 7EE8F0 BSP_Unit_AttackCommandApplies, the
// test every order choice of a squadron asks (7EEC50 for AttackMove / free attack / a script's PilotSetTarget, the AI's revalidation 9F8160,
// the order menus). For a squadron whose first plane is of a class in attack_ctl_table.h kLevelClasses (B5N Kate, B6N Jill, TBD, PBY, H6K,
// H8K), with attack_ctl=1: the level-bomb order E08F28 applies as for the exe's LevelBomber planes, the dive-bomb order E08F20 never; so with
// bombs the chooser gives the level-bomb task (9B9030), with a torpedo the torpedo order (E08F18) as before. Every other squadron, order and
// attack_ctl=0: the row beside ours (aiplanner's port of 7EE8F0, else the translation). The bombs stay unguided; only the order changes.
#include "attack_ctl_level.h"
#include "attack_ctl_rows.h"
#include "own/shared/game.h"

namespace ai_attack_ctl_bomb_choice {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;

static_assert(attack_ctl::kOrderLevelBomb == ::game::exe::var::ai::cmdBombDive && attack_ctl::kOrderDiveBomb == ::game::exe::var::ai::cmdBomb);
static_assert(attack_ctl::kOrderAttackMove == ::game::exe::var::attackMoveOrder);

struct PlaneClass { u8 unknown00[0x70]; u32 id; };                    // 70 the class number (vehicleclasses.lua)
static_assert(offsetof(PlaneClass, id) == 0x70);
struct Plane { u8 unknown000[0x538]; Ref<PlaneClass> cls; };           // 538 the plane class
static_assert(offsetof(Plane, cls) == 0x538);
struct Squadron { u8 unknown000[0x3D0]; Ref<Plane> first; };          // 3D0 the first place: the plane the exe asks for its kind (7EE94E, 7EE9D7)
static_assert(offsetof(Squadron, first) == 0x3D0);

constexpr char kModule[] = "ai_attack_ctl_bomb_choice";   // the module of our row (the row beside it is another module's)
constexpr int kIsKindOf = 23;                             // table slot +5C

unsigned classOf(const Squadron* self) {
    const Plane* plane = self ? self->first.get() : nullptr;
    const PlaneClass* cls = plane ? plane->cls.get() : nullptr;
    return cls ? cls->id : 0u;
}

struct Asks {                                                          // what the exe asks, through the game
    x32::Fn row;
    Squadron* self;
    u32 target, weapons, loadout;
    bool beside(unsigned order) {
        attack_ctl::callRow(row, self, {order, target, weapons, loadout});
        return (cpu().eax & 0xFF) != 0;
    }
    bool men() { return call<bool>(fn::weapons::BSP_Unit_HasLevelBombOrdnance, self, {loadout}); }   // 7ED830: men aboard (squadronHasMen)
    bool bombs() { return call<bool>(fn::planes::hasBombs, self, {loadout}); }                     // 7ED7E0
    bool targetIs(unsigned kind) { return callVirtual<bool>(x32::gp<u32>(target), kIsKindOf, {kind}); }
};

// 7EE8F0 thiscall(squadron, order, target, weapons, loadout), ret 10h -> al
bool bombChoice(Squadron* self, u32 order, u32 target, u32 weapons, u32 loadout) {
    static const x32::Fn beside = attack_ctl::rowBeside(fn::unit::attackCommandApplies, kModule);
    static const bool on = x32::rep_on("attack_ctl");
    Asks asks{beside, self, target, weapons, loadout};
    const bool ours = order == attack_ctl::kOrderLevelBomb || order == attack_ctl::kOrderDiveBomb;
    return attack_ctl::bombChoice(asks, on, ours && target ? classOf(self) : 0u, order, weapons);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::unit::attackCommandApplies), "ai_attack_ctl_bomb_choice", "bombChoice", GAME_MEMBER(bombChoice)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_attack_ctl_bomb_choice
