// mr_rules.h - mission_rules port (Warning/Marker/PowerUp/Spawn/Recon/MapPing/Dialog), port_mission_rules_1211,
// claude3 11/12/2026. CHUA THU trong game.
//
// Translated instruction by instruction from bsp_vanilla.exe (capstone listings in ../asm, bytes identical in
// bsp_hybrid.exe). Every function is template<class E> over mr_env.h (u32 addresses, no pointer crosses 32/64).
// x87: template R = float (PC24, device thread) or double (PC53, workers); each x87 op = one R op, FSTP dword = st().
// Children that stay in the exe (vcalls, STL iterator ++ / erase, CRT free / new, string, sound, Lua, net) are called
// through e.call in exe order with the exe arguments; ported children (96D540, 968550, 8E8C30) are also called through
// their exe address (when hooked the jmp lands in this port again), so each port equals exactly one exe function.
// Checked-iterator traps (_invalid_parameter_noinfo 0xBF6713) are kept only where they can fire on real data
// (empty-list deref in 8EB110); the others compare a value with itself or with a value already known different.
// The exe SEH frames (EH_prolog) are not rebuilt: no C++ exception crosses these functions in the game.
#pragma once
#include "mr_env.h"

namespace mr {

// ------------------------------------------------------------------ exe addresses
constexpr u32 G_TIME = ::game::exe::var::gameTime;          // float game time (s)
constexpr u32 G_GAME = ::game::exe::var::theGame;          // Game*
constexpr u32 G_APP = ::game::exe::var::view;           // App* (+A4 voice owner, +C4 gui root)
constexpr u32 G_RECON_TIMER = ::game::exe::var::ship::lookNow;   // float, recon refresh countdown
constexpr u32 G_RECON_SLOTS = ::game::exe::var::ship::tables;   // Recon*[3] (0xF874BC..0xF874C8)
constexpr u32 G_MAPPING_CD = ::game::exe::var::data::data_F88C28;    // float, map ping cooldown
constexpr u32 G_DIALOG_MIX = ::game::exe::var::mission::dialogs;    // dialog mixer (+218 primary gain, +21C secondary gain)
constexpr u32 G_WARNMGR = ::game::exe::var::missionEvents;       // WarningManager*
constexpr u32 G_FREE = ::game::exe::fn::ship::deleteSlot;          // CRT free (cdecl)
constexpr u32 G_NEW = ::game::exe::fn::crt::newMemory;           // operator new (cdecl)
constexpr u32 G_MEMCPY = ::game::exe::fn::other::memcpy;        // memcpy (cdecl)
constexpr u32 G_POOL_GET = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;      // SizedStoragePool singleton (no args; caller leaves 3 dwords on stack)
constexpr u32 G_POOL_RET = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;      // SizedStoragePool::ReturnBlock(ptr, size, 1), thiscall
constexpr u32 G_STR_RESIZE = ::game::exe::fn::other::BSP_NativeString_Resize;    // NativeString::Resize(n, 1)
constexpr u32 G_STR_ASSIGN_C = ::game::exe::fn::other::BSP_NativeString_AssignCString;  // NativeString::AssignCString(const char*)
constexpr u32 IAT_ENTER_CS = ::game::exe::var::imports::enterCriticalSection;    // [IAT] EnterCriticalSection (stdcall)
constexpr u32 IAT_LEAVE_CS = ::game::exe::var::imports::leaveCriticalSection;    // [IAT] LeaveCriticalSection (stdcall)

template <class E>
inline u32 call_x(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a, int kind = RET_EAX) {
    return e.call(target, ecx, a.begin(), (int)a.size(), kind, edx).eax;
}
// x87 PC24 keeps the 15-bit exponent: a product is rounded to 24 significant bits but NOT to the float range, so a
// tiny intermediate is not denormalised until the final FSTP dword (harness 11/12: gain 80000004 vs 80000005).
// xmul/xadd carry such values in a double: PC24 -> r24 (24-bit RNE, wide exponent), PC53 -> plain double op.
inline double r24(double x) {
    if (x == 0.0 || !std::isfinite(x)) return x;
    int ex;
    const double m = std::frexp(x, &ex);   // 0.5 <= |m| < 1: a normal float, (float)m rounds to 24 bits RNE
    return std::ldexp((double)(float)m, ex);
}
template <class R> inline double xmul(double a, double b) { return sizeof(R) == 4 ? r24(a * b) : a * b; }
template <class R> inline double xadd(double a, double b) { return sizeof(R) == 4 ? r24(a + b) : a + b; }
// float bits of an x87 copy: FLD dword / FSTP dword (sNaN comes out quiet)
inline u32 fcopy(u32 b) { return x87copy(b); }

// ================================================================== tiny leaves
// 007018A0 Warning_RemapKind (ecx = kind) -> 1 / 2 / 3
inline u32 remap_kind_7018a0(u32 k) { return k == 0 ? 1u : (k != 1 ? 3u : 2u); }

// 004B5530 ParticipantSlot_IsActive: [8] && (![9] || [0A])
template <class E>
u32 participant_is_active_4b5530(E& e, u32 s) {
    if (e.r8(s + 8) == 0) return 0;
    if (e.r8(s + 9) == 0) return 1;
    return e.r8(s + 0xA) != 0 ? 1u : 0u;
}

// 008E3710 PowerupSlotRecord_Reset -> eax = self
template <class E>
u32 powerup_slot_reset_8e3710(E& e, u32 s) {
    e.w32(s + 8, 0);
    e.w8(s + 0x14, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 4, 0);
    e.w8(s, 0);
    return s;
}

// 008E25F0 MapPing_ResetCooldown
template <class E>
void mapping_reset_cooldown_8e25f0(E& e) { e.w32(G_MAPPING_CD, 0); }

// 00A77820 / 00A77830 LogicalDialog_PrimaryGain / SecondaryGain (ST0 = float field)
template <class E>
float dialog_gain_a77820(E& e, u32 off) { return e.rf(e.r32(G_DIALOG_MIX) + off); }

// 006D61F0 MarkerInstance_Tick(dt): vt+8 (no args; the callee is ret 0 and never sees dt)
template <class E>
void marker_tick_6d61f0(E& e, u32 s) { call_v(e, vfn(e, s, 8), s, {}); }

// 0094C8F0 SpawnManager_TickThunk(dt): DrainOneRequest (ret 0) on the same ECX
template <class E>
void spawn_tick_94c8f0(E& e, u32 s) { call_v(e, ::game::exe::fn::other::BSP_SpawnManager_DrainOneRequest, s, {}); }

// 00809C10 UnitRepairZoneSlot_Update(dt)
template <class E>
void repairzone_slot_update_809c10(E& e, u32 s, u32 dt) {
    const u32 a = e.r32(s + 8);
    if (a) call_v(e, ::game::exe::fn::ships::RepairZoneArea_UpdateFromOwnerPose, a, {fcopy(dt)});   // RepairZoneArea_UpdateFromOwnerPose(float)
}

// 00928570 entity unlink from parent list (eax = 0 or the erase result)
template <class E>
u32 entity_unlink_928570(E& e, u32 s) {
    const u32 par = e.r32(s + 0x30);
    for (u32 n = e.r32(par + 0x28); n; n = e.r32(n + 4))
        if (e.r32(n + 8) == s) return call_i(e, ::game::exe::fn::list::erase, par + 0x24, {n});   // UnitList_EraseNode
    return 0;
}

// ================================================================== WarningManager
// 00968550 WarningManager_UpdateDeadlines
template <class E>
void warn_update_deadlines_968550(E& e, u32 s) {
    if (e.r32(s + 0x178) != 0 && e.rf(G_TIME) > e.rf(s + 0x174)) e.w32(s + 0x178, 0);
    if (e.r32(s + 0x180) != 0 && e.rf(G_TIME) > e.rf(s + 0x17C)) {
        e.w32(s + 0x180, 0);
        const u32 o = e.r32(e.r32(e.r32(G_APP) + 0xC4) + 0x60);
        call_v(e, vfn(e, o, 0x34), o, {0});
    }
}

// 0096D540 WarningManager_PollPrompt
template <class E>
void warn_poll_prompt_96d540(E& e, u32 s) {
    const u32 p = s + 0x19C;   // NativeString: prompt Lua function name
    if (e.r32(p) == 0) return;
    if ((call_i(e, ::game::exe::fn::input::actionPressed, e.r32(G_GAME), {3}) & 0xFF) == 0) return;   // InputAction_WasPressedThisFrame(3)
    const u32 c = e.r32(e.r32(G_GAME) + 0x1ED4);
    if (c && (call_i(e, vfn(e, c, 0x5C), c, {0x54}) & 0xFF)) {
        const u32 c2 = e.r32(e.r32(G_GAME) + 0x1ED4);
        if (c2) e.w8(c2 + 0x390, 1);
    }
    call_v(e, ::game::exe::fn::menu::callLua, e.r32(e.r32(G_GAME) + 0x1A08), {0, p, 0, 0, 0xFFFFFFFFu});   // MissionLuaHost_CallNamedThreadSafe
    call_v(e, G_STR_ASSIGN_C, p, {::game::exe::var::strings::empty});                                            // prompt = ""
}

// 00987590 WarningManager_Update(dt)
template <class R, class E>
void warn_update_987590_t(E& e, u32 s, u32 dt) {
    call_v(e, ::game::exe::fn::camera::BSP_WarningManager_PumpInputChannel, s, {});   // PumpInputChannel
    const float acc = st<R>((R)fbits(dt) + (R)e.rf(s + 0x198));
    e.wf(s + 0x198, acc);
    if (acc > 4.0f) {   // [0xCE3D34] = 4.0f (.rdata constant)
        e.w32(s + 0x198, 0);
        call_v(e, ::game::exe::fn::other::BSP_WarningManager_ScanProximity, s, {});   // ScanProximity
    }
    call_v(e, ::game::exe::fn::other::BSP_WarningManager_PollPrompt, s, {});   // PollPrompt
    call_v(e, ::game::exe::fn::other::BSP_WarningManager_UpdateDeadlines, s, {});   // UpdateDeadlines
    if (e.r32(s + 0xE8) == 0) return;
    const u32 L = s + 0xE0;       // std::list<Warning*> waiting (head +4, size +8)
    u32 nxt = e.r32(e.r32(s + 0xE4));
    u32 best = 0;
    for (;;) {
        if (nxt == e.r32(L + 4)) break;
        const u32 cur = nxt;
        nxt = e.r32(cur);
        u32 w = e.r32(cur + 8);
        const double life = (double)e.rf(w + 0x10);
        const double now = (double)e.rf(G_TIME);
        const double t0 = call_d(e, vfn(e, w, 0x1C), w, {});   // start time
        const R el = (R)(now - t0);                            // FSUBR qword: one rounding at PC
        if (life > (double)el) {
            w = e.r32(cur + 8);
            if ((call_i(e, ::game::exe::fn::sound::VoiceManager_CanPlay, e.r32(e.r32(G_APP) + 0xA4), {w + 0x14}) & 0xFF) == 0) continue;   // VoiceManager_CanPlay
            if (best) {
                const double pw = call_d(e, vfn(e, w, 0x18), w, {});   // priority
                const double pb = call_d(e, vfn(e, best, 0x18), best, {});
                if (!(pw > pb)) continue;
            }
            best = w;
        } else {
            const u32 x = e.r32(cur + 8);
            if (x) {
                call_v(e, vfn(e, x, 0), x, {1});   // scalar deleting destructor
                e.w32(cur + 8, 0);
            }
            e.w32(e.r32(cur + 4), e.r32(cur));
            e.w32(e.r32(cur) + 4, e.r32(cur + 4));
            call_v(e, G_FREE, 0, {cur});
            e.w32(L + 8, e.r32(L + 8) - 1);
        }
    }
    if (best) call_v(e, ::game::exe::fn::other::BSP_WarningManager_ApplyWarning, s, {best});   // ApplyWarning
}
template <class E>
void warn_update_987590(E& e, u32 s, u32 dt) {
    if (pc_mode() == PC53) warn_update_987590_t<double>(e, s, dt); else warn_update_987590_t<float>(e, s, dt);
}

// 0096BF70 WarningManager_ClearWaitingQueue
template <class E>
void warn_clear_waiting_96bf70(E& e, u32 s) {
    const u32 cs = e.r32(s + 0x24);   // lock {CRITICAL_SECTION, +18 depth}
    if (cs) {
        call_v(e, e.r32(IAT_ENTER_CS), 0, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    const u32 L = s + 0xE0;
    for (u32 n = e.r32(e.r32(s + 0xE4)); n != e.r32(L + 4); n = e.r32(n)) {
        const u32 w = e.r32(n + 8);
        if (w) {
            call_v(e, vfn(e, w, 0), w, {1});
            e.w32(n + 8, 0);
        }
    }
    const u32 h = e.r32(L + 4);
    u32 n = e.r32(h);
    e.w32(h, h);
    e.w32(e.r32(L + 4) + 4, e.r32(L + 4));
    e.w32(L + 8, 0);
    if (n != e.r32(L + 4)) {
        do {
            const u32 nx = e.r32(n);
            call_v(e, G_FREE, 0, {n});
            n = nx;
        } while (n != e.r32(L + 4));
    }
    const u32 app = e.r32(G_APP);
    if (app) call_v(e, ::game::exe::fn::menu::VoiceOwner_StopAndClear, e.r32(app + 0xA4), {});   // VoiceOwner_StopAndClear
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        call_v(e, e.r32(IAT_LEAVE_CS), 0, {cs});
    }
}

// ================================================================== Dialog
// 00A78820 LogicalDialog_Update(dt, volume)
template <class R, class E>
void dialog_update_a78820_t(E& e, u32 s, u32 dt, u32 vol) {
    if (e.r8(s + 0x4D)) {
        const float v = st<R>((R)e.rf(s + 0x2C) - (R)fbits(dt));
        e.wf(s + 0x2C, v);
        if (!(0.0f < v) && v == v) {   // FLDZ/FCOMIP: jb skips "0 < v" and unordered
            e.w8(s + 0x4D, 0);
            e.w8(s + 0x4C, 1);
            call_v(e, ::game::exe::fn::mission::LogicalDialogConfiguration_Assign, s + 0x10, {s + 0x30});   // LogicalDialogConfiguration_Assign
            call_v(e, ::game::exe::fn::other::BSP_LogicalDialogConfiguration_ClearReferences, s + 0x30, {});           // LogicalDialogConfiguration_ClearReferences
        }
    }
    const u32 snd = e.r32(s + 4);
    if (snd) {
        const double g0 = call_d(e, vfn(e, s, 0), s, {});
        const double g0r = sizeof(R) == 4 ? r24(g0) : g0;
        const float g = (float)xmul<R>(xmul<R>(g0r, (double)e.rf(s + 0x54)), (double)fbits(vol));
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_SetGain, e.r32(s + 4), {bitsf(g)});        // SoundStream_SetGain
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_Update, e.r32(s + 4), {fcopy(dt)});      // SoundStream_Update
    }
}
template <class E>
void dialog_update_a78820(E& e, u32 s, u32 dt, u32 vol) {
    if (pc_mode() == PC53) dialog_update_a78820_t<double>(e, s, dt, vol); else dialog_update_a78820_t<float>(e, s, dt, vol);
}

