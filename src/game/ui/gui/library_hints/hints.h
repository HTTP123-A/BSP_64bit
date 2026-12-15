// hints.h - hints (the game calls the class AwardTracker)
#pragma once
#include "../gui_common.h"
#include "common.h"
#include "front_end_managers.h"

namespace gui::library_hints {

// ---------------------------------------------------------------- hints (the game calls the class AwardTracker)
struct StringListNode {
    Ptr32<StringListNode> next, prev;
    NativeString text;
};
static_assert(sizeof(StringListNode) == 0x10);
struct StringList {
    uint32_t unknown00;
    Ptr32<StringListNode> head;
    uint32_t size;
};

struct CooldownNode {                // std::map<NativeString, float>
    Ptr32<CooldownNode> left, parent, right;
    NativeString name;               // +0C
    float seconds;                   // +14
};
static_assert(offsetof(CooldownNode, name) == 0xC && offsetof(CooldownNode, seconds) == 0x14);
struct CooldownMap {
    uint32_t unknown00;
    Ptr32<CooldownNode> head;
    uint32_t size;
};
struct CooldownIterator {
    Ptr32<CooldownMap> map;
    Ptr32<CooldownNode> node;
};

struct HintTracker {
    uint8_t unknown00[0x1C];
    NativeString lastHint;           // +1C (name guessed: the hint shown before)
    uint8_t unknown24[0xC];
    uint32_t definitions;            // +30: map of the hint definitions
    Ptr32<void> definitionsEnd;      // +34
    uint32_t definitionCount;        // +38
    CooldownMap cooldowns;           // +3C: seconds until a hint may come again
    StringList shownThisMission;     // +48
    uint8_t unknown54[0xC];
    NativeString activeHint;         // +60: empty = none on the screen
    uint32_t queue[4];               // +68: std::deque<NativeString> of waiting hints
    uint32_t queuedCount;            // +78
};
static_assert(offsetof(HintTracker, lastHint) == 0x1C && offsetof(HintTracker, definitions) == 0x30 && offsetof(HintTracker, cooldowns) == 0x3C);
static_assert(offsetof(HintTracker, shownThisMission) == 0x48 && offsetof(HintTracker, activeHint) == 0x60);
static_assert(offsetof(HintTracker, queue) == 0x68 && offsetof(HintTracker, queuedCount) == 0x78);

// a hint window is open: the in-game manager's object at +A4h
inline bool hintWindowActive() { return game::awardHintIsActive(inGame()->hint); }
inline bool hintsPossible() { return effectiveGameMode() != GAME_MODE_WITHOUT_HINTS && !hintWindowActive(); }
inline bool alreadyShown(const HintTracker* self, const NativeString* name) { return game::awardTrackerHasHintBeenShown(self, name); }

// no hint is active any more
inline void __fastcall finishActiveHint(HintTracker* self, int /*edx*/) {
    NativeString& hint = self->activeHint;
    resizeString(&hint, 0, false);
    if (hint.text != nullptr) std::memcpy(hint.text, "", hint.length);
}

// name of the active hint into the raw memory `out`
inline NativeString* __fastcall copyActiveHintName(const HintTracker* self, int /*edx*/, NativeString* out) {
    return constructCopy(out, &self->activeHint);
}

// first string of the record `key` into the raw memory `out`
struct AwardTable { uint32_t unknown00[4], records; };
inline NativeString* __fastcall copyRecordText(const AwardTable* self, int /*edx*/, NativeString* out, uint32_t key) {
    return constructCopy(out, game::awardTableFindRecord(&self->records, key));
}

// in the player's profile or in this mission
inline bool __fastcall hasHintBeenShown(const HintTracker* self, int /*edx*/, const NativeString* name) {
    if (game::awardTrackerStoredHintListContains(playerProfile(), name)) return true;
    const StringList& shown = self->shownThisMission;
    for (const StringListNode* node = shown.head->next; node != shown.head; node = node->next) {
        const CopiedString copy(&node->text);
        if (equalIgnoringCase(copy, *name)) return true;
    }
    return false;
}

struct HintDefinition {
    uint8_t unknown000[0x118];
    NativeString repeatMode;         // +118
    uint8_t unknown120[8];
};
static_assert(offsetof(HintDefinition, repeatMode) == 0x118 && sizeof(HintDefinition) == 0x128);
struct HintDefinitionIterator { Ptr32<void> map, node; };

// remembers a shown hint for ever ("unique") or for this mission ("missionunique")
inline void __fastcall addStoredHint(HintTracker* self, int /*edx*/, const NativeString* name) {
    const void* const end = self->definitionsEnd;
    const void* const definitions = &self->definitions;
    HintDefinitionIterator found;
    if (game::awardTrackerFindHintDefinition(definitions, &found, name)->node == end) return;

    HintDefinition definition;
    const void* const original = game::hintDefinitionAt(definitions, name);   // definitions[name]
    game::hintDefinitionCopyConstruct(&definition, original);                                   // copy constructor
    const auto repeatModeIs = [&](const char* mode) { return game::nativeStringEqualsCStringInsensitive<bool>(&definition.repeatMode, mode); };
    if (repeatModeIs("unique") && !alreadyShown(self, name)) {
        game::awardTrackerStoredHintListPushBack(playerProfile(), name);
    } else if (repeatModeIs("missionunique") && !alreadyShown(self, name)) {
        game::renderAliasListAppendCopiedString(&self->shownThisMission, name);       // push_back of a copy
    }
    game::hintDefinitionDestruct(&definition);
}

// map.find(name), inlined: the end when the lower bound is not the name itself
inline CooldownNode* findCooldown(CooldownMap* map, const NativeString* name) {
    CooldownNode* const node = game::weatherFloatMapLowerBound(map, name);
    if (node == map->head) return node;
    bool nameIsLess = node->name.length != 0;
    if (nameIsLess && name->length != 0) nameIsLess = compareIgnoringCase(name->text, node->name.text) < 0;
    return nameIsLess ? static_cast<CooldownNode*>(map->head) : node;
}

// time passes for all cooldowns; the finished ones are noted first and erased afterwards
inline void __fastcall tickCooldowns(HintTracker* self, int /*edx*/, float seconds) {
    CooldownMap* const cooldowns = &self->cooldowns;
    StringList finished;
    finished.head = game::pooledStringListAllocateSentinel(&finished);
    finished.size = 0;

    CooldownIterator it;
    it.node = cooldowns->head->left;
    it.map = cooldowns;
    while (it.node != cooldowns->head) {
        const CooldownNode* const node = it.node;
        const float left = node->seconds - seconds;
        *game::weatherFloatMapLookupOrInsert(cooldowns, &node->name) = left;            // cooldowns[name] = left
        if (node->seconds < 0.0f) {
            StringListNode* const end = finished.head;                         // push_back(name)
            StringListNode* const added = game::nativeRenderResourceAliasNodeAllocateCopy(&finished, end, end->prev, &node->name);
            game::nativeAliasListGrowCount(&finished, 1);
            end->prev = added;
            added->prev->next = added;
        }
        game::incrementNativeSoldierLoopIterator(&it);
    }
    for (const StringListNode* node = finished.head->next; node != finished.head; node = node->next) {
        CooldownNode* const entry = findCooldown(cooldowns, &node->text);
        CooldownIterator after;
        game::stringFloatMapEraseIterator(cooldowns, &after, cooldowns, entry);
    }
    game::pooledStringListClearStorage(&finished);
    release(finished.head);
}

// hint about the trouble of the player's unit: water, fire, periscope depth or engine
inline void __fastcall updateEnvironmentHints(HintTracker* self, int /*edx*/) {
    if (!hintsPossible()) return;
    if (controlledUnit() == nullptr || !isKind(controlledUnit(), kShip) || controlledUnit()->vehicleClass->hasDepthCharges == 0) return;

    NativeString hint;
    hint.length = 0;
    hint.text = nullptr;
    const int32_t fire = static_cast<int32_t>(game::damageAmountA(controlledUnit()->damageControl));
    const int32_t water = static_cast<int32_t>(game::damageAmountB(controlledUnit()->damageControl));
    const bool atPeriscopeDepth = isKind(controlledUnit(), kSubmarine) && controlledUnit()->depthOrder == 2;
    const bool engineDamaged = controlledUnit()->engineDamaged != 0;

    const char* const name = water != 0 ? "WATER" : fire != 0 ? "FIRE" : atPeriscopeDepth ? "PERISCOPE" : engineDamaged ? "ENGINE" : nullptr;
    if (name != nullptr) {
        game::nativeStringAssignCString(&hint, name);
        if (!game::nativeStringEqualsInsensitive(&self->activeHint, &hint)) triggerHint(self, &hint, 0);   // not the one already on the screen
    }
    releaseString(hint);
}

inline void* supportManagerScreen() { return inGame()->support; }

// first time the player has something in the support manager
inline void __fastcall updateSupportHint(HintTracker* self, int /*edx*/) {
    if (!hintsPossible()) return;
    const char* const hintName = "SM1STGET";
    bool show = false;
    {
        const ConstructedString name(hintName);
        if (!alreadyShown(self, &name) && game::hudSupportManagerScreenHasAvailableEntries(supportManagerScreen())
            && !game::supportManagerFlag8(supportManagerScreen()) && self->activeHint.length == 0) {   // its flag +8: already open (guess)
            const ConstructedString again(hintName);
            show = game::nativeStringNotEqualCaseInsensitive(&self->lastHint, &again);
        }
    }
    if (show) {
        const ConstructedString name(hintName);
        triggerHint(self, &name, 0);
    }
}

// the next waiting hint when nothing is on the screen
inline void __fastcall drainQueuedHint(HintTracker* self, int /*edx*/) {
    if (!hintsPossible() || self->queuedCount == 0 || self->activeHint.length != 0) return;
    triggerHint(self, game::hintQueueFront(self->queue), 1);
    game::dequeNativeStringPopFront(self->queue);                                        // queue.pop_front()
}

}  // namespace gui::library_hints
