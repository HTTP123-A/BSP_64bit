// r7groups.cpp (B2 render passes, 09/12, CHUA THU in game) - see r7groups.h and r7g_ipc.h.
//
// Where the four groups are drawn in the engine (MOD\analysis\r7\r7_frame_flow.md, repo docs CC13_*):
//   terrain  Terrain Visibility Group patches 33x33 (0xADD3F0 / 0xADE0E0 / 0xADC930), foliage cells 0xAE4CF0 -> 0xAE47E0,
//            bush LOD walk 0xAE1A10; their draw sections become render entries of the main scene command
//   weather  cloud manager [game+19E8h]+3Ch (0xBBD310, instances 0xBBE8B0: cCloud* constants), sky box 0xBBF8A0 (3 layers,
//            cLuminance), lightning 0xBC0510 / 0xBC0D40, camera water drops 0xBC12F0, rain particles
//   GUI      GuiManager_DrawLayers 0xAA45A0 -> SubmitLayerPass 0xAA3E00 -> RenderCommandQueue_SubmitScene 0xB1F4D0
//   post     SceneRenderer_RenderScene 0xB156C0 phase POST (luminance, tone map, bloom, composite), PostEffect
//            fullscreen primitive 0xB4DCC0 / 0xB4DEF0, old film 0xB529A0 (range 0xB4B490..0xB65AC0)
// All four end in the same place: RenderBatch_ExecuteEntries 0xB55550 / pass vt+8 -> MaterialPass_BindGeometryAndDraw
// 0xB44750 -> MaterialPass_ApplyStateAndDraw 0xB43410 -> renderer vt+13Ch / +140h. So the ops are recorded at that seam
// (the same as R7.2) and the group is decided by the pass' effect (.shfx name, learned when the effect is loaded).
// Per-frame data each group needs (and that the op carries): system constants c0..c76 per render command (view/projection,
// camera, sun, fog, shadow matrices: GOP_SYS), material constants c77.. (world matrix / instancing rows, cloud colours,
// GUI colour/transform, post-effect parameters: GOP_DRAW tail), textures per sampler slot (terrain atlas / normal /
// shadow map, cloud / sky layers, font / icon atlases, scene / luminance / bloom render targets), vertex / index streams
// (static terrain patches; dynamic 16 MiB VB for GUI quads, rain, post quads: byte offset per draw).
#include "r7groups.h"
#include "ultra.h"      // CompRegister (MOD/native/COMP_LINE.md)
#include "r7g_ipc.h"
#include "r7g_encode.h"   // L 10/12: grouping rule + op encoder shared with bsp_native64 (approach B)
#include "safe_probe.h"   // ultra::t_safeProbe (L 09/12)
#include <windows.h>
#include <d3d9.h>
#include <cstring>
#include <atomic>
#include <cstdio>

