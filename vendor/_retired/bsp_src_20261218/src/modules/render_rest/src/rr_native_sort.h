#pragma once
#include <cstddef>
#include <cstdint>

namespace render_sort {
using Address = std::uint32_t;
struct Entry {
    std::uint32_t reserved;
    Address object;
    char padding[12];
    std::uint32_t depthBits;
    char padding2[8];
    std::uint32_t keyLow, keyHigh;
};
struct ObjectPrefix { char padding[32]; Address model; };
struct ModelPrefix { char padding[124]; Address material; };
struct MaterialPrefix { char padding[176]; std::int32_t priority; };
static_assert(sizeof(Entry) == 40 && offsetof(Entry, object) == 4 &&
              offsetof(Entry, depthBits) == 20 && offsetof(Entry, keyLow) == 32 &&
              offsetof(Entry, keyHigh) == 36);
static_assert(sizeof(ObjectPrefix) == 36 && offsetof(ObjectPrefix, model) == 32);
static_assert(sizeof(ModelPrefix) == 128 && offsetof(ModelPrefix, material) == 124);
static_assert(sizeof(MaterialPrefix) == 180 && offsetof(MaterialPrefix, priority) == 176);

inline bool lessKey(const Entry& left, const Entry& right) {
    if (left.keyHigh != right.keyHigh) return left.keyHigh < right.keyHigh;
    return left.keyLow < right.keyLow;
}

template<class Memory>
int priority(const Memory& memory, const Entry& entry) {
    const auto& object = memory.template get<ObjectPrefix>(entry.object);
    const auto& model = memory.template get<ModelPrefix>(object.model);
    return memory.template get<MaterialPrefix>(model.material).priority;
}

template<class Memory>
bool lessMaterial(const Memory& memory, const Entry& left, const Entry& right) {
    const int a = priority(memory, left);
    const int b = priority(memory, right);
    if (a != b) return a < b;
    // Ordered binary32 comparison, including subnormals regardless of MXCSR.
    const auto x = left.depthBits, y = right.depthBits;
    const auto absX = x & 0x7fffffffu, absY = y & 0x7fffffffu;
    if (absX > 0x7f800000u || absY > 0x7f800000u) return false;
    if ((absX | absY) == 0) return false;
    const auto ordered = [](std::uint32_t bits) {
        return bits & 0x80000000u ? ~bits : bits ^ 0x80000000u;
    };
    return ordered(x) > ordered(y);
}

// The vanilla loop first probes the head, then scans backward from the tail.
// Its rotate call always moves the final element of the subrange to the front.
template<class Less>
void insertionSort(Address* first, Address* end, Less less) {
    if (first == end) return;
    for (auto current = first + 1; current != end; ++current) {
        const Address value = *current;
        auto position = first;
        if (!less(value, *first)) {
            position = current;
            while (position != first && less(value, position[-1])) --position;
        }
        if (position != current) {
            // Vanilla rotates this subrange in one cycle starting at slot 1.
            const Address saved = position[1];
            position[1] = *position;
            if (current == position + 1) {
                *position = saved;
            } else {
                *position = value;
                for (auto dest = current; dest != position + 2; --dest) *dest = dest[-1];
                position[2] = saved;
            }
        }
    }
}
}


