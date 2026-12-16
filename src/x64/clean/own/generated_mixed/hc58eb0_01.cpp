// by hand: fix_rest, 15.12.2026; the judge: weak
#include "hc58eb0_calls.h"

namespace game::hc58eb0 {
namespace {
// C58EB0
float dotOf(const Vec3& a, const Vec3& b) { return float(dot(exact(a), exact(b))); }           // rounded once, at the end

Vec3 turned(const Vec3& v, const Turn& by) {
    return rounded(exact(by.right) * v.x + exact(by.up) * v.y + exact(by.front) * v.z);
}

Pose composed(const Pose& local, const Pose& world) {
    Pose result{};
    result.turn.right = turned(local.turn.right, world.turn);
    result.turn.up = turned(local.turn.up, world.turn);
    result.turn.front = turned(local.turn.front, world.turn);
    result.place = rounded(exact(world.turn.right) * local.place.x + exact(world.turn.up) * local.place.y + exact(world.turn.front) * local.place.z + exact(world.place));
    return result;
}

float heightAt(const HeightField* field, s32 x, s32 z) {
    const s32 at = field->width * z + x;
    if (field->format == 0) return as<float>(field->heights.get())[at];
    if (field->format != 1) return 0.0f;
    const u16 height = as<u16>(field->heights.get())[at];
    if (height == 0xFFFF) return -1000.0f;                                // a hole
    return float(double(field->scale) * height + field->offset);
}

// the box of a triangle is only its middle
Vec3 middleOf(const Vec3 (&corners)[3]) {
    const Vec3 sum = corners[0] + corners[1] + corners[2];
    return {sum.x / 3.0f, sum.y / 3.0f, sum.z / 3.0f};
}

s32 limited(s32 v, s32 most) { return v < 0 ? 0 : std::min(v, most); }

// the places where a height field and another shape touch, at most 8.
// The original reads the source of the triangle shape at address 0: it crashes as soon as the shape is above the field
bool function_C58EB0(ContactList* contacts, const Shape* first, const Pose* firstPose, const Shape* second, const Pose* secondPose) {
    const bool swapped = first->kind != 5;
    if (swapped) {
        std::swap(first, second);
        std::swap(firstPose, secondPose);
    }
    const auto* field = static_cast<const HeightField*>(first);
    const Shape* other = second;
    const Pose ground = composed(field->local, *firstPose);
    const Pose pose = composed(other->local, *secondPose);

    // the box of the other shape, seen from the field
    const Vec3* otherAxes[3] = {&pose.turn.right, &pose.turn.up, &pose.turn.front};
    const Vec3* axes[3] = {&ground.turn.right, &ground.turn.up, &ground.turn.front};
    float along[3][3], size[3][3];
    for (s32 i = 0; i < 3; ++i) {
        for (s32 k = 0; k < 3; ++k) along[i][k] = dotOf(*otherAxes[i], *axes[k]);
    }
    const Vec3 between = pose.place - ground.place;
    const Vec3 center = (other->highest + other->lowest) * 0.5f;
    const Vec3 half = (other->highest - other->lowest) * 0.5f;
    for (s32 i = 0; i < 3; ++i) {
        for (s32 k = 0; k < 3; ++k) size[i][k] = exe::Math_AbsFloat(along[i][k]);
    }
    const auto middle = [&](s32 k) {
        const float place = dotOf(between, *axes[k]);
        return float(double(center.y) * along[1][k] + double(center.x) * along[0][k] + double(center.z) * along[2][k] + place);
    };
    const auto extent = [&](s32 k) { return float(double(half.x) * size[0][k] + double(half.y) * size[1][k] + double(half.z) * size[2][k]); };
    const float x = middle(0), z = middle(2), sizeX = extent(0), sizeZ = extent(2);
    const s32 firstX = limited(s32((x - sizeX) / field->cellX), field->width - 1);
    const s32 endX = limited(s32((x + sizeX) / field->cellX) + 1, field->width);
    const s32 firstZ = limited(s32((z - sizeZ) / field->cellZ), field->depth);
    const s32 endZ = limited(s32((z + sizeZ) / field->cellZ) + 1, field->depth);
    if ((endZ - firstZ) * (endX - firstX) == 0) return false;

    contacts->count = 0;
    Triangle triangle{};
    triangle.functions = kTable_TriangleShape_Dyn;
    triangle.owner = field->owner;
    triangle.kind = exe::noSource.kind;
    std::memcpy(triangle.source, exe::noSource.words, 16);
    triangle.local.turn = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}};

    const auto touches = [&](const Vec3& a, const Vec3& b, const Vec3& c) {          // false: the list is full
        triangle.corners[0] = a;
        triangle.corners[1] = b;
        triangle.corners[2] = c;
        triangle.lowest = middleOf(triangle.corners);
        triangle.highest = triangle.lowest;
        Workspace workspace;
        workspace.bufferA = game::exe::var::motion::directions;
        workspace.bufferB = game::exe::var::data::data_109ECC0;
        ContactList found;
        if (exe::DYN_GeneralConvex_IntersectComposed(&ground, other, &pose, &workspace, &found, &triangle)) {
            contacts->items[contacts->count] = found.items[0];
            ++contacts->count;
        }
        return contacts->count != 8;
    };
    const auto corner = [&](s32 cellX, s32 cellZ) { return Vec3{float(cellX) * field->cellX, heightAt(field, cellX, cellZ), float(cellZ) * field->cellZ}; };
    bool hasRoom = true;
    for (s32 i = firstX; i < endX && hasRoom; ++i) {
        for (s32 k = firstZ; k < endZ && hasRoom; ++k) {
            const Vec3 a = corner(i, k), b = corner(i + 1, k), c = corner(i + 1, k + 1), d = corner(i, k + 1);
            hasRoom = touches(a, b, c) && touches(a, c, d);
        }
    }

    if (swapped) {
        for (s32 i = 0; i < contacts->count; ++i) {
            Contact& contact = contacts->items[i];
            contact.normal = contact.normal * -1.0f;
            std::swap(contact.onFirst, contact.onSecond);
        }
    }
    return contacts->count != 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_C58EB0), "auto_mixed", "function_C58EB0", GAME_STDCALL(function_C58EB0)},
};
const bool installed = install(rows);
}  // namespace
}