namespace ultra::r7groups {
namespace {

Sink g_sink; Config g_cfg; Sites g_s; bool g_any, g_installed;
uintptr_t g_prevApply, g_prevTex, g_prevStream, g_prevIndex, g_prevDrawIdx, g_prevDraw, g_prevSysVs, g_prevSysPs, g_prevEff;
struct Saved { uintptr_t at; uint8_t bytes[5]; uint32_t n; };
Saved g_saved[9]; uint32_t g_nSaved;
std::atomic<uint32_t> g_st[16];   // Stats, see GetStats
enum { S_SYS = 5, S_EFF, S_EFFNAMED, S_SKIPW, S_UNREAD, S_NOTEMIT, S_STATE, S_STLOST };
// COMP r7.groups (DX11 09/12, MOD/native/COMP_LINE.md): calls = engine group ops sent, fallback = draws left as plain D3D9
// because they ran on the logic worker thread, bad = engine data that could not be read. Counters only (reporter thread).
// What the host did with the ops (replaced / fell back / differed) is the host's COMP r7.groups.host line in bsp_r4host.log.
void Comp(ultra::CompStats& s) {
    s.calls = (long long)g_st[1] + g_st[2] + g_st[3] + g_st[4]; s.fallback = g_st[S_SKIPW]; s.bad = g_st[S_UNREAD];
    if (g_cfg.stateOp && g_sink.log) g_sink.log("r7g state: ops with the pass-state tail %u, sent without (no D3D9 draw) %u", g_st[S_STATE].load(), g_st[S_STLOST].load());
}

// ---- phase profile (Config::phaseProf): label -> (ticks, draws); "gap" = time from the last draw of a frame to the first of
// the next one (simulation, present, everything outside the draw submission), kept apart so it is not charged to a phase
constexpr uint32_t kPhases = 16, kGap = 0x20474150u;   // ' GAP' (printed high byte first, like 'DRSH' = 0x44525348)
struct PhaseSlot { std::atomic<uint32_t> label; std::atomic<uint64_t> ticks; std::atomic<uint32_t> draws; };
PhaseSlot g_ph[kPhases];
std::atomic<uint64_t> g_phLastLog; std::atomic<uint32_t> g_phLastFrame; uint64_t g_qpf;
struct PhTls { uint32_t phase = 0, frame = ~0u; uint64_t start = 0; };
thread_local PhTls t_ph;
PhaseSlot* PhSlot(uint32_t label) {
    for (uint32_t i = 0; i < kPhases; i++) {
        uint32_t k = g_ph[i].label.load(std::memory_order_acquire);
        if (k == label) return &g_ph[i];
        if (k == 0 && g_ph[i].label.compare_exchange_strong(k, label)) return &g_ph[i];
        if (k == label) return &g_ph[i];
    }
    return nullptr;
}
void PhLog(uint64_t now, uint32_t frame);

// registers as the thunk saved them: pushad block (lowest address first), then EFLAGS, return address, stack arguments
struct Regs { uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax, eflags, ret, arg[6]; };

struct Tls {
    uint32_t pass, entry;
    uint32_t tex[20];
    uint32_t stream[4], streamMask;
    uint32_t ib; int32_t baseVertex;
    uint32_t drawFrame, drawSeq, sysFrame, sysSeq;
    float sysVs[r7g::kSysRegs][4];
    uint8_t rec[sizeof(r7g::G_Draw) + 20 * sizeof(r7g::G_Tex) + 4 * sizeof(r7g::G_Stream) + 2 * 256 * 16];
    // L 09/12: op waiting for its D3D9 draw ([r7] state_op), with room for the GD_STATE tail
    uint8_t pend[sizeof(r7g::G_Draw) + 20 * sizeof(r7g::G_Tex) + 4 * sizeof(r7g::G_Stream) + 2 * 256 * 16 + r7g::kStateMaxBytes];
    uint32_t pendLen; bool pendOn;
};
thread_local Tls t_;

bool Rd(uintptr_t a, void* out, size_t n) {   // guarded read of game memory
    if (a < 0x10000) return false;
    // DX11 09/12: mark the expected fault, else the VEH (r4null CrashLog, status.cpp) logs a first-chance AV in memcpy
    // (bsp_ultra+1B1B4E on main, B2M IJN02) as "CRASH AV" / a fatal exception although the __except below handles it
    bool ok = true;
    ++ultra::t_safeProbe;
    __try { memcpy(out, reinterpret_cast<const void*>(a), n); }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    --ultra::t_safeProbe;
    return ok;
}
uint32_t Rd32(uintptr_t a, bool& ok) { uint32_t v = 0; if (!Rd(a, &v, 4)) ok = false; return v; }

// ---- effect table: GameAddr32 -> group (open addressing, lock-free readers; writers only from the loader hook)
constexpr uint32_t kEffSlots = 8192;
struct EffSlot { std::atomic<uint32_t> key; std::atomic<uint8_t> group; };
EffSlot g_eff[kEffSlots];
uint32_t Hash(uint32_t k) { k ^= k >> 16; k *= 0x7FEB352Du; k ^= k >> 15; return k; }
void EffPut(uint32_t key, uint8_t group) {
    if (!key) return;
    for (uint32_t i = 0, h = Hash(key); i < kEffSlots; i++) {
        EffSlot& s = g_eff[(h + i) & (kEffSlots - 1)];
        uint32_t k = s.key.load(std::memory_order_acquire);
        if (k == key) { s.group.store(group, std::memory_order_release); return; }
        if (k == 0) {
            s.group.store(group, std::memory_order_relaxed);
            if (s.key.compare_exchange_strong(k, key, std::memory_order_acq_rel)) return;
            if (k == key) { s.group.store(group, std::memory_order_release); return; }
        }
    }
}
uint8_t EffGet(uint32_t key) {
    if (!key) return 0;
    for (uint32_t i = 0, h = Hash(key); i < kEffSlots; i++) {
        const EffSlot& s = g_eff[(h + i) & (kEffSlots - 1)];
        const uint32_t k = s.key.load(std::memory_order_acquire);
        if (k == key) return s.group.load(std::memory_order_acquire);
        if (k == 0) return 0;
    }
    return 0;
}

// .shfx path -> material base name (lower case, no directory, no extension)
bool ReadCStr(uintptr_t p, char* out, uint32_t cap) {
    for (uint32_t i = 0; i < cap; i++) {
        char c; if (!Rd(p + i, &c, 1)) return false;
        out[i] = c; if (!c) return i > 0;
        if (c < 32 || c > 126) return false;
    }
    return false;
}
using r7g::HasShfx;
bool EffectName(uintptr_t str, char* base, uint32_t cap) {
    char full[264]; bool got = false;
    uint32_t d[4] = {};
    if (Rd(str, d, sizeof d))   // NativeString: {length, char*} (bspreaders.h); try every dword as the character pointer
        for (int i = 0; i < 4 && !got; i++) if (d[i] >= 0x10000 && ReadCStr(d[i], full, sizeof full) && HasShfx(full)) got = true;
    if (!got && ReadCStr(str, full, sizeof full) && HasShfx(full)) got = true;   // inline characters
    if (!got) return false;
    return r7g::EffectBaseName(full, base, cap);   // shared (r7g_encode.h)
}

void Emit(uint16_t op, const void* p, uint32_t bytes) { if (g_sink.emit) g_sink.emit(op, 0, p, bytes); }
// an op that waited for a D3D9 draw that never came (renderer returned early): send it as before, without the state tail
void FlushPending() {
    if (!t_.pendOn) return;
    t_.pendOn = false;
    reinterpret_cast<r7g::G_Draw*>(t_.pend)->reserved &= ~r7g::GD_STATE;
    g_st[S_STLOST]++;
    Emit(r7g::GOP_DRAW, t_.pend, t_.pendLen);
}

// ---- recorders (called from the thunks with the saved registers; no floating point code here)
void PhaseTick() {
    LARGE_INTEGER q; QueryPerformanceCounter(&q); const uint64_t now = static_cast<uint64_t>(q.QuadPart);
    bool ok = true; const uint32_t rs = Rd32(g_s.renderService, ok); uint32_t ph = ok ? Rd32(rs + 0x684, ok) : 0; if (!ok) ph = 0;
    const uint32_t f = g_sink.frame ? g_sink.frame() : 0;
    if (t_ph.start) {
        PhaseSlot* s = PhSlot(f != t_ph.frame ? kGap : (t_ph.phase ? t_ph.phase : 0x3F3F3F3Fu));   // '????' = no label
        if (s) s->ticks.fetch_add(now - t_ph.start, std::memory_order_relaxed);
    }
    if (PhaseSlot* s = PhSlot(ph ? ph : 0x3F3F3F3Fu)) s->draws.fetch_add(1, std::memory_order_relaxed);
    t_ph.phase = ph; t_ph.frame = f; t_ph.start = now;
    PhLog(now, f);
}
void __stdcall OnApply(const Regs* r) { t_.pass = r->ecx; t_.entry = r->arg[0]; if (g_cfg.phaseProf) PhaseTick(); }
void __stdcall OnTex(const Regs* r) { if (r->arg[0] < 20) t_.tex[r->arg[0]] = r->arg[1]; }
void __stdcall OnStream(const Regs* r) { if (r->arg[0] < 4) { t_.stream[r->arg[0]] = r->arg[1]; t_.streamMask |= 1u << r->arg[0]; } }
void __stdcall OnIndex(const Regs* r) { t_.ib = r->arg[0]; t_.baseVertex = static_cast<int32_t>(r->arg[1]); }
void Draw(uint32_t renderer, uint8_t indexed, uint32_t prim, uint32_t a, uint32_t b, uint32_t c, uint32_t count) {
    const uint32_t streams = t_.streamMask; t_.streamMask = 0;   // vt+134h binds every stream of every draw
    if (!g_any || !count) return;   // primCount 0: the renderer returns without a D3D9 draw (0xB24010 / 0xB21B40), an op would be an orphan
    if (g_cfg.skipWorker) { uint8_t w = 0; if (Rd(g_s.workerFlag, &w, 1) && w) { g_st[S_SKIPW]++; return; } }
    bool ok = true;
    const uint32_t pass = t_.pass, entry = t_.entry;
    const uint32_t effect = Rd32(pass + 0x14, ok);
    const uint32_t section = Rd32(entry + 4, ok);
    const uint32_t material = Rd32(section + 0x20, ok);
    if (!ok) { g_st[S_UNREAD]++; return; }
    // grouping rule shared with native (r7g_encode.h): pass effect, else the material's effect; emitted if its mode is on
    const uint8_t pg = EffGet(effect);   // read once (DX11 10/12: a second lookup could see an effect inserted meanwhile)
    uint8_t mg = 0; if (!pg) { bool ok2 = true; const uint32_t e2 = Rd32(material + 0x7C, ok2); if (ok2) mg = EffGet(e2); }
    const uint8_t group = r7g::DrawGroup(pg, mg);
    if (!r7g::Emits(group, g_cfg.mode)) { g_st[S_NOTEMIT]++; return; }
    uint8_t* p = t_.rec;
    r7g::G_Draw* d = r7g::BeginDraw(p);
    if (g_sink.frame) { const uint32_t f = g_sink.frame(); if (f != t_.drawFrame) { t_.drawFrame = f; t_.drawSeq = 0; } }
    d->seq = t_.drawSeq++; d->group = group; d->prim = static_cast<uint8_t>(prim); d->indexed = indexed;
    d->pass = pass; d->material = material; d->effect = effect; d->entry = entry;
    { bool o = true; const uint32_t cam = Rd32(entry + 0x10, o); const uint32_t m = Rd32(cam + 0x198, o); d->mode = o && m < 255 ? static_cast<uint8_t>(m) : 0xFF; }
    { bool o = true; const uint32_t rs = Rd32(g_s.renderService, o); const uint32_t ph = Rd32(rs + 0x684, o); d->phase = o ? ph : 0; }
    { bool o = true; const int32_t s = static_cast<int32_t>(Rd32(material + 0x104, o)); d->stencilRef = o ? s : -1; }
    if (t_.ib) { bool o = true; d->indexStream = t_.ib; d->indexPhysical = Rd32(t_.ib + 8, o); if (!o) d->indexPhysical = 0; }
    d->baseVertex = t_.baseVertex;
    if (indexed) { d->minVertex = a; d->numVertices = b; d->startIndex = c; } else d->startIndex = a;
    d->primCount = count;
    for (uint32_t s = 0; s < 20; s++) if (t_.tex[s]) r7g::AppendTex(p, d, static_cast<uint8_t>(s), t_.tex[s]);
    for (uint32_t s = 0; s < 4; s++) if (streams & (1u << s)) {
        const uint32_t stream = t_.stream[s];
        bool o = true; uint32_t physical = Rd32(stream + 0x58, o), byteOffset = Rd32(stream + 0x5C, o);
        if (!o) { physical = 0; byteOffset = 0; }
        // 0xB24840 does NOT call SetStreamSource when the same logical stream is bound again, even if a dynamic lock has
        // moved stream+5Ch since. What D3D9 really has is the renderer's copy: [renderer+10h*s+1774h] = logical stream,
        // +1778h stride, +177Ch byte offset (review 09/12: in game one post draw per frame differed).
        uint32_t bound[3] = {};
        if (Rd(renderer + 0x1774 + 16 * s, bound, sizeof bound) && bound[0] == stream) byteOffset = bound[2];
        r7g::AppendStream(p, d, static_cast<uint8_t>(s), stream, physical, byteOffset);
    }
    {   // material constants: VS [first, byte[[pass+70h]+74h]), PS [first, byte[[pass+74h]+74h]) as 0xB43541..0xB4359B upload them
        bool o = true; const uint32_t first = Rd32(g_s.firstReg, o);
        const uint32_t vsInfo = Rd32(pass + 0x70, o), psInfo = Rd32(pass + 0x74, o);
        uint8_t ve = 0, pe = 0; if (o && !Rd(vsInfo + 0x74, &ve, 1)) o = false; if (o && !Rd(psInfo + 0x74, &pe, 1)) o = false;
        if (o && first == r7g::kSysRegs) {
            const uint32_t vn = ve > first ? ve - first : 0, pn = pe > first ? pe - first : 0;
            if (vn && Rd(g_s.vsBlock + first * 16, p, vn * 16)) { p += vn * 16; d->vsCount = static_cast<uint16_t>(vn); }
            if (pn && Rd(g_s.psBlock + first * 16, p, pn * 16)) { p += pn * 16; d->psCount = static_cast<uint16_t>(pn); }
        }
    }
    g_st[group]++;
    FlushPending();
    if (g_cfg.stateOp && (g_cfg.stateGroups & (1u << group))) {   // L 09/12: wait for the D3D9 draw, which adds the real pass state
        d->reserved |= r7g::GD_STATE;
        t_.pendLen = static_cast<uint32_t>(p - t_.rec);
        memcpy(t_.pend, t_.rec, t_.pendLen); t_.pendOn = true;
        return;
    }
    Emit(r7g::GOP_DRAW, t_.rec, static_cast<uint32_t>(p - t_.rec));
}
void __stdcall OnDrawIdx(const Regs* r) { Draw(r->ecx, 1, r->arg[0], r->arg[1], r->arg[2], r->arg[3], r->arg[4]); }
void __stdcall OnDraw(const Regs* r) { Draw(r->ecx, 0, r->arg[0], r->arg[1], 0, 0, r->arg[2]); }
void __stdcall OnSysVs(const Regs* r) {
    const uint32_t first = r->arg[0], n = r->arg[2];
    if (first == 0 && n >= r7g::kSysRegs) Rd(r->arg[1], t_.sysVs, sizeof t_.sysVs);
}
void __stdcall OnSysPs(const Regs* r) {
    const uint32_t first = r->arg[0], n = r->arg[2];
    if (!g_any || first != 0 || n < r7g::kSysRegs) return;
    if (g_cfg.skipWorker) { uint8_t w = 0; if (Rd(g_s.workerFlag, &w, 1) && w) { g_st[S_SKIPW]++; return; } }
    FlushPending();
    uint8_t* p = t_.rec; auto* h = reinterpret_cast<r7g::G_Sys*>(p);
    if (g_sink.frame) { const uint32_t f = g_sink.frame(); if (f != t_.sysFrame) { t_.sysFrame = f; t_.sysSeq = 0; } }
    h->seq = t_.sysSeq++; h->regs = r7g::kSysRegs; p += sizeof *h;
    memcpy(p, t_.sysVs, sizeof t_.sysVs); p += sizeof t_.sysVs;
    if (!Rd(r->arg[1], p, r7g::kSysRegs * 16)) { g_st[S_UNREAD]++; return; }
    p += r7g::kSysRegs * 16;
    g_st[S_SYS]++;
    Emit(r7g::GOP_SYS, t_.rec, static_cast<uint32_t>(p - t_.rec));
}
// Effects of group GUI by their name ("map_") that are world meshes: map_textured = islands, harbours, bridges (render64_scne_1412)
std::atomic<uint32_t> g_world[32];
void WorldNote(uint32_t effect, bool world) {   // an address can come back as another effect
    for (auto& w : g_world) if (w.load(std::memory_order_relaxed) == effect) { if (!world) w.store(0, std::memory_order_relaxed); return; }
    if (world) for (auto& w : g_world) { uint32_t none = 0; if (w.compare_exchange_strong(none, effect)) return; }
}
void __stdcall OnEff(const Regs* r) {
    g_st[S_EFF]++;
    char base[96];
    if (!EffectName(r->arg[0], base, sizeof base)) return;
    g_st[S_EFFNAMED]++;
    const uint8_t g = r7g::GroupOfMaterial(base);
    EffPut(r->ecx, g);
    WorldNote(r->ecx, r7g::Eq(base, "map_textured"));
    if (!g_any) return;
    uint8_t* p = t_.rec;
    r7g::EncodeEffect(p, r->ecx, g, base);
    Emit(r7g::GOP_EFFECT, t_.rec, static_cast<uint32_t>(p - t_.rec));
}

void PhLog(uint64_t now, uint32_t frame) {   // every ~10 s, by whichever thread gets the slot; integers only
    uint64_t last = g_phLastLog.load(std::memory_order_relaxed);
    if (!g_qpf || now - last < 10 * g_qpf || !g_phLastLog.compare_exchange_strong(last, now)) return;
    const uint32_t f0 = g_phLastFrame.exchange(frame); const uint32_t frames = frame - f0;
    if (!last || !frames || !g_sink.log) { for (auto& s : g_ph) { s.ticks.store(0); s.draws.store(0); } return; }
    char line[640]; int n = sprintf_s(line, "r7g phase prof: %u frames, %llu ms wall; per frame:", frames, static_cast<unsigned long long>((now - last) * 1000 / g_qpf));
    for (auto& s : g_ph) {
        const uint32_t k = s.label.load(); if (!k) continue;
        const uint64_t t = s.ticks.exchange(0); const uint32_t d = s.draws.exchange(0);
        const uint64_t us = t * 1000000 / g_qpf / frames;
        char lab[12]; bool txt = true; for (int i = 0; i < 4; i++) { const char ch = static_cast<char>(k >> (24 - 8 * i)); txt = txt && ch >= 32 && ch < 127; lab[i] = ch; } lab[4] = 0;
        if (!txt) sprintf_s(lab, "%08X", k);   // DX11 09/12: the label at [renderService]+684h is not always a FourCC (laptop: '....')
        if (n > 0 && n < static_cast<int>(sizeof line) - 48) n += sprintf_s(line + n, sizeof line - n, " %s %llu us %u dr", lab, static_cast<unsigned long long>(us), d / frames);
    }
    g_sink.log("%s", line);
}

// ---- thunks: EFLAGS + GPRs + XMM0..7 saved, DF cleared for the C++ code, everything restored, then JMP to the previous
// target (the original or an earlier hook of this DLL, e.g. R7.2 r7rec), which therefore sees the caller's registers.
#define R7G_THUNK(NAME, FN, PREV)                                              \
    __declspec(naked) void NAME() {                                            \
        __asm pushfd                                                           \
        __asm pushad                                                           \
        __asm cld                                                              \
        __asm sub esp, 128                                                     \
        __asm movdqu xmmword ptr [esp], xmm0                                               \
        __asm movdqu xmmword ptr [esp + 16], xmm1                                          \
        __asm movdqu xmmword ptr [esp + 32], xmm2                                          \
        __asm movdqu xmmword ptr [esp + 48], xmm3                                          \
        __asm movdqu xmmword ptr [esp + 64], xmm4                                          \
        __asm movdqu xmmword ptr [esp + 80], xmm5                                          \
        __asm movdqu xmmword ptr [esp + 96], xmm6                                          \
        __asm movdqu xmmword ptr [esp + 112], xmm7                                         \
        __asm lea eax, [esp + 128]                                             \
        __asm push eax                                                         \
        __asm call FN                                                          \
        __asm movdqu xmm0, xmmword ptr [esp]                                               \
        __asm movdqu xmm1, xmmword ptr [esp + 16]                                          \
        __asm movdqu xmm2, xmmword ptr [esp + 32]                                          \
        __asm movdqu xmm3, xmmword ptr [esp + 48]                                          \
        __asm movdqu xmm4, xmmword ptr [esp + 64]                                          \
        __asm movdqu xmm5, xmmword ptr [esp + 80]                                          \
        __asm movdqu xmm6, xmmword ptr [esp + 96]                                          \
        __asm movdqu xmm7, xmmword ptr [esp + 112]                                         \
        __asm add esp, 128                                                     \
        __asm popad                                                            \
        __asm popfd                                                            \
        __asm jmp dword ptr [PREV]                                             \
    }
R7G_THUNK(T_Apply, OnApply, g_prevApply)
R7G_THUNK(T_Tex, OnTex, g_prevTex)
R7G_THUNK(T_Stream, OnStream, g_prevStream)
R7G_THUNK(T_Index, OnIndex, g_prevIndex)
R7G_THUNK(T_DrawIdx, OnDrawIdx, g_prevDrawIdx)
R7G_THUNK(T_Draw, OnDraw, g_prevDraw)
R7G_THUNK(T_SysVs, OnSysVs, g_prevSysVs)
R7G_THUNK(T_SysPs, OnSysPs, g_prevSysPs)
R7G_THUNK(T_Eff, OnEff, g_prevEff)

HMODULE OwnModule() { HMODULE m = nullptr; GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(&OwnModule), &m); return m; }
bool OursOrExpected(uintptr_t v, uintptr_t expect) {   // the original, or an earlier hook of this same DLL (chained)
    if (v == expect) return true;
    HMODULE m = nullptr;
    return GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, reinterpret_cast<LPCSTR>(v), &m) && m == OwnModule();
}
void Save(uintptr_t at, uint32_t n) { Saved& s = g_saved[g_nSaved++]; s.at = at; s.n = n; memcpy(s.bytes, reinterpret_cast<const void*>(at), n); }
bool HookCall(const char* what, uintptr_t site, uintptr_t expect, void (*thunk)(), uintptr_t* prev) {
    const uint8_t* s = reinterpret_cast<const uint8_t*>(site);
    if (s[0] != 0xE8) { if (g_sink.log) g_sink.log("r7g: %s %08X is not a call: NOT hooked", what, static_cast<unsigned>(site)); return false; }
    const uintptr_t cur = site + 5 + *reinterpret_cast<const int32_t*>(site + 1);
    if (!OursOrExpected(cur, expect)) { if (g_sink.log) g_sink.log("r7g: %s %08X calls %08X, expected %08X: NOT hooked", what, static_cast<unsigned>(site), static_cast<unsigned>(cur), static_cast<unsigned>(expect)); return false; }
    DWORD old; if (!VirtualProtect(reinterpret_cast<void*>(site), 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    Save(site, 5); *prev = cur;
    *reinterpret_cast<int32_t*>(site + 1) = static_cast<int32_t>(reinterpret_cast<uintptr_t>(thunk) - (site + 5));
    VirtualProtect(reinterpret_cast<void*>(site), 5, old, &old); FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(site), 5);
    return true;
}
bool HookSlot(const char* what, uintptr_t slot, uintptr_t expect, void (*thunk)(), uintptr_t* prev) {
    const uintptr_t cur = *reinterpret_cast<const uintptr_t*>(slot);
    if (!OursOrExpected(cur, expect)) { if (g_sink.log) g_sink.log("r7g: %s slot %08X holds %08X, expected %08X: NOT hooked", what, static_cast<unsigned>(slot), static_cast<unsigned>(cur), static_cast<unsigned>(expect)); return false; }
    DWORD old; if (!VirtualProtect(reinterpret_cast<void*>(slot), 4, PAGE_READWRITE, &old)) return false;
    Save(slot, 4); *prev = cur;
    *reinterpret_cast<uintptr_t*>(slot) = reinterpret_cast<uintptr_t>(thunk);
    VirtualProtect(reinterpret_cast<void*>(slot), 4, old, &old);
    return true;
}
}  // namespace