// ================================================================== MapPing
// 008E2BF0 MapPingList_PruneExpired: erase every entry with time >= expire (+18)
template <class E>
void mapping_prune_8e2bf0(E& e, u32 s) {
    const u32 L = s + 4;
    u32 nxt = e.r32(e.r32(s + 8));
    for (;;) {
        if (nxt == e.r32(L + 4)) return;
        const u32 cur = nxt;
        nxt = e.r32(nxt);
        const float now = e.rf(G_TIME), ex = e.rf(cur + 0x18);
        if (now < ex || now != now || ex != ex) continue;   // jb: below or unordered
        e.w32(e.r32(cur + 4), e.r32(cur));
        e.w32(e.r32(cur) + 4, e.r32(cur + 4));
        call_v(e, G_FREE, 0, {cur});
        e.w32(L + 8, e.r32(L + 8) - 1);
    }
}

// ================================================================== Recon
// 008053C0 Recon_EnsureSlot (ecx = side 0..2) -> slot
template <class E>
u32 recon_ensure_slot_8053c0(E& e, u32 side) {
    const u32 a = G_RECON_SLOTS + side * 4;
    u32 v = e.r32(a);
    if (v) return v;
    const u32 p = call_i(e, G_NEW, 0, {0x12A0});
    v = p ? call_i(e, ::game::exe::fn::other::BSP_Recon_ConstructSlot, p, {side}) : 0;   // Recon_ConstructSlot
    e.w32(a, v);
    return v;
}

