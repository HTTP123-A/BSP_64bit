// net.h - hard_lift group net (namespace hl::net): network / XLive session code. CHUA THU trong game.
// Ports follow bsp_vanilla.exe instruction order: same child calls (same ECX / args / order), same memory writes.
// Children that stay in the exe are called through e.call / call_v / call_i (targets are literals for livein_check).
#pragma once
#include "hl_core.h"
namespace hl {
namespace net {

constexpr u32 kInvParam = 0xBF6713;   // LIBCRT_unmatched (checked-iterator failure), returns in the exe
constexpr u32 kFree = 0xBF65AC;       // _free (cdecl)

template <class E> inline void inv(E& e, u32 ecx) { call_v(e, 0xBF6713, ecx, {}); }
template <class E> inline void cfree(E& e, u32 ecx, u32 p) { call_v(e, 0xBF65AC, ecx, {p}); }
// IAT call (stdcall Win32 / XLive import): target read from the IAT slot (harness: HStub code written there).
template <class E> inline u32 iat(E& e, u32 slot, u32 ecx, std::initializer_list<u32> a, u32 edx = 0) {
    return e.call(e.r32(slot), ecx, a.begin(), (int)a.size(), RET_EAX, edx).eax;
}

// ---------------------------------------------------------------------------------------------------------------
// 00A60095 BSP_XLivePipeGlobals_CopyRawConstant (ECX = dst, ret 0): byte loop copying 0x48 bytes from 0xD55230.
// EAX on return = 0xD55230 - dst (the loop's base register; the only caller 0xA600AB overwrites it).
template <class E>
u32 copy_raw_a60095(E& e, u32 dst) {
    for (u32 i = 0; i < 0x48u; ++i) e.w8(dst + i, e.r8(0xD55230u + i));
    return 0xD55230u - dst;
}

// ---------------------------------------------------------------------------------------------------------------
// 007849C0 BSP_GamePeer_FlushMatchingRecords (thiscall, ret 0).
// self+0x44 = CRITICAL_SECTION-like lock object (+0x18 = recursion counter kept by the game),
// self+0x08 = std::list {?, head} of records (value [node+8]); up to 8 values copied into a local array (the exe has
// NO bound: >8 entries overwrite its own saved registers / return address -> undefined; the port keeps the first 8),
// self+0x38 = std::list of pending items: for each node whose [[node+8]+8] matches one of the 8 values, calls
// vfn+4 of [self+4] with the item; then the pending list is cleared (nodes freed), lock released.
template <class E>
u32 flush_7849c0(E& e, u32 self) {
    u32 cs = e.r32(self + 0x44);
    iat(e, 0xCE2218, self, {cs});                       // EnterCriticalSection
    e.w32(cs + 0x18, e.r32(cs + 0x18) + 1u);
    u32 esi = e.r32(e.r32(self + 0xC));
    u32 slot[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    u32 ebx = 0;
    const u32 lst = self + 8;
    for (;;) {
        u32 ebp = e.r32(lst + 4);
        if (lst == 0) inv(e, self);
        if (esi == ebp) break;
        if (esi == e.r32(lst + 4)) inv(e, self);
        u32 v = e.r32(esi + 8);
        if (ebx < 8) slot[ebx] = v;
        if (esi == e.r32(lst + 4)) inv(e, v);
        esi = e.r32(esi);
        ++ebx;
    }
    // (ebx < 8: rep stosd zero-fills the rest; already zero)
    u32 edi = e.r32(e.r32(self + 0x3C));
    const u32 l2 = self + 0x38;
    for (;;) {
        u32 hb = e.r32(l2 + 4);
        if (edi == hb) break;
        if (edi == e.r32(l2 + 4)) inv(e, self);
        u32 key = e.r32(e.r32(edi + 8) + 8);
        if (key != 0) {
            bool hit = false;
            for (int k = 0; k < 8; ++k) if (key == slot[k]) { hit = true; break; }
            if (hit) {
                if (edi == e.r32(l2 + 4)) inv(e, self);
                u32 obj = e.r32(self + 4);
                u32 a[1] = {e.r32(edi + 8)};
                e.call(vfn(e, obj, 4), obj, a, 1, RET_VOID);
            }
        }
        if (edi == e.r32(l2 + 4)) inv(e, self);
        edi = e.r32(edi);
    }
    u32 h = e.r32(l2 + 4);
    u32 eax = e.r32(h);
    e.w32(h, h);
    h = e.r32(l2 + 4);
    e.w32(h + 4, h);
    u32 stop = e.r32(l2 + 4);
    e.w32(l2 + 8, 0);
    if (eax != stop) {
        for (;;) {
            u32 nx = e.r32(eax);
            cfree(e, h, eax);
            if (nx == e.r32(l2 + 4)) break;
            eax = nx;
        }
    }
    u32 cs2 = e.r32(self + 0x44);
    e.w32(cs2 + 0x18, e.r32(cs2 + 0x18) - 1u);
    iat(e, 0xCE2210, h, {cs2});                         // LeaveCriticalSection
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// 0057B600 BSP_MultiSessionBrowserScreen_Update (thiscall, ret 4: float dt). Session browser screen of the multiplayer
// menu. Globals: 0xE188A8 game, 0xE198B4 multi menu, 0xF8A2FC Xenon/XLive system (vtable), 0xF8ABE8 Xenon system
// manager, byte 0xE08700. Records of the session vector self+0x2A0 are 0xA0 (160) bytes.
template <class E> inline u8 vb(E& e, u32 obj, u32 off, std::initializer_list<u32> a = {}) {   // bool vcall
    return (u8)e.call(vfn(e, obj, off), obj, a.begin(), (int)a.size(), RET_EAX).eax;
}
template <class E> inline void vv(E& e, u32 obj, u32 off, std::initializer_list<u32> a = {}) {
    e.call(vfn(e, obj, off), obj, a.begin(), (int)a.size(), RET_VOID);
}
inline i32 div160(u32 diff) { return (i32)diff / 160; }   // imul 0x66666667, sar 6, +sign (exact /160 trunc)

// 00568D40 BSP_MultiSessionBrowserScreen_GetSelectedXuid (thiscall, returns EDX:EAX). Not in the net group: ported
// here as a private helper because the caller needs EDX (the Env call API returns EAX only). Children stay in exe.
template <class E>
u64 selected_xuid_568d40(E& e, u32 self) {
    if (e.r32(e.r32(0xE188A8) + 0x1FE4) == 0) return 0;
    u32 first = e.r32(self + 0x2A4);
    const u32 vec = self + 0x2A0;
    if (first == 0) return 0;
    if (div160(e.r32(vec + 8) - first) == 0) return 0;
    if ((i32)call_i(e, 0xA9C920, e.r32(self + 0x30), {}) < 0) return 0;   // GuiListbox_GetSelectedIndex
    u32 f2 = e.r32(vec + 4);
    u32 n = f2 ? (u32)div160(e.r32(vec + 8) - f2) : 0u;
    u32 sel = call_i(e, 0xA9C920, e.r32(self + 0x30), {});
    if (sel >= n) return 0;
    u32 idx = call_i(e, 0x5661C0, e.r32(self + 0x30), {});               // GetSelectedSessionIndex
    u32 rec = call_i(e, 0x5663B0, vec, {idx});
    return (u64)e.r32(rec + 0x98) | ((u64)e.r32(rec + 0x9C) << 32);
}

template <class R, class E>
u32 browser_update_57b600(E& e, u32 self, u32 dt_bits) {
    const u32 s = self;
    call_v(e, 0x568930, s, {});                                   // LayoutFilterRows
    u32 xs = e.r32(0xF8A2FC);
    const u8 online = vb(e, xs, 0x19C);
    const float dt = fbits(dt_bits);
    auto count = [&]() -> i32 {
        u32 f = e.r32(s + 0x2A4);
        return f ? div160(e.r32(s + 0x2A8) - f) : 0;
    };
    bool go_75d = false;
    u32 arg75d = 0;
    bool to66f = true;
    if (e.r32(s + 0x2A4) == 0 || count() == 0) {
        to66f = false;
        if (vb(e, e.r32(s + 0x2C), 0x38) == 0 && e.r32(s + 0x28C) != 0) {
            vv(e, e.r32(s + 0x4C), 0x34, {1});
            go_75d = true;
            arg75d = 0;
        } else {
            to66f = true;
        }
    }
    bool to783 = false;
    if (to66f) {
        bool to748 = true;
        if (e.r32(s + 0x2A4) != 0 && count() != 0 && vb(e, e.r32(s + 0x2C), 0x38) == 0 && e.r32(s + 0x28C) == 1) {
            to748 = false;
            vv(e, e.r32(s + 0x4C), 0x34, {0});
            vv(e, e.r32(s + 0x30), 0x34, {1});
            vv(e, e.r32(s + 0x88), 0x34, {1});
            if (e.r8(s + 0x22C) == 0 && e.r32(s + 0x204) == 0)
                e.wf(s + 0x268, F<R>(L<R>(e.rf(s + 0x268)) - L<R>(dt)));
            float v = e.rf(s + 0x268);
            e.w8(s + 0x265, 0);
            if (0.0f > v) {                                          // comiss 0, v ; jbe -> 783
                u32 r = call_i(e, 0x425E50, e.r32(s + 0x30), {});
                e.w32(s + 0x26C, r);
                e.wf(s + 0x268, 10.0f);
                e.w8(s + 0x265, 1);
                call_v(e, 0x57A0F0, s, {0});                          // SetPage(0)
                return 0;
            }
            to783 = true;
        }
        if (to748) {
            if (e.r32(s + 0x28C) == 0) {
                to783 = true;
            } else {
                vv(e, e.r32(s + 0x4C), 0x34, {0});
                go_75d = true;
                arg75d = 1;
            }
        }
    }
    if (go_75d) {
        vv(e, e.r32(s + 0x30), 0x34, {arg75d});
        e.w8(s + 0x265, 0);
        e.wf(s + 0x268, 10.0f);
        e.w32(s + 0x26C, 0);
    }
    (void)to783;
    // 0057B783
    call_v(e, 0x56DD80, s, {});                                   // RefreshFilterRows
    call_v(e, 0x56E3E0, s, {});                                   // UpdateCommandBar
    if (vb(e, e.r32(s + 0x2C), 0x38) == 0) {
        if (e.r8(s + 0x51) != 0) {
            call_v(e, 0x683820, s + 0x188, {1});                  // GuiScroller_Update
        } else if (e.r8(s + 0x50) != 0) {
            call_v(e, 0x683820, s + 0x12C, {1});
        } else if (e.r8(e.r32(s + 0x30) + 0x85) != 0) {
            const u32 edi = s + 0x1E4;
            call_v(e, 0x683820, edi, {1});
            if (e.r8(s + 0x22C) != 0 || e.r32(s + 0x204) != 0) {
                u32 edx = e.r32(s + 0x84), eax = e.r32(s + 0x30), ebp = e.r32(s + 0x2CC);
                call_v(e, 0x56B610, s, {edi, eax, edx, 0});           // MoveSelection
                if (e.r32(s + 0x2CC) != ebp) e.wf(s + 0x268, 10.0f);
            }
        }
    }
    // 0057B829
    if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x4A}) != 0 && e.r8(s + 0x50) != 0) {
        if (vb(e, e.r32(s + 0x2C), 0x38) == 0) {
            call_v(e, 0x56E360, s, {});                           // BeginFilterEdit
            vv(e, e.r32(s + 0x2C), 0x34, {1});
            vv(e, e.r32(s + 0x2C), 0x60, {1});
            vv(e, e.r32(s + 0x34), 0x60, {1});
            vv(e, e.r32(s + 0x4C), 0x34, {0});
            vv(e, e.r32(s + 0x30), 0x34, {1});
        } else {
            call_v(e, 0x57A910, s, {});                           // ApplyFilterEdit
            vv(e, e.r32(s + 0x2C), 0x34, {0});
            vv(e, e.r32(s + 0x2C), 0x60, {0});
            vv(e, e.r32(s + 0x34), 0x60, {0});
        }
    }
    // 0057B8B5
    if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x4B}) != 0) {
        if (vb(e, e.r32(s + 0x2C), 0x38) != 0) {
            call_v(e, 0x56E360, s, {});
            vv(e, e.r32(s + 0x2C), 0x34, {0});
            vv(e, e.r32(s + 0x2C), 0x60, {0});
            vv(e, e.r32(s + 0x34), 0x60, {0});
            return 0;
        }
        u32 st = e.r32(s + 0x28C);
        if (st == 1) { call_v(e, 0x568CB0, s, {}); return 0; }  // BackFromResults
        if (st != 2) return 0;
        e.wf(s + 0x284, 12.0f);
        if (e.r8(0xE08700) == 0) return 0;
        e.w8(s + 0x288, 1);
        return 0;
    }
    // 0057B95C
    const u32 st = e.r32(s + 0x28C);
    if (st == 0) {
        if (online != 0) {
            float t = F<R>(L<R>(e.rf(s + 0x270)) - L<R>(e.rf(e.r32(0xE188A8) + 0x21EC)));
            e.wf(s + 0x270, t);
            if (!(0.0f < t) && t == t) vv(e, e.r32(0xF8A2FC), 0x8C);
        }
        u32 x = e.r32(0xF8A2FC);
        if (vb(e, x, 0x90) != 0) return 0;
        call_v(e, 0x57B530, s, {});                               // PollSessionList
        return 0;
    }
    if (st == 1) {
        if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x50}) != 0 && e.r8(e.r32(s + 0x2C) + 0x85) == 0) {
            call_v(e, 0x57A0F0, s, {0});
            return 0;
        }
        if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x4F}) != 0 && e.r8(e.r32(s + 0x30) + 0x85) != 0 &&
            vb(e, e.r32(0xF8A2FC), 0x198) != 0) {
            u32 mgr = e.r32(0xF8ABE8);
            u64 xuid = selected_xuid_568d40(e, s);
            u32 slot = call_i(e, 0xA3EAC0, mgr, {});              // XenonSystemManager_GetActiveUserSlot
            call_i(e, 0xA4D440, mgr, {slot, (u32)xuid, (u32)(xuid >> 32)});   // XLive import thunk (stdcall 12)
            return 0;
        }
        if (e.r8(e.r32(s + 0x30) + 0x85) == 0 && (u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x46}) != 0) {
            call_v(e, 0x568DF0, s, {0});                          // SelectToggle
            return 0;
        }
        if (e.r8(e.r32(s + 0x30) + 0x85) == 0 && (u8)call_i(e, 0x4C43C0, e.r32(0xE188A8), {0x47}) != 0) {
            if (e.r8(s + 0x50) != 0) return 0;
            if (e.r8(e.r32(s + 0x2C) + 0x85) != 0) return 0;
            u32 o40 = e.r32(s + 0x40);
            e.w8(s + 0x51, 0);
            vv(e, o40, 0x84, {0});
            vv(e, e.r32(s + 0x3C), 0x84, {1});
            u32 o30 = e.r32(s + 0x30);
            e.w8(s + 0x50, 1);
            vv(e, o30, 0x60, {0});
            return 0;
        }
        if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x4C}) != 0) {
            if (e.r8(e.r32(s + 0x2C) + 0x85) != 0) call_v(e, 0x56EE00, s, {});   // FilterValueDown
            else call_v(e, 0x56AAD0, s, {});                                     // ReturnToList
            return 0;
        }
        if ((u8)call_i(e, 0x4D92B0, e.r32(0xE188A8), {0x4D}) == 0) return 0;
        if (e.r8(e.r32(s + 0x2C) + 0x85) != 0) { call_v(e, 0x56EFB0, s, {}); return 0; }   // FilterValueUp
        if (e.r8(e.r32(s + 0x30) + 0x85) == 0) return 0;
        vv(e, e.r32(s + 0x40), 0x84, {1});
        u32 o30 = e.r32(s + 0x30);
        e.w8(s + 0x51, 1);
        vv(e, o30, 0x60, {0});
        return 0;
    }
    if (st != 2) return 0;
    // 0057BBA2: dt = min(dt, 0.1) through BSP_Math_MinFloatByRef(ECX = &dt, EDX = &0.1f) (pointers to the exe's
    // arg slot / local: here Env locals with the same contents)
    u32 m = e.local_mark();
    u32 pdt = e.local(4), p01 = e.local(4);
    e.w32(pdt, dt_bits);
    e.wf(p01, 0.1f);
    double mn = call_edx(e, 0x415510, pdt, p01, {}, RET_ST0).st0;
    e.local_release(m);
    float t = (float)(mn + (double)e.rf(s + 0x284));          // fadd dword (exact in double) + fstp dword
    e.wf(s + 0x284, t);
    if (!(t < 12.0f) && t == t) {
        if (e.r8(0xE08700) != 0) { call_v(e, 0x57AC10, s, {}); return 0; }   // FinishJoin
        call_v(e, 0x688C70, e.r32(0xE198B4), {});                // MultiMenu_LeaveToMainInterface
        if ((u8)call_i(e, 0x4C5090, e.r32(0xE188A8), {0x4B}) == 0) {   // InputManager_IsActionHeld
            call_v(e, 0x688AD0, e.r32(0xE198B4), {0x1B});        // PushRequestInterfaceLogged
            call_v(e, 0x5D2E70, e.r32(e.r32(0xE198B4) + 0x50), {4});   // MultiErrorScreen_SetErrorCode
        }
        e.w32(s + 0x28C, 0);
        return 0;
    }
    const u32 g = e.r32(0xE188A8);
    const u32 ebp = e.r32(g + 0x207C);
    const u32 edi = e.r32(ebp + 0x9C);
    if (edi == 5) {
        if (e.r8(0xE08700) != 0) { call_v(e, 0x57AC10, s, {}); return 0; }
        call_v(e, 0x688C70, e.r32(0xE198B4), {});
        call_v(e, 0x688AD0, e.r32(0xE198B4), {0x1B});
        call_v(e, 0x5D2E70, e.r32(e.r32(0xE198B4) + 0x50), {4});   // tail jmp (arg slot overwritten with 4)
        return 0;
    }
    if (edi == 7) {
        i32 n = e.r8(g + 0x750) ? 1 : 0;
        static const u32 offs[7] = {0x868, 0x980, 0xA98, 0xBB0, 0xCC8, 0xDE0, 0xEF8};
        for (u32 o : offs) if (e.r8(g + o)) ++n;
        if (n > 1 && (i32)e.r32(g + 0x18C8) >= 0 && (u8)call_i(e, 0x4B6BC0, g, {}) != 0) {   // HasLocalPlayerSlot
            call_v(e, 0x6881F0, e.r32(0xE198B4), {});            // PopRequestInterface
            call_v(e, 0x688AD0, e.r32(0xE198B4), {0x14});
            e.w32(s + 0x28C, 0);
            e.wf(s + 0x270, 2.5f);
            return 0;
        }
    }
    if (edi == 6) {
        if (call_i(e, 0xA39750, ebp + 0xC8, {}) == 0x217) {     // cNetworkClient_PollCreateResult
            u32 a = e.r32(s + 0x24);
            call_v(e, 0x76A7A0, e.r32(0xE188A8) + 0x1EF0, {a});
            call_v(e, 0x57A0F0, s, {2});
        }
    }
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// 00A488D0 BSP_XLiveSystem_Update (thiscall, ret 4: float dt; SEH frame, no unwind action with side effects:
// the only EH state covers the SessionRecord local whose wstring is freed on the normal path below).
// self+0xED..0xF0 flags (searching / refresh pending / host-QoS mode / ...), self+0x184 matchmaking, self+0x1AE8 host
// QoS, self+0x2098 XLive session, self+0x174 session record list (records 0xA0 bytes built on the stack from the
// session search results: name converted with MultiByteToWideChar (IAT 0xCE2268) into a 50-wchar buffer).
template <class E>
u32 xlive_update_a488d0(E& e, u32 self, u32 dt_bits) {
    const u32 s = self;
    const u8 bl = vb(e, s, 0x19C);
    if (e.r8(s + 0x220E) != 0 && e.r32(s + 0x21F0) != 2) {
        call_v(e, 0xA4ADC0, s + 0x2098, {});                       // XLiveSession_Delete
        e.w8(s + 0x220E, 0);
    }
    if (e.r8(s + 0xED) != 0 && bl == 0) {
        u8 al = e.r8(s + 0xEF);
        bool clr = al != 0 ? (e.r32(s + 0x1B74) == 4) : (e.r32(s + 0x1AC0) == 4);
        if (clr) e.w8(s + 0xED, 0);
    }
    if (e.r8(s + 0xF0) == 0 && e.r8(s + 0xED) == 0 && bl == 0 && e.r8(s + 0xEE) != 0) {
        u8 al = e.r8(s + 0xEF);
        bool go = al != 0 ? (e.r32(s + 0x1B74) == 4) : (e.r32(s + 0x1AC0) == 0xC);
        if (go) {
            e.w8(s + 0xEE, 0);
            call_v(e, 0xA48450, s, {});                            // RefreshSessionRecords
            u32 mm = e.r32(0xE198B4);
            if (mm != 0 && e.r32(mm + 0x4C) != 0) call_v(e, 0x5789C0, e.r32(mm + 0x4C), {6});   // BuildRows(6)
        }
    }
    const u32 mmk = s + 0x184;
    u32 a = e.r32(s + 0x1AC0);
    bool to_c56 = a == 1 || a == 2 || e.r32(s + 0x1AC0) == 3;
    if (!to_c56) {
        u32 b = e.r32(s + 0x1B74);
        to_c56 = b == 1 || b == 2 || b == 3;
    }
    if (to_c56) {
        u32 r = e.r8(s + 0xEF) == 0 ? call_i(e, 0xA49DF0, mmk, {})          // Matchmaking_PollSearch
                                    : call_i(e, 0xA4A4E0, s + 0x1AE8, {});  // HostQos_Poll
        if (r == 0) {
            bool refresh = true;
            if (e.r8(s + 0xEE) == 0 && e.r8(s + 0xED) != 0) {
                if (e.r8(s + 0xEF) != 0) {
                    call_v(e, 0xA4A420, s + 0x1AE8, {});               // HostQos_ReleaseAndRelinkEntries
                    e.w8(s + 0xEE, 1);
                } else if (e.r8(s + 0xF0) != 0) {
                    e.w8(s + 0xEE, 1);
                } else {
                    call_v(e, 0xA49D20, mmk, {});                      // ReleaseQosAndRelinkResults
                    e.w8(s + 0xEE, 1);
                    call_v(e, 0xA48450, s, {});
                    refresh = false;
                }
            }
            if (refresh) call_v(e, 0xA48450, s, {});
        } else if ((i32)r < 0) {
            if (e.r8(s + 0xEF) != 0) call_v(e, 0xA4AFD0, s + 0x1AE8, {});   // HostQos_Cancel
            else call_v(e, 0xA4B250, mmk, {});                               // Matchmaking_Reset
            e.w8(s + 0xED, 0);
        }
    } else if (e.r8(s + 0xED) != 0 && bl != 0 && e.r32(e.r32(s + 0x2210) + 0x1FE4) == 2) {
        const u32 lst = s + 0x174;
        u32 n = call_i(e, 0x566310, lst, {});
        if (n != 0) {
            for (u32 i = 0; i < n;) {
                u32 p = call_i(e, 0x5663B0, lst, {i});
                u32 o = e.r32(p);
                if (o != 0) vv(e, o, 0, {1});                          // scalar deleting dtor(1)
                ++i;
                n = call_i(e, 0x566310, lst, {});
            }
        }
        call_v(e, 0x573C90, lst, {});
        const u32 mk = e.local_mark();
        const u32 it = e.local(8), rec = e.local(0xA0), buf = e.local(0x64);
        const u32 cont = e.r32(e.r32(0xE188A8) + 0x207C) + 0xA0;
        call_v(e, 0x783FA0, cont, {it});                            // begin() checked iterator -> it {cont, ptr}
        u32 edi = e.r32(it + 4);
        u32 idx = 0;
        for (;;) {
            u32 end = e.r32(cont + 8);
            if (e.r32(cont + 4) > end) inv(e, 0);
            u32 ic = e.r32(it);
            if (ic == 0 || ic != cont) inv(e, 0);
            if (edi == end) break;
            if (e.r32(it) == 0) inv(e, 0);
            if (edi >= e.r32(e.r32(it) + 8)) inv(e, 0);
            const u32 si = e.r32(e.r32(edi) + 0x20);
            call_v(e, 0x571E50, rec, {});                           // SessionRecord_Construct
            i32 cnt = (i32)(int8_t)e.r8(si + 0x2A) - (i32)(int8_t)e.r8(si + 0x29) - (i32)(int8_t)e.r8(si + 0x28) +
                      (i32)(int8_t)e.r8(si + 0x27);
            if (cnt > 0) {
                e.w16(buf, 0);
                call_v(e, 0xBF79F0, 0, {buf + 2, 0, 0x62});          // memset (cdecl)
                u32 len = 0;
                while (e.r8(si + len) != 0) ++len;
                iat(e, 0xCE2268, 0, {0, 0, si, len, buf, 0x32});    // MultiByteToWideChar(CP_ACP, 0, ...)
                call_v(e, 0x67D6B0, rec + 8, {buf});                 // WideString_AssignZ
                e.w32(rec + 0x24, (u32)(i32)(int8_t)e.r8(si + 0x25));
                e.w8(rec + 4, (u8)idx);
                e.w32(rec + 0, 0);
                e.w32(rec + 0x28, (u32)(i32)(int8_t)e.r8(si + 0x28));
                e.w32(rec + 0x2C, (u32)(i32)(int8_t)e.r8(si + 0x27));
                e.w32(rec + 0x30, 0);
                e.w8(rec + 0x48, e.r8(si + 0x2D));
                e.w8(rec + 0x49, e.r8(si + 0x2C));
                for (u32 k = 0; k < 6; ++k) e.w32(rec + 0x88 + 4 * k, e.r32(si + 0x70 + 4 * k));
                for (u32 k = 0; k < 14; ++k) e.w32(rec + 0x4C + 4 * k, e.r32(si + 0x30 + 4 * k));
                e.w32(rec + 0x3C, 0x7D0000);
                e.w32(rec + 0x38, 0x7D0000);
                call_v(e, 0x575150, lst, {rec});                     // add record (copy)
            }
            if (e.r32(rec + 0x20) >= 8) cfree(e, 0, e.r32(rec + 0xC));   // ~wstring
            if (edi >= e.r32(e.r32(it) + 8)) inv(e, 0);
            edi += 4;
            ++idx;
        }
        e.local_release(mk);
    }
    // 00A48CEF
    if (e.r8(s + 0x4C) != 0) {
        u32 nc = e.r32(e.r32(0xE188A8) + 0x207C);
        if (e.r32(nc + 0x9C) == 6 && call_i(e, 0xA39750, nc + 0xC8, {}) == 0x217) {   // PollCreateResult
            u32 v = e.r32(e.r32(e.r32(0xE198B4) + 0x4C) + 0x24);
            call_v(e, 0x76A7A0, e.r32(0xE188A8) + 0x1EF0, {v});
            call_v(e, 0x688AD0, e.r32(0xE198B4), {0x1A});          // PushRequestInterfaceLogged(0x1A)
            e.w8(s + 0x4C, 0);
            return 0;
        }
    }
    if (vb(e, s, 0x40) == 0) vv(e, s, 0x44);
    call_v(e, 0xA4B1F0, s + 0x2098, {});                           // XLiveSession_PollOverlapped
    u32 st = e.r32(s + 0x2098 + 0x158);
    if ((st == 4 || st == 2) && e.r8(s + 0x220D) == 0) e.w8(s + 0x220D, 1);
    if (vb(e, e.r32(0xF8A2FC), 0x198) != 0) {
        const u32 mgr = e.r32(0xF8ABE8);
        u32 m12c = e.r32(mgr + 0x12C);
        if (m12c == 4) {
            const u32 g = e.r32(0xE188A8);
            u32 g73c = e.r32(g + 0x73C), m358 = e.r32(mgr + 0x358);
            u32 edx = m358 < g73c ? g73c : m358;
            u32 g740 = e.r32(g + 0x740), m35c = e.r32(mgr + 0x35C);
            u32 esi = m35c < g740 ? g740 : m35c;
            e.w32(g + 0x650 + 0xEC, edx);
            e.w32(g + 0x650 + 0xF0, esi);
            bool diff = e.r32(mgr + 0x358) != edx;
            e.w32(mgr + 0x12C, 1);
            if (diff || e.r32(mgr + 0x35C) != esi)
                call_v(e, 0xA3F4A0, mgr, {edx, esi});              // RequestUploadStorage
        } else if (m12c == 0xA) {
            const u32 g = e.r32(0xE188A8);
            e.w32(g + 0x650 + 0xEC, 0);
            e.w32(g + 0x650 + 0xF0, 0);
            call_v(e, 0xA3F4A0, mgr, {0, 0});
        }
    }
    if (e.r32(s + 0x1D28) != 0) call_v(e, 0xA46480, s, {xcopy(dt_bits)});   // UpdateFriendsAndVoice(dt)
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// 004DA780 BSP_Game_TeardownSessionState (thiscall, ret 0; SEH frame: the only EH state covers the by-value
// NativeString handed to ResourceManager_DumpCsv). Long linear teardown of the game session: cutscene, dynamics,
// sound listener (2x identity matrix to vfn+4 of 0xF8BBD8 twice, at start and end), input contexts, std::map
// clears (self+0x5B0, self+0x5BC, globals 0xE18A60 / 0xE18A6C), ref-counted objects (InterlockedDecrement IAT
// 0xCE2220 -> vfn 0 when it reaches 0), lists, world, script globals.
template <class E> inline void listener_identity(E& e) {
    const u32 snd = e.r32(0xF8BBD8);
    const u32 m = e.local_mark();
    const u32 mat = e.local(64);
    for (u32 i = 0; i < 16; ++i) e.wf(mat + 4 * i, (i % 5 == 0) ? 1.0f : 0.0f);
    u32 a[4] = {mat, 0, 0, 0};
    e.call(vfn(e, snd, 4), snd, a, 4, RET_VOID);
    e.local_release(m);
}
template <class E> inline void release_ref(E& e, u32 obj) {   // InterlockedDecrement(obj+4) == 0 -> vfn 0 (no args)
    if (iat(e, 0xCE2220, 0, {obj + 4}) == 0) e.call(vfn(e, obj, 0), obj, nullptr, 0, RET_VOID);
}

template <class E>
u32 teardown_4da780(E& e, u32 self) {
    const u32 s = self;
    const u32 st = e.r32(s + 0x5D4);
    if (st == 1 || st == 2 || st == 4) return 0;
    e.w8(0xF874FD, 0);
    u32 mv = e.r32(s + 0x38);
    if (mv != 0 && e.r32(mv + 0x60) == 1) {
        call_v(e, 0x45F600, mv, {});                               // EngineMovie_Stop
        u32 cp = e.r32(s + 0x38);
        if (cp != 0) {
            call_v(e, 0x45D930, cp, {});                           // CutscenePlayer_Destruct
            cfree(e, 0, cp);
            e.w32(s + 0x38, 0);
        }
        e.w32(s + 0x38, 0);
    }
    call_v(e, 0x447060, e.r32(s + 0x30), {});                     // GameDynamicsList_ReleaseAll
    call_v(e, 0x41F600, call_i(e, 0x4218E0, 0, {}), {});          // AvoidZoneManager_GetSingleton()->ClearGroups()
    call_v(e, 0x4CD0F0, s, {1, 0, 1});                            // Game_SetCinematicMode
    call_v(e, 0x76DA60, s + 0x1EF0, {});                          // Session_PurgeNetEntityMessages
    {
        u32 snd = e.r32(0xF8BBD8);
        if (!(e.rf(snd + 0x6C) == 1.0f)) {                         // ucomiss/lahf/jnp: also when NaN
            e.wf(snd + 0x6C, 1.0f);
            u32 s2 = e.r32(0xF8BBD8);
            call_v(e, 0xA7A440, s2, {xcopy(e.r32(s2 + 0x4C))});    // SoundManager_ApplyGlobalLevel
        }
    }
    call_v(e, 0xA77C10, e.r32(0xF8BBCC), {});                     // StreamedDialogManager_ClearChannels
    call_v(e, 0xA77860, e.r32(0xF8BBCC), {0x3F800000u});         // SetTargetLevel(1.0f)
    listener_identity(e);
    listener_identity(e);
    call_v(e, 0x4D8A50, s, {s, 0});                               // cdecl (s, 0)
    call_v(e, 0x4D8AE0, s, {s, 0});
    call_v(e, 0x4D8B70, s, {s, 0});
    call_v(e, 0x4D8C00, s, {s, 0});
    call_v(e, 0x4F8530, s, {0});
    call_v(e, 0x4F85D0, s, {0});
    call_v(e, 0x4F8670, s, {0});
    call_v(e, 0x4F8710, s, {0});
    for (u32 i = 1; i <= 0x1E; ++i) {
        u32 im = call_i(e, 0x4BEC00, 0, {});                      // InputManager_GetSingleton
        if ((i32)call_i(e, 0xA92290, im, {i}) > 1) {               // GetContextLevel
            u32 im2 = call_i(e, 0x4BEC00, 0, {});
            call_v(e, 0xA933F0, im2, {i, 0});                      // SetContextLevel(i, 0)
        }
    }
    {   // std::map clear at self+0x5B0 (header [self+0x5B4], isnil byte +0x11)
        const u32 tr = s + 0x5B0;
        u32 n = e.r32(e.r32(s + 0x5B4) + 4);
        while (e.r8(n + 0x11) == 0) {
            call_v(e, 0x4C1890, tr, {e.r32(n + 8)});               // DestroySubtree(right)
            u32 old = n;
            n = e.r32(n);
            cfree(e, 0, old);
        }
        u32 h = e.r32(tr + 4);
        e.w32(h + 4, h);
        h = e.r32(tr + 4);
        e.w32(tr + 8, 0);
        e.w32(h, h);
        h = e.r32(tr + 4);
        e.w32(h + 8, h);
    }
    {
        const u32 tr = s + 0x5BC;
        call_v(e, 0x4D16C0, tr, {e.r32(e.r32(s + 0x5C0) + 4)});   // GameStringPayloadTree_DestroySubtree(root)
        u32 h = e.r32(tr + 4);
        e.w32(h + 4, h);
        h = e.r32(tr + 4);
        e.w32(tr + 8, 0);
        e.w32(h, h);
        h = e.r32(tr + 4);
        e.w32(h + 8, h);
    }
    call_v(e, 0xA933F0, call_i(e, 0x4BEC00, 0, {}), {0x1E, 0});
    call_v(e, 0xA900F0, e.r32(0xF8BBF4), {});                     // InputDeviceTable_ResetSlots
    call_v(e, 0xAA0E50, call_i(e, 0x4C12B0, 0, {}), {1});         // GuiManager_GetOrCreate()->SetPointerVisible(1)
    for (u32 off : {0x19D4u, 0x19DCu, 0x19E0u}) {
        u32 o = e.r32(s + off);
        if (o != 0) {
            release_ref(e, o);
            e.w32(s + off, 0);
        }
        e.w32(s + off, 0);
    }
    u32 c4;
    if (e.r32(s + 0x1ED4) != 0) {
        call_v(e, 0x4254B0, 0, {0xCE78C4, 0});                    // cdecl
        u32 me = e.r32(s + 0x1ED4);
        if (me != 0) {
            call_v(e, 0x926D90, me, {2});                          // MissionEntity_Kill(2)
            e.w32(s + 0x1ED4, 0);
        }
        e.w32(s + 0x1ED4, 0);
        c4 = e.r32(0xE198C4);
        if (c4 != 0) e.w8(0xE19894, 0);
    } else {
        c4 = e.r32(0xE198C4);
    }
    u32 nd = e.r32(s + 0x19FC);
    if (nd != 0) {
        call_v(e, 0xB6DFA0, nd, {});                               // Node_UnlinkAndRelease
        e.w32(s + 0x19FC, 0);
        c4 = e.r32(0xE198C4);
    }
    if (c4 != 0) {
        vv(e, c4, 0, {1});                                         // scalar deleting dtor(1)
        e.w32(0xE198C4, 0);
    }
    call_v(e, 0x4D2BB0, s, {});                                   // Game_DestroyWorld
    for (u32 k = 0; k < 8; ++k) call_v(e, 0x4BF8E0, s + 0x1964 + 0xC * k, {});   // ParentList_ClearRawHeaderStorage
    u32 sd = e.r32(0xE18680);
    if (sd != 0) call_v(e, 0x46BD10, sd, {});                     // SceneDatabase_ReleaseRecordsAndPending
    u32 rf = e.r32(0xE18A78);
    if (rf != 0) release_ref(e, rf);
    e.w32(0xE18A78, 0);
    call_v(e, 0x8034E0, 0, {});                                   // Recon_DestroyAllSlots
    call_v(e, 0x695E40, 0, {});                                   // Observer_PurgeLocked
    call_v(e, 0x6DB2F0, 0, {});                                   // MarkerClasses_Clear
    {   // vector erase(begin, end) at self+0x718C (checked iterators)
        const u32 v = s + 0x718C;
        u32 last = e.r32(s + 0x7194);
        if (e.r32(s + 0x7190) > last) inv(e, 0);
        u32 first = e.r32(v + 4);
        if (first > e.r32(v + 8)) inv(e, 0);
        const u32 m = e.local_mark();
        const u32 out = e.local(4);
        e.w32(out, first);
        call_v(e, 0x4D17C0, v, {out, v, first, v, last});
        e.local_release(m);
    }
    const u32 mode = e.r32(s + 0x1FE4);
    if (mode != 0) {
        u32 c = s + 0x18F0, a = s + 0x755;
        for (u32 k = 0; k < 8; ++k) {
            e.w8(a - 1, 0);
            e.w8(a, 1);
            e.w16(a + 3, 0xFFFD);
            e.w8(a + 0xB, 0);
            e.w8(a + 0xE, 0);
            e.w32(c, 0);
            e.w32(a + 0x103, 0xFFFFFFFFu);
            c += 4;
            a += 0x118;
        }
    }
    if (e.r32(s + 0x1FE4) == 1) {
        u32 o = e.r32(s + 0x2078);
        if (e.r32(o + 0x9C) == 4 && e.r32(o + 0x9C) != 3) e.w32(o + 0x9C, 3);
    }
    if (e.r32(s + 0x1FE4) == 2) {
        u32 o = e.r32(s + 0x207C);
        if (e.r32(o + 0x9C) == 8 && e.r32(o + 0x9C) != 7) e.w32(o + 0x9C, 7);
    }
    call_v(e, 0xA95CB0, 0, {});                                   // GamepadForce_ClearAllChannels
    u32 lm = e.r32(e.r32(s + 0x1A08) + 4);
    if (lm != 0) call_v(e, 0x6B8AD0, lm, {0xCE4DE0, 0, 0, 2});     // LuaMachine_RunString
    call_v(e, 0x4BFD70, s, {});                                   // Game_ReleaseSessionRenderResources
    {
        u32 r = e.r32(0xF8D394);
        vv(e, r, 0xE8);
    }
    call_v(e, 0x874640, 0, {0});                                  // MissionClock_ResetState(0.0f)
    listener_identity(e);
    listener_identity(e);
    {   // NativeStringSet 0xE18A60 clear
        call_v(e, 0x4CEC60, 0xE18A60, {e.r32(e.r32(0xE18A64) + 4)});
        u32 h = e.r32(0xE18A64);
        e.w32(h + 4, h);
        h = e.r32(0xE18A64);
        e.w32(0xE18A68, 0);
        e.w32(h, h);
        h = e.r32(0xE18A64);
        e.w32(h + 8, h);
    }
    {   // map 0xE18A6C clear (isnil byte +0x19)
        u32 h = e.r32(0xE18A70);
        u32 n = e.r32(h + 4);
        if (e.r8(n + 0x19) == 0) {
            do {
                call_v(e, 0x4C1FF0, 0xE18A6C, {e.r32(n + 8)});
                u32 nx = e.r32(n);
                cfree(e, 0, n);
                n = nx;
            } while (e.r8(n + 0x19) == 0);
            h = e.r32(0xE18A70);
        }
        e.w32(h + 4, h);
        h = e.r32(0xE18A70);
        e.w32(0xE18A74, 0);
        e.w32(h, h);
        h = e.r32(0xE18A70);
        e.w32(h + 8, h);
    }
    e.w8(0xE188BD, 0);
    call_v(e, 0xBE3FD0, 0, {0xCE7B1C});                           // AllocationStats_LogStartupReport (cdecl)
    vv(e, e.r32(0xF8D394), 0x70, {0xCE7B08});
    call_v(e, 0xA7A460, e.r32(0xF8BBD8), {0xCE7AF4});             // SoundSystem_SampleFmodMemoryStats
    vv(e, e.r32(0xF8D394), 0x78, {0xCE7AE0});
    call_v(e, 0xAA0F30, call_i(e, 0x4C12B0, 0, {}), {});
    {   // by-value NativeString {size, ptr} = "..." (0xCE7ACC, 0x11 chars) -> ResourceManager_DumpCsv
        const u32 m = e.local_mark();
        const u32 ns = e.local(8);
        e.w32(ns, 0);
        e.w32(ns + 4, 0);
        call_v(e, 0x41DD40, ns, {0x11, 1});                        // NativeString_Resize
        u32 p = e.r32(ns + 4);
        if (p != 0) call_v(e, 0xBF7680, 0, {p, 0xCE7ACC, e.r32(ns) + 1});   // memcpy (cdecl)
        u32 rm = call_i(e, 0x4C1400, 0, {});                       // ResourceManager_GetSingleton
        call_v(e, 0xB811C0, rm, {e.r32(ns), e.r32(ns + 4)});       // DumpCsv(string by value, callee destroys)
        e.local_release(m);
    }
    call_v(e, 0x4CD0F0, s, {0, 0, 1});
    u32 mo = e.r32(0xE1930C);
    if (mo != 0) call_v(e, 0x549620, mo, {0});                    // MainMenuCommandOwner_SetHelpVariant(0)
    call_v(e, 0xAA0E20, call_i(e, 0x4C12B0, 0, {}), {1});         // GuiAnimatedValue_Restart(1)
    call_v(e, 0xC4D980, e.r32(s + 0x18), {});                     // Dyn_World_FlushPendingBodyRemovals
    call_v(e, 0x4D32A0, s, {});                                   // Game_NilScriptAddedGlobals
    for (u32 o = e.r32(0xE188B4); o != 0; o = e.r32(o + 8)) vv(e, o, 0);
    return 0;
}

// ---------------------------------------------------------------------------------------------------------------
// 00A5E844 BSP_XLivePipe_Create (stdcall 3 args: isServer/processId arg0, arg1 (server context), out ppPipe; ret 0xC;
// /GS frame: cookie 0xE15590 checked by __security_check_cookie 0xBFE120 (ECX = cookie) before every return).
// Real call target (called from 0xA5DE50). Server (arg0 != 0): pipe name from GetCurrentProcessId, DACL with 2
// EXPLICIT_ACCESS entries (local-SID 0x1FFFFF, logon SID 0xC0000000), CreateNamedPipeW. Client (arg0 == 0): name from
// FindParentProcess, CreateFileW + SetNamedPipeHandleState(PIPE_READMODE_MESSAGE). Returns HRESULT
// (Win32 error e -> 0x8007xxxx). Object 0x30 bytes: +4 arg0, +8 pipe handle, +0x1C/+0x24 event, +0x28 arg1, +0x2C mode.
// After SetNamedPipeHandleState the exe jumps onto the `je` of the shared `cmp eax,-1 / je` with the flags of
// `test eax,eax` (fails when the BOOL is 0).
template <class E>
u32 pipe_create_a5e844(E& e, u32 a0, u32 a1, u32 pout) {
    u32 res = 0, edi = 0, sd = 0, r = 0, p = 0, h = 0;
    const u32 m = e.local_mark();
    const u32 L_sid = e.local(4), L_logon = e.local(4), L_acl = e.local(4), L_pid = e.local(4);
    const u32 L_auth = e.local(8), L_name = e.local(0x24), L_ea = e.local(0x40), L_sa = e.local(0xC),
              L_mode = e.local(4);
    if (pout == 0) {
        res = 0x80070057u;
        goto done;
    }
    e.w32(L_sid, 0);
    e.w32(L_logon, 0);
    e.w32(L_acl, 0);
    p = call_i(e, 0xBF681B, 0, {0x30});                            // operator new (cdecl)
    edi = p != 0 ? call_i(e, 0xA5E145, p, {}) : 0;                 // XLivePipe_Construct
    if (edi == 0) {
        res = 0xE;
        goto cleanup;
    }
    e.w32(edi + 4, a0);
    if (a0 != 0) {
        e.w32(L_pid, iat(e, 0xCE21DC, p, {}));                     // GetCurrentProcessId
    } else {
        res = call_i(e, 0xA5E557, p, {L_pid});                     // FindParentProcess(&pid)
        if (res != 0) goto cleanup;
    }
    call_v(e, 0xA5E6CD, 0, {L_name, 0x12, 0xD25D80, e.r32(L_pid)});   // swprintf-like (cdecl)
    if (a0 == 0) goto client;
    e.w32(L_auth, 0);
    e.w8(L_auth + 4, 0);
    e.w8(L_auth + 5, 5);                                           // SECURITY_NT_AUTHORITY
    iat(e, 0xCE22BC, 0, {0});                                      // SetLastError(0)
    if (iat(e, 0xCE2004, 0, {L_auth, 1, 2, 0, 0, 0, 0, 0, 0, 0, L_sid}) == 0) {   // AllocateAndInitializeSid
        r = iat(e, 0xCE2258, 0, {});                               // GetLastError
        res = r != 0 ? r : 0x507;
        e.w32(L_sid, 0);
        goto cleanup2;
    }
    call_v(e, 0xBF79F0, 0, {L_ea, 0, 0x40});                       // memset (cdecl)
    e.w32(L_ea + 0x1C, e.r32(L_sid));
    e.w32(L_ea + 0x00, 0x1FFFFF);
    e.w32(L_ea + 0x04, 3);
    e.w32(L_ea + 0x08, 0);
    e.w32(L_ea + 0x10, 0);
    e.w32(L_ea + 0x14, 0);
    e.w32(L_ea + 0x18, 5);
    res = call_i(e, 0xA5E3D0, 0, {L_logon});                       // CopyLogonSid(&logon)
    if (res != 0) goto cleanup;
    e.w32(L_ea + 0x3C, e.r32(L_logon));
    e.w32(L_ea + 0x20, 0xC0000000u);
    e.w32(L_ea + 0x24 + 0x0, 2);
    e.w32(L_ea + 0x28, 0);
    e.w32(L_ea + 0x30, 0);
    e.w32(L_ea + 0x34, 0);
    e.w32(L_ea + 0x38, 2);
    res = iat(e, 0xCE2038, 0, {2, L_ea, 0, L_acl});                // SetEntriesInAclW
    if (res != 0) goto cleanup;
    iat(e, 0xCE22BC, 0, {0});
    sd = iat(e, 0xCE21F4, 0, {0x40, 0x14});                        // LocalAlloc(LPTR, 20)
    if (sd == 0) goto lasterr;
    iat(e, 0xCE22BC, 0, {0});
    if (iat(e, 0xCE2034, 0, {sd, 1}) == 0) goto lasterr;           // InitializeSecurityDescriptor
    iat(e, 0xCE22BC, 0, {0});
    if (iat(e, 0xCE2030, 0, {sd, 1, e.r32(L_acl), 1}) == 0) goto lasterr;   // SetSecurityDescriptorDacl(sd, TRUE, acl, TRUE)
    e.w32(L_sa, 0xC);
    e.w32(L_sa + 4, sd);
    e.w32(L_sa + 8, 0);
    iat(e, 0xCE22BC, 0, {0});
    h = iat(e, 0xCE21D0, 0, {L_name, 0x40080003, 6, 1, 0x400, 0x400, 0x1388, L_sa});   // CreateNamedPipeW
    e.w32(edi + 8, h);
    goto check_h;
client:
    iat(e, 0xCE22BC, 0, {0});
    h = iat(e, 0xCE2170, 0, {L_name, 0xC0000000u, 0, 0, 3, 0x40000000, 0});   // CreateFileW
    e.w32(edi + 8, h);
    if (h == 0xFFFFFFFFu) goto lasterr;
    e.w32(L_mode, 2);                                              // PIPE_READMODE_MESSAGE
    iat(e, 0xCE22BC, 0, {0});
    // test eax,eax ; jmp 0xA5EA5B (= the `je` after `cmp eax,-1`): fails when the BOOL is 0
    if (iat(e, 0xCE21D4, 0, {e.r32(edi + 8), L_mode, 0, 0}) == 0) goto lasterr;   // SetNamedPipeHandleState
    goto events;
check_h:
    if (h == 0xFFFFFFFFu) goto lasterr;
events:
    iat(e, 0xCE22BC, 0, {0});
    r = iat(e, 0xCE22D4, 0, {0, 1, 1, 0});                         // CreateEventW(NULL, TRUE, TRUE, NULL)
    e.w32(edi + 0x24, r);
    if (r == 0) goto lasterr;
    e.w32(edi + 0x1C, r);
    res = 0;
    if (a1 != 0) {
        e.w32(edi + 0x28, a1);
        e.w32(edi + 0x2C, 2);
    } else {
        e.w32(edi + 0x2C, 1);
    }
    goto cleanup;
lasterr:
    r = iat(e, 0xCE2258, 0, {});
    res = r != 0 ? r : 0x507;
cleanup:
    if (e.r32(L_sid) != 0) iat(e, 0xCE2000, 0, {e.r32(L_sid)});    // FreeSid
    if (e.r32(L_logon) != 0) iat(e, 0xCE21F8, 0, {e.r32(L_logon)});   // LocalFree
cleanup2:
    if (e.r32(L_acl) != 0) iat(e, 0xCE21F8, 0, {e.r32(L_acl)});
    if (sd != 0) iat(e, 0xCE21F8, 0, {sd});
    if (res != 0 && edi != 0) {
        u32 ph = e.r32(edi + 8);
        if (ph != 0xFFFFFFFFu) iat(e, 0xCE225C, 0, {ph});          // CloseHandle
        u32 ev = e.r32(edi + 0x24);
        if (ev != 0) iat(e, 0xCE225C, 0, {ev});
        call_v(e, 0xA5F371, edi, {});                              // XLivePipeProtocol_Destroy
        cfree(e, 0, edi);
        edi = 0;
    }
    e.w32(pout, edi);
    if ((i32)res > 0) res = (res & 0xFFFFu) | 0x80070000u;
done:
    e.local_release(m);
    call_v(e, 0xBFE120, e.r32(0xE15590), {});                      // __security_check_cookie(ECX = cookie)
    return res;
}

}  // namespace net
}  // namespace hl
