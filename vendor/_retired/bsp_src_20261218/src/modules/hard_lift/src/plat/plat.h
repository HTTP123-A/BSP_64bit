// plat.h - hard_lift group plat (namespace hl::plat): Win32 platform / startup / hardware probing. CHUA THU trong game.
//
// Conventions of this file:
//  * Win32 imports are called through their IAT slot: iat(e, 0xCE....) = e.call(e.r32(slot), ...) (stdcall, no
//    register live-in; ECX passed 0). Exe children: call_v/call_i/call_edx/callx with literal targets.
//  * Exe stack frames are rebuilt with e.local(<exe frame size>) and every local keeps its exe offset (comments give
//    the exe base register, e.g. "F = esp after the register pushes").
//  * bsp_hybrid.exe patches 4 of these functions (WinMain, QueryDisplayDriverVersion, ApplyWindowMode,
//    CreateWindowAndDevice). The ports read the patched code bytes at run time (hyb_* below) and follow whichever exe
//    they run in, so the SAME entry is right for vanilla and hybrid. The hybrid helper targets (0xCE18C0 / 0xCE1840)
//    are called only when the hybrid bytes are present. Harness: vanilla cases + *_hyb cases (hybrid bytes patched
//    into the emu, fake fn id 0x1xxxxxxx, nohook).
#pragma once
#include <type_traits>
#include "hl_core.h"
namespace hl {
namespace plat {

constexpr u32 kInvParam = 0xBF6713;
constexpr u32 kPoolGet = 0x419CC0;     // SizedStoragePool_GetSingleton (no args)
constexpr u32 kPoolRet = 0xBD1510;     // SizedStoragePool_ReturnBlock (thiscall, 3 args)
constexpr u32 kFree = 0xBF65AC;
constexpr u32 kSprintf = 0xBF7A6A;     // cdecl
constexpr u32 kMemset = 0xBF79F0;      // cdecl
constexpr u32 kMemcpy = 0xBF7680;      // cdecl
constexpr u32 kAspect43 = 0x3FAAAAABu; // float [0xD5BD98] = 1.33333337

// Win32 import, stdcall. Target = the pointer in the IAT slot (exe: call dword ptr [slot]).
template <class E>
inline u32 iat(E& e, u32 slot, std::initializer_list<u32> a) {
    return e.call(e.r32(slot), 0, a.begin(), (int)a.size(), RET_EAX).eax;
}

// inlined strlen / strcat of the exe (byte loops on exe memory)
template <class E>
inline u32 str_end(E& e, u32 p) {
    while (e.r8(p) != 0) ++p;
    return p;
}
template <class E>
inline void cat_n(E& e, u32 dst, u32 src, u32 n) {   // rep movsd/movsb of a fixed size (constant incl. NUL)
    const u32 p = str_end(e, dst);
    for (u32 i = 0; i < n; ++i) e.w8(p + i, e.r8(src + i));
}
template <class E>
inline void cat_z(E& e, u32 dst, u32 src) {          // strlen(src) + 1 bytes
    cat_n(e, dst, src, str_end(e, src) - src + 1);
}
template <class E>
inline void pool_free(E& e, u32 data, u32 len) {      // NativeString storage release (inline in the exe)
    const u32 pool = call_i(e, 0x419CC0, 0, {});
    call_v(e, 0xBD1510, pool, {data, len + 1, 1});
}

// fild w / fidiv h, fstp dword. PC24: correctly rounded float (exact when |w|,|h| < 2^24, else double rounding,
// <= 1 ULP); PC53: double then float (exact).
template <class R>
inline float ratio_f(u32 w, u32 h) {
    const i32 a = (i32)w, b = (i32)h;
    if (sizeof(R) == 4 && a > -(1 << 24) && a < (1 << 24) && b > -(1 << 24) && b < (1 << 24))
        return (float)a / (float)b;
    return (float)((double)a / (double)b);
}

// hybrid detection (bytes of bsp_hybrid.exe, see the file head)
template <class E> inline bool hyb_winmain(E& e) { return e.r8(0x8F8402) == 0x90; }            // affinity call nop'ed
template <class E> inline bool hyb_d3dcreate(E& e) { return e.r32(0x991F09) == 0x0034F9B3u; }  // call 0xCE18C0
template <class E> inline bool hyb_applywin(E& e) { return e.r8(0xBEC017) == 0x55; }           // push ebp; push hwnd; call 0xCE1840
template <class E> inline bool hyb_createwin(E& e) { return e.r8(0xBED04C) == 0x50; }          // push eax; call 0xCE1840

// =====================================================================================================================
// 00BEBFA0 BSP_Win32Platform_ApplyWindowMode (thiscall, ret 0Ch): (bool fullscreen, int width, int height).
// Stores size/mode, aspect float (+10h; fullscreen = desktop aspect +3Ch), wide flag (+0Dh, > 4/3), 1280x720 flag (+14h),
// then restyles the window [+30h]. Returns EAX of SetFocus. Hybrid: windowed branch = borderless helper 0xCE1840(hwnd).
template <class R, class E>
u32 apply_window_mode_t(E& e, u32 self, u32 a0, u32 w, u32 h) {
    const u8 full = (u8)a0;
    e.w32(self + 0x24, w);
    e.w32(self + 0x28, h);
    e.w8(self + 0xC, full);
    const u32 fbits_ = full ? xcopy(e.r32(self + 0x3C)) : bf(ratio_f<R>(w, h));
    e.w32(self + 0x10, fbits_);
    e.w8(self + 0xD, fb(fbits_) > fb(kAspect43) ? 1 : 0);
    e.w8(self + 0x14, (w == 0x500 && h == 0x2D0) ? 1 : 0);
    if (!full) {
        if (hyb_applywin(e)) {
            call_v(e, 0xCE1840, 0, {e.r32(self + 0x30)});      // hybrid: borderless window (ret 4, pushal/popal)
        } else {
            const u32 m = e.local_mark();
            const u32 P = e.local(0x60);   // P = exe esp after push ebp: WINDOWINFO P+20h, RECT P+10h
            iat(e, 0xCE2368, {e.r32(self + 0x30), P + 0x20});  // GetWindowInfo
            e.w32(P + 0x10, 0);
            e.w32(P + 0x14, 0);
            e.w32(P + 0x18, w);
            e.w32(P + 0x1C, h);
            iat(e, 0xCE232C, {P + 0x10, 0xC00000, 0});         // AdjustWindowRect(WS_CAPTION)
            const u32 hwnd = e.r32(self + 0x30);
            const u32 cx = e.r32(P + 0x18) - e.r32(P + 0x10), cy = e.r32(P + 0x1C) - e.r32(P + 0x14);
            const u32 y = e.r32(P + 0x28), x = e.r32(P + 0x24);  // rcWindow.top / .left
            iat(e, 0xCE2328, {hwnd, (u32)-16, 0xC00000});      // SetWindowLongA(GWL_STYLE)
            iat(e, 0xCE2328, {e.r32(self + 0x30), (u32)-20, 0x300});
            iat(e, 0xCE2324, {e.r32(self + 0x30), (u32)-2, x, y, cx, cy, 0x20});   // SetWindowPos(NOTOPMOST)
            e.local_release(m);
        }
        iat(e, 0xCE2320, {e.r32(self + 0x30), 5});             // ShowWindow
        const u32 desk = iat(e, 0xCE2360, {});                 // GetDesktopWindow
        iat(e, 0xCE231C, {desk, 0, 0, 0x181});                 // RedrawWindow
        iat(e, 0xCE2318, {e.r32(self + 0x30)});                // SetForegroundWindow
        return iat(e, 0xCE2314, {e.r32(self + 0x30)});         // SetFocus
    }
    const u32 swl = e.r32(0xCE2328);
    const u32 a1[3] = {e.r32(self + 0x30), (u32)-16, 0x80000000u};
    e.call(swl, 0, a1, 3, RET_EAX);
    const u32 a2[3] = {e.r32(self + 0x30), (u32)-20, 8};
    e.call(swl, 0, a2, 3, RET_EAX);
    iat(e, 0xCE2324, {e.r32(self + 0x30), (u32)-1, 0, 0, e.r32(self + 0x24), e.r32(self + 0x28), 0x20});
    iat(e, 0xCE2320, {e.r32(self + 0x30), 5});
    iat(e, 0xCE2318, {e.r32(self + 0x30)});
    return iat(e, 0xCE2314, {e.r32(self + 0x30)});
}

// =====================================================================================================================
// 00BECEE0 BSP_Win32Platform_CreateWindowAndDevice (cdecl, ret 0), 11 stack args:
//   A0 platform, A1 NativeString* title/class, A2 bool fullscreen (dword pushed whole to the device call), A3 bpp
//   (fullscreen), A4 x, A5 y, A6 width, A7 height, A8 device arg, A9 (+48h), A10 hInstance.
// Returns EAX of SystemParametersInfoA. Hybrid: windowed branch = 0xCE1840(hwnd).
template <class R, class E>
u32 create_window_t(E& e, const u32* A) {
    const u32 P = A[0];
    e.w32(P + 0x34, A[6]);
    e.w32(P + 0x38, A[7]);
    e.w32(P + 0x48, A[9]);
    if (e.r32(P + 0x30) != 0) call_v(e, vfn(e, P, 8), P, {});
    const u32 m = e.local_mark();
    const u32 F = e.local(0x60);   // F = exe esp after the 4 register pushes
    e.w32(F + 0x30, 0x2000);       // WNDCLASSA at F+30h
    e.w32(F + 0x34, 0xBEC3B0);
    e.w32(F + 0x38, 0);
    e.w32(F + 0x3C, 0x18);
    e.w32(F + 0x40, A[10]);
    e.w32(F + 0x44, 0);
    e.w32(F + 0x48, iat(e, 0xCE2370, {0, 0x7F00}));           // LoadCursorA(IDC_ARROW)
    e.w32(F + 0x4C, 0);
    e.w32(F + 0x50, 0);
    const u32 nm0 = e.r32(A[1] + 4);
    e.w32(F + 0x54, nm0 ? nm0 : 0x109DB8D);
    iat(e, 0xCE2300, {F + 0x30});                              // RegisterClassA
    e.w32(F + 0x14, 0);
    e.w32(F + 0x10, 0);
    e.w32(F + 0x18, A[6]);
    e.w32(F + 0x1C, A[7]);
    iat(e, 0xCE232C, {F + 0x10, 0xC00000, 0});                 // AdjustWindowRect
    const u32 cx = e.r32(F + 0x18) - e.r32(F + 0x10), cy = e.r32(F + 0x1C) - e.r32(F + 0x14);
    u32 nm = e.r32(A[1] + 4);
    if (!nm) nm = 0x109DB8D;
    const u32 hwnd = iat(e, 0xCE2304, {0, nm, nm, 0xC00000, A[4], A[5], cx, cy, 0, 0, A[10], P});   // CreateWindowExA
    e.w32(P + 0x30, hwnd);
    if ((u8)A[2]) {
        const u32 swl = e.r32(0xCE2328);
        const u32 a1[3] = {hwnd, (u32)-16, 0x80000000u};
        e.call(swl, 0, a1, 3, RET_EAX);
        const u32 a2[3] = {e.r32(P + 0x30), (u32)-20, 8};
        e.call(swl, 0, a2, 3, RET_EAX);
        iat(e, 0xCE2324, {e.r32(P + 0x30), (u32)-1, 0, 0, A[6], A[7], 0x20});
    } else if (hyb_createwin(e)) {
        call_v(e, 0xCE1840, 0, {hwnd});
    } else {
        const u32 swl = e.r32(0xCE2328);
        const u32 a1[3] = {hwnd, (u32)-16, 0xC00000};
        e.call(swl, 0, a1, 3, RET_EAX);
        const u32 a2[3] = {e.r32(P + 0x30), (u32)-20, 0x300};
        e.call(swl, 0, a2, 3, RET_EAX);
        iat(e, 0xCE2324, {e.r32(P + 0x30), 0, 0, 0, cx, cy, 0x20});
    }
    const u32 s = P + 4, src = A[1];
    if (s != src) {
        call_v(e, 0x41DD40, s, {e.r32(src), 1});              // NativeString_Resize
        if (e.r32(src) != 0) call_i(e, 0xBF7680, 0, {e.r32(s + 4), e.r32(src + 4), e.r32(s)});   // memcpy
    }
    const u32 desk = iat(e, 0xCE2360, {});                     // GetDesktopWindow
    iat(e, 0xCE236C, {desk, F + 0x20});                        // GetClientRect
    const u32 dw = e.r32(F + 0x28) - e.r32(F + 0x20), dh = e.r32(F + 0x2C) - e.r32(F + 0x24);
    const u8 full = (u8)A[2];
    const float desk_aspect = ratio_f<R>(dw, dh);
    e.w32(P + 0x24, A[6]);
    e.w32(P + 0x28, A[7]);
    e.w8(P + 0xC, full);
    e.wf(P + 0x3C, desk_aspect);
    const float asp = full ? desk_aspect : ratio_f<R>(A[6], A[7]);
    e.wf(P + 0x10, asp);
    e.w8(P + 0xD, asp > fb(kAspect43) ? 1 : 0);
    e.w8(P + 0x14, (A[6] == 0x500 && A[7] == 0x2D0) ? 1 : 0);
    if (full) {
        e.w32(P + 0x18, A[3]);
        e.w32(P + 0x1C, 0);
        e.w32(P + 0x20, 0);
    } else {
        const u32 dc = iat(e, 0xCE2364, {e.r32(P + 0x30)});    // GetDC
        e.w32(P + 0x18, iat(e, 0xCE2064, {dc, 0xC}));          // GetDeviceCaps(BITSPIXEL)
        iat(e, 0xCE2330, {e.r32(P + 0x30), dc});               // ReleaseDC
        e.w32(P + 0x20, A[5]);
        e.w32(P + 0x1C, A[4]);
    }
    e.w8(P + 0x42, 1);
    iat(e, 0xCE2320, {e.r32(P + 0x30), 1});                    // ShowWindow
    const u32 dev = e.r32(0xF8D394);
    call_v(e, vfn(e, dev, 4), dev, {e.r32(P + 0x30), A[2], e.r32(P + 0x24), e.r32(P + 0x28), 0x15, 1, A[8], 0x4B,
                                    A[3] != 0 ? 1u : 0u, 0});
    const u32 cache = call_i(e, 0xBF681B, 0, {0x14});          // operator new
    if (cache) call_v(e, 0xBEC870, cache, {});                 // RenderEntryCache_Construct
    call_v(e, 0xBEC3E0, e.r32(0x108FE88) + 4, {0x2710});       // RenderEntryArray_Reallocate...
    const u32 id = P + 0x4C;
    e.w32(id, 0xFFFFFFFFu);
    if ((u8)call_i(e, 0xC2DDDC, 0, {id})) {                    // GetActivePwrScheme
        call_i(e, 0xC2DDD6, 0, {e.r32(id), P + 0x50});         // ReadPwrScheme
        const u32 sid = e.r32(id);
        for (u32 i = 0; i < 0x90; i += 4) e.w32(P + 0xE0 + i, e.r32(P + 0x50 + i));
        e.w32(P + 0x11C, 0);
        e.w32(P + 0x118, 0);
        call_i(e, 0xC2DDD0, 0, {sid, 0, P + 0xE0});            // SetActivePwrScheme
    }
    const u32 r = iat(e, 0xCE2340, {0x11, 0, 0, 0});           // SystemParametersInfoA
    e.local_release(m);
    return r;
}

// =====================================================================================================================
// 00BF0050 BSP_RamImage_SaveTgaFile (custom: ECX = NativeString* path, EDX = RamImage*; cdecl ret 0).
// TGA header (18 bytes) exactly as the exe builds it, including its quirks: the D3D-format switch writes the image
// TYPE byte (+2: R8G8B8 -> 18h, A8R8G8B8 -> 20h, X1R5G5B5 -> 10h, L8 -> 3, others 0) and the descriptor byte (+17) gets
// depth*8 like the bpp byte (+16). Rows written bottom-up. Returns EAX (InterlockedDecrement / release vcall /
// MessageBoxA on open failure).
template <class E>
u32 save_tga(E& e, u32 path, u32 img) {
    const u32 m = e.local_mark();
    const u32 F = e.local(0x40);   // F = exe esp after push ebx/esi/edi: NativeString F+18h, header F+20h
    u32 s = e.r32(path + 4);
    if (!s) s = 0x109DBB8;
    call_i(e, 0x41E870, F + 0x18, {s});                        // NativeString_Assign
    const u32 fs = e.r32(0x109CEEC);
    const u32 file = call_i(e, vfn(e, fs, 4), fs, {F + 0x18, 5});   // file system: open(name, 5)
    if (e.r32(F + 0x1C) != 0) pool_free(e, e.r32(F + 0x1C), e.r32(F + 0x18));
    if (!file) {
        u32 s2 = e.r32(path + 4);
        if (!s2) s2 = 0x109DBB8;
        const u32 r = iat(e, 0xCE2348, {0, s2, 0xD68D98, 0});  // MessageBoxA
        e.local_release(m);
        return r;
    }
    const u32 H = F + 0x20;
    for (u32 i = 0; i < 18; ++i) e.w8(H + i, 0);
    const u32 fmt = call_i(e, 0xBEFBA0, img, {});              // RamImage_GetFormat
    switch (fmt) {
        case 20: e.w8(H + 2, 0x18); break;
        case 21: e.w8(H + 2, 0x20); break;
        case 24: e.w8(H + 2, 0x10); break;
        case 50: e.w8(H + 2, 3); break;
        default: break;
    }
    e.w16(H + 0xC, (u16)call_i(e, 0xBEFB70, img, {}));         // GetWidth
    e.w16(H + 0xE, (u16)call_i(e, 0xBEFB80, img, {}));         // GetHeight
    e.w8(H + 0x10, (u8)(call_i(e, 0xBEFB90, img, {}) * 8));    // GetDepth (bytes) * 8
    e.w8(H + 0x11, (u8)(call_i(e, 0xBEFB90, img, {}) * 8));
    call_i(e, vfn(e, file, 0x28), file, {H, 0x12, 0});         // write(header)
    const u32 data = call_i(e, 0xBEFB60, img, {});             // GetData
    const u32 row = (u32)(e.r8(H + 0x10) >> 3) * (u32)e.r16(H + 0xC);
    const u32 buf = call_i(e, 0xBF55BE, 0, {row});             // operator new (unused buffer, freed below)
    i32 y = (i32)e.r16(H + 0xE) - 1;
    u32 p = data + (u32)y * row;
    for (; y >= 0; --y) {
        call_i(e, vfn(e, file, 0x28), file, {p, row, 0});
        p -= row;
    }
    call_v(e, 0xBF6989, 0, {buf});                             // free
    u32 r = iat(e, 0xCE2220, {file + 4});                      // InterlockedDecrement(&refcount)
    if (r == 0) r = call_i(e, vfn(e, file, 0), file, {});      // destroy
    e.local_release(m);
    return r;
}

// =====================================================================================================================
// 00BF3ACC BSP_PhysicalDirectory_GetFileDate_EnabledContinuation: tail fragment of 0xBF3A80 (entered by jmp when the
// "packed files only" flag is off). Exe frame at entry: [esp] = this (saved ECX), [esp+4..43h] locals, [esp+44h] SEH
// next, [esp+50h] return address, [esp+54h] out (5 dwords), [esp+58h] NativeString* name; ends `add esp,50h; ret 8`
// returning EAX = out. Fills out = {year, month, day, seconds of day, milliseconds} of the last write time, or on
// GetFileAttributesExA failure logs (0x4254B0) and stores {0, 0, 0, local+14h, local+18h} (dwords the virtual path
// resolver may have written into the local string) - kept as the exe.
template <class E>
u32 file_date_cont(E& e, u32 self, u32 out, u32 path) {
    const u32 m = e.local_mark();
    const u32 L = e.local(0x48);   // L = exe esp at fragment entry: NativeString L+4 (1Ch), SYSTEMTIME L+0Ch, attr L+20h
    const u32 S = L + 4;
    e.w32(L + 0x1C, 0);
    e.w32(L + 0x18, 0);
    e.w32(L + 4, 0);
    e.w32(L + 8, 0);
    if (S != path) {
        call_v(e, 0x41DD40, S, {e.r32(path), 1});              // NativeString_Resize
        if (e.r32(path) != 0) call_i(e, 0xBF7680, 0, {e.r32(L + 8), e.r32(path + 4), e.r32(L + 4)});   // memcpy
    }
    call_v(e, vfn(e, self, 0x18), self, {S});                  // virtual: make physical path
    u32 p = e.r32(L + 8);
    if (!p) p = 0x109DBEC;
    u32 yr = 0, mo = 0, dy = 0, secs, ms;
    if (iat(e, 0xCE2118, {p, 0, L + 0x20}) != 0) {             // GetFileAttributesExA
        iat(e, 0xCE211C, {L + 0x34, L + 0xC});                 // FileTimeToSystemTime(ftLastWriteTime)
        yr = e.r16(L + 0xC);
        mo = e.r16(L + 0xE);
        dy = e.r16(L + 0x12);
        secs = ((u32)e.r16(L + 0x14) * 60u + e.r16(L + 0x16)) * 60u + e.r16(L + 0x18);
        ms = e.r16(L + 0x1A);
    } else {
        u32 s = e.r32(path + 4);
        if (!s) s = 0x109DBEC;
        const u32 err = iat(e, 0xCE2258, {});                  // GetLastError
        call_v(e, 0x4254B0, 0, {0xD68E70, s, err});            // log warning (cdecl)
        secs = e.r32(L + 0x18);
        ms = e.r32(L + 0x1C);
    }
    e.w32(out, yr);
    e.w32(out + 4, mo);
    e.w32(out + 8, dy);
    e.w32(out + 0xC, secs);
    e.w32(out + 0x10, ms);
    if (e.r32(L + 8) != 0) pool_free(e, e.r32(L + 8), e.r32(L + 4));
    e.local_release(m);
    return out;
}

// =====================================================================================================================
// 00991EF0 BSP_Hardware_QueryDisplayDriverVersion (thiscall, ret 0): Direct3DCreate9, adapter identifier -> driver
// version text (+B34h) and description (+A34h), GPU table index (+28h, table 0xE0CFF4 stride 12), display modes >=
// 640x480 not yet known -> 0x991C20, multisample types 2..15 supported -> vector<int> at +10h, shader level (+24h),
// Release. Returns EAX of Release. Hybrid: Direct3DCreate9 through 0xCE18C0 (sets env vars, then jmp 0xA4C2A8).
template <class E>
u32 query_display_driver(E& e, u32 self) {
    const u32 m = e.local_mark();
    const u32 F = e.local(0x600);   // F = exe esp after the 4 register pushes (frame aligned 8 in the exe)
    e.w32(F + 0x14, self);
    const u32 d3d = hyb_d3dcreate(e) ? call_i(e, 0xCE18C0, self, {0x20}) : call_i(e, 0xA4C2A8, self, {0x20});
    call_i(e, vfn(e, d3d, 0x14), 0, {d3d, 0, 0, F + 0x1A0});   // GetAdapterIdentifier
    const u32 lo = e.r32(F + 0x5C0), hi = e.r32(F + 0x5C4);   // DriverVersion
    call_i(e, 0xBF7A6A, 0, {self + 0xB34, 0xD1D538, hi >> 16, hi & 0xFFFF, lo >> 16, lo & 0xFFFF});
    // "%s", Description. The exe pushes 3 args right below the 6 of the first call (one `add esp, 24h` cleans both):
    // the callee's stack image continues with the first call's dst / fmt / hi>>16, passed explicitly here.
    call_i(e, 0xBF7A6A, 0, {self + 0xA34, 0xCEB484, F + 0x3A0, self + 0xB34, 0xD1D538, hi >> 16});
    e.w32(self + 0x28, 0xFFFFFFFFu);
    {
        const u32 dev = e.r32(F + 0x5CC);
        for (u32 i = 0; e.r32(0xE0CFF8 + 12 * i) != 0; ++i)
            if (dev == e.r32(0xE0CFF4 + 12 * i)) e.w32(self + 0x28, i);
    }
    const i32 nmodes = (i32)call_i(e, vfn(e, d3d, 0x18), 0, {d3d, 0, 0x16});   // GetAdapterModeCount(X8R8G8B8)
    for (i32 i = 0; i < nmodes; ++i) {
        if (call_i(e, vfn(e, d3d, 0x1C), 0, {d3d, 0, 0x16, (u32)i, F + 0x20}) != 0) continue;   // EnumAdapterModes
        const u32 w = e.r32(F + 0x20);
        if (w < 0x280) continue;
        const u32 h = e.r32(F + 0x24);
        if (h < 0x1E0) continue;
        if ((u8)call_i(e, 0x98E0E0, self, {w, h})) continue;   // SupportsDisplayMode
        e.w32(F + 0x18, e.r32(F + 0x20));
        e.w32(F + 0x1C, e.r32(F + 0x24));
        call_v(e, 0x991C20, self, {F + 0x18});                 // add mode
    }
    for (u32 t = 2; t < 0x10; ++t) {
        e.w32(F + 0x10, t);
        if (call_i(e, vfn(e, d3d, 0x2C), 0, {d3d, 0, 1, 0x15, 0, t, F + 0x18}) != 0) continue;   // CheckDeviceMultiSampleType
        const u32 vec = self + 0x10;
        const u32 first = e.r32(self + 0x14);
        if (first != 0) {
            const u32 size = (u32)((i32)(e.r32(vec + 8) - first) >> 2);
            const u32 cap = (u32)((i32)(e.r32(vec + 0xC) - first) >> 2);
            if (size < cap) {
                const u32 p = e.r32(vec + 8);
                e.w32(p, t);
                e.w32(vec + 8, p + 4);
                continue;
            }
        }
        const u32 last = e.r32(vec + 8);
        if (first > last) call_v(e, 0xBF6713, 0, {});          // invalid parameter (checked iterator)
        call_v(e, 0x441F30, vec, {F + 0x20, vec, last, F + 0x10});   // vector<int>::insert(end, t)
    }
    call_i(e, vfn(e, d3d, 0x38), 0, {d3d, 0, 1, F + 0x70});    // GetDeviceCaps(HAL)
    const u32 ps = e.r32(F + 0x13C) & 0xFFFF;                  // PixelShaderVersion low word
    static const u32 kIds[16] = {0x301, 0x302, 0x311, 0x312, 0x313, 0x314, 0x320, 0x321,
                                 0x322, 0x323, 0x326, 0x327, 0x341, 0x342, 0x343, 0x344};
    for (u32 i = 0; i < 16; ++i) e.w32(F + 0x30 + 4 * i, kIds[i]);
    const u32 dev = e.r32(F + 0x5CC);
    e.w32(self + 0x24, ps >= 0x200 ? 2 : 1);
    for (u32 i = 0; i < 16; ++i)
        if (dev == e.r32(F + 0x30 + 4 * i)) e.w32(self + 0x24, 1);
    const u32 r = call_i(e, vfn(e, d3d, 8), 0, {d3d});        // Release
    e.local_release(m);
    return r;
}

// =====================================================================================================================
// 0098C9C0 BSP_HardwareInfo_DescribeOsVersion (thiscall, ret 0, returns bool in AL): the Platform-SDK
// "GetOSDisplayString" sample. +C34h = (major >= 5), text appended at +234h. All string copies are the exe's inlined
// strcat of constants in .rdata (0xD1CF08..0xD1D1F0) with the exact byte counts of its rep movs.
template <class E>
u32 describe_os(E& e, u32 self, u32 edi_in) {   // edi_in = EDI at entry (stack image only)
    const u32 m = e.local_mark();
    const u32 F = e.local(0x900);  // F = exe esp after the 4 register pushes: OSVERSIONINFOEXA F+18h
    const u32 buf = self + 0x234;
    const u32 OS = F + 0x18, CSD = F + 0x2C, PT = F + 0xB4, TMP = F + 0x104;
    e.w8(self + 0xC34, 0);
    e.w8(buf, 0);
    call_i(e, 0xBF79F0, 0, {OS, 0, 0x9C});                    // memset
    const u32 gve = e.r32(0xCE2298);                           // GetVersionExA
    e.w32(OS, 0x9C);
    const u32 a1[1] = {OS};
    const u32 ex = e.call(gve, 0, a1, 1, RET_EAX).eax;
    if (ex == 0) {
        e.w32(OS, 0x94);
        if (e.call(gve, 0, a1, 1, RET_EAX).eax == 0) { e.local_release(m); return 0; }
    }
    const u32 major = e.r32(F + 0x1C), minor = e.r32(F + 0x20), plat = e.r32(F + 0x28);
    if (major >= 5) e.w8(self + 0xC34, 1);
    auto done = [&](u32 v) { e.local_release(m); return v; };
    if (plat == 0) {
        cat_n(e, buf, 0xD1CF08, 17);
        return done(1);
    }
    if (plat == 1) {
        if (major != 4) return done(1);
        if (minor == 0) {
            cat_n(e, buf, 0xD1CF68, 22);
            const u8 c = e.r8(F + 0x2D);
            if (c == 0x43 || c == 0x42) cat_n(e, buf, 0xD1CF60, 6);
        } else if (minor == 10) {
            cat_n(e, buf, 0xD1CF48, 22);
            if (e.r8(F + 0x2D) == 0x41) cat_n(e, buf, 0xD1CF44, 4);
        } else if (minor == 0x5A) {
            cat_n(e, buf, 0xD1CF1C, 37);
        }
        return done(1);
    }
    if (plat != 2) return done(1);
    // ---- Windows NT
    if (major > 6) cat_n(e, buf, 0xD1D1CC, 37);
    if (major == 6) {
        cat_n(e, buf, 0xD1D1B0, 25);
    } else if (major == 5) {
        if (minor == 2) cat_n(e, buf, 0xD1D190, 32);
        else if (minor == 1) cat_n(e, buf, 0xD1D178, 22);
        else if (minor == 0) cat_n(e, buf, 0xD1D160, 24);
    } else if (major <= 4) {
        cat_n(e, buf, 0xD1D148, 22);
    }
    const u32 cmpi = e.r32(0xCE2294);                          // lstrcmpiA
    const u32 regopen = e.r32(0xCE2010);                       // RegOpenKeyExA
    auto lcmp = [&](u32 a, u32 b) {
        const u32 x[2] = {a, b};
        return e.call(cmpi, 0, x, 2, RET_EAX).eax;
    };
    auto ropen = [&](u32 sub) {
        const u32 x[5] = {0x80000002u, sub, 0, 1, F + 0x10};
        return e.call(regopen, 0, x, 5, RET_EAX).eax;
    };
    auto sp_build = [&]() {                                    // 0x98CD1C: "%s (Build %d)" + return 1
        call_i(e, 0xBF7A6A, 0, {TMP, 0xD1D0F0, CSD, e.r16(F + 0x24)});
        cat_z(e, buf, TMP);
        return done(1);
    };
    enum { TO_SP, TO_F3, TO_FC } next = TO_SP;
    if (ex != 0) {
        const u8 pt = e.r8(F + 0xB2);
        const u32 suite = e.r32(F + 0xB0);
        if (pt == 1) {
            if (major == 4) {
                cat_n(e, buf, 0xD1D134, 17);
                next = TO_FC;
            } else {
                cat_n(e, buf, (suite & 0x200) ? 0xD1D124 : 0xD1D114, 14);
                next = TO_F3;
            }
        } else if (pt == 3 || pt == 2) {
            if (major == 5 && minor == 2) {
                if (suite & 0x80) cat_n(e, buf, 0xD1D100, 20);
                else if (suite & 2) cat_n(e, buf, 0xD1D0DC, 20);
                else if ((u16)suite == 0x400) cat_n(e, buf, 0xD1D0CC, 13);
                else cat_n(e, buf, 0xD1D0B8, 18);
                return sp_build();
            }
            if (major == 5 && minor == 0) {
                if (suite & 0x80) cat_n(e, buf, 0xD1D0A4, 19);
                else if (suite & 2) cat_n(e, buf, 0xD1D090, 17);
                else cat_n(e, buf, 0xD1D088, 8);
                return sp_build();
            }
            if (suite & 2) cat_n(e, buf, 0xD1D068, 32);
            else cat_n(e, buf, 0xD1D05C, 12);
            next = TO_F3;
        } else {
            next = TO_F3;
        }
    } else {
        e.w32(F + 0x14, 0x50);
        if (ropen(0xD1D02C) != 0) return done(0);
        if (iat(e, 0xCE200C, {e.r32(F + 0x10), 0xD1D020, 0, 0, PT, F + 0x14}) != 0) return done(0);   // RegQueryValueExA
        if (e.r32(F + 0x14) > 0x50) return done(0);
        iat(e, 0xCE2008, {e.r32(F + 0x10)});                   // RegCloseKey
        if (lcmp(0xD1D018, PT) == 0) cat_n(e, buf, 0xD1D008, 13);
        if (lcmp(0xD1CFFC, PT) == 0) cat_n(e, buf, 0xD1D088, 8);
        if (lcmp(0xD1CFF0, PT) == 0) cat_n(e, buf, 0xD1D090, 17);
        call_i(e, 0xBF7A6A, 0, {TMP, 0xD1CFE8, major, minor});
        cat_z(e, buf, TMP);
        next = TO_F3;
    }
    if (next == TO_F3 && major != 4) return sp_build();
    if (next == TO_SP) return sp_build();
    // 0x98D0FC (NT 4.0)
    if (lcmp(CSD, 0xD1CFD8) != 0) return sp_build();           // != "Service Pack 6"
    if (ropen(0xD1CF9C) == 0)
        call_i(e, 0xBF7A6A, 0, {TMP, 0xD1CF80, e.r16(F + 0x24), edi_in});   // "Service Pack 6a (Build %d)"; 4th dword =
                                                                              // the exe stack image (saved EDI)
    else
        call_i(e, 0xBF7A6A, 0, {TMP, 0xD1D0F0, CSD, e.r16(F + 0x24)});
    cat_z(e, buf, TMP);
    iat(e, 0xCE2008, {e.r32(F + 0x10)});                       // RegCloseKey (also when the open failed, as the exe)
    return done(1);
}

// =====================================================================================================================
// 008F81F0 BSP_WinMain (stdcall, ret 10h; the 4 WinMain args are not read). COM Game Explorer VerifyAccess
// (exit(0) when denied), RandomThreads, single-instance mutex (already running -> localized MessageBoxW, return 0),
// SetThreadAffinityMask(GetCurrentThread(), 1) [hybrid: removed], Application construct / init / run / shutdown.
// exit (0xBFBDBB) never returns in the game; the port returns its EAX only so the harness can stop there.
template <class E>
u32 winmain(E& e) {
    const u32 m = e.local_mark();
    const u32 F = e.local(0xC50);  // F = exe esp after push esi/edi (before push ebp): obj/str F+8, wstr F+14h,
                                   // app F+1Ch, path F+38h
    auto done = [&](u32 v) { e.local_release(m); return v; };
    if ((i32)iat(e, 0xCE257C, {0, 8}) >= 0) {                  // CoInitializeEx
        if ((i32)iat(e, 0xCE2578, {0, 0xFFFFFFFFu, 0, 0, 0, 3, 0, 0, 0}) >= 0) {   // CoInitializeSecurity
            e.w32(F + 8, 0);
            if ((i32)iat(e, 0xCE2574, {0xD16A94, 0, 0x17, 0xD16844, F + 8}) >= 0) {   // CoCreateInstance(GameExplorer)
                iat(e, 0xCE2264, {0xBFE, F + 0x38});           // GetCurrentDirectoryA
                cat_n(e, F + 0x38, 0xD16A78, 27);              // "\battlestationspacific.exe"
                call_v(e, 0x4C5E60, F + 0x14, {F + 0x38});     // WideString from C string
                u32 ws = e.r32(F + 0x18);
                if (!ws) ws = 0xF89988;
                const u32 obj = e.r32(F + 8);
                call_i(e, vfn(e, obj, 0x18), ws, {obj, ws, F + 0x10});   // IGameExplorer::VerifyAccess
                if (e.r32(F + 0x10) == 0) return done(call_i(e, 0xBFBDBB, 0, {0}));   // exit(0)
                call_v(e, 0x436430, F + 0x14, {});             // ~WideString
            }
            const u32 obj = e.r32(F + 8);
            if (obj) call_i(e, vfn(e, obj, 8), 0, {obj});      // Release
        }
    }
    iat(e, 0xCE2580, {});                                      // CoUninitialize
    call_v(e, 0xBD2E20, 0, {});                                // RandomThreads_Initialize
    u32 rt = call_i(e, 0xBF681B, 0, {1});                      // operator new(1)
    if (rt) e.callx(0xBD2FE0, Regs{rt, 0, 0, 0, rt, 0}, nullptr, 0, RET_VOID);   // RegisterCurrent (esi = eax = obj)
    const u32 mtx = iat(e, 0xCE228C, {0, 1, 0xD16A64});        // CreateMutexA
    if (mtx != 0 && iat(e, 0xCE2258, {}) == 0xB7) {            // ERROR_ALREADY_EXISTS
        call_v(e, 0x8F7DB0, F + 8, {});                        // ResolveLanguage -> NativeString F+8
        u32 text = 0xD16A10, cap = 0xD16A00;
        if ((u8)call_i(e, 0x425850, F + 8, {0xD15B14})) {
        } else if ((u8)call_i(e, 0x425850, F + 8, {0xCE432C})) {
            text = 0xD16990, cap = 0xD1697C;
        } else if ((u8)call_i(e, 0x425850, F + 8, {0xCE4324})) {
            text = 0xD16920, cap = 0xD16910;
        } else if ((u8)call_i(e, 0x425850, F + 8, {0xCE4308})) {
            text = 0xD168C0, cap = 0xD168B0;
        } else if ((u8)call_i(e, 0x425850, F + 8, {0xCE431C})) {
            text = 0xD16858;
        }
        iat(e, 0xCE2358, {0, text, cap, 0x10});                // MessageBoxW
        if (e.r32(F + 0xC) != 0) pool_free(e, e.r32(F + 0xC), e.r32(F + 8));
        return done(0);
    }
    const u32 th = iat(e, 0xCE2288, {});                       // GetCurrentThread
    if (!hyb_winmain(e)) iat(e, 0xCE2284, {th, 1});            // SetThreadAffinityMask (vanilla only)
    e.w32(0xF8D31C, call_i(e, 0x7175D0, 0, {}));               // GameResourceFactory singleton
    const u32 app = F + 0x1C;
    call_v(e, 0x737970, app, {});                              // Application_Construct
    call_v(e, 0x73D410, app, {0, 0xCE8168});                   // Initialize
    call_v(e, 0xBEA800, app, {});                              // RunLoopDispatch
    call_v(e, 0x737F30, app, {});                              // Shutdown
    call_v(e, 0x7379A0, app, {});                              // Destruct
    const u32 sl = e.r32(0x1090AA0);
    if (sl) {
        e.call(0xBD0400, sl, nullptr, 0, RET_VOID, 0, sl);     // SingletonLifetime_Destroy (edi = obj in the exe)
        call_v(e, 0xBF65AC, 0, {sl});
        e.w32(0x1090AA0, 0);
    }
    iat(e, 0xCE225C, {mtx});                                   // CloseHandle
    if (rt) {
        e.callx(0xBD3050, Regs{0, 0, 0, 0, rt, 0}, nullptr, 0, RET_VOID);   // UnregisterCurrent (esi = obj)
        call_v(e, 0xBF65AC, 0, {rt});
    }
    call_v(e, 0xBD30D0, 0, {});                                // RandomThreads_Shutdown
    return done(0);
}

// =====================================================================================================================
// 0073C3B0 BSP_SystemOptions_ProbeHardware (no args, ret 0). Port of mission_rules mb_probe_hw_73c3b0 (fn 168,
// mr_rules5_misc_b.h; 1000 samples / 0 bad on its harness), re-checked here. Exe frame 11070h (_chkstk); F = exe esp
// after push ebx/esi, every local at its exe offset. Quirk kept: the final report is formatted into F+42Ch but
// MessageBoxW shows F+430h. The 4-arg cdecl calls of 0x735450 are made with 4 args; the harness pads them (PadEnv).
template <class E>
inline void wclear(E& e, u32 w) {   // mov word [w], 0 + memset(w + 2, 0, 1FFEh)
    e.w16(w, 0);
    call_i(e, 0xBF79F0, 0, {w + 2, 0, 0x1FFE});
}
template <class E>
void probe_hw(E& e) {
    const u32 mk = e.local_mark();
    const u32 F = e.local(0x11070);
    const u32 C = F + 0x30, HI = F + 0xC430;
    const u32 W0 = F + 0x430, W5 = F + 0x2430, W2 = F + 0x4430, W3 = F + 0x6430, W1 = F + 0x8430, W4 = F + 0xA430;
    e.w32(F + 0x10, 0);
    e.w32(F + 0xC, 0);
    e.w32(F + 0x18, 0);
    e.w8(C, 0);
    call_i(e, 0xBF79F0, 0, {C + 1, 0, 0x3FF});
    e.w32(F + 0x24, 0x400);
    u32 ok = call_edx(e, 0x98D5C0, 0xCFE9D4, F + 0x10, {}, RET_EAX).eax & 0xFF;   // ReadQword "MemSize"
    ok += call_edx(e, 0x98D5C0, 0xCF3AA8, F + 0xC, {}, RET_EAX).eax & 0xFF;       // CPU speed
    ok += call_edx(e, 0x98D5C0, 0xCFE9DC, F + 0x18, {}, RET_EAX).eax & 0xFF;      // GPU device id
    const u32 al4 = call_edx(e, 0x98D5F0, 0xCFE9E8, C, {F + 0x24}, RET_EAX).eax & 0xFF;   // ReadString sound device
    ok += al4;
    if (ok != 4) { e.local_release(mk); return; }
    const u32 lang = call_i(e, 0x992830, al4, {});             // ReadLanguageFromOptions (ecx = al)
    call_v(e, 0x9927D0, HI, {lang});                           // HardwareInfo_Construct
    u32 cnt = 0;
    wclear(e, W1);
    const u32 gid = call_i(e, 0x98C870, HI, {});               // GpuDeviceId
    const u32 mbtwc = e.r32(0xCE2268);                         // MultiByteToWideChar
    if (gid != e.r32(F + 0x18)) {
        cnt = 1;
        e.w32(F + 0x1C, call_i(e, 0x98C890, e.r32(F + 0x18), {}));   // GpuDeviceName(old id)
        const u32 id2 = call_i(e, 0x98C870, HI, {});
        e.w32(F + 0x14, call_i(e, 0x98C890, id2, {}));
        wclear(e, W0);
        const u32 x0[6] = {0, 0, e.r32(F + 0x1C), 0x1000, W0, 0x1000};
        e.call(mbtwc, 0, x0, 6, RET_EAX);
        wclear(e, W3);
        const u32 x1[6] = {0, 0, e.r32(F + 0x14), 0x1000, W3, 0x1000};
        e.call(mbtwc, 0, x1, 6, RET_EAX);
        const u32 fmt = call_edx(e, 0x996060, lang, 2, {}, RET_EAX).eax;
        call_edx(e, 0x735450, 0, 0x1000, {W1, fmt, W0, W3}, RET_VOID);
    }
    wclear(e, W2);
    e.w32(F + 0x14, call_i(e, 0x41E870, F + 0x28, {C}));       // S1 = C
    const u32 snd = call_i(e, 0x98D3D0, HI, {});               // SoundDeviceName
    const u32 s2 = call_i(e, 0x41E870, F + 0x1C, {snd});       // S2 = name
    e.w8(F + 0xB, (u8)call_i(e, 0x449AF0, s2, {e.r32(F + 0x14)}));   // S2 != S1 (case-insensitive)
    if (e.r32(F + 0x20) != 0) pool_free(e, e.r32(F + 0x20), e.r32(F + 0x1C));
    if (e.r32(F + 0x2C) != 0) pool_free(e, e.r32(F + 0x2C), e.r32(F + 0x28));
    if (e.r8(F + 0xB) != 0) {
        ++cnt;
        wclear(e, W3);
        const u32 x0[6] = {0, 0, C, 0x1000, W3, 0x1000};
        e.call(mbtwc, 0, x0, 6, RET_EAX);
        wclear(e, W0);
        const u32 snd2 = call_i(e, 0x98D3D0, HI, {});
        const u32 x1[6] = {0, 0, snd2, 0x1000, W0, 0x1000};
        e.call(mbtwc, 0, x1, 6, RET_EAX);
        const u32 fmt = call_edx(e, 0x996060, lang, 3, {}, RET_EAX).eax;
        call_edx(e, 0x735450, 0, 0x1000, {W2, fmt, W3, W0}, RET_VOID);
    }
    wclear(e, W4);
    if (call_i(e, 0x98C7F0, HI, {}) != e.r32(F + 0xC)) {       // CpuSpeed
        ++cnt;
        const u32 cur = call_i(e, 0x98C7F0, HI, {});
        const u32 old = e.r32(F + 0xC);
        const u32 fmt = call_edx(e, 0x996060, lang, 4, {}, RET_EAX).eax;
        call_edx(e, 0x735450, 0, 0x1000, {W4, fmt, old, cur}, RET_VOID);
    }
    wclear(e, W5);
    if (call_i(e, 0x98C800, HI, {}) != e.r32(F + 0x10)) {      // MemorySize
        ++cnt;
        const u32 cur = call_i(e, 0x98C800, HI, {});
        const u32 old = e.r32(F + 0x10);
        const u32 fmt = call_edx(e, 0x996060, lang, 5, {}, RET_EAX).eax;
        call_edx(e, 0x735450, 0, 0x1000, {W5, fmt, old, cur}, RET_VOID);
    }
    if ((i32)cnt > 0) {
        wclear(e, W0);
        const u32 fmt7 = call_edx(e, 0x996060, lang, 7, {}, RET_EAX).eax;
        call_edx(e, 0x735450, 0, 0x1000, {F + 0x42C, 0xCFF128, W1, W2, W4, W5, fmt7}, RET_VOID);   // "%s%s%s%s\n%s"
        const u32 title = call_edx(e, 0x996060, lang, 6, {}, RET_EAX).eax;
        if (iat(e, 0xCE2358, {0, W0, title, 0x34}) == 6)       // MessageBoxW(MB_YESNO|ICON) == IDYES
            call_v(e, 0x98F430, HI, {0xCFF11C});               // WriteDefaultOptionsFile
        call_edx(e, 0x98D570, 0xCFE9D4, call_i(e, 0x98C800, HI, {}), {}, RET_VOID);   // WriteDword MemSize
        call_edx(e, 0x98D570, 0xCF3AA8, call_i(e, 0x98C7F0, HI, {}), {}, RET_VOID);
        call_edx(e, 0x98D570, 0xCFE9DC, call_i(e, 0x98C870, HI, {}), {}, RET_VOID);
        call_edx(e, 0x98D590, 0xCFE9E8, call_i(e, 0x98D3D0, HI, {}), {}, RET_VOID);   // WriteString
    }
    {   // ~HardwareInfo (inline)
        const u32 p14 = e.r32(HI + 0x14);
        if (p14 != 0) call_v(e, 0xBF65AC, 0, {p14});
        const u32 p4 = e.r32(HI + 4);
        e.w32(HI + 0x14, 0);
        e.w32(HI + 0x18, 0);
        e.w32(HI + 0x1C, 0);
        if (p4 != 0) call_v(e, 0xBF65AC, 0, {p4});
    }
    e.local_release(mk);
}

// Harness-only wrapper (selected at compile time for HarnessEnv, the game calls the ports directly): an exe call of a
// cdecl vararg child with fewer stack args than another call of the same child leaves the dwords above them on the
// stack; the harness stub has one fixed arg count and reads them, so the harness env appends the same dwords:
//   0x735450 (ProbeHardware, 4 -> 7 args): saved edi / ebp / esi of the entry.
// (sprintf with fewer args in QueryDisplayDriverVersion / DescribeOsVersion: the ports pass the exe's stack image
//  explicitly, which is right in the game too.)
template <class E>
struct PadEnv {
    E& b;
    u32 tgt;
    int want;
    u32 pad[3];
    u8 r8(u32 a) { return b.r8(a); }
    u16 r16(u32 a) { return b.r16(a); }
    u32 r32(u32 a) { return b.r32(a); }
    void w8(u32 a, u8 v) { b.w8(a, v); }
    void w16(u32 a, u16 v) { b.w16(a, v); }
    void w32(u32 a, u32 v) { b.w32(a, v); }
    void wf(u32 a, float v) { b.wf(a, v); }
    u32 local_mark() { return b.local_mark(); }
    void local_release(u32 m) { b.local_release(m); }
    u32 local(u32 n) { return b.local(n); }
    CallRet call(u32 t, u32 cx, const u32* a, int k, int kind, u32 dx = 0, u32 di = 0) {
        if (t == tgt && k < want && want - k <= 3) {
            u32 x[8] = {0};
            for (int i = 0; i < k; ++i) x[i] = a[i];
            for (int i = k; i < want; ++i) x[i] = pad[i - k];
            return b.call(t, cx, x, want, kind, dx, di);
        }
        return b.call(t, cx, a, k, kind, dx, di);
    }
    CallRet callx(u32 t, const Regs& g, const u32* a, int k, int kind) { return b.callx(t, g, a, k, kind); }
};
// dispatch entries
template <class E>
void probe_hw_entry(E& e, const Regs& R, u32 ebp_h) {   // ebp_h = exe EBP at entry (harness cpp_args[0])
    if constexpr (std::is_same<E, HarnessEnv>::value) {
        PadEnv<E> pe{e, 0x735450, 7, {R.edi, ebp_h, R.esi}};
        probe_hw(pe);
    } else {
        (void)R;
        (void)ebp_h;
        probe_hw(e);
    }
}
}  // namespace plat
}  // namespace hl