// 00803D40 Recon_FilterUndetectedUnit (fastcall: ecx = side, edx = unit) -> unit or 0
template <class E>
u32 recon_filter_undetected_803d40(E& e, u32 side, u32 unit) {
    if (!unit) return 0;
    if (call_i(e, vfn(e, unit, 0x5C), unit, {2}) & 0xFF) {   // IsKindOf(2)
        const u32 r = side * 0x34 + unit;
        const u32 cnt = e.r8(r + 0x1F8) ? e.r32(r + 0x1F0) : e.r32(r + 0x1EC);
        if ((i32)cnt < 1) return 0;
    }
    return unit;
}

// 008079B0 Recon_ServicePeriodicRefresh(dt) (ecx unused)
template <class R, class E>
void recon_periodic_8079b0_t(E& e, u32 dt) {
    const float t = st<R>((R)e.rf(G_RECON_TIMER) - (R)fbits(dt));
    e.wf(G_RECON_TIMER, t);
    if (!(0.0f > t)) return;   // FCOMI 0,t: jbe returns on 0 <= t and unordered
    const float u = st<R>((R)t + (R)3.0);
    e.wf(G_RECON_TIMER, u > 0.0f ? u : 0.0f);
    for (u32 a = G_RECON_SLOTS; a < G_RECON_SLOTS + 12; a += 4) {
        const u32 r = e.r32(a);
        if (!r) continue;
        call_v(e, ::game::exe::fn::planes::rebuildSightings, r, {});   // Recon_RebuildSlotLists
        if (e.r8(r + 0x25)) call_v(e, ::game::exe::fn::other::BSP_Recon_PublishSlotTable, r, {e.r32(e.r32(e.r32(G_GAME) + 0x1A08) + 4)});   // PublishSlotTable(L)
        e.w8(r + 0x25, 0);
    }
}
template <class E>
void recon_periodic_8079b0(E& e, u32 dt) {
    if (pc_mode() == PC53) recon_periodic_8079b0_t<double>(e, dt); else recon_periodic_8079b0_t<float>(e, dt);
}

