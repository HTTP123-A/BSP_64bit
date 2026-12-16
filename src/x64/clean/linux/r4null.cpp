// r4null.cpp - the null renderer of the Linux test host: reads the game's Direct3D 9 records (r4, src/shared/r4_ipc.h, the format of the ring
// and of .bsptrace files) and keeps what a card would keep - textures, surfaces, buffers with their bytes, shaders, declarations, the bound
// state - without drawing. Every draw becomes one entry of a draw list and is checked as a card would need it:
//   render states and sampler states known and with values Direct3D 9 accepts; shader constants inside the register files, numbers;
//   shaders bound, live and of the right stage; declaration bound; every stream the declaration reads bound, live, its stride wide enough;
//   the vertices and indices inside their buffers; every index inside [minIndex, minIndex + numVertices); textures and targets live.
// Engine records (r7 EOP_DRAW, written by the game just before its D3D9 draw) are paired with the next draw and compared field by field.
// Output: one line per frame (draws, primitives, problems, draw-list hash) and a summary; the hash of the whole draw list is the number
// to compare between two runs or two producers. Portable C++17, no GPU, no Windows.
//   r4null FILE.rec [frames] [-v] [-drop OP:N]   FILE.rec = records one after another (linux/trace_unpack.py makes one from a .bsptrace)
//   -drop OP:N leaves out the N-th record of op OP (hex): a fault put in on purpose, to see that the checks catch it
#include "r4_ipc.h"                                                   // src/shared (-I)
#include "r7_ipc.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <vector>

