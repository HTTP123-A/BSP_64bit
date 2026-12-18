#include "hook/game32.h"
#include "bind_geometry_runtime.h"
#include "run_frame.h"
#include <cstring>
#include "../../modules/x32common/include/dcall.h"   // claude2 direct_calls_1312
#include "short_path.h"   // short_path_build_1312 (DX11 13/12, CHUA THU): sp::g_on / sp::Bind (modules/render_core)
#include "hitch_probe.h"   // hitch_1412 DRAFT_1 (CHUA THU): HITCH_STAGE sim / sys / loadq
#include "frame_packet_core.h"   // parallel_frame_1312 (13/12, CHUA THU): fpk::g_on / fpk::Bind (shadow atlas into the frame packet)

// o_port_entry_cost G2 (12/12, CHUA THU): [hook] lift_checks. Written once by Install() before any hook; 1 = today.
extern "C" volatile int rc32_lift_checks = 1;
// frame_cost2_1312 PART_1: [frame_cost] pc_fold (1 = one inline control-word guard per engine callback, 0 = PcScope as before). Set by Install().
extern "C" volatile int rc32_pc_fold = 1;

namespace ultra::rendercore {
static_assert(sizeof(void*) == 4 && sizeof(bsp_dispatch::Entry) == 8);
// One cache line per counter: Dispatch (job threads) and Bind/Apply (render thread) no longer share a line.
alignas(64) volatile LONG dispatchCalls;
volatile LONG* dispatchGlobal;

namespace {
// Statistics only. lift_checks=1: LOCK-ed as before. 0: plain increment (a count lost to a race is accepted).
inline void Count(volatile LONG& counter) {
    if (rc32_lift_checks) InterlockedIncrement(&counter);
    else counter = counter + 1;
}
}

void __fastcall Dispatch(bsp_dispatch::Header* state, void*, uint32_t mode) {
    if (rc32_lift_checks || !dispatchGlobal) {   // today's path
        const auto base = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
        auto* counter = reinterpret_cast<volatile LONG*>(base + 0xC9DBE4);
        InterlockedIncrement(&dispatchCalls);
        bsp_dispatch::run(*state, static_cast<unsigned char>(mode), *counter);
        return;
    }
    // lift_checks=0: the same exe counter, its address taken once by Install (no GetModuleHandleW per call)
    dispatchCalls = dispatchCalls + 1;
    bsp_dispatch::run(*state, static_cast<unsigned char>(mode), *dispatchGlobal);
}

namespace {
using render_core::Word;
unsigned char* Map(Word address) { return reinterpret_cast<unsigned char*>(address); }

// The engine uses thiscall, stdcall and CRT cdecl callbacks. Restore ESP
// from the callee-saved ESI for either stack cleanup convention.
__declspec(noinline) Word Invoke(Word target, Word receiver, const Word* args, Word count) {
#if DCALL_ENABLE   // claude2 direct_calls_1312 (dcall.h), [direct_calls] default 0
    if (dcall_on) {   // converted callee (rest_lift / rest_lift2 ...) run directly; the asm below keeps only eax too
        dcall::Res d_;
        if (dcall::Try(dcall::M_RENDER_CORE, target, receiver, 0u, reinterpret_cast<Word>(args), 0u, 0u, 0u, args,
                       static_cast<int>(count), dcall::RK_EAX, 0u, 0, d_))
            return d_.eax;
    }
#endif
    Word result;
    __asm {
        mov esi, esp
        mov eax, args
        mov edx, count
        test edx, edx
        jz invokeTarget
    pushArg:
        dec edx
        push dword ptr [eax+edx*4]
        test edx, edx
        jnz pushArg
    invokeTarget:
        mov ecx, receiver
        call target
        mov esp, esi
        mov result, eax
    }
    return result;
}
struct PcScope {
    unsigned short saved;
    PcScope() { unsigned short cw; __asm { fnstcw cw }
        saved = cw; }
    // L 13/12: fldcw only when the callee really changed the control word (per-draw path; fldcw costs far more than fnstcw + compare)
    ~PcScope() { unsigned short cw; __asm { fnstcw cw }
        if (cw != saved) { cw = saved; __asm { fldcw cw } }
    }
};
// lift_checks=0: the game DLL's Map is the identity, so guest memory is linear with base 0 (rc_mem.h ViaLinear).
// frame_cost2_1312 PART_1 ([frame_cost] pc_fold, CHUA THU in game): the precision guard of every engine callback is folded into the call
// itself. Same rule as PcScope + Invoke: control word stored before the call, after it loaded back only when the callee changed it; the
// result is EAX, ESP comes back from ESI (stdcall / thiscall / cdecl callees). Today's path was two out-of-line PcScope calls (functions
// with __asm are never inlined) around a third out-of-line call: 1.1 ms of a 30 ms battle frame in the A76 profile (PcScope ctor + dtor).
// pc_fold=0: today's path. With [direct_calls] on, dcall's own path keeps today's guard.
Word InvokeLinear(Word target, Word receiver, const Word* args, Word count) {
#if DCALL_ENABLE
    if (dcall_on) { PcScope precision; return Invoke(target, receiver, args, count); }
#endif
    if (!rc32_pc_fold) { PcScope precision; return Invoke(target, receiver, args, count); }
    Word result;
    unsigned short savedCw, afterCw;
    __asm {
        fnstcw savedCw
        mov esi, esp
        mov eax, args
        mov edx, count
        test edx, edx
        jz invokeTarget
    pushArg:
        dec edx
        push dword ptr [eax+edx*4]
        test edx, edx
        jnz pushArg
    invokeTarget:
        mov ecx, receiver
        call target
        mov esp, esi
        mov result, eax
        fnstcw afterCw
        mov ax, afterCw
        cmp ax, savedCw
        je sameCw
        fldcw savedCw
    sameCw:
    }
    return result;
}
const render_core::LinearRuntime kLinear{0, InvokeLinear};

Word FrameRead(void*, Word object, unsigned offset, unsigned width) {
    Word result = 0;
    std::memcpy(&result, Map(object + offset), width);
    return result;
}
void FrameWrite(void*, Word object, unsigned offset, unsigned width, Word value) {
    std::memcpy(Map(object + offset), &value, width);
}
Word FrameInvoke(void*, unsigned function, Word self, Word argument) {
    // Profiler begin/end take the slot on the stack. All other callbacks
    // (including the singleton accessors and live vtable methods) take none.
    const unsigned count = function == 0xBE3640 || function == 0xBE3660 ? 1 : 0;
    if (count || function == 0xBE34D0) return Invoke(function, self, &argument, count);   // profiler begin / end / end frame: not a stage
    if (function == 0x509190) { HITCH_STAGE(K_LOADQ); return Invoke(function, self, &argument, count); }   // LoadingQueue_Update
    HITCH_STAGE(K_SYS);   // hitch_1412: manager loop (frame systems: scene walk, render submit, ...), clock, singletons
    return Invoke(function, self, &argument, count);
}
void FrameUpdate(void*, Word game, float seconds) {
    HITCH_STAGE(K_SIM);   // hitch_1412: game update 0x4E4A40 (whole game tick)
    reinterpret_cast<void (__thiscall*)(void*, float)>(0x4E4A40)(
        reinterpret_cast<void*>(game), seconds);
}
std::int64_t FrameCounter(void*, Word pair, unsigned index) {
    std::int64_t value;
    std::memcpy(&value, Map(pair + index * sizeof(value)), sizeof(value));
    return value;
}
}
alignas(64) volatile LONG runFrameCalls;
// Once per frame (seh=1 only): kept as it was, only the counter (cost per call does not matter at ~50 calls/s).
void __fastcall Frame(Word app, void*) {
    PcScope precision;
    static const render_core::RunFrameHost host{
        nullptr, FrameRead, FrameWrite, FrameInvoke, FrameUpdate, FrameCounter
    };
    Count(runFrameCalls);
    render_core::RunFrame(host, app);
}

// Bind (0xB44750) and Apply (0xB43410): ~2650 calls each per frame in USN21 (CMPFPS_F2 log, 12.16 M each).
// x86 stubs = the __fastcall entries below (HookJmp jumps here directly: no keepregs.inc row for either VA).
//   Bind : ecx = pass, [esp+4] packet, [esp+8] arg, ret 8.    Apply: ecx = pass, 6 stack dwords, ret 0x18.
//   Kept: ebx esi edi ebp (MSVC callee-saved, as the exe). Not kept: eax ecx edx (the exe returns an unused eax).
//   No ST0 result, x87 depth 0 in and out.
// lift_checks=1: today's entries, unchanged (BindChecked / ApplyChecked).
// Fast Bind and Apply preserve the incoming CW across the D3D callbacks.
//   Guest memory is read inline (rc_mem.h ViaLinear, base 0) instead of one Map call per field.
alignas(64) volatile LONG bindCalls;
// short_path_build_1312 (DX11 13/12, CHUA THU in game): [render_core] short_path. sp::g_on == 0 (default) = today's body; the
// only added cost is one compare of a global. g_on != 0: sp::Bind decides fast (one recorder program) or calls the old way
// below, inside the same PcScope (the module's constant maths runs at the caller's precision, as Constants::run does).
// OldWay* = today's body after the counter, unchanged (bindCalls still counts every B44750 call, fast or old).
__forceinline void OldWayCheckedBody(Word pass, Word packet, Word arg) {
    render_core::Runtime runtime{Map, Invoke};
    Word plane[4];
    render_core::BindGeometryAndDraw(&runtime, pass, packet, arg, reinterpret_cast<Word>(plane));
}
__forceinline void OldWayLinearBody(Word pass, Word packet, Word arg) {
    Word plane[4];
    render_core::BindGeometryAndDrawLinear(&kLinear, pass, packet, arg, reinterpret_cast<Word>(plane));
}
void OldWayChecked(std::uint32_t pass, std::uint32_t packet, std::uint32_t arg) { OldWayCheckedBody(pass, packet, arg); }
void OldWayLinear(std::uint32_t pass, std::uint32_t packet, std::uint32_t arg) { OldWayLinearBody(pass, packet, arg); }
// parallel_frame_1312 (13/12, CHUA THU in game): [frame_packet] shadow. fpk::g_on == 0 (default) = today's body, one more global
// compare. g_on != 0 (set when the r4 ring and the shared memory exist): fpk::Bind extracts shadow-atlas entries into the frame
// packet (old way skipped in mode 1, except templates) or calls the old way below, inside the same PcScope. Never both short_path
// and frame_packet (frame_packet.cpp forces shadow=0 when short_path != 0).
__declspec(noinline) void BindChecked(Word pass, Word packet, Word arg) {
    PcScope precision;
    InterlockedIncrement(&bindCalls);
    if (sp::g_on) { sp::Bind(pass, packet, arg, &OldWayChecked); return; }
    if (ultra::fpk::g_on) { ultra::fpk::Bind(pass, packet, arg, &OldWayChecked); return; }
    OldWayCheckedBody(pass, packet, arg);
}
void __fastcall Bind(Word pass, void*, Word packet, Word arg) {
    if (rc32_lift_checks) {
        BindChecked(pass, packet, arg);
        return;
    }
    PcScope precision;
    bindCalls = bindCalls + 1;
    if (sp::g_on) { sp::Bind(pass, packet, arg, &OldWayLinear); return; }
    if (ultra::fpk::g_on) { ultra::fpk::Bind(pass, packet, arg, &OldWayLinear); return; }
    OldWayLinearBody(pass, packet, arg);
}
// frame_packet: the WORLD op of Constants::run for one node (same lifted code, same linear guest memory as the fast entries)
void FpWorld(std::uint32_t node, std::uint32_t out[16]) { render_core::NodeWorldLinear(&kLinear, node, out); }
// frame_packet, live_state=1 (render64_scne_1412, CHUA THU in game): the state calls of one old-way draw; the LOD fade of one entry
void FpState(std::uint32_t pass, std::uint32_t entry, std::uint32_t stages) {
    Word plane[4];
    render_core::ApplyPassStateLinear(&kLinear, pass, entry, stages, reinterpret_cast<Word>(plane));
}
std::uint32_t FpFade(std::uint32_t entry) { return render_core::EntryFadeLinear(&kLinear, entry); }
std::uint32_t FpBindMesh(std::uint32_t entry) { Word plane[4]; return render_core::BindMeshLinear(&kLinear, entry, reinterpret_cast<Word>(plane)); }
std::uint32_t FpBlocks(std::uint32_t pass, std::uint32_t entry, std::uint32_t pairs) { return render_core::EntryBlocksLinear(&kLinear, pass, entry, pairs); }
alignas(64) volatile LONG applyCalls;
__declspec(noinline) void ApplyChecked(Word pass, const Word args[6]) {
    PcScope precision;
    render_core::Runtime runtime{Map, Invoke};
    InterlockedIncrement(&applyCalls);
    render_core::ApplyStateAndDraw(&runtime, pass, args);
}
void __fastcall Apply(Word pass, void*, Word packet, Word arg1, Word indexed,
                      Word arg3, Word indexOffset, Word vertexOffset) {
    const Word args[]{packet, arg1, indexed, arg3, indexOffset, vertexOffset};
    if (rc32_lift_checks) {
        ApplyChecked(pass, args);
        return;
    }
    PcScope precision;
    applyCalls = applyCalls + 1;
    render_core::ApplyStateAndDrawLinear(&kLinear, pass, args);
}
}
#if defined(_M_IX86)
// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 3 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../modules/x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static const dcall::EntryRow krc32_dc_rows[] = {
    {0x00B43410u, (const void*)&ultra::rendercore::Apply, 6, 24, 0u},
    {0x00B44750u, (const void*)&ultra::rendercore::Bind, 2, 8, 0u},
    {0x00737A50u, (const void*)&ultra::rendercore::Frame, 0, 0, 0u},
};
extern "C" void __cdecl rc32_dcall_register() {
    dcall_add_entry(dcall::M_RENDER_CORE, krc32_dc_rows, (int)(sizeof(krc32_dc_rows) / sizeof(krc32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