// 008DDF90 SzurkeNyil_ContainsUnit(unit) -> al
template <class E>
u32 szurke_contains_8ddf90(E& e, u32 s, u32 unit) {
    if (e.r32(s + 0x20) == 0) return 0;
    u32 u = unit;
    if ((call_i(e, vfn(e, u, 0x5C), u, {5}) & 0xFF) == 0) {
        if ((call_i(e, vfn(e, u, 0x5C), u, {0x18}) & 0xFF) == 0) return 0;
        u = e.r32(u + 0x3D0);   // plane -> squadron
    }
    return call_i(e, ::game::exe::fn::other::fn_8DDF00, s, {u});
}

// ================================================================== triggers
// 00750000 ProximityTrigger_Check(unused): fire when radius (+5C) > dx*dx + dz*dz
template <class R, class E>
void proximity_check_750000_t(E& e, u32 s) {
    const u32 ent = e.r32(e.r32(s + 4) + 0x28);
    if (e.r8(ent + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, ent, {});   // EntityPose_RefreshWorld
    const float px = fbits(fcopy(e.r32(ent + 0xFC)));
    const float pz = fbits(fcopy(e.r32(ent + 0x104)));
    const u32 mk = e.local_mark();
    const u32 out = e.local(12);
    call_v(e, ::game::exe::fn::orderTarget::position, s + 0x44, {out});   // TargetDescriptor_ResolvePosition(&vec3)
    const float dx = st<R>((R)px - (R)e.rf(out));
    const float dz = st<R>((R)pz - (R)e.rf(out + 8));
    e.local_release(mk);
    const double xx = xmul<R>(dx, dx);
    const double zz = xmul<R>(dz, dz);
    const float d2 = (float)xadd<R>(xadd<R>(xx, 0.0), zz);   // the exe adds 0*0 for y
    if (e.rf(s + 0x5C) > d2) call_v(e, ::game::exe::fn::script::BSP_LuaTrigger_FireCallback, s, {});   // LuaTrigger_FireCallback
}
template <class E>
void proximity_check_750000(E& e, u32 s) {
    if (pc_mode() == PC53) proximity_check_750000_t<double>(e, s); else proximity_check_750000_t<float>(e, s);
}

// ================================================================== PowerUp
// 008E8C30 PowerUpManager_ExpireModifier(mod)
template <class E>
void powerup_expire_8e8c30(E& e, u32 s, u32 mod) {
    const u32 item = e.r32(mod);
    if (item) {
        if (e.r32(e.r32(item + 4) + 8) == 2) {
            e.w32(item, e.r32(item) - 1);
        } else {
            const u32 l = item + 0x10;
            for (u32 n = e.r32(e.r32(item + 0x14)); n != e.r32(l + 4); n = e.r32(n)) {
                if (e.r32(n + 8) == mod) {
                    e.w32(mod, 0);
                    const u32 mk = e.local_mark();
                    const u32 it = e.local(8);
                    call_v(e, ::game::exe::fn::network::function_8E5610, l, {it, l, n});   // list::erase(out, where)
                    e.local_release(mk);
                    break;
                }
            }
        }
    }
    const u32 k = e.r32(mod + 4) * 12;
    const u32 l2 = s + k + 0x80;
    u32 n = e.r32(e.r32(s + k + 0x84));
    for (; n != e.r32(l2 + 4); n = e.r32(n))
        if (n + 8 == mod) break;
    if (n != e.r32(l2 + 4)) {
        const u32 g = e.r32(G_GAME);
        const u32 mk = e.local_mark();
        if (e.r32(g + 0x1FE4) == 1) {   // network session: send SessionMessage68
            const u32 msg = e.local(0x44);
            const u32 m = call_i(e, ::game::exe::fn::mission::messageModifier, msg, {mod, 2});   // SessionMessage68_ConstructFromModifier
            call_v(e, ::game::exe::fn::mission::sendToAll, e.r32(G_GAME) + 0x1EF0, {m, 0});
            e.w32(msg, ::game::exe::var::text::Yv);                               // ~Message: base vtable, free string
            const u32 sp = e.r32(msg + 0x40);
            if (sp) {
                const u32 pool = call_i(e, G_POOL_GET, 0, {});
                call_v(e, G_POOL_RET, pool, {sp, e.r32(msg + 0x3C) + 1, 1});
            }
        }
        const u32 it = e.local(8);
        call_v(e, ::game::exe::fn::mission::function_8E8370, l2, {it, l2, n});   // list::erase
        e.local_release(mk);
    }
    if (item && e.r32(e.r32(item + 4) + 8) == 2 && (i32)e.r32(item) < 1 && e.r32(item + 0xC) == 0)
        call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_RemoveItem, s, {item});   // PowerUpManager_RemoveItem
}

