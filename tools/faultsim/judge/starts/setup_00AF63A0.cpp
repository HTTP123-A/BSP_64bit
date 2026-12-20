#include "setup.h"
#include "fake_renderer.h"
// crit5_1219: ParticleModel_buildFrame (00AF63A0, hot row, was 0/44 branches).
// What made-up starts did: the model and the camera are scene nodes whose world matrix B6DB70 walks the parent chain ([node + 30]) while bit 2 of [node + 5C] is clear; made-up parents
// lead into other pool objects and the walk never ends (650 of 1000 cases 'runs too long at B6DB70'); the sprite / distortion meshes, the world's lock and the layer array are
// made-up words (faults at AFF7F0, the vertex stream's Lock is a made-up callee).
// Here: no parents, a camera with a normal view angle, a world with a lock, sprite and distortion meshes (mesh + 54 -> parts, mesh + 64 -> stream with the made-up vtable),
// no layers (the per-layer draw is its own row), and the fake renderer + device (fake_renderer.h).
namespace ori {
static u32 mesh() {
    const u32 m = empty(0x100), part = empty(0x40), parts = empty(0x10), stream = empty(0x100);
    set(parts, part); set(m + 0x54, parts); set(stream, VTAB); set(m + 0x64, stream); return m;
}
}
SETUP(0x00AF63A0) {
    fake_renderer();
    set(self + 0x30, 0u);
    const u32 cam = empty(0x400); set(cam + 0x1C4, 0.5f + 0.01f * random(200)); set(cam + 0x30, 0u);
    arg(1) = cam;
    const u32 world = empty(0x100); set(world + 0x30, empty(0x40)); set(world + 0x24, mesh()); set(world + 0x28, object(0x1000)); set(0xF8C274, world);
    set(self + 0x1B4, mesh()); set(self + 0x1C8, mesh());
    set(self + 0x1F0, random(3) ? 0u : 1u + random(300)); set(self + 0x1F4, random(3) ? 0u : 1u + random(300)); set(self + 0x1F8, random(3) ? 0u : 1u + random(300));
    set(self + 0x194, 0u); set(self + 0x198, 0u); set(self + 0x19C, 0u);
}
