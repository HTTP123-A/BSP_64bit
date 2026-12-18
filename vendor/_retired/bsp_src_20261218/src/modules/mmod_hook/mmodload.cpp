// mmodload.cpp - B11 [mmodload]: shadow of the exe's .mmod parse with mmodlib, and REPLACE of the root parse
// (claude2 b11_mmod_hook 09/12/2026; b11_mmod_replace 09/12/2026). Details, evidence and merge steps: HOOK_NOTES.md.
// SHADOW passed in game (B11, REPLACE_ALL_B10 on main 13:18: TRN3 980 calls + IJN02P 674, 0 differences).
// REPLACE: CHUA THU trong game.
//
// SOURCE (b11_mmod_replace): the DLL reads the .mmod through bspvfs (MOD\migrate\vfs, the B12 library) with the exe's
//   own name rule (name, then "models/" + name for .mmod: mmodload_src.h), so names like "bullets/us100.mmod" and files
//   inside MPAK/MPKG archives are found the way the exe finds them. source=file keeps loose files only.
// SHADOW (shadow=1): entry + exit hook on 0xB80720 BSP_ResourceManager_LoadAndCache (capture_hook.h). On return of a
//   fresh .mmod load the DLL parses the same bytes with mmodlib, builds what B7F430 must have produced
//   (mmodload_core) and compares it bit for bit with the exe's resource object. Nothing in the game changes.
// REPLACE (replace=1, off by default): 0xB7F430 DispatchRoot is taken over while an .mmod load of the same manager is in
//   progress and mmodlib parsed the file. The loop is the exe's own (same exe calls, same order: B7F44C..B7F597); per
//   root node it decides:
//     Hierarchy   -> records built from mmodlib with the exe's pool/string/array functions, node skipped (BE9C40)
//     BoundingBox -> the 6 floats from mmodlib (x87 copy like B93310), node skipped
//     Resource    -> the exe (B7E970): meshes become D3D buffers, GeomMesh/ConvexObject physics objects
//     other       -> skipped, as the exe does
//   Fallback to the exe on any error: no load context, REPLACE turned off, file not readable through the VFS or not an
//   MMOD for mmodlib, root node (tag, size, unread bytes) not equal to the mmodlib root -> the exe's B7F430 runs
//   untouched. Inside the loop every exe node is checked against mmodlib's child k (tag bytes, payload size, unread
//   bytes, version word): from the first mismatch on, every node goes to the exe's own function (B7F100 / B93310).
//   With shadow=1 a difference found in a replaced load turns REPLACE off for the rest of the session.
//
// ini [mmodload]: shadow=0|1, replace=0|1, check_every=N, max_mb=48, log_diffs=20, log_names=8, report_s=30,
//   replace_off_on_diff=1, source=vfs|file, root= (game folder; empty = exe folder), vfs_dir=1, vfs_mpak=1, vfs_mpkg=1,
//   vfs_extra= (more *.mpak, e.g. the Steam packs), vfs_wait_ms=10000, ext_prefix=models/ (comma list).
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "capture_hook.h"   // MOD\migrate\mission\adapter32 (claude2 shadow_ai_load_new, merged by L)
#include "mmodload.h"
#include "mmodload_r64.h"   // [mmodload] remote64=1: parse + expectation on the 64-bit worker (logic-64 09/12)
#include <cstdio>
#include <cstring>
#include <memory>
#include <string>