// 008EB110 PowerUpManager_Update (ret 0)
template <class R, class E>
void powerup_update_8eb110_t(E& e, u32 s) {
    call_v(e, ::game::exe::fn::planes::PowerUpManager_BindPendingFlights, s, {});   // BindPendingFlights
    const u32 tb = e.r32(G_TIME);
    const float t = fbits(tb);
    for (u32 k = 0; k < 16; ++k) {   // 16 timed-modifier lists (+80 + 12k; head at +84)
        const u32 hp = s + 0x84 + 12 * k;
        u32 n = e.r32(e.r32(hp));
        while (n != e.r32(hp)) {
            const float ex = e.rf(n + 0x20);
            const u32 cur = n;
            n = e.r32(n);
            if (t > ex) call_v(e, ::game::exe::fn::mission::expireModifier, s, {cur + 8});   // ExpireModifier
        }
    }
    const u32 mk = e.local_mark();
    const u32 it = e.local(8);   // map iterator {container, node}
    {
        const u32 k = e.r32(e.r32(G_GAME) + 0x18EC) * 12;
        e.w32(it, s + k + 0x14C);
        e.w32(it + 4, e.r32(e.r32(s + k + 0x150)));
    }
    for (;;) {
        const u32 k = e.r32(e.r32(G_GAME) + 0x18EC) * 12;
        const u32 cont = e.r32(it), node = e.r32(it + 4);
        if (cont == 0 || cont != s + k + 0x14C) invalid_param(e);
        if (node == e.r32(s + k + 0x150)) break;
        float when;
        if (e.r8(node + 0x24)) when = st<R>((R)e.rf(e.r32(node + 0x18) + 0x80) + (R)e.rf(G_TIME));
        else when = e.rf(node + 0x20);
        if (t > when && e.r8(node + 0x10) == 0) {
            e.w8(node + 0x10, 1);
            const u32 k2 = e.r32(e.r32(G_GAME) + 0x18EC) * 12;
            if (e.r32(s + k2 + 0x28) != 0) {
                const u32 str = e.local(8);   // NativeString {len, ptr}
                e.w32(str, 0);
                e.w32(str + 4, 0);
                call_v(e, G_STR_RESIZE, str, {9, 1});
                if (e.r32(str + 4)) call_v(e, G_MEMCPY, 0, {e.r32(str + 4), ::game::exe::var::text::pup_ready, e.r32(str) + 1});
                const u32 side = e.r32(e.r32(G_GAME) + 0x18EC);
                const u32 k3 = side * 12;
                const u32 head = e.r32(s + k3 + 0x24);
                const u32 last = e.r32(head + 4);
                if (last == head) invalid_param(e);
                if (last == e.r32(s + k3 + 0x24)) invalid_param(e);
                call_v(e, ::game::exe::fn::other::BSP_WarningManager_ReportPowerup, e.r32(G_WARNMGR), {side, last + 8, str});   // WarningManager_ReportPowerup
                if (e.r32(str + 4)) {
                    const u32 pool = call_i(e, G_POOL_GET, 0, {});
                    call_v(e, G_POOL_RET, pool, {e.r32(str + 4), e.r32(str) + 1, 1});
                }
            }
        }
        call_v(e, 0x613760, it, {});   // map iterator ++
    }
    e.local_release(mk);
}
template <class E>
void powerup_update_8eb110(E& e, u32 s) {
    if (pc_mode() == PC53) powerup_update_8eb110_t<double>(e, s); else powerup_update_8eb110_t<float>(e, s);
}