uint8_t ParseMode(const char* s) { return r7g::ParseMode(s); }   // shared rule (r7g_encode.h), same for host and native

bool Install(const Sink& sink, const Config& cfg, const Sites& sites) {
    if (g_installed) return true;
    g_sink = sink; g_cfg = cfg; g_s = sites;
    g_any = false; for (int g = 1; g < r7g::G_COUNT; g++) if (cfg.mode[g]) g_any = true;
    // nothing enabled = nothing patched (the [r7] keys are read once at start, before the first effect is loaded)
    if (cfg.phaseProf) { LARGE_INTEGER f; QueryPerformanceFrequency(&f); g_qpf = static_cast<uint64_t>(f.QuadPart); }
    if (!g_any && cfg.phaseProf) {   // phase profile only: the apply hook alone
        const bool ok = HookCall("apply", g_s.applyCall, g_s.applyTarget, &T_Apply, &g_prevApply);
        g_installed = ok;
        if (g_sink.log) g_sink.log("r7g: phase profile %s (groups off)", ok ? "ON" : "NOT hooked");
        return ok;
    }
    if (!g_any) { if (g_sink.log) g_sink.log("r7g: groups off ([r7] terrain/weather/gui/post): no hooks"); return true; }
    bool ok = HookCall("effect loader", g_s.effLoadCall, g_s.effLoadTarget, &T_Eff, &g_prevEff);
    ok &= HookCall("apply", g_s.applyCall, g_s.applyTarget, &T_Apply, &g_prevApply);
    ok &= HookSlot("BindTexture", g_s.slotTex, g_s.slotTexOrig, &T_Tex, &g_prevTex);
    ok &= HookSlot("BindVertexStream", g_s.slotStream, g_s.slotStreamOrig, &T_Stream, &g_prevStream);
    ok &= HookSlot("BindIndexStream", g_s.slotIndex, g_s.slotIndexOrig, &T_Index, &g_prevIndex);
    ok &= HookSlot("DrawIndexedPrimitive", g_s.slotDrawIdx, g_s.slotDrawIdxOrig, &T_DrawIdx, &g_prevDrawIdx);
    ok &= HookSlot("DrawPrimitive", g_s.slotDraw, g_s.slotDrawOrig, &T_Draw, &g_prevDraw);
    ok &= HookCall("system constants VS", g_s.sysVsCall, g_s.sysVsTarget, &T_SysVs, &g_prevSysVs);
    ok &= HookCall("system constants PS", g_s.sysPsCall, g_s.sysPsTarget, &T_SysPs, &g_prevSysPs);
    if (!ok) { Uninstall(); if (g_sink.log) g_sink.log("r7g: hooks incomplete -> all removed, groups OFF"); g_any = false; return false; }
    g_installed = true;
    { bool rep = false; for (int g = 1; g < r7g::G_COUNT; g++) rep |= cfg.mode[g] == r7g::GM_REPLACE;
      ultra::CompRegister("r7.groups", rep ? "replace" : "shadow", &Comp); }
    g_cfg.stateOp = ultra::IniInt("r7", "state_op", 0) != 0;   // L 09/12 (white GUI panel): pass-state tail, see r7groups.h
    g_cfg.stateGroups = static_cast<uint8_t>(ultra::IniInt("r7", "state_op_groups", 8));
    if (g_sink.log && g_cfg.stateOp) g_sink.log("r7g: state_op ON (groups mask %u): ops wait for their D3D9 draw and carry decl / sampler / render states (GD_STATE, 'GST1')", g_cfg.stateGroups);
    if (g_sink.log) g_sink.log("r7g: engine group ops ON (terrain %u, weather %u, gui %u, post %u; 0 off 1 shadow 2 replace): GOP_DRAW 0x%X, GOP_SYS 0x%X, GOP_EFFECT 0x%X",
                               cfg.mode[1], cfg.mode[2], cfg.mode[3], cfg.mode[4], r7g::GOP_DRAW, r7g::GOP_SYS, r7g::GOP_EFFECT);
    return true;
}

