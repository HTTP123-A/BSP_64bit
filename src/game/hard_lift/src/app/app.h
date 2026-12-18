// app.h - hard_lift group app (namespace hl::app): application frame / job pool / startup tail / localization table
// parser. claude3 lift_hard_1211, 11/12/2026. CHUA THU trong game.
// Ports follow bsp_vanilla.exe instruction order: same child calls (same ECX / args / order), same memory writes.
// Every child stays in the exe (call_v / call_i / e.call with literal targets; virtual calls through vfn()).
#pragma once
#include "hl_core.h"
namespace hl {
namespace app {

// IAT call (stdcall Win32 import): target read from the IAT slot (harness: HStub code written there).
template <class E> inline u32 iat(E& e, u32 slot, u32 ecx, std::initializer_list<u32> a) {
    return e.call(e.r32(slot), ecx, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E> inline u32 vcall(E& e, u32 obj, u32 off, std::initializer_list<u32> a, int kind = RET_EAX) {
    return e.call(vfn(e, obj, off), obj, a.begin(), (int)a.size(), kind, e.r32(obj)).eax;
}

// ---------------------------------------------------------------------------------------------------------------
// 64-bit (EDX:EAX) results of virtual calls (stream size / position in 00AA0020). The Env API returns EAX only:
//  * Game32EnvT: own copy of callx that also keeps EDX (below).
//  * HarnessEnv: the harness stub of such a child is declared kind 'st0' and its exe stub code is replaced by
//    `mov eax,[slot+4]; mov edx,[slot+8]; ret` (test/cases_app.py stub64): EDX = low dword of the stub's ST0 double,
//    so the C++ side takes EDX from the low 32 bits of CallRet::st0. Harness-only encoding, never used in the game.
//  * any other Env (native64 Legacy32 later) must provide e.call64(target, ecx, args, n, edx) -> u64.
template <class E> inline u64 call64(E& e, u32 t, u32 ecx, const u32* a, int n, u32 edx_in) {
    return e.call64(t, ecx, a, n, edx_in);
}
inline u64 call64(HarnessEnv& e, u32 t, u32 ecx, const u32* a, int n, u32 edx_in) {
    CallRet r = e.call(t, ecx, a, n, RET_ST0, edx_in);
    u64 b;
    std::memcpy(&b, &r.st0, 8);
    return ((u64)(u32)b << 32) | r.eax;
}
#if defined(_M_IX86)
template <u32 K> inline u64 call64(Game32EnvT<K>& e, u32 t, u32 ecx_, const u32* args, int n, u32 edx_in) {
    (void)e;
    u32 lo = 0, hi = 0, tgt = t, gc = ecx_, gd = edx_in, saved = 0;
    __asm {
        sub esp, 128
        movups xmmword ptr [esp], xmm0
        movups xmmword ptr [esp + 16], xmm1
        movups xmmword ptr [esp + 32], xmm2
        movups xmmword ptr [esp + 48], xmm3
        movups xmmword ptr [esp + 64], xmm4
        movups xmmword ptr [esp + 80], xmm5
        movups xmmword ptr [esp + 96], xmm6
        movups xmmword ptr [esp + 112], xmm7
        mov saved, esp
        mov ecx, n
        mov edx, args
    lp:
        test ecx, ecx
        jz go
        dec ecx
        push dword ptr [edx + ecx * 4]
        jmp lp
    go:
        mov ecx, gc
        mov edx, gd
        call tgt
        mov esp, saved
        mov lo, eax
        mov hi, edx
        movups xmm0, xmmword ptr [esp]
        movups xmm1, xmmword ptr [esp + 16]
        movups xmm2, xmmword ptr [esp + 32]
        movups xmm3, xmmword ptr [esp + 48]
        movups xmm4, xmmword ptr [esp + 64]
        movups xmm5, xmmword ptr [esp + 80]
        movups xmm6, xmmword ptr [esp + 96]
        movups xmm7, xmmword ptr [esp + 112]
        add esp, 128
    }
    return ((u64)hi << 32) | lo;
}
#endif
// virtual 64-bit getter without args (EDX at the call = vtable pointer, like the exe `mov edx,[obj]`)
template <class E> inline u64 vcall64(E& e, u32 obj, u32 off) {
    return call64(e, vfn(e, obj, off), obj, nullptr, 0, e.r32(obj));
}

// ---------------------------------------------------------------------------------------------------------------
// 00737A50 BSP_Application_RunFrame (thiscall ECX = application, ret 0). EH frame only (no unwind actions).
// Profiler counter [0x109D014] seeded once from the static byte quad 0xE1AE94 (guard bit 0 of dword 0xE1AE98),
// Begin/EndCounter around: escape-key flag self+0x19 (InputAction 0xE unless game mode 1/2/4), [0x1090AB0] vfn+8 then
// vfn+0x1C -> {i64 ticks, i64 freq} -> Game_OnMove(self+0x14, (float)(ticks / freq)), clear self+0x18,
// [0x109CF04]+0x181 = 1 when byte 0xE1AE75 set, VFS tick, loading queue update, profiler EndFrame.
// fild/fdiv/fstp dword: one division of exact int64 values rounded to float (PC24: one rounding; here double then
// float = <= 1 ULP away; PC53 the same double rounding as the exe). Returns EAX of EndFrame (the exe leaves it).
template <class E>
u32 run_frame_737a50(E& e, u32 self) {
    if (!(e.r8(0xE1AE98) & 1u)) {
        e.w32(0xE1AE98, e.r32(0xE1AE98) | 1u);
        e.w8(0xE1AE96, 0);
        e.w8(0xE1AE95, 0);
        e.w8(0xE1AE94, 0);
        e.w8(0xE1AE97, 0xFF);
    }
    const u32 id = e.r32(0x109D014);
    u32 p = call_i(e, 0x4C1DD0, self, {});              // Profiler_GetInstance
    e.w32(e.r32(p + 0x24) + id * 4u, e.r32(0xE1AE94));
    p = call_i(e, 0x4C1DD0, self, {});
    call_v(e, 0xBE3640, p, {id});                         // BeginCounter
    if (e.r8(self + 0x19)) e.w8(self + 0x19, 0);
    u32 g = e.r32(0xE188A8);
    u32 m = e.r32(g + 0x5D4);
    if (m != 1 && m != 2 && m != 4) {
        if ((u8)call_i(e, 0x4C43C0, g, {0xE})) e.w8(self + 0x19, 1);   // InputAction_WasPressedThisFrame(0xE)
    }
    u32 o = e.r32(0x1090AB0);
    vcall(e, o, 8, {}, RET_VOID);
    o = e.r32(0x1090AB0);
    const u32 q = vcall(e, o, 0x1C, {});
    const double a = (double)(i64)e.r64(q), b = (double)(i64)e.r64(q + 8);
    const float f = (float)(a / b);
    call_v(e, 0x4E4A40, e.r32(self + 0x14), {bitsf(f)});   // Game_OnMove(float)
    if (e.r8(self + 0x18)) e.w8(self + 0x18, 0);
    g = e.r32(0xE188A8);
    m = e.r32(g + 0x5D4);                                  // both branches of the exe do the same
    (void)m;
    if (e.r8(0xE1AE75)) e.w8(e.r32(0x109CF04) + 0x181, 1);
    call_v(e, 0xBDB0B0, e.r32(0x109CEEC), {});           // VFS_TickProviders
    const u32 lq = call_i(e, 0x4FDE20, self, {});         // LoadingQueue_GetInstance
    call_v(e, 0x509190, lq, {});                          // LoadingQueue_Update
    p = call_i(e, 0x4C1DD0, self, {});
    call_v(e, 0xBE3660, p, {id});                         // EndCounter
    p = call_i(e, 0x4C1DD0, self, {});
    return call_i(e, 0xBE34D0, p, {});                    // EndFrame
}

// ---------------------------------------------------------------------------------------------------------------
// 00BE3150 BSP_FrameJobPool_Dispatch (thiscall, ret 4; arg = bool byte "threaded").
// JobScope_Enter (EnterCriticalSection 0x109DBE4), busy = 1; threaded: WakeWorkers then SetEvent(events[i]) for
// i < [self+0x14] (IAT 0xCE22CC read once, count / array re-read every iteration); else jobs[i]->vfn4() inline.
// DrainAndWait, busy = 0 (BEFORE Leave), JobScope_Leave. Same order of Win32 calls as the exe. EAX = Leave's EAX.
template <class E>
u32 dispatch_be3150(E& e, u32 self, u32 a0) {
    call_v(e, 0xBF2CE0, self, {});                        // FrameJobScope_Enter
    e.w32(self + 0x18, 1);
    if ((u8)a0) {
        call_v(e, 0xBE3110, self, {});                    // WakeWorkers
        if ((i32)e.r32(self + 0x14) > 0) {
            const u32 se = e.r32(0xCE22CC);               // SetEvent
            i32 i = 0;
            do {
                const u32 arr = e.r32(self + 4);
                const u32 ev = e.r32(arr + (u32)i * 4u);
                e.call(se, arr, &ev, 1, RET_EAX);
                ++i;
            } while (i < (i32)e.r32(self + 0x14));
        }
    } else {
        for (i32 i = 0; i < (i32)e.r32(self + 0x14); ++i) {
            const u32 job = e.r32(e.r32(self + 0x10) + (u32)i * 4u);
            vcall(e, job, 4, {}, RET_VOID);
        }
    }
    call_v(e, 0xBE2FA0, self, {});                        // DrainAndWait
    e.w32(self + 0x18, 0);
    return call_i(e, 0xBF2CF0, self, {});                 // FrameJobScope_Leave
}

// ---------------------------------------------------------------------------------------------------------------
// 0073DC70 BSP_Application_ConstructOnlineManagerNonNull = TAIL BLOCK of BSP_Application_Initialize (0x73D410): entered
// by fall-through after `new(0x3F0) != 0` (the null path jumps to 0x73DC81 inside this block), ends with the
// parent's epilogue (pop edi/esi/ebp, fs:[0], pop ebx, add esp 0x138, ret 8). NOT a function -> port nohook
// (native64 / reference only). Live-in: EAX (new XLiveSystem object -> Initialize ECX), EDI (the parent's 0 register,
// used for every null test and zero store), EBX (EH state, only stored to the frame), EBP (Application this),
// parent frame (E = ESP at entry): [E+0x18] object deleted by vfn+4(1) at the end, [E+0x20] flags (bit 1),
// [E+0x2C]/[E+0x30] NativeString (overwritten by Assign before any read). Frame temporaries mirrored in a local block F
// at the same offsets (F+0x10 NativeString T, F+0x2C T2, F+0x34 T3; F+0x10 also receives every `new` result like the
// exe). The two `ret`-only children (0x8D88E0, 0x4C9C90 Trace_MessageStub) are not called (no effect, cannot be
// hooked). Returns the EAX left at the parent's `ret 8` (FrameHook_ConstructAndRegister's EAX, or the null `new`).
template <class E>
u32 online_tail_73dc70(E& e, const Regs& R, u32 ebp, u32 f18, u32 f20, u32 f2c, u32 f30) {
    const u32 z = R.edi;
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x40);
    e.w32(F + 0x18, f18);
    e.w32(F + 0x20, f20);
    e.w32(F + 0x2C, f2c);
    e.w32(F + 0x30, f30);
    auto newp = [&](u32 sz) {
        const u32 p = call_i(e, 0xBF681B, 0, {sz});       // operator new (cdecl)
        e.w32(F + 0x10, p);
        return p;
    };
    auto free_str = [&](u32 s) {                         // NativeString destructor inline
        const u32 ptr = e.r32(s + 4);
        if (ptr != z) {
            const u32 pool = call_i(e, 0x419CC0, 0, {});  // SizedStoragePool_GetSingleton
            call_v(e, 0xBD1510, pool, {ptr, e.r32(s) + 1u, 1});
        }
    };
    auto make_str = [&](u32 s, u32 len, u32 lit) {      // NativeString(literal) inline
        e.w32(s, z);
        e.w32(s + 4, z);
        call_v(e, 0x41DD40, s, {len, 1});                 // NativeString_Resize
        const u32 ptr = e.r32(s + 4);
        if (ptr != z) call_v(e, 0xBF7680, 0, {ptr, lit, e.r32(s) + 1u});   // memcpy
    };
    call_v(e, 0xA40DF0, R.eax, {0x735510, 0x735520});   // XLiveSystem_Initialize
    e.w32(e.r32(0xF8ABE8) + 0x18, 0x737D60);
    u32 p;
    if (e.r32(0xF8ABDC) == z) {
        p = newp(0x4003F0);
        if (p != z) call_v(e, 0xA3D060, p, {});         // NetworkConsoleSend_Construct
    }
    const u32 sz = e.r8(0xF8899D) ? 0x1000u : 0x800u;
    p = newp(0x2C);
    if (p != z) call_v(e, 0xA8FE30, p, {sz, sz});         // ShadowDepthTarget_Construct
    call_v(e, 0x73BF80, ebp, {});                         // ShaderCache_PreloadFromScript
    {
        const u32 o = e.r32(0xF8D394);
        vcall(e, o, 0xF0, {xcopy(e.r32(0xF889E4))}, RET_VOID);   // fld/fstp dword
    }
    if (e.r32(0xF871B4) == z) {
        p = newp(0x7649B4);
        if (p != z) call_v(e, 0x78C400, p, {});         // NetworkPacketStatistics_Construct
    }
    p = newp(0xF8);
    if (p != z) call_v(e, 0xA982D0, p, {});             // InputDeviceManager_Construct
    e.w32(e.r32(0xF8BBF4) + 0xD8, 0x4B4630);
    call_v(e, 0xA900F0, e.r32(0xF8BBF4), {});           // InputDeviceTable_ResetSlots
    p = newp(0x1C);
    if (p != z) {
        call_v(e, 0x7364A0, p, {});                       // Singleton_Register_00f8c26c
        e.w32(p, 0xCFEAE8);
        for (u32 k = 4; k <= 0x18; k += 4) e.w32(p + k, z);
    }
    make_str(F + 0x10, 0x1D, 0xCE81C4);                   // "interface/textures/common.ats"
    call_v(e, 0xAF0060, e.r32(0xF8C26C), {F + 0x10});    // TextureAtlas_Load
    free_str(F + 0x10);
    p = newp(0x1C);
    if (p != z) call_v(e, 0x740840, p, {});             // DecalSystem_LoadDefinitions
    p = newp(0xA8);
    if (p != z) call_v(e, 0xAD9AC0, p, {});             // FoliageSystem_LoadTypes
    call_v(e, 0xAD71C0, e.r32(0xF8C210), {e.r8(0xF88A06) ? 1u : z});   // FoliageSystem_SetEnabled
    p = newp(0x6AC);
    if (p != z) call_v(e, 0xB14A10, p, {});             // RenderResources_Construct
    p = newp(4);
    if (p != z) call_v(e, 0xB3C4C0, p, {});             // RenderSingleton0108FED8_Construct
    p = newp(0x14);
    if (p != z) call_v(e, 0xAD9F90, p, {});             // TerrainRenderObject_ConstructSingleton
    p = newp(0x30);
    if (p != z) call_v(e, 0xAF1450, p, {});             // ParticleSystem_LoadShaders
    vcall(e, e.r32(0xF8C218), 0xC, {}, RET_VOID);
    p = newp(4);
    if (p != z) {
        call_v(e, 0x7366B0, p, {});                       // Singleton_Register_00f8aefc
        e.w32(p, 0xCFEA78);
        call_i(e, 0xA4D356, p, {0xA4D35C, z});            // jmp [0xCE23D0] import, stdcall 8
    }
    p = newp(4);
    if (p != z) {
        call_v(e, 0x7367F0, p, {});                       // Singleton_Register_010909b0
        e.w32(p, 0xCFEAC8);
    }
    p = newp(0x34);
    if (p != z) call_v(e, 0xAF0B10, p, {});             // FoliageGroupManager_Ctor
    p = newp(0x4040);
    if (p != z) call_v(e, 0x73C960, p, {});             // LocaleTableManager_Construct
    const u32 lang = call_i(e, 0x8D4870, 0xF88980, {}); // GameSettings_GetLanguageName
    call_i(e, 0x41E870, F + 0x10, {lang});                // NativeString_Assign
    call_v(e, 0xAA09D0, e.r32(0xF8BC4C), {F + 0x10});    // Localization_SetLanguage
    free_str(F + 0x10);
    make_str(F + 0x10, 7, 0xCF7774);                      // "globals"
    call_v(e, 0xAA0D30, e.r32(0xF8BC4C), {F + 0x10});    // Localization_RegisterTableName
    free_str(F + 0x10);
    call_v(e, 0xAA06D0, e.r32(0xF8BC4C), {z});           // Localization_ReloadTables
    call_v(e, 0x73BAE0, ebp, {});                         // FontSystem_LoadDefinitions
    call_i(e, 0x4C14C0, 0, {});                           // DiagnosticSink_GetOrCreate
    const u32 g = call_i(e, 0xBF55BE, 0, {0x71A0});       // operator new
    call_v(e, 0xBF79F0, 0, {g, z, 0x71A0});               // memset
    e.w32(F + 0x10, g);
    u32 gs = 0;
    if (g != z) {
        call_i(e, 0x41E870, F + 0x2C, {e.r32(0xE1AE78)}); // NativeString_Assign
        e.w32(F + 0x20, e.r32(F + 0x20) | 2u);
        gs = call_i(e, 0x4DDB90, g, {F + 0x2C});          // Game_ConstructActualStorage
    }
    e.w32(ebp + 0x14, gs);
    if (e.r8(F + 0x20) & 2u) free_str(F + 0x2C);
    {
        const u32 gp = e.r32(ebp + 0x14);
        e.w8(gp + 0x719D, e.r8(ebp + 0x1A));
    }
    static const u32 kFs[][3] = {{0x10, 0x1D, 0xCFEB80}, {0x10, 0x24, 0xCFEB58}, {0x10, 0x2B, 0xCFEB2C},
                                 {0x10, 0x25, 0xCFEB04}, {0x34, 0x1E, 0xCFF188}};
    for (const auto& c : kFs) {                           // scripts/datatables/*.lua
        const u32 s = F + c[0];
        make_str(s, c[1], c[2]);
        const u32 fs = call_i(e, 0x4FC150, 0, {});        // FileStoreFactory_GetSingleton
        const u32 st = call_i(e, 0xBE80B0, fs, {});       // FileStoreFactory_GetOrCreate
        call_v(e, 0xBE7AB0, st, {s, 0x32});               // FileStore_CacheFromVFS
        free_str(s);
    }
    {
        const u32 b = e.r32(0xE1AE78);
        if (b != z) {
            call_v(e, 0xBF6989, 0, {b});                  // free
            e.w32(0xE1AE78, z);
        }
    }
    call_v(e, 0x4E5540, e.r32(ebp + 0x14), {});         // Game_BeginStartupSequence
    e.w8(ebp + 4, 1);
    call_v(e, 0x8D5B50, 0xF88980, {});                    // Settings_ApplyAll
    p = newp(0x23C);
    if (p != z) call_v(e, 0x757FE0, p, {});             // MetricsSystem_Construct
    {
        const u32 o = e.r32(F + 0x18);
        if (o != z) vcall(e, o, 4, {1}, RET_VOID);        // scalar deleting destructor
    }
    p = newp(0xC);
    u32 r = p;
    if (p != z) {
        r = call_i(e, 0x7372A0, p, {});                   // FrameHook_ConstructAndRegister
        e.w32(p, 0xCFEA98);
        e.w8(p + 4, 0);
        e.w32(p + 8, 0);                                  // movss 0.0f
    }
    e.local_release(mk);
    return r;
}

// ---------------------------------------------------------------------------------------------------------------
// 00AA0020 BSP_Localization_ParseTableFile (thiscall ECX = localization manager, ret 0x10). Stack args: [0..1] =
// NativeString {len, ptr} BY VALUE (path; destroyed at the end), [2] unused, [3] bool byte "skip the glyph table".
// Frame 0x4F88 (_chkstk); F mirrors the exe frame at the same offsets (F == ESP after the 4 register pushes):
// F+0x10 column pos, F+0x14 read count / scratch, F+0x18 NativeString key, F+0x20 file iterator, F+0x24 state,
// F+0x28 end / vector ptr, F+0x2C vector<NativeString> {ptr, count, cap}, F+0x38 stream, F+0x40 this,
// F+0x48 key bytes (0x98), F+0xE0 column-2 bytes (0x98), F+0x178 UTF-16 text (0x4E20). The by-value argument is copied
// into a local (children get its address; they treat it as const).
// For every file (VfsManager_AppendLuaScriptOverrides + the path itself): open (vfs vfn4(path, 2)), memory stream;
// state 1: bytes up to ' ' -> key (EOF test after every byte: pos >= size), state 2: bytes up to ' ' -> column 2,
// state 3: u16 words (vfn40) up to the pair 0x0A00,0x0D00 -> map[key "." col2] = text (StringMap_InsertOrGet +
// WideString_Resize + inline wcscpy), then EOF test pos == size. Unknown state spins (re-read) like the exe.
// Then unless arg3: clear the two u16 vectors this+0x4020 / +0x4030 and fill them with word pairs read from
// path + "x" (Concat) after a 2-byte header. Same buffer overflow behaviour as the exe inside the mirrored frame.
template <class E>
u32 cstrlen(E& e, u32 p) { u32 n = 0; while (e.r8(p + n)) ++n; return n; }

template <class E>
void pt_free_str(E& e, u32 ptr, u32 len) {
    const u32 pool = call_i(e, 0x419CC0, 0, {});          // SizedStoragePool_GetSingleton
    call_v(e, 0xBD1510, pool, {ptr, len + 1u, 1});         // ReturnBlock
}

template <class E>
void pt_push_u16(E& e, u32 v, u32 val, u32 out) {          // vector<u16>::push_back inline (+ _Insert_n 0xA9FF20)
    const u32 b = e.r32(v + 4);
    const u32 n = b ? (u32)((i32)(e.r32(v + 8) - b) >> 1) : 0u;
    if (b && n < (u32)((i32)(e.r32(v + 0xC) - b) >> 1)) {
        const u32 p = e.r32(v + 8);
        e.w16(p, e.r16(val));
        e.w32(v + 8, p + 2);
    } else {
        const u32 end = e.r32(v + 8);
        if (b > end) call_v(e, 0xBF6713, v, {});           // invalid parameter
        call_v(e, 0xA9FF20, v, {out, v, end, val});
    }
}

template <class E>
void pt_clear_u16(E& e, u32 v) {                            // vector<u16>::erase(begin(), end()) inline
    const u32 last = e.r32(v + 8);
    if (e.r32(v + 4) > last) call_v(e, 0xBF6713, v, {});
    const u32 first = e.r32(v + 4);
    if (first > e.r32(v + 8)) call_v(e, 0xBF6713, v, {});
    if (first != last) {
        const i32 n = (i32)(e.r32(v + 8) - last) >> 1;
        const u32 nb = (u32)n * 2u;
        if (n > 0) call_v(e, 0xBF67A7, 0, {first, nb, last, nb});   // memmove_s
        e.w32(v + 8, nb + first);
    }
}

template <class E>
u32 parse_table_aa0020(E& e, u32 self, u32 a0, u32 a1, u32 a2, u32 a3) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x4FA0);
    const u32 S = e.local(0x10);
    e.w32(S, a0);
    e.w32(S + 4, a1);
    e.w32(S + 8, a2);
    e.w32(F + 0x40, self);
    e.w32(F + 0x2C, 0);
    e.w32(F + 0x30, 0);
    e.w32(F + 0x34, 0);
    call_v(e, 0xBDEF90, e.r32(0x109CEEC), {S, F + 0x2C});   // VfsManager_AppendLuaScriptOverrides
    call_v(e, 0x4CDC20, F + 0x2C, {S});                     // NativeStringVector_Append
    u32 it = e.r32(F + 0x2C);
    const u32 end = it + e.r32(F + 0x30) * 8u;
    e.w32(F + 0x20, it);
    e.w32(F + 0x28, end);
    if (it != end) {
        do {
            const u32 vfs = e.r32(0x109CEEC);
            e.w32(F + 0x14, 0);
            e.w32(F + 0x24, 1);
            e.w32(F + 0x10, 0);
            const u32 st = vcall(e, vfs, 4, {it, 2});         // open
            e.w32(F + 0x38, st);
            const u32 ms = call_i(e, 0xBEF750, st, {});       // Stream_ConvertToMemory
            for (;;) {
                const u32 state = e.r32(F + 0x24);
                if (state == 1) {
                    const u32 p = F + 0x48 + e.r32(F + 0x10);
                    vcall(e, ms, 0x24, {p, 1, F + 0x14});     // read 1 byte
                    const u64 size = vcall64(e, ms, 0x30);
                    const u64 cur = vcall64(e, ms, 0x20);
                    if (cur >= size) break;
                    if (e.r8(p) == 0x20) {
                        e.w32(F + 0x24, 2);
                        e.w8(p, 0);
                        e.w32(F + 0x10, 0);
                    } else {
                        e.w32(F + 0x10, e.r32(F + 0x10) + 1u);
                    }
                } else if (state == 2) {
                    const u32 p = F + 0xE0 + e.r32(F + 0x10);
                    vcall(e, ms, 0x24, {p, 1, F + 0x14});
                    if (e.r8(p) == 0x20) {
                        e.w32(F + 0x24, 3);
                        e.w8(p, 0);
                        e.w32(F + 0x10, 0);
                    } else {
                        e.w32(F + 0x10, e.r32(F + 0x10) + 1u);
                    }
                } else if (state == 3) {
                    const u16 ax = (u16)vcall(e, ms, 0x40, {F + 0x14});   // read u16
                    const u32 c = F + 0x178 + e.r32(F + 0x10) * 2u;
                    e.w16(c, ax);
                    if (ax != 0x0D00 || e.r16(c - 2) != 0x0A00) {
                        e.w32(F + 0x10, e.r32(F + 0x10) + 1u);
                        continue;
                    }
                    e.w32(F + 0x24, 1);
                    e.w16(c, 0);
                    e.w16(c - 2, 0);
                    e.w32(F + 0x10, 0);
                    u32 d = F + 0x48 + cstrlen(e, F + 0x48);
                    e.w16(d, e.r16(0xCE3A70));                   // "."
                    const u32 n = cstrlen(e, F + 0xE0) + 1u;
                    d = F + 0x48 + cstrlen(e, F + 0x48);
                    u32 sp = F + 0xE0;
                    for (u32 k = n >> 2; k; --k, d += 4, sp += 4) e.w32(d, e.r32(sp));   // rep movsd
                    for (u32 k = n & 3u; k; --k, ++d, ++sp) e.w8(d, e.r8(sp));            // rep movsb
                    e.w32(F + 0x18, 0);
                    e.w32(F + 0x1C, 0);
                    call_v(e, 0x41DD40, F + 0x18, {cstrlen(e, F + 0x48), 1});   // NativeString_Resize
                    const u32 kp = e.r32(F + 0x1C), kl = e.r32(F + 0x18);
                    if (kp) call_v(e, 0xBF7680, 0, {kp, F + 0x48, kl + 1u});     // memcpy
                    const u32 ws = call_i(e, 0xA9FC30, e.r32(F + 0x40) + 0x14, {F + 0x18});   // StringMap_InsertOrGet
                    u32 wl = 0;
                    while (e.r16(F + 0x178 + wl * 2u)) ++wl;
                    call_v(e, 0x4C53E0, ws, {wl, 1});            // WideString_Resize
                    const u32 wp = e.r32(ws + 4);
                    if (wp) {
                        u32 k = 0;
                        u16 w;
                        do {
                            w = e.r16(F + 0x178 + k * 2u);
                            e.w16(wp + k * 2u, w);
                            ++k;
                        } while (w);
                    }
                    if (kp) pt_free_str(e, kp, kl);
                    const u64 size = vcall64(e, ms, 0x30);
                    const u64 cur = vcall64(e, ms, 0x20);
                    if (cur == size) break;
                } else {
                    continue;                                     // the exe spins on an unknown state
                }
            }
            const u32 dec = e.r32(0xCE2220);                      // InterlockedDecrement
            {
                const u32 rc = ms + 4;
                if (e.call(dec, ms, &rc, 1, RET_EAX).eax == 0) vcall(e, ms, 0, {}, RET_VOID);
            }
            {
                const u32 so = e.r32(F + 0x38), rc = so + 4;
                if (e.call(dec, so, &rc, 1, RET_EAX).eax == 0) vcall(e, so, 0, {}, RET_VOID);
            }
            it = e.r32(F + 0x20) + 8u;
            e.w32(F + 0x20, it);
        } while (it != e.r32(F + 0x28));
    }
    if (!(u8)a3) {
        const u32 th = e.r32(F + 0x40);
        const u32 v1 = th + 0x4020, v2 = th + 0x4030;
        e.w32(F + 0x28, v1);
        pt_clear_u16(e, v1);
        pt_clear_u16(e, v2);
        e.w32(F + 0x18, 0);
        e.w32(F + 0x1C, 0);
        call_v(e, 0x41DD40, F + 0x18, {1, 1});
        const u32 kp = e.r32(F + 0x1C), kl = e.r32(F + 0x18);
        if (kp) call_v(e, 0xBF7680, 0, {kp, 0xCEB488, kl + 1u});        // "x"
        const u32 vfs = e.r32(0x109CEEC);
        const u32 cat = call_i(e, 0x4261A0, S, {F + 0x38, F + 0x18});  // NativeString_Concat
        const u32 st = vcall(e, vfs, 4, {cat, 2});
        {
            const u32 tp = e.r32(F + 0x3C);
            if (tp) pt_free_str(e, tp, e.r32(F + 0x38));
        }
        if (kp) pt_free_str(e, kp, kl);
        vcall(e, st, 0x24, {F + 0x14, 2, 0});                         // 2-byte header
        u64 size = vcall64(e, st, 0x30);
        u64 cur = vcall64(e, st, 0x20);
        while (cur < size) {
            e.w32(F + 0x14, (u16)vcall(e, st, 0x40, {0}));
            const u32 w2 = (u16)vcall(e, st, 0x40, {0});
            const u32 vb = e.r32(F + 0x28);
            e.w32(F + 0x20, w2);
            pt_push_u16(e, vb, F + 0x14, F + 0x18);
            pt_push_u16(e, v2, F + 0x20, F + 0x40);
            size = vcall64(e, st, 0x30);
            cur = vcall64(e, st, 0x20);
        }
        const u32 rc = st + 4;
        if (e.call(e.r32(0xCE2220), st, &rc, 1, RET_EAX).eax == 0) vcall(e, st, 0, {}, RET_VOID);
    }
    call_v(e, 0x427110, F + 0x2C, {0});                           // NativeStringVector_Resize(0)
    u32 r = call_i(e, 0xBF6989, 0, {e.r32(F + 0x2C)});           // free
    {
        const u32 ap = e.r32(S + 4);
        if (ap) {
            const u32 pool = call_i(e, 0x419CC0, 0, {});
            r = call_i(e, 0xBD1510, pool, {ap, e.r32(S) + 1u, 1});
        }
    }
    e.local_release(mk);
    return r;
}

}  // namespace app
}  // namespace hl