// ================================================================== Marker
// 006DC1A0 MarkerManager_Update(dt)
template <class R, class E>
float marker_pulse_t(E& e) {   // |cos(2 * (game+64C - [E19970]))| as stored by the exe (float)
    const R d = (R)e.rf(e.r32(G_GAME) + 0x64C) - (R)e.rf(::game::exe::var::data::data_E19970);
    const float a = st<R>(d + d);
    const float c = st<R>((R)std::cos((double)a));   // FCOS
    return fbits(bitsf(c) & 0x7FFFFFFFu);
}
template <class R, class E>
void marker_update_6dc1a0_t(E& e, u32 s, u32 dt) {
    const u32 mk = e.local_mark();
    const u32 it1 = e.local(8), it2 = e.local(8), col = e.local(16);
    // two map<.., map<.., MarkerInstance*>> (+14 inner at node+10, ++ 6D6B70; +20 inner at node+18, ++ 6D7DA0)
    for (int pass = 0; pass < 2; ++pass) {
        const u32 M = s + (pass ? 0x20 : 0x14);
        const u32 inner = pass ? 0x18 : 0x10;
        e.w32(it1, M);
        e.w32(it1 + 4, e.r32(e.r32(M + 4)));
        for (;;) {
            const u32 node = e.r32(it1 + 4);
            if (node == e.r32(M + 4)) break;
            const u32 IC = node + inner;
            e.w32(it2, IC);
            e.w32(it2 + 4, e.r32(e.r32(IC + 4)));
            for (;;) {
                const u32 n2 = e.r32(it2 + 4);
                if (n2 == e.r32(e.r32(it1 + 4) + inner + 4)) break;   // end of the CURRENT outer node's map
                const u32 inst = e.r32(n2 + 0x14);
                if (inst) call_v(e, vfn(e, inst, 4), inst, {fcopy(dt)});   // MarkerInstance::Tick(dt)
                call_v(e, ::game::exe::fn::other::fn_6D7D20, it2, {});
            }
            call_v(e, pass ? ::game::exe::fn::other::fn_6D7DA0 : ::game::exe::fn::other::fn_6D6B70, it1, {});
        }
    }
    // +2C: pulse scale (+94 = |cos| * 0.28)
    e.w32(it1, s + 0x2C);
    e.w32(it1 + 4, e.r32(e.r32(s + 0x30)));
    while (e.r32(it1 + 4) != e.r32(s + 0x30)) {
        const u32 obj = e.r32(e.r32(it1 + 4) + 0xC);
        const float c = marker_pulse_t<R>(e);
        e.wf(obj + 0x94, st<R>((R)c * (R)0.2800000011920929));
        call_v(e, ::game::exe::fn::other::fn_6D6AD0, it1, {});
    }
    // +38: highlight pulse
    e.w32(it1, s + 0x38);
    e.w32(it1 + 4, e.r32(e.r32(s + 0x3C)));
    while (e.r32(it1 + 4) != e.r32(s + 0x3C)) {
        call_x(e, ::game::exe::fn::render::BSP_GuiElement_ApplyHighlightPulse, e.r32(e.r32(it1 + 4) + 0xC), 1, {1, 0, 0x3F800000u}, RET_VOID);   // ApplyHighlightPulse
        call_v(e, ::game::exe::fn::other::fn_6D6AD0, it1, {});
    }
    // +44: alpha = |cos| * 0.75 + 0.25
    e.w32(it1, s + 0x44);
    e.w32(it1 + 4, e.r32(e.r32(s + 0x48)));
    while (e.r32(it1 + 4) != e.r32(s + 0x48)) {
        const u32 obj = e.r32(e.r32(it1 + 4) + 0xC);
        const float c = marker_pulse_t<R>(e);
        call_v(e, vfn(e, obj, 0x54), obj, {col});   // GetColor(&rgba)
        e.wf(col + 0xC, st<R>((R)c * (R)0.75 + (R)0.25));
        call_v(e, vfn(e, obj, 0x50), obj, {col});   // SetColor(&rgba)
        call_v(e, ::game::exe::fn::other::fn_6D6AD0, it1, {});
    }
    e.local_release(mk);
}
template <class E>
void marker_update_6dc1a0(E& e, u32 s, u32 dt) {
    if (pc_mode() == PC53) marker_update_6dc1a0_t<double>(e, s, dt); else marker_update_6dc1a0_t<float>(e, s, dt);
}

// ================================================================== batch 2 (warning list / powerup rules / recon)
// 0096C280 WarningList_RemoveByValue(const T* v): erase every node with value == *v (end captured once)
template <class E>
void warnlist_remove_96c280(E& e, u32 s, u32 pv) {
    const u32 head = e.r32(s + 4);
    const u32 v = e.r32(pv);
    u32 n = e.r32(head);
    while (n != head) {
        if (e.r32(n + 8) == v) {
            const u32 nx = e.r32(n);
            if (n != e.r32(s + 4)) {
                e.w32(e.r32(n + 4), nx);
                e.w32(e.r32(n) + 4, e.r32(n + 4));
                call_v(e, G_FREE, 0, {n});
                e.w32(s + 8, e.r32(s + 8) - 1);
            }
            n = nx;
        } else {
            n = e.r32(n);
        }
    }
}