void Uninstall() {
    while (g_nSaved) {
        Saved& s = g_saved[--g_nSaved];
        DWORD old; VirtualProtect(reinterpret_cast<void*>(s.at), s.n, PAGE_EXECUTE_READWRITE, &old);
        memcpy(reinterpret_cast<void*>(s.at), s.bytes, s.n);
        VirtualProtect(reinterpret_cast<void*>(s.at), s.n, old, &old); FlushInstructionCache(GetCurrentProcess(), reinterpret_cast<void*>(s.at), s.n);
    }
    g_installed = false;
}

Stats GetStats() {
    Stats s{};
    for (int g = 0; g < 5; g++) s.draws[g] = g_st[g];
    s.sys = g_st[S_SYS]; s.effects = g_st[S_EFF]; s.effectsNamed = g_st[S_EFFNAMED]; s.skippedWorker = g_st[S_SKIPW]; s.unreadable = g_st[S_UNREAD]; s.notEmitted = g_st[S_NOTEMIT];
    return s;
}
uint8_t GroupOfEffect(uint32_t effect) { return EffGet(effect); }
bool IsWorldMesh(uint32_t effect) { for (auto& w : g_world) if (effect && w.load(std::memory_order_relaxed) == effect) return true; return false; }

// ---- short_path_build_1312 (DX11 13/12, CHUA THU in game): see r7groups.h. The old way of one draw, as these hooks see it:
// B44750 (bind_geometry.cpp): vt+134h BindVertexStream(i, [section+3Ch+4i]) for i < [section+4Ch] -> OnStream; vt+138h
// BindIndexStream([[entry+8]+60h], [[section+3Ch]+70h]) -> OnIndex (always, the index may be 0); C01 0xB44AF2 -> OnApply;
// B43410 (apply_state.cpp): textures() vt+130h(stage, tex) per pass texture entry -> OnTex; Constants::run(): vt+130h for
// effect params (pass+6Ch, tex from a game getter), pass+7Ch (shadow texture holder), pass+78h (light getter); then the draw
// slot vt+13Ch / +140h -> Draw (stream mask cleared; emitted, or counted "not emitted" when primCount != 0).
bool Busy() { return g_installed && t_.pendOn; }