namespace ultra::mmodload {
namespace {
static_assert(sizeof(void*) == 4, "mmodload hooks exe code: 32-bit DLL only");
using ::mmodload::Expect;
using ::mmodload::Report;
using ::mmodload::ExpItem;

const uint8_t kOrigLoad[7] = {0x6A, 0xFF, 0x68, 0xA4, 0x21, 0xCC, 0x00};   // B80720: push -1; push 0CC21A4h
const uint8_t kOrigRoot[6] = {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};         // B7F430: mov eax, fs:[0]
enum { SLOT_LOAD = 0 };

// structured node behind a handle cell (BEA250): +08 owner (reader; +64h = head word read by BE9A40),
// +10/+14 tag (len, char*), +1C payload size, +20 unread bytes (715BF0 tests it)
constexpr uint32_t kNodeOwner = 0x08, kNodeTagLen = 0x10, kNodeTag = 0x14, kNodeSize = 0x1C, kNodeRemain = 0x20, kOwnerHead = 0x64;

Targets g_t;
Config g_c;
::mmodload::Consts g_consts;
::mmodload::Source* g_src;    // lives for the whole process
bool g_installed;

volatile long g_calls, g_mmodCalls, g_fresh, g_hits, g_checked, g_diffFiles, g_diffs, g_skipped, g_noFile, g_big, g_notMmod,
    g_parseErr, g_sampledOut, g_pc24, g_pc53, g_otherCw, g_vtConf, g_lost, g_names, g_diffLines, g_skipLines, g_resolveLines,
    g_notReady, g_viaPrefix, g_fromPack, g_readFail, g_srcLogged;
volatile long g_rootCalls, g_replLoads, g_replHierC, g_replItems, g_replBoxes, g_exeRes, g_exeHier, g_exeBox, g_exeOther, g_fbOutside,
    g_fbOff, g_fbSource, g_fbRoot, g_fbMidway, g_fbAlloc, g_fbRepeat, g_replOff, g_replLines;
volatile long g_cat[::mmodload::CAT_N];
volatile long long g_exeUs, g_libUs;
volatile long g_lastReport, g_lastSeen, g_firstReport;
LARGE_INTEGER g_qpf;

long long NowUs() { LARGE_INTEGER t; QueryPerformanceCounter(&t); return t.QuadPart * 1000000 / g_qpf.QuadPart; }
template <class T> T& M(uint32_t a) { return *reinterpret_cast<T*>(uintptr_t(a)); }
uint32_t A(const void* p) { return uint32_t(uintptr_t(p)); }

// ------------------------------------------------------------------ per-thread load context (nested loads possible)
struct Ctx {
    uint32_t slotAddr;          // stack address of B80720's return address (stale-frame detection like capture_hook)
    uint32_t manager, factory;
    char name[260];
    bool nameOk;
    uint16_t cw;
    long long t0;
    mmod::File* file;           // parsed lazily (exit, or B7F430 in replace mode)
    Expect* exp;
    int state;                  // 0 not tried, 1 ok, 2 failed (reason counted)
    int rootCalls;
    bool replaced;              // REPLACE used mmodlib data in this load (shadow: a difference turns REPLACE off)
};
constexpr int kMaxCtx = 8;
thread_local Ctx t_ctx[kMaxCtx];
thread_local int t_n;

void FreeCtx(Ctx& c) {
    delete c.file;
    delete c.exp;
    c.file = nullptr;
    c.exp = nullptr;
}

bool EndsMmod(const char* s, size_t n) { return n >= 5 && _stricmp(s + n - 5, ".mmod") == 0; }

// its own counter: SKIP lines must not use up the DIFF lines
void SkipLine(const char* name, const char* why, unsigned long arg) {
    if (_InterlockedIncrement(&g_skipLines) <= g_c.logDiffs) Log("mmodload SKIP %s: %s (%lu)", name, why, arg);
}
void ReplLine(const char* fmt, const char* name, const char* what) {
    if (_InterlockedIncrement(&g_replLines) <= g_c.logDiffs) {
        char b[600];
        _snprintf_s(b, sizeof b, _TRUNCATE, fmt, name, what);
        Log("mmodload replace %s", b);
    }
}
void LogSourceOnce() {
    if (g_src && g_src->Ready() && _InterlockedCompareExchange(&g_srcLogged, 1, 0) == 0) Log("mmodload source %s", g_src->MountReport().c_str());
}

// read through the VFS + mmodlib parse + expectation; 1 ok, 2 failed (counted once per load)
int Ensure(Ctx& c) {
    if (c.state) return c.state;
    c.state = 2;
    if (!c.nameOk) { _InterlockedIncrement(&g_skipped); return 2; }
    mmod::Bytes b;
    const ::mmodload::SrcResult r = g_src->Load(c.name, uint64_t(g_c.maxMb) << 20, b);
    LogSourceOnce();
    switch (r.err) {
        case ::mmodload::SRC_OK: break;
        case ::mmodload::SRC_NOT_READY:
            SkipLine(c.name, "the VFS was not mounted in time, vfs_wait_ms", g_c.src.waitMs);
            _InterlockedIncrement(&g_notReady); _InterlockedIncrement(&g_skipped); return 2;
        case ::mmodload::SRC_NOT_FOUND:
            SkipLine(c.name, g_c.src.mode == 1 ? "no exe candidate name is in the VFS (name, prefix+name, prefix+base), last Windows error"
                                               : "no exe candidate name is a loose file, last Windows error", r.winErr);
            _InterlockedIncrement(&g_noFile); _InterlockedIncrement(&g_skipped); return 2;
        case ::mmodload::SRC_TOO_BIG:
            SkipLine(c.name, "larger than max_mb, bytes", (unsigned long)r.size);
            _InterlockedIncrement(&g_big); _InterlockedIncrement(&g_skipped); return 2;
        default:
            SkipLine(c.name, "read failed, bytes", (unsigned long)r.size);
            _InterlockedIncrement(&g_readFail); _InterlockedIncrement(&g_skipped); return 2;
    }
    if (r.cand > 0) {
        _InterlockedIncrement(&g_viaPrefix);
        if (_InterlockedIncrement(&g_resolveLines) <= g_c.logNames)
            Log("mmodload resolve '%s' -> '%s' (%s, %llu bytes)", c.name, r.resolved.c_str(),
                r.kind == 0 ? "mpak" : r.kind == 1 ? "mpkg" : r.kind == 2 ? "vfs dir" : "loose", (unsigned long long)r.size);
    }
    if (r.kind == 0 || r.kind == 1) _InterlockedIncrement(&g_fromPack);
    if (::ultra::mmodload64::On()) {   // logic-64 09/12: mmodlib parse + BuildExpect on the 64-bit worker; 0 = locally below
        c.exp = new Expect();
        const int rr = ::ultra::mmodload64::Remote(b.data(), b.size(), c.cw, g_consts, *c.exp);
        if (rr == 1) { c.state = 1; return 1; }
        if (rr == 2) {
            SkipLine(c.name, "not an MMOD chunk file (worker), bytes", (unsigned long)b.size());
            _InterlockedIncrement(&g_notMmod); _InterlockedIncrement(&g_skipped); return 2;
        }
        if (rr >= 3) {
            _InterlockedIncrement(&g_parseErr); _InterlockedIncrement(&g_skipped);
            if (_InterlockedIncrement(&g_skipLines) <= g_c.logDiffs) Log("mmodload SKIP %s: %s (worker)", c.name, rr == 3 ? c.exp->why.c_str() : "exception");
            return 2;
        }
        delete c.exp;
        c.exp = nullptr;
    }
    c.file = new mmod::File(mmod::parse(b));
    if (!c.file->chunked) {
        SkipLine(c.name, "not an MMOD chunk file, bytes", (unsigned long)b.size());
        _InterlockedIncrement(&g_notMmod);
        _InterlockedIncrement(&g_skipped);
        return 2;
    }
    c.exp = new Expect();
    if (!::mmodload::BuildExpect(*c.file, g_consts, c.cw, *c.exp)) {
        _InterlockedIncrement(&g_parseErr);
        _InterlockedIncrement(&g_skipped);
        if (_InterlockedIncrement(&g_skipLines) <= g_c.logDiffs) Log("mmodload SKIP %s: %s", c.name, c.exp->why.c_str());
        return 2;
    }
    c.state = 1;
    return 1;
}

void MaybeReport(bool force) {
    const long now = long(GetTickCount() / 1000);
    const long last = g_lastReport;
    // every counter that a load moves after its entry, so a line written in the middle of a load is followed by another one
    const long seen = g_calls + g_hits + g_checked + g_skipped + g_sampledOut + g_rootCalls + g_replLoads;
    if (!force && (now - last < g_c.reportS || seen == g_lastSeen)) return;
    if (!force && _InterlockedCompareExchange(&g_lastReport, now, last) != last) return;
    g_lastReport = now;
    g_lastSeen = seen;
    Log("mmodload: %ld calls, %ld differences, %ld skipped, pc53 %ld, other cw %ld (mmod %ld, fresh %ld, cache hits %ld, checked %ld, "
        "files with diff %ld [res %ld hier %ld box %ld class %ld read %ld], sampled out %ld, nofile %ld, notready %ld, readfail %ld, "
        "big %ld, notmmod %ld, odd %ld, via prefix %ld, packed %ld, vt conflicts %ld, lost %ld, exe %.1f ms, lib %.1f ms)",
        g_calls, g_diffs, g_skipped, g_pc53, g_otherCw, g_mmodCalls, g_fresh, g_hits, g_checked, g_diffFiles, g_cat[0], g_cat[1],
        g_cat[2], g_cat[3], g_cat[4], g_sampledOut, g_noFile, g_notReady, g_readFail, g_big, g_notMmod, g_parseErr, g_viaPrefix,
        g_fromPack, g_vtConf, g_lost + caphook::Lost(), g_exeUs / 1000.0, g_libUs / 1000.0);
    if (g_c.replace)
        Log("mmodload replace: %ld root calls, %ld loads from mmodlib (hierarchy %ld containers %ld items, root box %ld; exe: resource %ld, "
            "hierarchy %ld, box %ld, other %ld), fallback outside %ld off %ld source %ld root %ld midway %ld alloc %ld repeat %ld, %s",
            g_rootCalls, g_replLoads, g_replHierC, g_replItems, g_replBoxes, g_exeRes, g_exeHier, g_exeBox, g_exeOther, g_fbOutside, g_fbOff,
            g_fbSource, g_fbRoot, g_fbMidway, g_fbAlloc, g_fbRepeat, g_replOff ? "OFF for this session" : "on");
    ::ultra::mmodload64::Report();
}

// COMP line (L 09/12, MOD/native/COMP_LINE.md): counters only. replace: calls = loads from mmodlib, fallback = every fallback
// to the exe, bad = differences, mode off after a difference. shadow: calls = files checked, bad = differences.
void Comp(ultra::CompStats& s) {
    s.bad = g_diffs;
    if (g_c.replace) {
        s.calls = g_replLoads; s.fallback = (long long)g_fbOutside + g_fbOff + g_fbSource + g_fbRoot + g_fbMidway + g_fbAlloc + g_fbRepeat;
        s.mode = g_replOff ? "off" : "replace";
    } else { s.calls = g_checked; s.mode = "shadow"; }
    if (::ultra::mmodload64::On() && !g_replOff) {   // remote64: calls = files built by the worker, fallback += built locally
        long long rem = 0, loc = 0;
        ::ultra::mmodload64::Counters(rem, loc);
        s.calls = rem; s.fallback += loc; s.mode = "remote64";
    }
}

// the hook only runs on loads: without this thread the totals after the last load of a mission would never be written
DWORD WINAPI ReportThread(void*) {
    for (;;) {
        Sleep(DWORD(g_c.reportS) * 1000);
        LogSourceOnce();
        MaybeReport(false);
    }
}

// ------------------------------------------------------------------ B80720 entry / exit
bool OnLoadEntry(int, caphook::Regs* r) {
    _InterlockedIncrement(&g_calls);
    const uint16_t cw = caphook::SavedCw(r);
    const unsigned pc = (cw >> 8) & 3;
    if (pc == 0) _InterlockedIncrement(&g_pc24);
    else if (pc == 2) _InterlockedIncrement(&g_pc53);
    else _InterlockedIncrement(&g_otherCw);
    uint32_t* st = caphook::EntryStack(r);
    const uint32_t slotAddr = uint32_t(uintptr_t(st));
    while (t_n > 0 && t_ctx[t_n - 1].slotAddr <= slotAddr) FreeCtx(t_ctx[--t_n]);   // an exception unwound past them
    bool ok = true;
    const uint32_t hdr = st[1];
    const uint32_t len = caphook::RU(hdr, &ok), data = caphook::RU(hdr + 4, &ok);
    char name[260] = {};
    const bool nameOk = ok && len < sizeof name && caphook::SafeCopy(name, data, len);
    if (nameOk) name[len] = 0;
    if (nameOk && _InterlockedIncrement(&g_names) <= g_c.logNames)
        Log("mmodload name: '%s' (len %u, manager %08X, factory %08X, cw %04X)", name, len, r->ecx, st[2], cw);
    if (!nameOk || !EndsMmod(name, len)) return false;   // not an .mmod: the exe runs alone, no exit hook
    _InterlockedIncrement(&g_mmodCalls);
    if (t_n >= kMaxCtx) { _InterlockedIncrement(&g_lost); return false; }
    Ctx& c = t_ctx[t_n++];
    c = Ctx{};
    c.slotAddr = slotAddr;
    c.manager = r->ecx;
    c.factory = st[2];
    memcpy(c.name, name, sizeof name);
    c.nameOk = true;
    c.cw = cw;
    c.t0 = NowUs();
    caphook::SetUser(uint32_t(t_n - 1), slotAddr);
    return true;
}

void OnLoadExit(int, caphook::Regs* r) {
    const int idx = int(caphook::User(0));
    const uint32_t slot = caphook::User(1);
    if (idx < 0 || idx >= t_n || t_ctx[idx].slotAddr != slot) { _InterlockedIncrement(&g_lost); return; }
    while (t_n > idx + 1) FreeCtx(t_ctx[--t_n]);
    Ctx& c = t_ctx[idx];
    struct Pop { Ctx& c; ~Pop() { FreeCtx(c); --t_n; } } pop{c};
    const long long t1 = NowUs();
    bool ok = true;
    const uint32_t res = r->eax;
    const bool fresh = c.factory != 0 && caphook::RU(c.manager + ::mmodload::kMgrFactory, &ok) == 0 && ok;
    if (!fresh) { _InterlockedIncrement(&g_hits); MaybeReport(false); return; }
    const long n = _InterlockedIncrement(&g_fresh);
    InterlockedExchangeAdd64(&g_exeUs, t1 - c.t0);
    if (!g_c.shadow) { MaybeReport(false); return; }   // replace without shadow: no compare (and no off switch)
    if (g_c.checkEvery > 1 && (n - 1) % g_c.checkEvery != 0 && c.state == 0) { _InterlockedIncrement(&g_sampledOut); MaybeReport(false); return; }
    try {
        if (Ensure(c) == 1) {
            Report rep;
            rep.maxLines = 4;
            ::mmodload::Compare(res, *c.exp, g_t.layout, rep);
            _InterlockedIncrement(&g_checked);
            if (rep.vtConflicts) _InterlockedExchangeAdd(&g_vtConf, long(rep.vtConflicts));
            if (rep.total()) {
                _InterlockedIncrement(&g_diffFiles);
                _InterlockedExchangeAdd(&g_diffs, long(rep.total()));
                for (int k = 0; k < ::mmodload::CAT_N; ++k) _InterlockedExchangeAdd(&g_cat[k], long(rep.diffs[k]));
                for (const std::string& s : rep.lines)
                    if (_InterlockedIncrement(&g_diffLines) <= g_c.logDiffs) Log("mmodload DIFF %s: %s", c.name, s.c_str());
                if (c.replaced && g_c.replaceOffOnDiff && _InterlockedCompareExchange(&g_replOff, 1, 0) == 0)
                    Log("mmodload replace: a difference in a replaced load (%s): REPLACE is OFF for the rest of this session", c.name);
            }
        }
    } catch (...) {
        _InterlockedIncrement(&g_parseErr);
        _InterlockedIncrement(&g_skipped);
    }
    InterlockedExchangeAdd64(&g_libUs, NowUs() - t1);
    MaybeReport(g_checked > 0 && _InterlockedCompareExchange(&g_firstReport, 1, 0) == 0);   // first compare: one line at once
}

// ------------------------------------------------------------------ REPLACE: B7F430
// exe calls (thiscall == __fastcall with a dummy EDX; the callee pops its stack arguments)
using FnV = void(__fastcall*)(uint32_t ecx, uint32_t edx);                                  // no stack args, plain RET
using FnHas = uint32_t(__fastcall*)(uint32_t ecx, uint32_t edx);                            // AL
using FnCell = void(__fastcall*)(uint32_t ecx, uint32_t edx, uint32_t arg);                 // RET 4
using FnBox = void(__fastcall*)(uint32_t cellAddr, float* dst);                             // ECX, EDX, RET
using FnAlloc = uint32_t(__fastcall*)(uint32_t ecx, uint32_t edx);                          // B87A90
using FnResize = void(__fastcall*)(uint32_t hdr, uint32_t edx, uint32_t len, uint32_t keep); // RET 8
using FnReserve = void(__fastcall*)(uint32_t hdr, uint32_t edx, int32_t cap);                // RET 4
using FnAppend = void(__fastcall*)(uint32_t res, uint32_t edx, uint32_t rec);                // RET 4

uint8_t* g_rootTramp;
struct RR { uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax, eflags, ret, arg; };   // pushad image + pushfd + call frame

// one record exactly like B7EB90 would leave it (defaults B7EBCA..B7EC17, then the final field values)
bool BuildRecord(const ExpItem& x, uint32_t manager) {
    const uint32_t rec = reinterpret_cast<FnAlloc>(uintptr_t(g_t.poolAlloc))(0x84, 0);
    if (!rec) return false;
    using namespace ::mmodload;
    M<int32_t>(rec + kRecParent) = -1;
    M<uint32_t>(rec + kRecNameLen) = 0;
    M<uint32_t>(rec + kRecNameData) = 0;
    M<uint32_t>(rec + kRecResData) = 0;
    M<uint32_t>(rec + kRecResCount) = 0;
    M<uint32_t>(rec + kRecResCap) = 0;
    M<uint32_t>(rec + kRecFlags) = 0;
    M<int32_t>(rec + kRecParent) = x.parent;
    if (x.hasName) {
        reinterpret_cast<FnResize>(uintptr_t(g_t.strResize))(rec + kRecNameLen, 0, uint32_t(x.name.size()), 1);
        if (!x.name.empty() && M<uint32_t>(rec + kRecNameData))
            memcpy(reinterpret_cast<void*>(uintptr_t(M<uint32_t>(rec + kRecNameData))), x.name.data(), M<uint32_t>(rec + kRecNameLen));
    }
    if (x.hasMatrix) memcpy(reinterpret_cast<void*>(uintptr_t(rec + kRecMatrix)), x.matrix, 64);
    for (uint32_t v : x.res) {                                     // B7ECAE..B7ECDE
        const uint32_t cnt = M<uint32_t>(rec + kRecResCount), cap = M<uint32_t>(rec + kRecResCap);
        if (cnt == cap) {
            int32_t nc = int32_t(cap) + 4;
            if (nc <= 8) nc = 8;
            reinterpret_cast<FnReserve>(uintptr_t(g_t.reserve))(rec + kRecResData, 0, nc);
        }
        const uint32_t p = M<uint32_t>(rec + kRecResData) + 4 * M<uint32_t>(rec + kRecResCount);
        if (p) M<uint32_t>(p) = v;
        M<uint32_t>(rec + kRecResCount) += 1;
    }
    M<uint32_t>(rec + kRecFlags) = x.flags;
    memcpy(reinterpret_cast<void*>(uintptr_t(rec + kRecSphere)), x.sphere, 16);
    memcpy(reinterpret_cast<void*>(uintptr_t(rec + kRecBox)), x.box, 24);
    reinterpret_cast<FnAppend>(uintptr_t(g_t.append))(M<uint32_t>(manager + kMgrResource), 0, rec);   // B7EE70..B7EE78
    return true;
}

// B7F56C..B7F578: every child cell is released, also when an exe function throws (B7F430's unwind state 0 does the same)
struct CellGuard {
    uint32_t cell = 0;
    ~CellGuard() { reinterpret_cast<FnV>(uintptr_t(g_t.release))(A(&cell), 0); }
};

// tag of a node: the exe compares the NUL-terminated tag string with _stricmp (BF7FBF); a NULL tag matches nothing
bool NodeTag(uint32_t node, char* out, size_t cap, uint32_t& len) {
    bool ok = true;
    len = caphook::RU(node + kNodeTagLen, &ok);
    const uint32_t p = caphook::RU(node + kNodeTag, &ok);
    out[0] = 0;
    if (!ok || !p) return false;
    const uint32_t n = len < cap - 1 ? len : uint32_t(cap - 1);
    if (!caphook::SafeCopy(out, p, n)) return false;
    out[n] = 0;
    return true;
}

// the B7F430 loop, deciding per node (see the file header). Exe calls are not wrapped in try: an exe exception unwinds
// through here (CellGuard releases the child) to B80720's handler, as it would through B7F430.
void RunRoot(Ctx& c, uint32_t manager, uint32_t cellPtr) {
    using namespace ::mmodload;
    const Expect& e = *c.exp;
    const uint32_t ctl = M<uint32_t>(g_t.loadCtl);
    {
        const uint32_t fn = M<uint32_t>(M<uint32_t>(ctl) + 0x50);   // B7F44C..B7F457 (EDX = the target, as in the exe)
        reinterpret_cast<FnV>(uintptr_t(fn))(ctl, fn);
    }
    reinterpret_cast<FnV>(uintptr_t(g_t.readHead))(cellPtr, 0);   // B7F45F: version word -> [owner+64h]
    bool lib = true;
    {
        bool ok = true;
        const uint32_t node = caphook::RU(cellPtr, &ok);
        const uint32_t owner = ok ? caphook::RU(node + kNodeOwner, &ok) : 0;
        const uint32_t ver = ok && owner ? caphook::RU(owner + kOwnerHead, &ok) : 0;
        if (!ok || !owner || ver != e.version) {
            lib = false;
            _InterlockedIncrement(&g_fbMidway);
            ReplLine("%s: version word of the exe stream is not mmodlib's (%s): exe from here", c.name, "head");
        }
    }
    size_t k = 0;
    bool used = false;
    while (uint8_t(reinterpret_cast<FnHas>(uintptr_t(g_t.hasRem))(cellPtr, 0))) {   // B7F466 / B7F57F
        CellGuard g;
        reinterpret_cast<FnCell>(uintptr_t(g_t.child))(cellPtr, 0, A(&g.cell));     // B7F47A
        char tag[96];
        uint32_t tlen = 0;
        const bool hasTag = g.cell && NodeTag(g.cell, tag, sizeof tag, tlen);
        int kind = KID_OTHER;
        if (hasTag) {
            if (_stricmp(tag, "Resource") == 0) kind = KID_RESOURCE;
            else if (_stricmp(tag, "Hierarchy") == 0) kind = KID_HIERARCHY;
            else if (_stricmp(tag, "BoundingBox") == 0) kind = KID_BOX;
        }
        if (lib) {
            bool ok = true;
            const uint32_t sz = g.cell ? caphook::RU(g.cell + kNodeSize, &ok) : 0, rem = g.cell ? caphook::RU(g.cell + kNodeRemain, &ok) : 0;
            const bool same = ok && hasTag && k < e.kids.size() && tlen == e.kids[k].name.size() && tlen < sizeof tag &&
                              memcmp(tag, e.kids[k].name.data(), tlen) == 0 && sz == e.kids[k].size && rem == sz;
            if (!same) {
                lib = false;
                _InterlockedIncrement(&g_fbMidway);
                ReplLine("%s: root node '%s' differs from mmodlib's (tag/size): exe from here", c.name, hasTag ? tag : "?");
            }
        }
        switch (kind) {
            case KID_RESOURCE:                                                   // B7F4A9..B7F4B0
                reinterpret_cast<FnCell>(uintptr_t(g_t.resParse))(manager, 0, A(&g.cell));
                _InterlockedIncrement(&g_exeRes);
                break;
            case KID_HIERARCHY:
                if (lib && e.kids[k].hier >= 0 && size_t(e.kids[k].hier) < e.hier.size()) {
                    reinterpret_cast<FnV>(uintptr_t(g_t.skip))(A(&g.cell), 0);   // consumed like an unknown tag (B7F563)
                    long n = 0;
                    for (const ExpItem& x : e.hier[size_t(e.kids[k].hier)]) {
                        if (!BuildRecord(x, manager)) {
                            _InterlockedIncrement(&g_fbAlloc);
                            ReplLine("%s: %s", c.name, "hierarchy slot allocation failed (the exe would have crashed here)");
                            break;
                        }
                        ++n;
                    }
                    _InterlockedIncrement(&g_replHierC);
                    _InterlockedExchangeAdd(&g_replItems, n);
                    used = true;
                } else {
                    reinterpret_cast<FnCell>(uintptr_t(g_t.hier))(manager, 0, A(&g.cell));   // B7F4DC..B7F4E3
                    _InterlockedIncrement(&g_exeHier);
                }
                break;
            case KID_BOX: {
                float box[6];
                if (lib && e.kids[k].boxOk) {
                    memcpy(box, e.kids[k].box, sizeof box);
                    reinterpret_cast<FnV>(uintptr_t(g_t.skip))(A(&g.cell), 0);
                    _InterlockedIncrement(&g_replBoxes);
                    used = true;
                } else {
                    reinterpret_cast<FnBox>(uintptr_t(g_t.boxRead))(A(&g.cell), box);   // B7F50F..B7F517
                    _InterlockedIncrement(&g_exeBox);
                }
                memcpy(reinterpret_cast<void*>(uintptr_t(M<uint32_t>(manager + kMgrResource) + kResBox)), box, sizeof box);   // B7F51C..B7F55C
                break;
            }
            default:
                reinterpret_cast<FnV>(uintptr_t(g_t.skip))(A(&g.cell), 0);       // B7F563
                _InterlockedIncrement(&g_exeOther);
                break;
        }
        ++k;
    }
    {
        const uint32_t fn = M<uint32_t>(M<uint32_t>(ctl) + 0x54);   // B7F58C..B7F597
        reinterpret_cast<FnV>(uintptr_t(fn))(ctl, fn);
    }
    c.replaced = used;
    if (used) _InterlockedIncrement(&g_replLoads);
}

// 0 = the exe's B7F430 runs (trampoline), 1 = done here (stub returns RET 4)
int RootDecide(uint8_t* base) {
    RR* rr = reinterpret_cast<RR*>(base + 236);
    const uint32_t manager = rr->ecx, cellPtr = rr->arg;
    _InterlockedIncrement(&g_rootCalls);
    Ctx* c = (t_n > 0 && t_ctx[t_n - 1].manager == manager) ? &t_ctx[t_n - 1] : nullptr;
    if (!c) { _InterlockedIncrement(&g_fbOutside); return 0; }              // not inside an .mmod load of this manager
    if (c->rootCalls++) { _InterlockedIncrement(&g_fbRepeat); return 0; }   // B80720 calls B7F430 once per load
    if (g_replOff) { _InterlockedIncrement(&g_fbOff); return 0; }
    int st = 2;
    try { st = Ensure(*c); } catch (...) { st = 2; }
    if (st != 1) { _InterlockedIncrement(&g_fbSource); return 0; }
    // the exe's root node must be the file mmodlib read: tag, payload size, nothing read yet
    bool ok = true;
    const uint32_t node = caphook::RU(cellPtr, &ok);
    char tag[16];
    uint32_t tlen = 0;
    const bool hasTag = ok && node && NodeTag(node, tag, sizeof tag, tlen);
    const uint32_t sz = hasTag ? caphook::RU(node + kNodeSize, &ok) : 0, rem = hasTag ? caphook::RU(node + kNodeRemain, &ok) : 0;
    const Expect& e = *c->exp;
    if (!ok || !hasTag || tlen != e.rootName.size() || tlen >= sizeof tag || memcmp(tag, e.rootName.data(), tlen) != 0 ||
        sz != e.rootSize || rem != sz) {
        _InterlockedIncrement(&g_fbRoot);
        char what[96];
        _snprintf_s(what, sizeof what, _TRUNCATE, "exe size %u unread %u, mmodlib %llu", sz, rem, (unsigned long long)e.rootSize);
        ReplLine("%s: the exe's root node is not the file read through the VFS (%s): exe parses", c->name, what);
        return 0;
    }
    RunRoot(*c, manager, cellPtr);
    return 1;
}

extern "C" int __cdecl mmodload_RootC(uint8_t* base) { return RootDecide(base); }

__declspec(naked) void mmodload_RootStub() {
    __asm {
        pushfd
        pushad
        sub esp, 236
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        fnsave [esp + 128]
        fldcw word ptr [esp + 128]       // review fix: fnsave leaves CW = 0x37F (PC64); the exe calls in RunRoot must run under the caller's PC24/PC53
        mov eax, esp
        push eax
        call mmodload_RootC
        add esp, 4
        mov [esp + 236 + 28], eax        // decision into the saved EAX (dead at B7F430 entry: mov eax, fs:[0])
        frstor [esp + 128]
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 236
        popad
        test eax, eax
        jnz handled
        popfd
        jmp dword ptr [g_rootTramp]
    handled:
        popfd
        ret 4                           // B7F5A9; EAX is dead (B808CA reloads it)
    }
}

bool InstallRoot(char* why, size_t cap) {
    uint8_t* at = reinterpret_cast<uint8_t*>(g_t.root);
    if (memcmp(at, kOrigRoot, sizeof kOrigRoot) != 0) { _snprintf_s(why, cap, _TRUNCATE, "bytes at %08X differ", unsigned(g_t.root)); return false; }
    uint8_t* tr = static_cast<uint8_t*>(VirtualAlloc(nullptr, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    if (!tr) { _snprintf_s(why, cap, _TRUNCATE, "VirtualAlloc failed"); return false; }
    memcpy(tr, kOrigRoot, 6);                       // position independent (fs:[0])
    tr[6] = 0xE9;
    const int32_t back = int32_t((g_t.root + 6) - (uintptr_t(tr) + 11));
    memcpy(tr + 7, &back, 4);
    g_rootTramp = tr;
    DWORD old;
    if (!VirtualProtect(at, 6, PAGE_EXECUTE_READWRITE, &old)) { _snprintf_s(why, cap, _TRUNCATE, "VirtualProtect failed"); return false; }
    at[0] = 0xE9;
    const int32_t rel = int32_t(uintptr_t(&mmodload_RootStub) - (g_t.root + 5));
    memcpy(at + 1, &rel, 4);
    at[5] = 0x90;
    VirtualProtect(at, 6, old, &old);
    FlushInstructionCache(GetCurrentProcess(), at, 6);
    return true;
}

std::wstring ExeFolder(std::wstring* exe) {
    wchar_t p[MAX_PATH];
    const DWORD n = GetModuleFileNameW(nullptr, p, MAX_PATH);
    std::wstring s(p, n);
    if (exe) *exe = s;
    const size_t k = s.find_last_of(L"\\/");
    return k == std::wstring::npos ? std::wstring(L".") : s.substr(0, k);
}
std::wstring WidenA(const char* s) {
    std::wstring w(strlen(s) + 1, L'\0');
    const int n = MultiByteToWideChar(CP_ACP, 0, s, int(strlen(s)), &w[0], int(w.size()));
    w.resize(n > 0 ? size_t(n) : 0);
    return w;
}
void TrimValue(char* v) {   // GetPrivateProfileString keeps a trailing "; comment" and blanks
    if (char* sc = strchr(v, ';')) *sc = 0;
    for (size_t n = strlen(v); n && (v[n - 1] == ' ' || v[n - 1] == '\t' || v[n - 1] == '\\'); --n) v[n - 1] = 0;
}
}  // namespace

bool InstallWith(const Targets& t, const Config& c) {
    if (g_installed) return true;
    g_t = t;
    g_c = c;
    if (g_c.checkEvery < 1) g_c.checkEvery = 1;
    if (g_c.reportS < 1) g_c.reportS = 1;
    if (g_c.src.root.empty()) g_c.src.root = ExeFolder(g_c.src.exePath.empty() ? &g_c.src.exePath : nullptr);
    if (g_c.src.exePath.empty()) ExeFolder(&g_c.src.exePath);
    QueryPerformanceFrequency(&g_qpf);
    g_lastReport = long(GetTickCount() / 1000);
    bool ok = true;
    uint32_t lo = caphook::RU(t.layout.cLoAddr, &ok), hi = caphook::RU(t.layout.cHiAddr, &ok);
    memcpy(&g_consts.lo, &lo, 4);
    memcpy(&g_consts.hi, &hi, 4);
    if (!ok || g_consts.lo != -1e10f || g_consts.hi != 1e10f) Log("mmodload: default constants %08X %08X unexpected (using them anyway)", lo, hi);
    char why[160] = {};
    if (!caphook::Install(SLOT_LOAD, t.load, kOrigLoad, sizeof kOrigLoad, 8, OnLoadEntry, OnLoadExit, why, sizeof why)) {
        Log("mmodload: NOT installed: %s", why);
        return false;
    }
    g_installed = true;
    g_src = new ::mmodload::Source();
    g_src->Configure(g_c.src);
    g_src->Start();   // vfs: background mount
    RegisterCalls("mmodload", t.load, "load", &g_calls);
    Log("mmodload: hooked %08X (shadow=%d replace=%d check_every=%d max_mb=%d source=%s)", unsigned(t.load), g_c.shadow, g_c.replace,
        g_c.checkEvery, g_c.maxMb, g_c.src.mode == 1 ? "vfs" : "file");
    if (g_c.replace) {
        if (InstallRoot(why, sizeof why)) {
            RegisterCalls("mmodload", t.root, "root dispatch", &g_rootCalls);
            Log("mmodload: REPLACE hooked %08X (root dispatch: hierarchy + root box from mmodlib, resources by the exe)", unsigned(t.root));
        } else { Log("mmodload: REPLACE not installed: %s", why); g_c.replace = 0; }
    }
    ::ultra::mmodload64::Init();
    ultra::CompRegister("mmodload", ::ultra::mmodload64::On() ? "remote64" : g_c.replace ? "replace" : "shadow", &Comp);
    if (HANDLE th = CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr)) CloseHandle(th);
    return true;
}

void Install() {
    Config c;
    c.shadow = IniInt("mmodload", "shadow", 0);
    c.replace = IniInt("mmodload", "replace", 0);
    if (!c.shadow && !c.replace) return;
    c.checkEvery = IniInt("mmodload", "check_every", 1);
    c.maxMb = IniInt("mmodload", "max_mb", 48);
    c.logDiffs = IniInt("mmodload", "log_diffs", 20);
    c.logNames = IniInt("mmodload", "log_names", 8);
    c.reportS = IniInt("mmodload", "report_s", 30);
    c.replaceOffOnDiff = IniInt("mmodload", "replace_off_on_diff", 1);
    char v[520];
    IniString("mmodload", "source", "vfs", v, sizeof v);
    TrimValue(v);
    c.src.mode = _stricmp(v, "file") == 0 ? 0 : 1;
    IniString("mmodload", "root", "", v, sizeof v);
    TrimValue(v);
    if (v[0]) c.src.root = WidenA(v);
    c.src.mountDir = IniInt("mmodload", "vfs_dir", 1);
    c.src.mountMpak = IniInt("mmodload", "vfs_mpak", 1);
    c.src.mountMpkg = IniInt("mmodload", "vfs_mpkg", 1);
    c.src.waitMs = uint32_t(IniInt("mmodload", "vfs_wait_ms", 10000));
    IniString("mmodload", "vfs_extra", "", v, sizeof v);
    TrimValue(v);
    if (v[0]) c.src.extraMpak = WidenA(v);
    IniString("mmodload", "ext_prefix", "models/", v, sizeof v);
    TrimValue(v);
    c.src.prefixes.clear();
    for (char* p = strtok(v, ","); p; p = strtok(nullptr, ",")) {
        while (*p == ' ') ++p;
        std::string s = p;
        while (!s.empty() && s.back() == ' ') s.pop_back();
        if (s.empty()) continue;
        if (s.back() != '/' && s.back() != '\\') s += '/';
        c.src.prefixes.push_back(s);
    }
    InstallWith(Targets{}, c);
}

void ReportNow() { LogSourceOnce(); MaybeReport(true); }
bool SourceReady(uint32_t waitMs) { return g_src && g_src->WaitReady(waitMs); }
void ResetOffForTest() { _InterlockedExchange(&g_replOff, 0); }

Totals GetTotals() {
    Totals t{};
    t.calls = g_calls; t.mmodCalls = g_mmodCalls; t.fresh = g_fresh; t.hits = g_hits; t.checked = g_checked; t.diffFiles = g_diffFiles;
    t.diffs = g_diffs; t.skipped = g_skipped; t.noFile = g_noFile; t.big = g_big; t.notMmod = g_notMmod; t.parseErr = g_parseErr;
    t.sampledOut = g_sampledOut; t.pc24 = g_pc24; t.pc53 = g_pc53; t.otherCw = g_otherCw; t.vtConflicts = g_vtConf;
    t.lost = g_lost + caphook::Lost();
    t.notReady = g_notReady; t.viaPrefix = g_viaPrefix; t.fromPack = g_fromPack; t.readFail = g_readFail;
    t.rootCalls = g_rootCalls; t.replacedLoads = g_replLoads; t.replHierContainers = g_replHierC; t.replItems = g_replItems;
    t.replBoxes = g_replBoxes; t.exeResource = g_exeRes; t.exeHier = g_exeHier; t.exeBox = g_exeBox; t.exeOther = g_exeOther;
    t.fbOutside = g_fbOutside; t.fbOff = g_fbOff; t.fbSource = g_fbSource; t.fbRoot = g_fbRoot; t.fbMidway = g_fbMidway;
    t.fbAlloc = g_fbAlloc; t.fbRepeat = g_fbRepeat; t.replOff = g_replOff;
    for (int k = 0; k < ::mmodload::CAT_N; ++k) t.cat[k] = g_cat[k];
    t.exeMs = g_exeUs / 1000.0;
    t.libMs = g_libUs / 1000.0;
    return t;
}

}  // namespace ultra::mmodload
