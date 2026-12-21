// script_events.h - the listeners of mission scripts ("tell me when a unit of this list is killed, hit, seen ..."): build, load, test, take apart;
// and the ordered maps (std::map of the game's library) of missions and scores.
#pragma once
#include "lua_types.h"

namespace lua_cpp::script_events {

// ---- std::map: what every map does, with the functions the game has for this map (MapCalls, game_calls.h)
inline void linkToItself(Map* map) {
    MapNode* const head = map->head;
    head->left = head->parent = head->right = head;
    map->size = 0;
}
inline void makeMap(Map* map, const MapCalls& calls) {
    map->head = newEndNode(calls);
    linkToItself(map);
}
inline void clearMap(Map* map, const MapCalls& calls) {
    eraseSubtree(calls, map, map->head->parent);
    linkToItself(map);
}
inline void destroyMap(Map* map, const MapCalls& calls) {
    eraseEntries(calls, map);
    freeBlock(map->head);
    map->head = nullptr;
    map->size = 0;
}
// erase(first, last): the whole map at once, or one entry after the other
inline MapPlace* eraseRange(Map* self, const MapCalls& calls, MapPlace* result, MapPlace at, const MapNode* last) {
    if (at.node == self->head->left && last == self->head) {
        clearMap(self, calls);
        *result = {self, self->head};
        return result;
    }
    while (at.node != last) {
        const MapPlace old = at;
        nextPlace(calls, &at);
        eraseOne(calls, self, old);
    }
    *result = at;
    return result;
}
inline MapPlace* __fastcall eraseScalars(Map* self, Edx, MapPlace* result, Map* map, MapNode* first, Map*, MapNode* last) { return eraseRange(self, kScalars, result, {map, first}, last); }
inline MapPlace* __fastcall eraseDamageCounters(Map* self, Edx, MapPlace* result, Map* map, MapNode* first, Map*, MapNode* last) { return eraseRange(self, kDamageCounters, result, {map, first}, last); }
inline MapPlace* __fastcall eraseKillCounters(Map* self, Edx, MapPlace* result, Map* map, MapNode* first, Map*, MapNode* last) { return eraseRange(self, kKillCounters, result, {map, first}, last); }
inline void __fastcall clearDamageCounters(Map* self, Edx) { clearMap(self, kDamageCounters); }
inline Map* __fastcall assignObjectives(Map* self, Edx, const Map* from) {
    if (self != from) {
        eraseEntries(kObjectives, self);
        copyEntries(kObjectives, self, from);
    }
    return self;
}
inline void __fastcall initVariantMap(Map* self, Edx) { makeMap(self, kVariants); }

struct ObjectWithMapAt10 { uint32_t unknown00[4]; Map map; };
struct ObjectWithMap { uint32_t vtable; Map map; };
inline void __stdcall destroyScalarsAt10(ObjectWithMapAt10* entry) { destroyMap(&entry->map, kScalars); }
inline void __fastcall destroyNestedA(ObjectWithMap* self, Edx) { destroyMap(&self->map, kNestedA); }
inline void __fastcall destroyNestedB(ObjectWithMap* self, Edx) { destroyMap(&self->map, kNestedB); }
inline void __fastcall destroyEntityNames(ObjectWithMap* self, Edx) { destroyMap(&self->map, kEntityNames); }
inline void __fastcall destroyFunctionNames(ObjectWithMap* self, Edx) {
    destroyMap(&self->map, kFunctionNames);
    functionNamesSingleton() = nullptr;
}

// the first entry whose key is not less than `key`, the end node when there is none
template <class Node, class Key> inline MapNode* lowerBound(const Map* map, const Key& key) {
    MapNode* found = map->head;
    for (Node* node = static_cast<Node*>(static_cast<MapNode*>(found->parent)); node->isEnd == 0;) {
        const bool right = node->key < key;
        if (!right) found = node;
        node = static_cast<Node*>(static_cast<MapNode*>(right ? node->right : node->left));
    }
    return found;
}
// map[key]: a missing entry is made with 0 / an empty map. Returns the place of the value
template <class Key, class Value> struct EntryNode : MapNode { Key key; Value value; uint8_t colour, isEnd; };
template <class Key> inline uint32_t* numberAt(Map* self, const Key& key, const MapCalls& calls) {
    using Node = EntryNode<Key, uint32_t>;
    MapNode* found = lowerBound<Node>(self, key);
    if (found == self->head || key < static_cast<Node*>(found)->key) {
        const struct { Key key; uint32_t value; } entry = {key, 0};
        found = insertBefore(calls, self, found, &entry);
    }
    return &static_cast<Node*>(found)->value;
}
template <class Key> inline Map* mapAt(Map* self, const Key& key, const MapCalls& calls, const MapCalls& valueCalls) {
    using Node = EntryNode<Key, Map>;
    MapNode* found = lowerBound<Node>(self, key);
    if (found == self->head || key < static_cast<Node*>(found)->key) {
        struct Entry {
            Key key;
            Map value;
        } entry;
        // The empty map and its copy in the pair own separate end nodes.
        Map empty;
        makeMap(&empty, valueCalls);
        entry.key = key;
        icall<Map*>(valueCalls.copyConstruct, &entry.value, &empty);
        found = insertBefore(calls, self, found, &entry);                    // copies the entry
        destroyMap(&entry.value, valueCalls);
        destroyMap(&empty, valueCalls);
    }
    return &static_cast<Node*>(found)->value;
}
inline uint32_t* __fastcall minimapIconAt(Map* self, Edx, const uint32_t* key) { return numberAt(self, *key, kMinimapIcons); }
inline uint32_t* __fastcall numberAtShortKey(Map* self, Edx, const uint16_t* key) { return numberAt(self, *key, kShortKeyNumbers); }
inline Map* __fastcall mapAtNumber(Map* self, Edx, const int32_t* key) { return mapAt(self, *key, kMapsByNumber, kScalars); }
inline Map* __fastcall mapAtShortKey(Map* self, Edx, const uint16_t* key) { return mapAt(self, *key, kMapsByShortKey, kShortKeyScalars); }

// map<Lua value, Lua value>::insert of a key / value pair: nothing changes when the key is there already
inline MapInserted* __fastcall insertVariant(Map* self, Edx, MapInserted* result, const LuaVariantPair* pair) {
    struct Node : MapNode { LuaVariantPair pair; uint8_t colour, isEnd; };
    MapNode* parent = self->head;
    Node* node = static_cast<Node*>(static_cast<MapNode*>(parent->parent));
    bool left = true;
    while (node->isEnd == 0) {
        parent = node;
        left = isLess(pair, &node->pair);
        node = static_cast<Node*>(static_cast<MapNode*>(left ? node->left : node->right));
    }
    MapPlace before = {self, parent};                                        // the entry that would stand before the new one
    const bool newFirst = left && parent == self->head->left;
    if (left && !newFirst) previousVariant(&before);
    if (newFirst || isLess(&static_cast<Node*>(static_cast<MapNode*>(before.node))->pair, pair)) {
        result->place = insertVariantAt(self, left, parent, pair);
        result->isNew = 1;
    } else {
        result->place = before;
        result->isNew = 0;
    }
    return result;
}

// ---- listeners
// one condition of a listener: a list of accepted values; an empty list accepts all
struct Condition { uint32_t vtable; Map values; };
struct Subscription {
    uint32_t vtable;
    NativeString callback;                                                   // the script function to call
    Condition conditions[4];                                                 // how many there are depends on the kind of event
};
static_assert(offsetof(Subscription, conditions) == 0xC && sizeof(Condition) == 0x10);

// takes a listener apart: its conditions hold lists of these kinds
template <class... Lists> inline void destroySubscription(Subscription* self, const Lists&... lists) {
    const MapCalls* const kinds[] = {&lists...};
    for (size_t i = sizeof...(lists); i-- > 0;) destroyMap(&self->conditions[i].values, *kinds[i]);
    self->vtable = kSubscriptionVtable;                                      // the base class: no event reaches it any more
    releaseString(self->callback);
}
inline void __fastcall destructRecon(Subscription* self, Edx) { destroySubscription(self, kEntityList, kNumberList, kNumberList, kNumberList); }
inline void __fastcall destructStock(Subscription* self, Edx) { destroySubscription(self, kEntityList, kNumberList, kNumberList); }
inline void __fastcall destructGui(Subscription* self, Edx) { destroySubscription(self, kTextList, kWidgetList); }
inline void __fastcall destructGenerate(Subscription* self, Edx) { destroySubscription(self, kTextList, kNumberList); }
inline void __fastcall destructMusicOver(Subscription* self, Edx) { destroySubscription(self, kTextList); }
inline void __fastcall destructChat(Subscription* self, Edx) { destroySubscription(self, kNumberList, kTextList, kNumberList); }

template <class... Kinds> inline Subscription* makeSubscription(Subscription* self, uint32_t vtable, const Kinds&... kinds) {
    self->vtable = vtable;
    makeEmpty(&self->callback);
    Condition* condition = self->conditions;
    ((condition->vtable = kinds.vtable, makeMap(&condition->values, kinds.list), ++condition), ...);
    return self;
}
inline Subscription* __fastcall constructZone(Subscription* self, Edx) { return makeSubscription(self, kZoneVtable, kEntities, kTexts, kFlags); }
inline Subscription* __fastcall constructChat(Subscription* self, Edx) { return makeSubscription(self, kChatVtable, kNumbers, kTexts, kNumbers); }
inline Subscription* __fastcall constructHpEvent(Subscription* self, Edx) { return makeSubscription(self, kHpEventVtable, kEntities, kTexts); }

// fire, generate, killed, hit points: the two values of the event against the two conditions
struct EventValues { uint32_t unknown00; Ptr32<const uint32_t> values; };
inline int32_t __fastcall matchesTwo(const Subscription* self, Edx, const EventValues* event) {
    return accepts(&self->conditions[0], event->values[0]) && accepts(&self->conditions[1], event->values[1]);
}
inline int32_t __fastcall acceptsValue(const Condition* self, Edx, const TextKey* value) {
    return self->values.size == 0 || findText(&self->values, &value->text) != self->values.head;
}

// a listener is read from an archive (a saved game or a script table), field by field
inline void __fastcall loadMusicOver(Subscription* self, Edx, Archive* archive) {
    load(archive, "callback", &self->callback);
    loadTexts(archive, "music", &self->conditions[0]);
}
inline void __fastcall loadEntityDuration(Subscription* self, Edx, Archive* archive) {        // leak, fire
    load(archive, "callback", &self->callback);
    loadEntities(archive, "entity", &self->conditions[0]);
    loadMinMax(archive, "duration", &self->conditions[1]);
}
inline void __fastcall loadHpEvent(Subscription* self, Edx, Archive* archive) {
    load(archive, "callback", &self->callback);
    loadEntities(archive, "entity", &self->conditions[0]);
    loadTexts(archive, "reason", &self->conditions[1]);
    load(archive, "hp", reinterpret_cast<float*>(&self->conditions[2]));
}
}  // namespace lua_cpp::script_events