using namespace r4;
namespace {
struct Texture { TexRec rec; };
struct Surface { uint32_t res, face, level; bool standalone; };
struct Buffer { BufRec rec; std::vector<uint8_t> bytes; std::vector<uint8_t> written; };   // written: one flag per 256 bytes
struct Shader { uint32_t stage; };
struct Element { uint16_t stream, offset; uint8_t type, method, usage, usageIndex; };
struct Declaration { std::vector<Element> elements; uint32_t width[16] = {}; uint32_t streams = 0; };   // width: bytes a vertex needs per stream
struct Stream { uint32_t id = 0, offset = 0, stride = 0, frequency = 1; };

std::unordered_map<uint32_t, Texture> textures;
std::unordered_map<uint32_t, Surface> surfaces;
std::unordered_map<uint32_t, Buffer> buffers;
std::unordered_map<uint32_t, Shader> shaders;
std::unordered_map<uint32_t, Declaration> declarations;

struct State {
    uint32_t vs = 0, ps = 0, decl = 0, fvf = 0, indices = 0, depth = kIdAutoDepth;
    uint32_t targets[4] = {kIdBackBuffer, 0, 0, 0};
    std::map<uint32_t, uint32_t> textureAt;                                   // sampler -> texture id
    Stream streams[16];
} state;

// problems, by kind
enum Problem { kNoVs, kNoPs, kWrongStage, kNoDecl, kStreamMissing, kStrideShort, kVerticesOut, kIndicesOut, kIndexValueOut, kIndicesUnwritten,
               kDeadTexture, kDeadTarget, kNoIndices, kBadRecord, kEngineMismatch, kEngineAlone, kDrawAlone,
               kUnknownState, kBadStateValue, kBadSampler, kBadSamplerValue, kConstantsOut, kProblems };
const char* kProblemNames[kProblems] = {"no vertex shader", "no pixel shader", "shader of the wrong stage", "no declaration", "stream not bound",
    "stride shorter than the declaration", "vertices outside the buffer", "indices outside the buffer", "index outside [min, min+count)",
    "indices never uploaded", "texture not alive", "target not alive", "no index buffer", "malformed record", "engine draw differs", "engine draw without a draw", "draw without an engine draw",
    "unknown render state", "render state value out of its range", "unknown sampler or sampler state", "sampler state value out of its range",
    "shader constants outside the registers"};
uint64_t problems[kProblems], frameProblems;
bool verbose;
uint32_t frameNumber;

void problem(Problem p, const char* fmt = nullptr, uint64_t a = 0, uint64_t b = 0, uint64_t c = 0) {
    ++problems[p]; ++frameProblems;
    if (verbose && problems[p] <= 5) { std::printf("  frame %u: %s", frameNumber, kProblemNames[p]); if (fmt) { std::printf(" - "); std::printf(fmt, a, b, c); } std::printf("\n"); }
}

uint32_t typeBytes(uint8_t t) {                                             // D3DDECLTYPE
    static const uint8_t k[] = {4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8};
    return t < sizeof k ? k[t] : 0;
}
uint32_t indexCount(uint32_t type, uint32_t prims) {                        // D3DPRIMITIVETYPE
    switch (type) { case 1: return prims; case 2: return 2 * prims; case 3: return prims + 1; case 4: return 3 * prims; case 5: case 6: return prims + 2; }
    return 0;
}

uint64_t frameDraws, framePrims, draws, prims, frames, engineDraws, enginePaired, engineEmpty;
// ---- render states, sampler states, constants: what is set now. Each kind keeps a hash of its whole current content (xor of one hash per slot),
// so that a draw entry names the state it was drawn with, whatever order it was set in.
uint64_t slotHash(uint32_t kind, uint32_t slot, const void* value, size_t n) {
    uint64_t h = 1469598103934665603ull ^ (static_cast<uint64_t>(kind) << 32 | slot);
    for (size_t i = 0; i < n; ++i) h = (h ^ static_cast<const uint8_t*>(value)[i]) * 1099511628211ull;
    return h * 0x9E3779B97F4A7C15ull;
}
struct Slots {                                                              // values by slot number, and the hash of all of them
    uint32_t kind; std::unordered_map<uint32_t, std::vector<uint8_t>> values; uint64_t hash = 0;
    void set(uint32_t slot, const void* value, size_t n) {
        auto& v = values[slot];
        if (!v.empty()) hash ^= slotHash(kind, slot, v.data(), v.size());
        v.assign(static_cast<const uint8_t*>(value), static_cast<const uint8_t*>(value) + n);
        hash ^= slotHash(kind, slot, value, n);
    }
};
Slots renderStates{1}, samplerStates{2}, vsConstants{3}, psConstants{4};
// notes, not problems: Direct3D takes them; a NaN only matters where a shader reads that register
uint64_t snapshotWide, nanUploads; std::set<uint32_t> nanRegisters;          // 0x1000 | register = pixel shader

// D3DRENDERSTATETYPE values that exist, and the ranges of the ones that are enumerations
bool knownRenderState(uint32_t s) {
    static const uint16_t known[] = {7, 8, 9, 14, 15, 16, 19, 20, 22, 23, 24, 25, 26, 27, 28, 29, 34, 35, 36, 37, 38, 48, 52, 53, 54, 55, 56, 57, 58, 59, 60,
        128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 139, 140, 141, 142, 143, 145, 146, 147, 148, 151, 152, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163,
        165, 166, 167, 168, 170, 171, 172, 173, 174, 175, 176, 178, 179, 180, 181, 182, 183, 184, 185, 186, 187, 188, 189, 190, 191, 192, 193, 194, 195,
        198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209};
    for (uint16_t k : known) if (k == s) return true;
    return false;
}
bool renderStateValueOk(uint32_t s, uint32_t v) {
    switch (s) {
    case 19: case 20: case 207: case 208: return v >= 1 && v <= 17;          // D3DBLEND
    case 23: case 25: case 56: case 189: return v >= 1 && v <= 8;            // D3DCMPFUNC
    case 53: case 54: case 55: case 186: case 187: case 188: return v >= 1 && v <= 8;   // D3DSTENCILOP
    case 22: case 8: return v >= 1 && v <= 3;                                 // cull, fill
    case 171: case 209: return v >= 1 && v <= 5;                              // D3DBLENDOP
    case 7: return v <= 2;                                                    // z: off, z, w
    case 35: case 140: return v <= 3;                                         // fog modes
    }
    return true;
}
bool samplerOk(uint32_t sampler) { return sampler < 16 || (sampler >= 256 && sampler <= 260); }
bool samplerValueOk(uint32_t type, uint32_t v) {
    switch (type) {
    case 1: case 2: case 3: return v >= 1 && v <= 5;                          // D3DTEXTUREADDRESS
    case 5: case 6: return v <= 7 && v != 4 && v != 5;                       // D3DTEXTUREFILTERTYPE
    case 7: return v <= 2;                                                    // mip: none, point, linear
    case 10: return v >= 1 && v <= 16;                                        // anisotropy
    }
    return type >= 1 && type <= 13;
}
void setConstants(const Rec* r, Slots& file, uint32_t registers) {
    const uint32_t* w = reinterpret_cast<const uint32_t*>(r + 1);
    if (r->size < sizeof(Rec) + 8 || r->size < sizeof(Rec) + 8 + 16ull * w[1]) { problem(kBadRecord, "constants"); return; }
    if (static_cast<uint64_t>(w[0]) + w[1] > registers) {
        if (draws + frameDraws == 0) ++snapshotWide;                          // the state a trace starts with: its writer copies the whole file of 256
        else problem(kConstantsOut, "c%llu + %llu of %llu", w[0], w[1], registers);
    }
    const float* f = reinterpret_cast<const float*>(w + 2);
    for (uint32_t i = 0; i < w[1]; ++i) {
        for (int k = 0; k < 4; ++k) if (std::isnan(f[4 * i + k])) { nanRegisters.insert((&file == &vsConstants ? 0u : 0x1000u) | (w[0] + i)); ++nanUploads; break; }
        file.set(w[0] + i, f + 4 * i, 16);
    }
}

// the draw list: one entry per draw, hashed (FNV-1a 64) per frame and for the whole run
struct Hash { uint64_t h = 1469598103934665603ull; void add(const void* p, size_t n) { auto* b = static_cast<const uint8_t*>(p); for (size_t i = 0; i < n; ++i) h = (h ^ b[i]) * 1099511628211ull; } template <class T> void put(const T& v) { add(&v, sizeof v); } };
Hash frameHash, runHash;
bool pendingEngine; r7::E_Draw engine;
uint64_t droppedFrames;

void checkTargets() {
    for (uint32_t t : state.targets) if (t && t != kIdBackBuffer && !surfaces.count(t)) problem(kDeadTarget, "surface %llu", t);
    if (state.depth && state.depth != kIdAutoDepth && !surfaces.count(state.depth)) problem(kDeadTarget, "depth surface %llu", state.depth);
    for (auto& [sampler, id] : state.textureAt) if (id && !textures.count(id)) problem(kDeadTexture, "sampler %llu texture %llu", sampler, id);
}

// vertices first..first+count of every stream the declaration reads
void checkVertices(int64_t first, uint64_t count) {
    if (!state.decl) { if (!state.fvf) problem(kNoDecl); return; }            // FVF draws: no declaration to measure against
    auto d = declarations.find(state.decl);
    if (d == declarations.end()) { problem(kNoDecl, "declaration %llu not alive", state.decl); return; }
    for (uint32_t s = 0; s < 16; ++s) {
        if (!(d->second.streams >> s & 1)) continue;
        const Stream& st = state.streams[s];
        auto b = buffers.find(st.id);
        if (!st.id || b == buffers.end()) { problem(kStreamMissing, "stream %llu (buffer %llu)", s, st.id); continue; }
        if (st.stride < d->second.width[s]) problem(kStrideShort, "stream %llu stride %llu < %llu", s, st.stride, d->second.width[s]);
        if (st.frequency & 0x80000000u) continue;                             // instance data: indexed by instance, not by vertex
        const uint64_t end = st.offset + static_cast<uint64_t>(first + count) * st.stride;
        if (first < 0 || (count && end > b->second.rec.bytes)) problem(kVerticesOut, "stream %llu needs %llu bytes of %llu", s, end, b->second.rec.bytes);
    }
}

void listEntry(uint32_t kind, uint32_t type, uint32_t primCount, uint32_t a, uint32_t b) {
    Hash& h = frameHash;
    h.put(kind); h.put(type); h.put(primCount); h.put(a); h.put(b);
    h.put(state.vs); h.put(state.ps); h.put(state.decl); h.put(state.fvf); h.put(state.indices); h.put(state.targets[0]); h.put(state.depth);
    for (const Stream& s : state.streams) if (s.id) { h.put(s.id); h.put(s.offset); h.put(s.stride); }
    for (auto& [sampler, id] : state.textureAt) if (id) { h.put(sampler); h.put(id); }
    h.put(renderStates.hash); h.put(samplerStates.hash); h.put(vsConstants.hash); h.put(psConstants.hash);
    ++frameDraws; framePrims += primCount;
}

void draw(uint32_t type, uint32_t primCount, bool indexed, int32_t baseVertex, uint32_t minIndex, uint32_t numVertices, uint32_t start) {
    if (!state.vs) problem(kNoVs); else if (!shaders.count(state.vs) || shaders[state.vs].stage != 0) problem(kWrongStage, "vs %llu", state.vs);
    if (!state.ps) problem(kNoPs); else if (!shaders.count(state.ps) || shaders[state.ps].stage != 1) problem(kWrongStage, "ps %llu", state.ps);
    checkTargets();
    const uint32_t n = indexCount(type, primCount);
    if (!indexed) checkVertices(start, n);
    else {
        auto ib = buffers.find(state.indices);
        if (!state.indices || ib == buffers.end()) problem(kNoIndices, "index buffer %llu", state.indices);
        else {
            const uint32_t size = ib->second.rec.format == 102 ? 4 : 2;
            const uint64_t end = (static_cast<uint64_t>(start) + n) * size;
            if (end > ib->second.rec.bytes) problem(kIndicesOut, "needs %llu bytes of %llu", end, ib->second.rec.bytes);
            else {
                const Buffer& b = ib->second;
                bool unwritten = false; uint32_t worst = 0; bool out = false;
                for (uint64_t at = static_cast<uint64_t>(start) * size; at < end; at += size) {
                    if (!b.written[at >> 8]) unwritten = true;
                    const uint32_t v = size == 4 ? *reinterpret_cast<const uint32_t*>(&b.bytes[at]) : *reinterpret_cast<const uint16_t*>(&b.bytes[at]);
                    if (v < minIndex || v >= minIndex + numVertices) { out = true; worst = v; }
                }
                if (unwritten) problem(kIndicesUnwritten, "index buffer %llu", state.indices);
                else if (out) problem(kIndexValueOut, "index %llu outside [%llu, +%llu)", worst, minIndex, numVertices);
            }
        }
        checkVertices(static_cast<int64_t>(baseVertex) + minIndex, numVertices);
    }
    if (!pendingEngine && engineDraws) problem(kDrawAlone, "draw of %llu primitives", primCount);   // a stream with engine records has one before every draw
    if (pendingEngine) {                                                     // the engine's own account of this draw
        pendingEngine = false; ++enginePaired;
        const bool same = engine.indexed == (indexed ? 1 : 0) && engine.prim == type && engine.primCount == primCount && engine.startIndex == start &&
                          (!indexed || (engine.minVertex == minIndex && engine.numVertices == numVertices));
        if (!same) problem(kEngineMismatch, "engine prim %llu count %llu, draw count %llu", engine.prim, engine.primCount, primCount);
    }
    listEntry(indexed ? 2 : 1, type, primCount, indexed ? minIndex : start, indexed ? numVertices : 0);
}

template <class T> const T* as(const Rec* r, size_t extra = 0) { if (r->size < sizeof(Rec) + sizeof(T) + extra) { problem(kBadRecord, "op %llu size %llu", r->op, r->size); return nullptr; } return reinterpret_cast<const T*>(r + 1); }
const uint32_t* words(const Rec* r, size_t n) { return as<uint32_t>(r, 4 * (n - 1)); }

void endFrame() {
    ++frames;
    std::printf("frame %6u: %6llu draws %9llu primitives %5llu problems, draw list %016llx\n", frameNumber, static_cast<unsigned long long>(frameDraws),
                static_cast<unsigned long long>(framePrims), static_cast<unsigned long long>(frameProblems), static_cast<unsigned long long>(frameHash.h));
    runHash.put(frameHash.h);
    draws += frameDraws; prims += framePrims;
    frameDraws = framePrims = frameProblems = 0; frameHash = {};
    ++frameNumber;
}

void record(const Rec* r) {
    const uint32_t* w = reinterpret_cast<const uint32_t*>(r + 1);
    switch (r->op) {
    case OP_FRAME_END:
        if (pendingEngine && engine.primCount == 0) { pendingEngine = false; ++engineEmpty; }
        if (words(r, 2) && w[1]) ++droppedFrames;                            // the game did not record this frame's draws
        endFrame(); break;
    case OP_RESET: if (auto* x = as<ResetRec>(r)) { (void)x; state = {}; renderStates = {1}; samplerStates = {2}; } break;   // a new device: its defaults
    case OP_CREATE_TEX: if (auto* x = as<TexRec>(r)) {
        if (x->type >= RT_SURF_RT) surfaces[x->id] = {x->id, 0, 0, true};
        else textures[x->id] = {*x};
    } break;
    case OP_DESTROY: if (words(r, 1)) { textures.erase(w[0]); surfaces.erase(w[0]); buffers.erase(w[0]); shaders.erase(w[0]); declarations.erase(w[0]); } break;
    case OP_SURFACE: if (auto* x = as<SurfRec>(r)) surfaces[x->surf] = {x->res, x->face, x->level, false}; break;
    case OP_UPLOAD_TEX: if (auto* x = as<UploadTexRec>(r)) if (!textures.count(x->res) && !surfaces.count(x->res)) problem(kDeadTexture, "upload into %llu", x->res); break;
    case OP_CREATE_BUF: if (auto* x = as<BufRec>(r)) { Buffer& b = buffers[x->id]; b.rec = *x; b.bytes.assign(x->bytes, 0); b.written.assign((x->bytes >> 8) + 1, 0); } break;
    case OP_UPLOAD_BUF: if (auto* x = as<UploadBufRec>(r)) {
        auto b = buffers.find(x->id);
        if (b == buffers.end() || static_cast<uint64_t>(x->offset) + x->bytes > b->second.bytes.size() || r->size < sizeof(Rec) + sizeof(UploadBufRec) + x->bytes) { problem(kBadRecord, "upload into buffer %llu", x->id); break; }
        std::memcpy(&b->second.bytes[x->offset], x + 1, x->bytes);
        for (uint32_t at = x->offset; at < x->offset + x->bytes; at += 256) b->second.written[at >> 8] = 1;
        if (x->bytes) b->second.written[(x->offset + x->bytes - 1) >> 8] = 1;
    } break;
    case OP_CREATE_SHADER: if (auto* x = as<ShaderRec>(r)) shaders[x->id] = {x->stage}; break;
    case OP_CREATE_DECL: if (auto* x = as<DeclRec>(r)) {
        if (r->size < sizeof(Rec) + sizeof(DeclRec) + 8ull * x->count) { problem(kBadRecord, "declaration %llu", x->id); break; }
        Declaration d;
        const auto* e = reinterpret_cast<const Element*>(x + 1);
        for (uint32_t i = 0; i < x->count; ++i) {
            d.elements.push_back(e[i]);
            if (e[i].stream < 16) { d.streams |= 1u << e[i].stream; d.width[e[i].stream] = std::max<uint32_t>(d.width[e[i].stream], e[i].offset + typeBytes(e[i].type)); }
        }
        declarations[x->id] = d;
    } break;
    case OP_SET_RS: if (words(r, 2)) {
        if (!knownRenderState(w[0])) problem(kUnknownState, "state %llu", w[0]);
        else if (!renderStateValueOk(w[0], w[1])) problem(kBadStateValue, "state %llu = %llu", w[0], w[1]);
        renderStates.set(w[0], &w[1], 4);
    } break;
    case OP_SET_SS: if (words(r, 3)) {
        if (!samplerOk(w[0]) || w[1] < 1 || w[1] > 13) problem(kBadSampler, "sampler %llu state %llu", w[0], w[1]);
        else if (!samplerValueOk(w[1], w[2])) problem(kBadSamplerValue, "sampler %llu state %llu = %llu", w[0], w[1], w[2]);
        samplerStates.set(w[0] << 8 | (w[1] & 0xFF), &w[2], 4);
    } break;
    case OP_SET_VSC: setConstants(r, vsConstants, 256); break;               // shader model 3: 256 float registers in a vertex shader,
    case OP_SET_PSC: setConstants(r, psConstants, 224); break;               // 224 in a pixel shader
    case OP_SET_TEX: if (words(r, 2)) state.textureAt[w[0]] = w[1]; break;
    case OP_SET_RT: if (words(r, 2) && w[0] < 4) state.targets[w[0]] = w[1]; break;
    case OP_SET_DS: if (words(r, 1)) state.depth = w[0]; break;
    case OP_SET_VS: if (words(r, 1)) state.vs = w[0]; break;
    case OP_SET_PS: if (words(r, 1)) state.ps = w[0]; break;
    case OP_SET_DECL: if (words(r, 1)) { state.decl = w[0]; if (w[0]) state.fvf = 0; } break;
    case OP_SET_FVF: if (words(r, 1)) { state.fvf = w[0]; if (w[0]) state.decl = 0; } break;
    case OP_SET_STREAM: if (words(r, 4) && w[0] < 16) { Stream& s = state.streams[w[0]]; s.id = w[1]; s.offset = w[2]; s.stride = w[3]; } break;
    case OP_SET_FREQ: if (words(r, 2) && w[0] < 16) state.streams[w[0]].frequency = w[1]; break;
    case OP_SET_INDICES: if (words(r, 1)) state.indices = w[0]; break;
    case OP_DRAW: if (words(r, 3)) draw(w[0], w[2], false, 0, 0, 0, w[1]); break;
    case OP_DRAW_IDX: if (auto* x = as<DrawIdxRec>(r)) draw(x->type, x->primCount, true, x->baseVertex, x->minIndex, x->numVertices, x->startIndex); break;
    case OP_DRAW_UP: if (words(r, 4)) {                                         // vertices inline
        if (static_cast<uint64_t>(w[2]) * indexCount(w[0], w[1]) > w[3]) problem(kVerticesOut, "inline draw %llu bytes for %llu vertices", w[3], indexCount(w[0], w[1]));
        if (pendingEngine) { pendingEngine = false; ++enginePaired; }
        listEntry(3, w[0], w[1], w[2], w[3]);
    } break;
    case OP_DRAW_IDX_UP: if (auto* x = as<DrawIdxUpRec>(r)) {
        const uint32_t size = x->indexFormat == 102 ? 4 : 2;
        if (static_cast<uint64_t>(indexCount(x->type, x->primCount)) * size > x->ibytes) problem(kIndicesOut, "inline indices %llu bytes", x->ibytes);
        if (static_cast<uint64_t>(x->minIndex + x->numVertices) * x->stride > x->vbytes) problem(kVerticesOut, "inline vertices %llu bytes", x->vbytes);
        if (pendingEngine) { pendingEngine = false; ++enginePaired; }
        listEntry(4, x->type, x->primCount, x->numVertices, x->stride);
    } break;
    case r7::EOP_DRAW: if (auto* x = as<r7::E_Draw>(r)) {
        if (pendingEngine && engine.primCount == 0) ++engineEmpty;              // 0 primitives: nothing reaches Direct3D, as with the game's own device
        else if (pendingEngine) problem(kEngineAlone, "engine draw %llu", engine.seq);
        engine = *x; pendingEngine = true; ++engineDraws;
    } break;
    default: break;                                                          // clears, viewports, engine groups, ocean: no check here
    }
}
}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) { std::fprintf(stderr, "r4null FILE.rec [frames] [-v]\n"); return 2; }
    uint64_t most = ~0ull;
    uint32_t dropOp = 0, dropNth = 0, seenOfOp = 0;
    for (int i = 2; i < argc; ++i) {
        if (!std::strcmp(argv[i], "-v")) verbose = true;
        else if (!std::strcmp(argv[i], "-drop") && i + 1 < argc) { char* end; dropOp = std::strtoul(argv[++i], &end, 16); dropNth = *end == ':' ? std::strtoul(end + 1, nullptr, 10) : 1; }
        else most = std::strtoull(argv[i], nullptr, 10);
    }
    FILE* f = std::fopen(argv[1], "rb");
    if (!f) { std::fprintf(stderr, "cannot open %s\n", argv[1]); return 2; }
    std::vector<uint8_t> rec(1 << 20);
    uint64_t records = 0;
    for (;;) {
        Rec head;
        if (std::fread(&head, sizeof head, 1, f) != 1) break;
        if (head.size < sizeof head || head.size % kAlign) { problem(kBadRecord, "record size %llu", head.size); break; }
        if (rec.size() < head.size) rec.resize(head.size);
        std::memcpy(rec.data(), &head, sizeof head);
        if (std::fread(rec.data() + sizeof head, 1, head.size - sizeof head, f) != head.size - sizeof head) { problem(kBadRecord, "cut short"); break; }
        ++records;
        if (dropOp && head.op == dropOp && ++seenOfOp == dropNth) continue;
        record(reinterpret_cast<const Rec*>(rec.data()));
        if (frames >= most) break;
    }
    std::fclose(f);
    uint64_t total = 0;
    for (uint64_t p : problems) total += p;
    std::printf("%llu records, %llu frames (%llu dropped by the game), %llu draws, %llu primitives; engine draws %llu: paired %llu, empty %llu; alive: %zu textures %zu surfaces %zu buffers %zu shaders %zu declarations\n",
                static_cast<unsigned long long>(records), static_cast<unsigned long long>(frames), static_cast<unsigned long long>(droppedFrames), static_cast<unsigned long long>(draws), static_cast<unsigned long long>(prims),
                static_cast<unsigned long long>(engineDraws), static_cast<unsigned long long>(enginePaired), static_cast<unsigned long long>(engineEmpty), textures.size(), surfaces.size(), buffers.size(), shaders.size(), declarations.size());
    for (int p = 0; p < kProblems; ++p) if (problems[p]) std::printf("  %-40s %llu\n", kProblemNames[p], static_cast<unsigned long long>(problems[p]));
    if (snapshotWide) std::printf("  note: %llu constant uploads of the starting state wider than the register file (trace writer)\n", static_cast<unsigned long long>(snapshotWide));
    if (nanUploads) {
        std::printf("  note: %llu constant uploads hold NaN, registers", static_cast<unsigned long long>(nanUploads));
        for (uint32_t r : nanRegisters) std::printf(" %s c%u", r & 0x1000 ? "ps" : "vs", r & 0xFFF);
        std::printf("\n");
    }
    std::printf("draw list %016llx, %s\n", static_cast<unsigned long long>(runHash.h), total ? "PROBLEMS" : "CLEAN");
    return total ? 1 : 0;
}