namespace {
bool NoteTex(FastNote& n, uint32_t stage, uint32_t tex) {
    if (stage >= 20) return true;   // OnTex keeps stages < 20 only
    if (n.nTex >= sizeof n.texStage) return false;
    n.texStage[n.nTex] = static_cast<uint8_t>(stage); n.texVal[n.nTex++] = tex;
    return true;
}
}  // namespace

bool FastPrepare(uint32_t pass, uint32_t entry, FastNote& n) {
    n.pass = pass; n.entry = entry; n.ib = 0; n.baseVertex = 0; n.nStream = 0; n.nTex = 0;
    if (!g_installed || !g_any) return true;   // no hook, or the apply hook alone (phase profile): FastDone stores pass / entry
    if (t_.pendOn) return false;               // state_op: this draw's D3D9 draw completes a waiting op
    bool ok = true;
    // Draw(): group decision, read exactly as there
    const uint32_t effect = Rd32(pass + 0x14, ok);
    const uint32_t section = Rd32(entry + 4, ok);
    const uint32_t material = Rd32(section + 0x20, ok);
    if (!ok) return false;
    const uint8_t pg = EffGet(effect);
    uint8_t mg = 0; if (!pg) { bool ok2 = true; const uint32_t e2 = Rd32(material + 0x7C, ok2); if (ok2) mg = EffGet(e2); }
    if (r7g::Emits(r7g::DrawGroup(pg, mg), g_cfg.mode)) return false;
    // B44750 streams and index
    const uint32_t streams = Rd32(section + 0x4C, ok);
    for (uint32_t i = 0; ok && i < streams && i < 4; i++) n.stream[n.nStream++] = Rd32(section + 0x3C + 4 * i, ok);
    const uint32_t mesh = Rd32(entry + 8, ok);
    n.ib = Rd32(mesh + 0x60, ok);
    const uint32_t s0 = Rd32(section + 0x3C, ok);
    n.baseVertex = static_cast<int32_t>(Rd32(s0 + 0x70, ok));
    // B43410 textures(): mask [[pass+74h]+84h], entries [pass+24h] + 8i {index, byte vertex}
    const uint32_t count = Rd32(pass + 0x28, ok), table = Rd32(pass + 0x24, ok), mask = Rd32(Rd32(pass + 0x74, ok) + 0x84, ok);
    if (!ok || count > 64) return false;
    uint32_t vertex = 16, pixel = 0;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t e[2] = {};
        if (!Rd(table + 8 * i, e, sizeof e)) return false;
        const uint8_t vflag = static_cast<uint8_t>(e[1]);
        if (!(mask & (1u << (i % 32))) && !vflag) { ++pixel; continue; }
        uint32_t index = e[0], tex = 0;
        if (static_cast<int32_t>(index) < 0) {
            const uint32_t owner = Rd32(pass + 0x14, ok);
            index = ~index;
            int16_t have = 0; if (!Rd(owner + 0x38, &have, 2)) return false;
            if (static_cast<int32_t>(index) < have) tex = Rd32(owner + 12 + 4 * index, ok);
            if (!tex) tex = Rd32(owner + 0x98, ok);   // the old way binds the owner's default (and AddRefs it)
        } else {
            int16_t have = 0; if (!Rd(material + 0x34, &have, 2)) return false;
            if (static_cast<int32_t>(index) < have) tex = Rd32(material + 16 + 4 * index, ok);
        }
        if (!ok || !NoteTex(n, vflag ? vertex++ : pixel++, tex)) return false;
    }
    // Constants::run(): effect params and the light shadow map bind what a game getter returns -> old way
    if (Rd32(pass + 0x6C, ok) != 0 || Rd32(pass + 0x78, ok) != 0xFFFFFFFFu || !ok) return false;
    const uint32_t holderStage = Rd32(pass + 0x7C, ok);
    if (holderStage != 0xFFFFFFFFu) {   // BSP_ShadowTextureHolder_GetTexture([[0xF8D39C]+3Ch]) = holder+8
        const uint32_t holder = Rd32(Rd32(0xF8D39C, ok) + 0x3C, ok);
        const uint32_t tex = Rd32(holder + 8, ok);
        if (!ok || !NoteTex(n, holderStage, tex)) return false;
    }
    return ok;
}

