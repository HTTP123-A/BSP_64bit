// element_vector_insert_copies.cpp - a vector of 68-byte effect elements: `count` copies of one element are put in before `where`
// (the vector's insert-n of the game's library). It grows by half when the room is short; else the elements behind move up.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace effects_element_vector_insert_copies {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Element { u32 words[17]; };
struct ElementVector { u8 unknown00[4]; u32 first, last, end; };               // the elements lie in [first, last); the room goes to end
static_assert(sizeof(Element) == 68 && offsetof(ElementVector, first) == 4 && offsetof(ElementVector, last) == 8 && offsetof(ElementVector, end) == 0xC);

constexpr u32 kElementBytes = 68;
constexpr u32 kMostElements = 63161283;                                        // what fits in 4 GB
constexpr u32 kFrameBytes = 100;                                               // the exe's frame pointer, 3 EH words, 0x48 of locals and 3 saved registers
constexpr s32 kCopyAt = -88;                                                   // the exe's local: the element to copy (the argument may lie in the vector)
constexpr s32 kCountSlot = 12, kValueSlot = 16;                                // argument slots the exe uses as locals

u32 elementsBetween(u32 from, u32 to) { return static_cast<u32>(static_cast<s32>(to - from) / static_cast<s32>(kElementBytes)); }
u32 elementsIn(u32 first, u32 to) { return first ? elementsBetween(first, to) : 0; }

// the helpers of the game's vector code, named by what they do
void throwLengthError() { call(exe::fn::effects::fn_95A680, 0); }
u32 sizeOf(ElementVector* v) { return call(exe::fn::other::fn_80E7B0, v); }
u32 allocateElements(u32 count) { return callRegisters(exe::fn::effects::fn_952B60, count, 0); }
// the elements [from, to) are copied to uninitialised room at `dest`; the answer is the end of the copies
u32 copyInto(u32 from, u32 to, u32 dest, ElementVector* owner, u32 destAgain, u32 filler) {
    return callRegisters(exe::fn::effects::fn_9552B0, from, to, {dest, owner, destAgain, filler});
}
u32 fillInto(ElementVector* v, u32 dest, u32 count, const Element* value) { return call(exe::fn::effects::fn_958670, v, {dest, count, value}); }
u32 copyUp(ElementVector* v, u32 from, u32 to, u32 dest) { return call(exe::fn::other::fn_959020, v, {from, to, dest}); }
void copyBackward(u32 from, u32 to, u32 destEnd) { call(exe::fn::other::fn_957280, 0, {from, to, destEnd}); }
void assignAll(u32 from, u32 to, const Element* value) { call(exe::fn::other::fill_44_00955090, 0, {from, to, value}); }

// 95B130
// a copy of the value is taken first. Without room the vector gets a new block (half more, at least what is needed): the
// elements before `where`, the copies and the rest are put in it, the old block is freed. With room, the elements behind
// `where` are moved up and the places in front are set to the value. (Left as the exe has it: the argument slots hold the
// new block, the byte count or the old end, and the first slot is not read.)
void insertCopies(ElementVector* self, u32, u32 where, u32 count, const Element* value) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    Element& copy = frameWord<Element>(entry, kCopyAt);
    copy = *value;
    u32& countSlot = frameWord<u32>(entry, kCountSlot);
    u32& valueSlot = frameWord<u32>(entry, kValueSlot);

    const u32 first = self->first;
    const u32 capacity = elementsIn(first, self->end);
    if (count == 0) return;
    const u32 size = elementsIn(first, self->last);
    if (kMostElements - size < count) throwLengthError();
    if (capacity < elementsIn(first, self->last) + count) {
        u32 newCapacity = capacity + capacity / 2;
        if (kMostElements - capacity / 2 < capacity) newCapacity = 0;
        if (newCapacity < elementsIn(first, self->last) + count) newCapacity = sizeOf(self) + count;
        const u32 block = allocateElements(newCapacity);
        frameWord<u8>(entry, kCountSlot) = 0;
        valueSlot = block;
        const u32 afterFront = copyInto(self->first, where, block, self, valueSlot, countSlot);
        const u32 afterCopies = fillInto(self, afterFront, count, &copy);
        frameWord<u8>(entry, kCountSlot) = 0;
        copyInto(where, self->last, afterCopies, self, valueSlot, countSlot);
        const u32 oldFirst = self->first;
        const u32 total = count + elementsIn(oldFirst, self->last);
        if (oldFirst) call(exe::fn::ship::deleteSlot, 0, {oldFirst});
        self->end = valueSlot + newCapacity * kElementBytes;
        self->last = valueSlot + total * kElementBytes;
        self->first = valueSlot;
        return;
    }

    const u32 oldLast = self->last;
    countSlot = oldLast;
    if (elementsBetween(where, oldLast) < count) {                              // the copies reach past the old end
        valueSlot = count * kElementBytes;
        copyUp(self, where, oldLast, where + valueSlot);
        const u32 last = self->last;
        fillInto(self, last, count - elementsBetween(where, last), &copy);
        self->last += valueSlot;
        assignAll(where, self->last - valueSlot, &copy);
    } else {
        valueSlot = count * kElementBytes;
        const u32 from = oldLast - valueSlot;
        self->last = copyUp(self, from, oldLast, oldLast);
        copyBackward(where, from, countSlot);
        assignAll(where, valueSlot + where, &copy);
    }
}

x32::Rep rows[] = {
    {0x95B130, "effects_element_vector_insert_copies", "insertCopies", GAME_MEMBER(insertCopies)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_0095B130 = GAME_MEMBER(insertCopies); extern "C" void k3_0095B130(x32::Cpu& c) { k3a_0095B130(c); }   // K3 direct target
}  // namespace
}  // namespace effects_element_vector_insert_copies
