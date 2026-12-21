// library_arrays.h - std::vector, std::list and the game's own growing arrays, one body for all kinds of elements. See library_trees.h.
// SIZE = length of an element. Functions that end in "Plain" are for elements that are copied as bytes; the others call the game's copy functions.
#pragma once
#include "containers.h"

namespace game::library {
struct VectorObject {
    u32 allocator;
    Ref<u8> first, last, limit;
    u32 bytes() const { return first ? last.address - first.address : 0; }
    u32 room() const { return first ? limit.address - first.address : 0; }
};
struct VectorSpot { Ref<VectorObject> vector; Ref<u8> item; };
inline VectorSpot* answer(VectorSpot* out, VectorObject* vector, u8* item) {
    setRef(out->vector, vector);
    setRef(out->item, item);
    return out;
}

// ---- std::vector
template <int SIZE> void fillPlain(u8* to, u32 count, const u8* item) {
    for (; count > 0; --count, to += SIZE) std::memcpy(to, item, SIZE);
}
template <int SIZE> void insertPlain(VectorObject* vector, VectorObject*, u8* at, u32 count, const u8* value) {
    if (count == 0) return;
    u8 item[SIZE];                                                        // value may lie in the vector
    std::memcpy(item, value, SIZE);
    const u32 used = vector->bytes(), front = vector->first ? addressOf(at) - vector->first.address : 0, added = count * SIZE;
    if (used + added <= vector->room()) {
        std::memmove(at + added, at, used - front);
        fillPlain<SIZE>(at, count, item);
        vector->last.address += added;
        return;
    }
    u32 room = vector->room() / SIZE;
    room = std::max(room + room / 2, used / SIZE + count) * SIZE;
    auto* larger = static_cast<u8*>(allocate(room));
    if (front > 0) std::memcpy(larger, vector->first.get(), front);
    fillPlain<SIZE>(larger + front, count, item);
    if (used > front) std::memcpy(larger + front + added, at, used - front);
    release(vector->first.get());
    setRef(vector->first, larger);
    setRef(vector->last, larger + used + added);
    setRef(vector->limit, larger + room);
}
// INSERT = the game's insertPlain or a relative of it for elements with a life of their own
#include "library_insert_sizes.inc"
// as the exe (4206A0): the place is kept as an element index, (where - first) / SIZE rounded toward 0, and 0 when the vector holds no whole element
template <u32 INSERT> VectorSpot* insertOne(VectorObject* vector, VectorSpot* out, VectorObject* owner, u8* at, const void* value) {
    constexpr s32 kSize = static_cast<s32>(insertOneSize(INSERT));
    const u32 first = vector->first.address;
    const s32 index = first && static_cast<s32>(vector->last.address - first) / kSize != 0 ? static_cast<s32>(addressOf(at) - first) / kSize : 0;
    call(INSERT, vector, {owner, at, 1, value});
    Ref<u8> place; place.address = vector->first.address + static_cast<u32>(index * kSize);
    return answer(out, vector, place.get());
}
template <u32 INSERT_ONE> void appendSlow(VectorObject* vector, const void* value) {
    VectorSpot ignored;
    call(INSERT_ONE, vector, {&ignored, vector, vector->last, value});
}
template <int SIZE, u32 INSERT_ONE> void appendPlain(VectorObject* vector, const void* value) {
    if (vector->bytes() >= vector->room()) return appendSlow<INSERT_ONE>(vector, value);
    std::memcpy(vector->last.get(), value, SIZE);
    vector->last.address += SIZE;
}
template <int SIZE, u32 FILL, u32 INSERT_ONE> void append(VectorObject* vector, const void* value) {
    if (vector->bytes() / SIZE >= vector->room() / SIZE) return appendSlow<INSERT_ONE>(vector, value);
    callRegisters(FILL, vector->last, 1, {value, vector, value, 0});
    vector->last.address += SIZE;
}
template <int SIZE, u32 INSERT, u32 ERASE> void resize(VectorObject* vector, u32 count, u32 value) {
    const u32 now = vector->bytes() / SIZE;
    if (count > now) {
        call(INSERT, vector, {vector, vector->last, count - now, &value});
    } else if (count < now) {
        VectorSpot ignored;
        call(ERASE, vector, {&ignored, vector, vector->first.address + count * SIZE, vector, vector->last});
    }
}
inline VectorSpot* erasePlain(VectorObject* vector, VectorSpot* out, VectorObject* owner, u8* from, VectorObject*, u8* to) {
    if (from != to) {                                                     // as the exe (4685A0): the bytes behind are counted signed; none to move when to is past the end
        const s32 behind = (static_cast<s32>(vector->last.address - addressOf(to)) >> 2) * 4;   // all 31 rows are 4-byte elements: whole elements only
        if (behind > 0 && from && to) std::memmove(from, to, static_cast<size_t>(behind));   // the exe's _memmove_s (BF67A7) copies nothing to or from 0
        vector->last.address = addressOf(from) + static_cast<u32>(behind);
    }
    return answer(out, owner, from);
}
template <int AT> void destroyVector(u8* object) {                        // elements without a destructor; AT = place of the vector in the object
    auto* vector = reinterpret_cast<VectorObject*>(object + AT);
    release(vector->first.get());
    vector->first.address = vector->last.address = vector->limit.address = 0;
}
template <int SIZE> s32 sizeOf(VectorObject* vector) { return static_cast<s32>(vector->bytes()) / SIZE; }

// ---- ranges
template <int SIZE> void* allocateItems(u32 count) { return allocate(count * SIZE); }
inline u8* copyRange(VectorObject*, const u8* from, const u8* to, u8* out) {
    // Copy whole words and advance by the same byte count.
    const u32 bytes = static_cast<u32>(to - from) & ~3u;
    if (bytes && out && from) std::memmove(out, from, bytes);
    return bytes ? elementAt(Ref<u8>{word(out)}, static_cast<s32>(bytes)) : out;
}
inline u8* moveBackward(const u8* from, const u8* to, u8* outEnd) {       // out ends at outEnd
    std::memmove(outEnd - (to - from), from, static_cast<size_t>(to - from));
    return outEnd - (to - from);
}
template <int SIZE> u8* fillCount(VectorObject*, u8* to, u32 count, const u8* item) {
    fillPlain<SIZE>(to, count, item);
    return to + count * SIZE;
}
template <int SIZE> void fillRange(u8* from, u8* to, const u8* item) {
    for (; from != to; from += SIZE) std::memcpy(from, item, SIZE);
}
// elements with a copy function of their own: COPY makes one out of raw memory
// (the last three arguments are of no use, but the functions take them from the stack)
template <int SIZE, u32 COPY> void fillByCopy(u8* to, u32 count, const void* item, u32, u32, u32) {
    for (; count > 0; --count, to += SIZE) if (to) call(COPY, to, {item});   // placement new: nothing made at address 0 (exe 44ADDC)
}
template <int SIZE, u32 COPY> u8* copyByCopy(const u8* from, const u8* to, u8* out, u32, u32, u32) {
    for (; from != to; from += SIZE, out += SIZE) if (out) call(COPY, out, {from});   // placement new: nothing made at address 0 (exe 44ADDC)
    return out;
}
// the compiler's steps in between, which only hand the arguments on
template <u32 FUNCTION> u32 handOnCopy(u32 self, u32 from, u32 to, u32 out) { return callRegisters(FUNCTION, from, to, {out, self, out, 0}); }
template <u32 FUNCTION> u32 handOnBackward(u32 from, u32 to, u32 outEnd) { return call(FUNCTION, 0, {from, to, outEnd, outEnd, outEnd, 0}); }
template <int SIZE, u32 FUNCTION> u32 handOnFill(u32 self, u32 to, u32 count, u32 item) {
    callRegisters(FUNCTION, to, count, {item, self, item, 0});
    return to + count * SIZE;
}

// ---- std::list
struct ListNode { Ref<ListNode> next, previous; };
struct ListObject { u32 allocator; Ref<ListNode> end; u32 count; };
inline void growCount(ListObject* list, u32 added) { list->count += added; }
template <u32 BYTES> ListNode* makeListEnd(ListObject*) {
    auto* node = static_cast<ListNode*>(allocate(BYTES));
    node->next.address = node->previous.address = addressOf(node);
    return node;
}
inline void destroyList(ListObject* list) {                               // elements without a destructor
    ListNode* node = list->end->next.get();
    list->end->next = list->end;
    list->end->previous = list->end;
    list->count = 0;
    while (node != list->end.get()) {
        ListNode* next = node->next.get();
        release(node);
        node = next;
    }
    release(list->end.get());
    list->end.address = 0;
}
template <u32 MAKE_NODE, u32 GROW> void insertRange(ListObject* list, ListObject*, ListNode* before, ListObject*, ListNode* from, ListObject*, ListNode* to, u32) {                          // the last argument is of no use
    for (; from != to; from = from->next.get()) {
        auto* node = call<ListNode*>(MAKE_NODE, list, {before, before->previous, from + 1});
        call(GROW, list, {1});
        setRef(before->previous, node);
        setRef(node->previous->next, node);
    }
}

// ---- the game's own array: items, count, capacity; four byte elements
using Words = Array<u32>;
inline void setCapacity(Words* words, s32 capacity) {
    u32* larger = allocateArray<u32>(capacity);
    if (words->count > 0) std::memcpy(larger, words->items.get(), static_cast<size_t>(words->count) * 4);
    release(words->items.get());
    setRef(words->items, larger);
    words->capacity = capacity;
}
template <int LEAST> void reserveAtLeast(Words* words, s32 wanted) { words->reserve(std::max(wanted, LEAST)); }
inline void reserve(Words* words, u32 wanted) { if (static_cast<u32>(words->capacity) < wanted) setCapacity(words, static_cast<s32>(wanted)); }
inline void grow(Words* words) { setCapacity(words, 2 * words->capacity + 2); }
inline void appendWord(Words* words, const u32* value) {
    const u32 item = *value;
    if (words->count == words->capacity) grow(words);
    words->items[words->count++] = item;
}
template <u32 RESERVE> void resizeWords(Words* words, s32 count) {
    if (count > words->capacity) call(RESERVE, words, {count});
    for (s32 i = words->count; i < count; ++i) if (u32* slot = words->place(i)) *slot = 0;
    words->count = count;
}
template <u32 RESERVE, int LEAST> void appendReserved(Words* words, const u32* value) {
    const u32 item = *value;
    if (words->count == words->capacity) call(RESERVE, words, {std::max(2 * words->capacity, LEAST)});
    words->items[words->count++] = item;
}
template <u32 RESIZE> void destroyArray(Words* words) {                   // RESIZE ends the elements
    call(RESIZE, words, {0});
    release(words->items.get());
}
inline void reserveCounted(Array<Counted<CountedObject>>* items, s32 wanted) { items->reserve(wanted); }
template <int AT> void letGo(u8* object) { reinterpret_cast<Counted<CountedObject>*>(object + AT)->set(nullptr); }
inline Counted<CountedObject>* letGoToo(Counted<CountedObject>* place) { place->set(nullptr); return place; }
}  // namespace game::library