void FastDone(const FastNote& n, uint32_t primCount) {
    if (!g_installed) return;
    t_.pass = n.pass; t_.entry = n.entry;      // OnApply
    if (g_cfg.phaseProf) PhaseTick();
    if (!g_any) return;
    for (uint32_t i = 0; i < n.nStream; i++) t_.stream[i] = n.stream[i];
    t_.streamMask = 0;                          // set by OnStream, cleared by the draw slot
    t_.ib = n.ib; t_.baseVertex = n.baseVertex; // OnIndex
    for (uint32_t i = 0; i < n.nTex; i++) t_.tex[n.texStage[i]] = n.texVal[i];   // OnTex, in call order
    if (primCount) g_st[S_NOTEMIT]++;           // Draw: not an emitting group (FastPrepare)
}

// L 09/12 (white GUI panel, option B): the waiting op gets the D3D9 pass state of its own draw and goes out now
void OnD3DDraw(void* device) {
    if (!t_.pendOn || !device) return;
    t_.pendOn = false;
    auto* dev = static_cast<IDirect3DDevice9*>(device);
    auto* d = reinterpret_cast<r7g::G_Draw*>(t_.pend);
    uint8_t* p = t_.pend + t_.pendLen;
    r7g::G_StateHead* h = r7g::BeginState(p, d);   // d->reserved already has GD_STATE (set in Draw)
    DWORD fvf = 0; if (SUCCEEDED(dev->GetFVF(&fvf))) h->fvf = fvf;
    D3DVIEWPORT9 vp{}; if (SUCCEEDED(dev->GetViewport(&vp))) { static_assert(sizeof vp == 24, "vp"); memcpy(h->viewport, &vp, 24); }
    RECT sc{}; if (SUCCEEDED(dev->GetScissorRect(&sc))) { h->scissor[0] = sc.left; h->scissor[1] = sc.top; h->scissor[2] = sc.right; h->scissor[3] = sc.bottom; }
    IDirect3DVertexDeclaration9* decl = nullptr;
    if (SUCCEEDED(dev->GetVertexDeclaration(&decl)) && decl) {
        D3DVERTEXELEMENT9 el[MAXD3DDECLLENGTH + 1]; UINT n = MAXD3DDECLLENGTH + 1;
        if (SUCCEEDED(decl->GetDeclaration(el, &n)))
            for (UINT i = 0; i < n && i <= MAXD3DDECLLENGTH && el[i].Stream != 0xFF && h->declCount < r7g::kStateMaxDecl; i++) {
                r7g::AppendVElem(p, h, r7g::G_VElem{el[i].Stream, el[i].Offset, el[i].Type, el[i].Method, el[i].Usage, el[i].UsageIndex});
            }
        decl->Release();
    }
    const auto* tex = reinterpret_cast<const r7g::G_Tex*>(t_.pend + sizeof(r7g::G_Draw));
    for (uint32_t i = 0; i < d->texCount; i++) {
        const uint8_t slot = tex[i].slot; if (slot >= 20) continue;
        const DWORD s = slot < 16 ? slot : D3DVERTEXTEXTURESAMPLER0 + (slot - 16);
        uint32_t v13[13] = {};
        for (uint32_t k = 0; k < 13; k++) { DWORD v = 0; if (SUCCEEDED(dev->GetSamplerState(s, static_cast<D3DSAMPLERSTATETYPE>(k + 1), &v))) v13[k] = v; }
        r7g::AppendSS(p, h, slot, v13);
    }
    for (uint32_t i = 0; i < r7g::kStateRsCount; i++) {
        DWORD v = 0; dev->GetRenderState(static_cast<D3DRENDERSTATETYPE>(r7g::kStateRs[i]), &v);
        r7g::AppendRS(p, h, r7g::kStateRs[i], v);
    }
    g_st[S_STATE]++;
    Emit(r7g::GOP_DRAW, t_.pend, static_cast<uint32_t>(p - t_.pend));
}

}  // namespace ultra::r7groups
