// mesh_streams.h - the vertex streams of a mesh, the only way to read or change them. A mesh (Mesh in scene/mesh.h, Geometry in render/render_types.h)
// holds limits::kInlineVertexStreams of them in its own memory; with a larger limits::kMaxVertexStreams the others live in a table of ours.
// An index outside 0 .. count-1 (read) or 0 .. kMaxVertexStreams-1 (write) is logged once and gives nullptr / false, never memory behind the slots.
#pragma once
#include "containers.h"
#include "limits.h"
#include <span>

namespace game { struct Vec3; }
namespace game::mesh_streams {
using limits::kInlineVertexStreams; using limits::kMaxVertexStreams;
struct Slots {                                                            // the part of a mesh that holds its streams
    u8 before[0x64];
    Counted<CountedObject> inside[kInlineVertexStreams];
    s32 count;                                                            // all streams, inside and ours
};
static_assert(offsetof(Slots, inside) == 0x64 && offsetof(Slots, count) == 0x7C, "Mesh layout of the game: streams at 0x64, count at 0x7C");

s32 count(const void* mesh);
CountedObject* at(const void* mesh, s32 index);                           // nullptr outside 0 .. count-1
bool put(void* mesh, s32 index, CountedObject* stream);                   // the mesh keeps a user of it; false (stream not kept) at kMaxVertexStreams or more
void releaseAll(void* mesh);                                              // when the mesh ends: lets go of every stream, forgets our table entry
void positionsOf(const void* stream, u32 first, std::span<Vec3> to);      // of a locked stream, unpacked; the readPosition of the game (render/vertices.cpp) without a call for every vertex
s32 overflowMeshes();                                                     // meshes with streams in our table (tests)

// the model file being read on this thread, for the log line; set by the loader (scene/resource_manager.cpp)
class ReadingFile {
public:
    explicit ReadingFile(const char* name);
    ~ReadingFile();
    static const char* name();
private:
    const char* before_;
};
}  // namespace game::mesh_streams
