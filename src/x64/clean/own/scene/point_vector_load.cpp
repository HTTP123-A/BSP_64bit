// point_vector_load.cpp - a vector of points (12 bytes each) loaded from a save: element i is read while the save has an
// entry with the number i.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_point_vector_load {
namespace {
using namespace ::game;

struct PointVector { u32 unknown0; Ref<Vec3> first, end; };
static_assert(offsetof(PointVector, first) == 0x4 && offsetof(PointVector, end) == 0x8 && sizeof(Vec3) == 12);
struct Archive;
constexpr int kReadValue = 4, kHasValue = 5;          // table slots: read(name, value) and has(name), each by value
constexpr u32 kByNumber = 1, kPoint = 5;              // name kind: a number; value kind: a point
constexpr u32 kTempBelowReturnAddress = 32;           // bytes

// 7B2780
void load(PointVector* self, Archive* archive) {
    Cpu& c = cpu();
    for (u32 i = 0; callVirtual<bool>(archive, kHasValue, {kByNumber, i}); ++i) {
        x32::m32(c.esp + 4) = c.esp - kTempBelowReturnAddress;                  // the exe keeps a pointer to the filler in its argument slot
        // the filler of the new element is what lies on the exe's stack after has(): the return address it pushed (40 bytes
        // into this function), then the name {number, i}
        call(::game::exe::fn::other::STL_CheckedVector12_Resize_004D1510, self, {i + 1, ::game::exe::fn::scene::point3_vector_load_from_archive + 40, kByNumber, i});
        const Vec3* first = self->first.get();
        if (!first || i >= static_cast<u32>(static_cast<s32>(self->end.address - addressOf(first)) / 12)) call(::game::exe::fn::crt::invalidParameter, 0);
        callVirtual(archive, kReadValue, {kByNumber, i, kPoint, self->first.get() + i});
    }
}

x32::Rep rows[] = {
    {0x7B2780, "scene_point_vector_load", "load", GAME_MEMBER(load)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace scene_point_vector_load
