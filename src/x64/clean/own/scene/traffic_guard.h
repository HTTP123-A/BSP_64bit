#pragma once
// traffic_guard.h - may a traffic record (a "traffic" item of a scene, a Traffic row of a ship class) be made into a runtime? PathRuntime_Construct
// (4A4B70) and SceneTrafficRuntime_Construct (4A50D0) take path, templates and point numbers as they stand in the record.
#include "../auto/auto_support.h"
namespace game::traffic {
struct Path { u8 unknown_0[8]; u32 firstPoint, endOfPoints; s32 count() const { return firstPoint ? s32(endOfPoints - firstPoint) >> 2 : 0; } };
struct Record {
    Ref<Path> path;
    s32 firstPoint, lastPoint;
    u8 unknown_C[0x30];
    s32 templates;                                                         // how many names the list at +34h holds
    /// null = fine, else what is missing
    const char* missing() const {
        const s32 points = path ? path->count() : 0;
        if (!path) return "path";
        if (points <= 0) return "point on its path";
        if (templates <= 0) return "template";
        return nullptr;
    }
    /// a path that lost points in the editor: the numbers of its first and last point stay inside
    void keepOnPath() {
        const s32 last = path->count() - 1;
        firstPoint = firstPoint < 0 ? 0 : firstPoint < last ? firstPoint : last;
        lastPoint = lastPoint < 0 ? 0 : lastPoint < last ? lastPoint : last;
    }
};
static_assert(sizeof(Record) == 0x40);
}
