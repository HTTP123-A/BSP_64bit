// short_path_ops.h (short_path_build_1312, DX11 13/12) - CHUA THU in game.
// The interface between the short draw path core (modules/render_core/short_path.cpp, no windows.h, no d3d9.h) and the
// r4 recorder (src/ultra/features/r4shadow.cpp). A fast draw is ONE Program: the exact list of device calls the old way
// (B44750 Bind -> renderer setters -> B44AF2 -> B43410 Apply -> renderer draw slot) would have made for this draw, in the
// same order, with the same arguments. r4shadow issues the whole Program under ONE recorder lock through the device's
// vtable, so the SAME hook code writes the SAME raw records (scene=0: VSC/PSC, STREAM, FREQ, INDICES, DECL, TEX/RS/SS/VS/PS,
// EOP_DRAW, DRAW/DRAW_IDX) and the device (r4null or D3D9) keeps its state and references exactly as today.
// The checking mode (short_path=2) captures the device calls the old way really made into a Program of the same shape and
// compares it op by op with the prediction.
#pragma once
#include <cstdint>

namespace sp {
enum OpKind : std::uint8_t {
    OK_NONE = 0,
    OK_STREAM,      // a = slot, p = IDirect3DVertexBuffer9*, b = offset, c = stride       -> SetStreamSource
    OK_FREQ,        // a = slot, b = value                                                 -> SetStreamSourceFreq
    OK_DECL,        // p = IDirect3DVertexDeclaration9*                                    -> SetVertexDeclaration
    OK_INDICES,     // p = IDirect3DIndexBuffer9*                                          -> SetIndices
    OK_RS,          // a = D3DRENDERSTATETYPE, b = value                                   -> SetRenderState
    OK_SS,          // a = sampler, b = D3DSAMPLERSTATETYPE, c = value                     -> SetSamplerState
    OK_TEX,         // a = stage, p = IDirect3DBaseTexture9*                               -> SetTexture
    OK_VS,          // p = IDirect3DVertexShader9*                                         -> SetVertexShader
    OK_PS,          // p = IDirect3DPixelShader9*                                          -> SetPixelShader
    OK_VSC,         // a = start register, b = count, p = const float[count*4]             -> SetVertexShaderConstantF
    OK_PSC,         // a = start register, b = count, p = const float[count*4]             -> SetPixelShaderConstantF
    OK_CLIP,        // a = index, p = const float[4]                                       -> SetClipPlane
    OK_ENGINE_DRAW, // r7rec EOP_DRAW (only when [r7] shadow=1 hooked the renderer draw slots): a = indexed,
                    //   b = prim, c = minVertex (indexed) / startVertex, d = numVertices, e = startIndex, g = primCount
    OK_DRAW_IDX,    // a = prim, b = (INT) baseVertex, c = minIndex, d = numVertices, e = startIndex, g = primCount -> DrawIndexedPrimitive
    OK_DRAW,        // a = prim, c = startVertex, g = primCount                            -> DrawPrimitive
    OK_KINDS
};
struct Op {
    std::uint8_t kind, pad0, pad1, pad2;
    std::uint32_t a, b, c, d, e, g;
    const void* p;
};
constexpr int kMaxOps = 160;                 // fixed: a longer old-way sequence = old way, counted (R_BIG)
constexpr int kMaxConstFloats = 2 * 256 * 4; // constant data owned by the program (VS + PS)
struct Program {
    int n;                                   // ops used
    void* device;                            // IDirect3DDevice9* the renderer calls (renderer field), checked by the recorder
    std::uint32_t pass, entry;               // B44750 ecx / [esp+4]: for the EOP_DRAW record (r7rec)
    Op op[kMaxOps];
    alignas(16) float consts[kMaxConstFloats];
    int nConsts;                             // floats used in consts
};

// Recorder side (r4shadow.cpp). Set by r4shadow at install; null = no recorder = every draw goes the old way.
struct Recorder {
    // Issue the program under one recorder lock (device vtable -> the usual hooks -> raw records). false = nothing was
    // done (recorder off, device not the hooked one, loading worker on): the caller runs the old way.
    bool (*submit)(const Program& prog);
    // native pointer -> recorder id (r4shadow g_obj / g_sh / g_decl), 0 = unknown. Packet build only.
    std::uint32_t (*resourceId)(const void* native);
    // checking mode: start / stop capturing this thread's device calls into 'out' (the old way runs in between)
    void (*captureBegin)(Program* out);
    void (*captureEnd)();
    // 1 when an r7groups group op is waiting for / emitting on the next draw (state_op): that draw goes the old way
    bool (*groupBusy)();
    // monotonic: bumped on native destroy, device Reset, mission change (packets built under an older value are rebuilt)
    volatile std::uint32_t* generation;
};
extern Recorder g_recorder;                  // defined in short_path.cpp, filled by r4shadow
}  // namespace sp