// 00976B00 Warning_AddMessage(name): {vtbl CF0DD0, MessageRecord*, remapped kind} -> 5BB020(this+14)
template <class E>
void warning_add_message_976b00(E& e, u32 s, u32 name) {
    const u32 g = e.r32(G_GAME);
    const u32 side = e.r32(g + 0x18EC);
    const u32 kind = remap_kind_7018a0(e.r32(e.r32(g + side * 4 + 0x18CC) + 0x28));   // 007018A0 (pure, inlined)
    const u32 rec = call_i(e, ::game::exe::fn::mission::findVoice, e.r32(e.r32(G_GAME) + 0x21DC), {name, 0});    // MessageRecord_ResolveNamed
    const u32 mk = e.local_mark();
    const u32 m = e.local(12);
    e.w32(m, ::game::exe::vtable::Clip);
    e.w32(m + 4, rec);
    e.w32(m + 8, kind);
    call_v(e, ::game::exe::fn::other::fn_5BB020, s + 0x14, {m});
    e.local_release(mk);
}

// 008E9630 PowerUpManager_OnObservedReleased(obj)
template <class E>
void powerup_on_released_8e9630(E& e, u32 s, u32 obj) {
    if (call_i(e, vfn(e, obj, 4), obj, {}) == 0) return;
    const u32 a = call_i(e, vfn(e, obj, 4), obj, {});
    if (call_i(e, vfn(e, a, 0x64), a, {}) == 0) return;
    const u32 b = call_i(e, vfn(e, obj, 4), obj, {});
    const u32 id = call_i(e, vfn(e, b, 0x64), b, {});
    call_v(e, ::game::exe::fn::other::BSP_PowerUpManager_RemoveItemsBoundTo, s, {id});   // RemoveItemsBoundTo
}

// 008ED9C0 PowerUpManager_LocalPlayerHasUsableItem -> al (works on a copy of the local side's item list)
template <class E>
u32 powerup_local_has_usable_8ed9c0(E& e, u32 s) {
    const u32 side = e.r32(e.r32(G_GAME) + 0x18EC);
    const u32 mk = e.local_mark();
    const u32 cp = e.local(12);
    call_v(e, ::game::exe::fn::planes::STL_List_CopyConstruct, cp, {s + side * 12 + 0x20});   // list copy-construct
    u32 found = 0;
    for (u32 n = e.r32(e.r32(cp + 4)); n != e.r32(cp + 4); n = e.r32(n)) {
        if (e.r32(e.r32(n + 0xC) + 8) == 3 || e.r32(n + 0x14) != 0) { found = 1; break; }
    }
    call_v(e, ::game::exe::fn::mission::fn_8E7DA0, cp, {});                    // clear
    call_v(e, G_FREE, 0, {e.r32(cp + 4)});         // free head
    e.local_release(mk);
    return found;
}

// 008E3680 PowerupClass_UnitKindMaskAccepts (fastcall: ecx = unit, edx = powerup class) -> al
template <class E>
u32 powerup_class_accepts_8e3680(E& e, u32 unit, u32 cls) {
    if (!unit) return 0;
    const u32 m = e.r32(cls + 0x88);
    if (m == 0xF) return 1;
    auto kind = [&](u32 k) { return (call_i(e, vfn(e, unit, 0x5C), unit, {k}) & 0xFF) != 0; };
    if (kind(8)) return (m >> 1) & 1;          // ship
    if (kind(6)) return m & 1;                 // plane
    if (kind(0x18) || kind(0xF)) return (m >> 2) & 1;
    if (call_i(e, ::game::exe::fn::mission::isFixed, unit, {}) & 0xFF) return (m >> 3) & 1;   // Entity_IsStaticInstallation
    return 0;
}

// 0097FF90 PowerupWarning_Activate / 00980070 (same bytes): stamp time, pick a message variant, AddMessage
template <class E>
void powerup_warning_activate_97ff90(E& e, u32 s) {
    e.w32(s + 0xC, 1);
    e.w32(s + 0x10, e.r32(G_TIME));
    const u32 wm = e.r32(G_WARNMGR);
    const u32 key = call_i(e, ::game::exe::fn::mission::variantsOf, wm + 0x108, {s + 4});   // PowerupRandomNameMap_LookupOrInsert
    const u32 v = call_i(e, ::game::exe::fn::mission::pickVariant, wm, {key});              // WarningMessageTable_PickVariant -> NativeString*
    const u32 mk = e.local_mark();
    const u32 str = e.local(8);
    e.w32(str, 0);
    e.w32(str + 4, 0);
    if (str != v) {
        call_v(e, G_STR_RESIZE, str, {e.r32(v), 1});
        if (e.r32(v)) call_v(e, G_MEMCPY, 0, {e.r32(str + 4), e.r32(v + 4), e.r32(str)});
    }
    call_v(e, ::game::exe::fn::mission::addClip, s, {str});   // Warning_AddMessage
    if (e.r32(str + 4)) {
        const u32 pool = call_i(e, G_POOL_GET, 0, {});
        call_v(e, G_POOL_RET, pool, {e.r32(str + 4), e.r32(str) + 1, 1});
    }
    e.local_release(mk);
}

