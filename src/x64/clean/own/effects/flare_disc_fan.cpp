// flare_disc_fan.cpp - the geometry of a flare: a disc as a fan of n triangles around the centre. The centre vertex stands
// at the origin, the rim vertices on an ellipse (radii x, y) a little in front (z 0.999); all white with alpha 0.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cmath>

namespace effects_flare_disc_fan {
namespace {
using namespace ::game;

struct Vertex { float x, y, z, w; u32 colour; u32 unknown14; float u, v; u8 unknown20[8]; };
static_assert(sizeof(Vertex) == 0x28 && offsetof(Vertex, colour) == 0x10 && offsetof(Vertex, u) == 0x18);
struct Mesh { u8 unknown00[0x60]; Ref<void> indices; };
static_assert(offsetof(Mesh, indices) == 0x60);
constexpr int kLockIndices = 3, kLockVertices = 4, kUnlockVertices = 5, kUnlockIndices = 4;    // table slots of the buffers
constexpr u32 kWhiteNoAlpha = (1u << 24) - 1;
constexpr float kRimDepth = 0.999000013f, kRimTexture = 0.5f;
constexpr double kFullTurn = 6.2831854820251465;                 // the exe's double (2 pi as a float, widened)

// B8B980
// stdcall (mesh, radii, count). The exe leaves the last sine and cosine in the argument slots of count and radii
u32 writeDiscFan(Mesh* mesh, const float* radii, u32 count) {
    const u32 entry = cpu().esp;
    const float step = static_cast<float>(kFullTurn / static_cast<double>(count));           // fild of the count as unsigned
    void* vertices = call<void*>(::game::exe::fn::effects::vertexStream, mesh, {0});
    Vertex* v = callVirtual<Vertex*>(vertices, kLockVertices, {0, 0, 0});
    v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; v->w = 1.0f;
    v->colour = kWhiteNoAlpha;
    float angle = 0.0f;
    for (u32 i = 0; i < count; ++i) {
        Vertex& rim = v[1 + i];
        const float sine = static_cast<float>(std::sin(static_cast<double>(angle)));
        const float cosine = static_cast<float>(std::cos(static_cast<double>(angle)));
        frameWord<float>(entry, 12) = sine;
        frameWord<float>(entry, 8) = cosine;
        rim.colour = kWhiteNoAlpha;
        rim.x = radii[0] * cosine;
        rim.y = radii[1] * sine;
        rim.z = kRimDepth;
        rim.w = 1.0f;
        angle = step + angle;
        rim.u = kRimTexture;
        rim.v = kRimTexture;
    }
    callVirtual(vertices, kUnlockVertices);
    void* indices = mesh->indices.get();
    u16* index = callVirtual<u16*>(indices, kLockIndices, {0, 0, 0});
    for (u32 i = 0; i < count; ++i, index += 3) {
        index[0] = 0;
        index[1] = static_cast<u16>(i + 1);
        index[2] = static_cast<u16>((i + 1) % count + 1);
    }
    return callVirtual(indices, kUnlockIndices);
}

x32::Rep rows[] = {
    {0xB8B980, "effects_flare_disc_fan", "writeDiscFan", GAME_STDCALL(writeDiscFan)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B8B980 = GAME_STDCALL(writeDiscFan); extern "C" void k3_00B8B980(x32::Cpu& c) { k3a_00B8B980(c); }   // K3 direct target
}  // namespace
}  // namespace effects_flare_disc_fan
