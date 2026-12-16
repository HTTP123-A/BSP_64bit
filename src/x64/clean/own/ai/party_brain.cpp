// party_brain.cpp - a party that the computer leads: which planners it has in which game mode and when it thinks next.
#include "planners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai {
static PlannerSlot slotOfMode(s32 mode) {                                    // these modes have one planner for everything
    switch (mode) {
    case kDuel: return kDuelSlot;
    case kEscort: return kEscortSlot;
    case kSiege: return kSiegeSlot;
    case kCompetitive: return kCompetitiveSlot;
    default: return kPlannerSlots;
    }
}
static PartyBrain* constructBrain(PartyBrain* brain, s32 party) {
    *brain = {};
    brain->party = party;
    brain->side = sideOfParty(party);
    const PlannerSlot only = slotOfMode(gameMode());
    const auto add = [&](PlannerSlot slot) { setRef(brain->planners[slot], newPlanner(slot, brain)); };
    if (only != kPlannerSlots) add(only);
    else for (PlannerSlot slot : {kDefendSlot, kAttackSlot, kSellSlot, kCaptureSlot}) add(slot);
    return brain;
}
static void destroyBrain(PartyBrain* brain) {
    for (Ref<Planner>& planner : brain->planners) {
        if (planner) callVirtual(planner.get(), 0, {1});
        planner.address = 0;
    }
}
static bool wantsToThink(const PartyBrain* brain) {                          // every planner is asked: the question also clears its news
    const auto asks = [&](s32 slot) { const Planner* planner = brain->planners[slot].get(); return planner && hasReasonToThink(planner); };
    const PlannerSlot only = slotOfMode(gameMode());
    if (only != kPlannerSlots) return asks(only);
    bool any = false;
    for (s32 slot = kDefendSlot; slot <= kCaptureSlot; ++slot) any |= asks(slot);
    return any;
}

// ---- all parties
static s32 firstActiveParty() {
    for (s32 party = 0; party < kParties; ++party) if (const PartyBrain* brain = brainOf(party).get(); brain && brain->planners[kCaptureSlot]) return party;
    return -1;
}
static void beginParties() {
    for (s32 party = 0; party < kParties; ++party) {
        nextThought(party) = gameTime() + randomBetween(3.0f, 5.0f);         // not all in the same step
        PartyMood& mood = moodOf(party);
        mood.isLed = 0;
        mood.unknown04 = mood.boldness = 0.5f;
        brainOf(party).address = 0;
    }
}
void thinkWithin(s32 party, float seconds) { nextThought(party) = std::min(nextThought(party), gameTime() + seconds); }
static void forgetBrain(s32 party) {
    PartyBrain* brain = brainOf(party).get();
    if (!brain) return;
    destroyBrain(brain);
    release(brain);
    brainOf(party).address = 0;
}
static void destroyParties() { for (s32 party = 0; party < kParties; ++party) forgetBrain(party); }
static bool isItsTurn(s32 party) {                                           // news make a party think at once
    const PartyBrain* brain = brainOf(party).get();
    return brain && wantsToThink(brain) || nextThought(party) <= gameTime();
}
static void updateParties() {
    const float now = gameTime();
    for (s32 party = 0; party < kParties; ++party) {
        thinkingParty() = party;
        if (!isItsTurn(party)) continue;
        nextThought(party) = now + randomBetween(3.0f, 5.0f);
        if (moodOf(party).isLed == 0 || !isAiAllowed(party)) {
            forgetBrain(party);
            continue;
        }
        if (!brainOf(party)) setRef(brainOf(party), constructBrain(static_cast<PartyBrain*>(allocate(sizeof(PartyBrain))), party));
        think(brainOf(party).get());
    }
    thinkingParty() = -1;
}

namespace {
x32::Rep rows[] = {
    {0xA15950, "ai_rules", "firstActiveParty", GAME_CDECL(firstActiveParty)},
    {0xA15970, "ai_rules", "wantsToThink", GAME_MEMBER(wantsToThink)},
    {0xA15A70, "ai_rules", "constructBrain", GAME_MEMBER(constructBrain)},
    {0xA16490, "ai_rules", "destroyBrain", GAME_MEMBER(destroyBrain)},
    {0xA163D0, "ai_rules", "beginParties", GAME_CDECL(beginParties)},
    {0xA16450, "ai_rules", "thinkWithin", GAME_MEMBER(thinkWithin)},
    {0xA182C0, "ai_rules", "updateParties", GAME_CDECL(updateParties)},
    {0xA16B20, "ai_rules", "destroyParties", GAME_CDECL(destroyParties)},
};
extern "C" const x32::Fn k3a_00A163D0 = GAME_CDECL(beginParties); extern "C" void k3_00A163D0(x32::Cpu& c) { k3a_00A163D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A16B20 = GAME_CDECL(destroyParties); extern "C" void k3_00A16B20(x32::Cpu& c) { k3a_00A16B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A182C0 = GAME_CDECL(updateParties); extern "C" void k3_00A182C0(x32::Cpu& c) { k3a_00A182C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::ai