// 008E62A0 PowerUp_AppliesToUnit(unit) -> al
template <class E>
u32 powerup_applies_8e62a0(E& e, u32 s, u32 unit) {
    if ((call_x(e, ::game::exe::fn::other::BSP_PowerupClass_UnitKindMaskAccepts, unit, e.r32(s + 4), {}) & 0xFF) == 0) return 0;   // UnitKindMaskAccepts
    const u32 cls = e.r32(s + 4);
    const u32 t = e.r32(cls + 8);
    if (t == 3 && e.r32(s + 8) != 0) {
        const u32 m = e.r32(cls + 0x84);
        const u32 o = e.r32(e.r32(s + 8) + 4);
        if (m == 4 && e.r32(unit + 0x180) == e.r32(o + 0x180)) return 1;
        if (m != 5) return 0;
        return e.r32(unit + 0x54) == e.r32(o + 0x54) ? 1u : 0u;
    }
    if (t != 2) return 0;
    for (u32 b = 0; b < 0xC0; b += 12) {
        const u32 hp = e.r32(::game::exe::var::modifiers) + b + 0x84;
        for (u32 n = e.r32(e.r32(hp)); n != e.r32(hp); n = e.r32(n)) {
            if (e.r32(n + 8) == s && (call_i(e, ::game::exe::fn::units::isForUnit, e.r32(::game::exe::var::modifiers), {n + 8, unit}) & 0xFF)) return 1;
        }
    }
    return 0;
}

// 00805BE0 Recon_ResetDetection -> eax (count when unchanged, else the listener's eax)
template <class E>
u32 recon_reset_detection_805be0(E& e, u32 s) {
    const u32 old = e.r8(s + 0x10) ? e.r32(s + 8) : e.r32(s + 4);
    e.w32(s + 0xC, 0);
    e.w32(s + 4, 0);
    const u32 c = e.r32(s + 0x28);
    if (c) {
        call_x(e, ::game::exe::fn::entity::watchEnds, c, s + 0x14, {}, RET_VOID);   // Observer_UnregisterPair (ecx, edx)
        e.w32(s + 0x28, 0);
    }
    const u32 cur = e.r8(s + 0x10) ? e.r32(s + 8) : e.r32(s + 4);
    if (cur == old) return cur;
    const u32 l = e.r32(s + 0x2C);
    return call_i(e, e.r32(e.r32(l)), l, {e.r32(s + 0x30), old, cur});   // listener->OnCountChanged(ctx, old, new)
}

// ================================================================== Spawn
// 00949300 SpawnRequest_TryFrame(const Matrix44* frame, const u32* owner) ret 8 -> eax (last child eax)
// Verified 11/12 (capstone, asked by port_app_core_1211):
//  * 00413920 Matrix_Multiply4x4: ecx = A, [esp+4] = out, [esp+8] = B; row-major float[16], out[r][c] = sum_k
//    A[r][k]*B[k][c] (sum order ((A0B0c... k=1 first, then 0, 2, 3), ret 8. Here A = T(offset_i) (identity, row 3 =
//    member offset i, vec3 array +90 stride 12), B = frame -> out row 3 = offset_i transformed by the frame.
//  * 00941D30 MemberPlacementLegal: EDX = &out[12] (the member's world position, vec3: x +0, y +4, z +8),
//    ECX = [this+78]; its 4 stack args (ret 10h) are [vt+18(15) result, member class, *owner, this+9C]: the
//    compiler pushes 3 of them BEFORE the vt+18 call (that call pops only its own 15).
template <class E>
u32 spawn_try_frame_949300(E& e, u32 s, u32 frame, u32 owner) {
    const u32 mk = e.local_mark();
    const u32 M = e.local(64), out = e.local(64);
    u32 eax = 0;
    u32 ok = 1;
    for (u32 i = 0;; ++i) {
        eax = call_i(e, ::game::exe::fn::other::fn_941350, s, {});   // member count
        if (i >= eax) break;
        const u32 a = e.r32(s + 0x90);
        if (a == 0 || i >= (u32)((i32)(e.r32(s + 0x94) - a) / 12)) invalid_param(e);
        const u32 off = e.r32(s + 0x90) + i * 12;
        for (u32 k = 0; k < 16; ++k) e.w32(M + 4 * k, (k % 5 == 0) ? 0x3F800000u : 0u);
        e.w32(M + 0x30, e.r32(off));
        e.w32(M + 0x34, e.r32(off + 4));
        e.w32(M + 0x38, e.r32(off + 8));
        call_v(e, ::game::exe::fn::ship::multiplied, M, {out, frame});   // out = T(offset) * frame
        const u32 b = e.r32(s + 4);
        if (b == 0 || i >= (u32)((i32)(e.r32(s + 8) - b) >> 4)) invalid_param(e);
        const u32 cls = e.r32(e.r32(s + 4) + i * 16);
        const u32 k15 = call_i(e, vfn(e, cls, 0x18), cls, {0xF});
        eax = call_x(e, ::game::exe::fn::spawnRequest::memberPlacementLegal, e.r32(s + 0x78), out + 0x30, {k15, cls, e.r32(owner), s + 0x9C});
        ok &= eax & 0xFF;
        if (!ok) { e.local_release(mk); return eax; }
    }
    e.local_release(mk);
    if (ok) eax = call_i(e, ::game::exe::fn::mission::SpawnRequest_CreateMembers, s, {frame});   // SpawnRequest_CreateMembers
    return eax;
}

}  // namespace mr
#include "mr_rules2.h"
