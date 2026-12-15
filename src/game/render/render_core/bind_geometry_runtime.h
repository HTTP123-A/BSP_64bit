#pragma once
#include "apply_state.h"
namespace render_core {
// scratchPlane is a caller-owned, guest-addressable 16-byte buffer per invocation.
extern "C" void BindGeometryAndDraw(Runtime* runtime, Word pass, Word packet, Word argument, Word scratchPlane);
// o_port_entry_cost G2 (12/12): same logic, guest memory = base + address (rc_mem.h ViaLinear).
extern "C" void BindGeometryAndDrawLinear(const LinearRuntime* runtime, Word pass, Word packet, Word argument, Word scratchPlane);
// render64_scne_1412 (CHUA THU in game), for the frame packet: everything of one old-way draw that is STATE, without its geometry, shaders,
// constants, textures 0..7 and the draw: clip plane (B44750), render / sampler state blocks, stencil reference, textures of the
// stages in `stages` (bit per sampler slot 0..19). Same calls, same caches, same order as the old way.
extern "C" Word BindMeshLinear(const LinearRuntime* runtime,Word packet,Word scratchPlane);   // streams, frequencies, layout, index buffer of one entry, for real; 1 = B24010 would not draw it
extern "C" void ApplyPassStateLinear(const LinearRuntime* runtime, Word pass, Word packet, Word stages, Word scratchPlane);
}
