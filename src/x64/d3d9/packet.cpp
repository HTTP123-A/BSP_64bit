// packet.cpp - the frame packet inside one process: for a draw entry (exe function 00B44750) the game side only notes mesh, material and world matrix in the packet (frame_packet_core.cpp of BSP_Source,
// unchanged), the renderer draws it from there (bsp_r4host_fp.inl, already in bsp_r4.dll). The translated path Bind -> Apply -> constants -> device calls -> records is skipped.
// Switch: frame_packet=1 in clean/replace.ini. [d3d9] packet=1 new way, 2 = compare (both ways run, the renderer checks every object, nothing is drawn from the packet); packet_shadow / _drsh / _scne / _refl single passes.
// packet_walk=1 (2 = compare): one walk for the four shadow cameras (cascade_walk.cpp), needs hot_scene=1.
#include "../clean/gen_src/dll/features/frame_packet_core.cpp"
#include "packet_names.h"
#include "../clean/gen_src/modules/render_core/bind_geometry_runtime.h"
#include "../clean/clean.h"
#include "../clean/asmx64.h"
#include "facade.h"
#include "ring.h"
#include "short.h"
namespace fpk = ultra::fpk; using render_core::Word; using namespace x32;
namespace {
struct PcScope { unsigned short saved = asm_cw(); ~PcScope() { asm_setcw(saved); } };
Word invoke(Word target, Word self, const Word* a, Word n) { PcScope p; return asm_calli(target, self, 0, a, (int)n); }
const render_core::LinearRuntime RT{0, invoke};
void bound() { static_assert(sizeof(fpk::DevState) == sizeof(ring::Bound)); memcpy(&fpk::g_dev, &ring::bound, sizeof ring::bound); }   // what the device functions bound last, as ids
void long_way(Word pass, Word entry, Word arg) { Word plane[4]; render_core::BindGeometryAndDrawLinear(&RT, pass, entry, arg, (Word)(uintptr_t)plane); }
void old_way(Word pass, Word entry, Word arg) { if (gfx::g_short) gfx::short_draw(pass, entry, arg, long_way); else long_way(pass, entry, arg); bound(); }   // short.cpp: [d3d9] short_path
void world(Word node, Word out[16]) { Word m[16]; render_core::NodeWorldLinear(&RT, node, m); memcpy(out, m, sizeof m); }
void state(Word pass, Word entry, Word stages) { Word plane[4]; render_core::ApplyPassStateLinear(&RT, pass, entry, stages, (Word)(uintptr_t)plane); bound(); }
Word mesh(Word entry) { Word plane[4]; const Word r = render_core::BindMeshLinear(&RT, entry, (Word)(uintptr_t)plane); bound(); return r; }
Word fade(Word entry) { return render_core::EntryFadeLinear(&RT, entry); }
Word blocks(Word pass, Word entry, Word pairs) { return render_core::EntryBlocksLinear(&RT, pass, entry, pairs); }
Word tid() { return GetCurrentThreadId(); }
bool ready() { return ring::on && !ring::drop; }
Word frame() { return ring::frame(); }
void put_pending() { fpk::FlushRec r; while (fpk::TakePending(r)) if (u8* p = ring::begin(r.op, r.bytes)) memcpy(p, r.payload, r.bytes); }
void before_record() { if (fpk::g_pending && GetCurrentThreadId() == fpk::g_mainTid) put_pending(); }   // the waiting objects go before the next record of the same thread: the order of the draws stays
bool emit(std::uint16_t op, const void* d, Word n) { gfx::Lock l; u8* p = ring::begin(op, n); if (p) memcpy(p, d, n); return p != nullptr; }
void flush() { gfx::Lock l; put_pending(); }
u64 ticks() { static LARGE_INTEGER f, q0; static u64 t0; LARGE_INTEGER q; QueryPerformanceCounter(&q); if (!f.QuadPart) { QueryPerformanceFrequency(&f); q0 = q; t0 = __rdtsc(); return 0; } const u64 us = (q.QuadPart - q0.QuadPart) * 1000000 / f.QuadPart; return us ? (__rdtsc() - t0) * 1000 / us : 0; }
void end_frame() { if (fpk::g_on) { bound(); fpk::OnFrameEnd(); } }
void start_frame() { if (fpk::g_on) fpk::OnFrameStart(); }
void reset() { if (fpk::g_track) { fpk::NewGeneration(fpk::GEN_RESET); fpk::OnDevReset(); } }
void retired(u32 id) { if (fpk::g_track) fpk::OnRetire(id); }
void dynamic(u32 id) { if (fpk::g_track) fpk::NoteDynamic(id); }
void mission() { static u32 last = ~0u; const u32 g = m32(0xE188A8), s = g >= 0x10000 ? m32(g + 0x5D4) : ~0u; if (s != last) { if (fpk::g_on && (s == 0x0D || last == 0x0D)) fpk::NewGeneration(fpk::GEN_MISSION); last = s; } }
}
namespace x32::gfx {
void packet_start() {                                              // before the renderer starts: buffers created from now on are known as dynamic or not
    if (!rep_on("frame_packet", 0x00B44750)) return; const int m = cfg("packet", 1); fpk::Config c{};
    c.mode = cfg("packet_shadow", m); c.drsh = cfg("packet_drsh", m); c.scne = cfg("packet_scne", m); c.refl = cfg("packet_refl", m); const int walk = cfg("packet_walk", 0); c.walk = c.mode && walk && cascade_start() ? walk : 0; if (walk) glog("packet: one walk for the shadow cameras: %s", c.walk == 1 ? "on" : c.walk ? "compare" : "off, it needs hot_scene=1 and packet_shadow"); c.keyCheck = cfg("packet_key_check", 3); c.checkFrames = cfg("packet_check_frames", 60);
    c.logEvery = cfg("packet_log", 600); c.abFrames = cfg("packet_ab", 0); c.cost = cfg("packet_cost", 0); c.allowSpecial = 1; ticks();
    fpk::SetHooks(world, tid, 0); fpk::SetStateHooks(state, fade, blocks, mesh); fpk::SetTickRate(ticks); if (!fpk::Configure(c, glog) || !c.Any()) { glog("packet: off"); return; }
    // The renderer opens the block by its name (Local\bsp_fp_<process>), so it stays a named one; both views show the same pages, nothing is copied.
    char name[64]; sprintf_s(name, "Local\\bsp_fp_%lu", GetCurrentProcessId()); HANDLE h = CreateFileMappingA(INVALID_HANDLE_VALUE, nullptr, PAGE_READWRITE, 0, fp::kMappingBytes, name);
    auto* p = h ? (unsigned char*)MapViewOfFile(h, FILE_MAP_ALL_ACCESS, 0, 0, fp::kMappingBytes) : nullptr; if (!p) { glog("packet: no memory (%lu), off", GetLastError()); return; }
    static const fpk::Recorder rec{ready, frame, emit, flush, nullptr, ring::host_caps()}; fpk::OnDevReset(); fpk::Attach(p, GetCurrentProcessId(), rec);
    ring::hooks = {&fpk::g_pending, before_record, end_frame, start_frame, reset, retired, dynamic};
    glog("packet: on, shadow %d drsh %d scene %d reflection %d (1 = new way, 2 = compare), %u KB", c.mode, c.drsh, c.scne, c.refl, fp::kMappingBytes >> 10);
}
void packet_report() { if (fpk::g_on) fpk::LogStats(true); }
}
REPLACE(0x00B44750, frame_packet, Bind) {                          // ecx = pass, stack: entry, argument
    const Word pass = c.ecx, entry = m32(c.esp + 4), arg = m32(c.esp + 8), ecx = c.ecx, edx = c.edx; PcScope p;
    if (fpk::g_on) { mission(); bound(); fpk::Bind(pass, entry, arg, old_way); } else old_way(pass, entry, arg);
    c.ecx = ecx; c.edx = edx; c.esp += 12;
}
// B10.7: recompiled for the English log lines of the included gen_src text (the object cache did not see that include change)
