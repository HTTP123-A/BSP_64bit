// gw_world.h - game_world port (port_game_world_1211, claude3, 11/12/2026). CHUA THU trong game.
//
// Reverse: capstone listings in MOD\agents\claude3\port_game_world_1211\asm (fdis.py, bsp_vanilla.exe == bsp_hybrid.exe
// byte for byte on every range below). Every function is template<class E> over the u32-address Env of gw_env.h, so the
// same source runs in bsp_ultra.dll x86 (Game32Env), in the harness (HarnessEnv) and later in native64 (Legacy32 image).
// Children that are not ported here are called through the exe address (e.call); in the hybrid a hooked child jumps into
// its own port anyway. Exception: 0x98BC70 recurses into itself directly (same code either way).
// Floats: every x87 op here is ONE op whose result is stored to a float (or compared), so a float SSE op gives the same
// value at PC24 and at PC53 (double rounding of +,-,/ through 53 bits is innocuous for float operands). FLD+FSTP copies
// of a float are x87copy() (a signalling NaN comes out quiet). No FMA (/fp:precise).
// 0x875BB0 RunFixedSimulationSteps is NOT here: reused from MOD\migrate\frame (frameloop.cpp FixedStepCpp +
// include\frame_clock.h / frame_owner.h, [frameloop] replace bit 1 or [frame] replace=1), see HOOK_NOTES.md.
#pragma once
#include "gw_env.h"
#include <algorithm>
#include <vector>

namespace gw {

constexpr u32 kGame = ::game::exe::var::theGame;          // Game* singleton
constexpr u32 kStepF = ::game::exe::floatBits(0.05f);      // float 0.05 (exe constant 0xD0DE84), fixed step length
constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;          // CRT free (cdecl), stays in the exe (allocator owned by the exe)

// ------------------------------------------------------------------ world / entity update chain
// 0x904BF0 World_UpdateEntities (thiscall world, float dt), ret 4. World vt+0Ch (rdata CE7790), called from 0x4C40A0.
// for n = *(world+4)->first; n; n = n+38h: if byte n+5Ch: n->vt[DCh](dt). Then 0x904600 UpdateMatrixInterpolators(dt).
template <class E>
void world_update_entities_904bf0(E& e, u32 s, u32 dt) {
    const u32 a = x87copy(dt);
    for (u32 n = e.r32(e.r32(s + 4)); n; n = e.r32(n + 0x38))
        if (e.r8(n + 0x5C)) call_v(e, vfn(e, n, 0xDC), n, {a});
    call_v(e, ::game::exe::fn::other::BSP_World_UpdateMatrixInterpolators, s, {a});
}

// 0x481640 EntityManager_Update (thiscall, float dt), ret 4: if Game->world(+19CCh)->active(+4ACh) then
// (this+8)->vt[4](dt).
template <class E>
void entity_manager_update_481640(E& e, u32 s, u32 dt) {
    const u32 w = e.r32(e.r32(kGame) + 0x19CC);
    if (!e.r8(w + 0x4AC)) return;
    const u32 o = e.r32(s + 8);
    call_v(e, vfn(e, o, 4), o, {x87copy(dt)});
}

// 0x487270 EntityList_UpdateAll (thiscall, float dt), ret 4. std::list at this+0Ch (head node pointer this+10h, node
// +0 next, +8 object); next is read BEFORE the vcall, the head is re-read every iteration. The checked-iterator
// _invalid_parameter_noinfo branches of the exe are unreachable (they compare values just proven different).
template <class E>
void entity_list_update_all_487270(E& e, u32 s, u32 dt) {
    const u32 a = x87copy(dt);
    u32 it = e.r32(e.r32(s + 0x10));
    for (;;) {
        if (it == e.r32(s + 0x10)) break;
        const u32 cur = it;
        it = e.r32(cur);
        const u32 o = e.r32(cur + 8);
        call_v(e, vfn(e, o, 4), o, {a});
    }
}

// 0x903670 EntityWorld_FlushActivations (thiscall world), ret 0: kill nodes flagged +5Eh with no expiry (+6Ch == 0)
// whose parent (+3Ch) is absent or not flagged: 0x922FD0 SceneNode_Kill(ecx = node). Next (+38h) read after the call.
template <class E>
void world_flush_activations_903670(E& e, u32 s) {
    for (u32 n = e.r32(e.r32(s + 4)); n; n = e.r32(n + 0x38)) {
        if (!e.r8(n + 0x5E) || e.r32(n + 0x6C)) continue;
        const u32 p = e.r32(n + 0x3C);
        if (p && e.r8(p + 0x5E)) continue;
        call_v(e, ::game::exe::fn::other::BSP_SceneNode_Kill, n, {});
    }
}

inline void (*grid_log)(const char* fmt, ...) = nullptr;          // ultra::Log in the game (gw_game32.cpp), none in the offline tests: the lines of the grid and of the removed nodes

// memreview: the end of a removed node and its parts. A part leaves the lists of the world when the removal queue tells it (0x9273A0, vt[80h]), and the queue holds
// the parts that hung there when the parent was marked (0x926D90, +5Fh). One that came between the mark and the kill (a bomb that a rack of a doomed plane hung
// up) was killed with its parent but never told: it was freed while it stood in the lists, and every later walk over the world read its memory (Normandy 25.12:
// the support map stopped the game minutes after a bomber group had left). Such a part is told here, as the queue does it, before its memory goes.
template <class E>
void note_parts(E& e, u32 n, std::vector<u32>& out) {
    out.push_back(n);
    for (u32 c = e.r32(n + 0x48); c; c = e.r32(c + 0x44)) note_parts(e, c, out);
}
template <class E>
void parts_listed(E& e, u32 s, const std::vector<u32>& parts, std::vector<u32>& out) {   // the parts (sorted) that stand in the list of everything
    out.clear();
    for (u32 l = e.r32(s + 0x28); l; l = e.r32(l + 4)) if (std::binary_search(parts.begin(), parts.end(), e.r32(l + 8))) out.push_back(e.r32(l + 8));
}
template <class E>
void release_node(E& e, u32 s, u32 n) {
    static std::vector<u32> parts, listed; static i32 said = 0;          // one thread runs the steps of the world
    parts.clear(); note_parts(e, n, parts); std::sort(parts.begin(), parts.end());
    parts_listed(e, s, parts, listed);
    const bool late = !listed.empty();
    for (const u32 c : listed) {
        if (grid_log && said++ < 20) grid_log("world: part %08X (table %08X) came to %08X after its removal had begun: it leaves the lists now", c, e.r32(c), n);
        call_v(e, ::game::exe::fn::other::BSP_ObserverEndpoint_NotifySlot04IfAny, c, {});
        call_v(e, vfn(e, c, 0x80), c, {});
    }
    while (e.r32(n + 0x50)) call_v(e, ::game::exe::fn::other::BSP_SceneNode_DestroySubtree, e.r32(n + 0x48), {});
    call_v(e, vfn(e, n, 0), n, {1});
    if (late) parts_listed(e, s, parts, listed);
    if (late && !listed.empty() && grid_log) grid_log("world: FREED IN LIST %08X and %u more, parts of %08X: a later walk reads their memory", listed[0], static_cast<u32>(listed.size()) - 1, n);
}

// 0x903610 World_ReleaseExpiredObjects (thiscall world), ret 0. Expiry counter +6Ch: > 0 -> +1; reaching 3 -> destroy
// the children (0x9035E0 on +48h while +50h != 0), vt[0](1) (scalar deleting dtor), restart from the predecessor's
// next (or the list head). The predecessor (EDI) only advances over nodes whose counter was > 0 and stayed < 3.
template <class E>
void world_release_expired_903610(E& e, u32 s) {
    u32 prev = 0;
    u32 n = e.r32(e.r32(s + 4));
    while (n) {
        const i32 c = (i32)e.r32(n + 0x6C);
        if (c <= 0) {
            n = e.r32(n + 0x38);
            continue;
        }
        const u32 c1 = (u32)c + 1u;
        e.w32(n + 0x6C, c1);
        if ((i32)c1 < 3) {
            prev = n;
            n = e.r32(n + 0x38);
            continue;
        }
        release_node(e, s, n);
        n = prev ? e.r32(prev + 0x38) : e.r32(e.r32(s + 4));
    }
}

// ------------------------------------------------------------------ fixed-step children (called from 0x875BB0)
// 0x874DE0 FixedStepCallbackList_Run (no args), ret 0. Intrusive list head [E0B748], sentinel E0B76C, node +0Ch prev,
// +10h next, +18h queued flag, +19h repeat flag: node->vt[10h](0.05f); a non-repeating node is unlinked after its call.
template <class E>
void fixedstep_callbacks_run_874de0(E& e) {
    u32 n = e.r32(::game::exe::var::data::data_E0B748);
    if (n == ::game::exe::var::data::data_E0B76C) return;
    for (;;) {
        call_v(e, vfn(e, n, 0x10), n, {kStepF});
        const u8 rep = e.r8(n + 0x19);
        const u32 nx = e.r32(n + 0x10);
        if (!rep) {
            const u32 pv = e.r32(n + 0x0C);
            e.w8(n + 0x18, 0);
            e.w32(pv + 0x10, nx);
            const u32 x = e.r32(n + 0x10);
            const u32 y = e.r32(n + 0x0C);
            e.w32(x + 0x0C, y);
        }
        n = nx;
        if (nx == ::game::exe::var::data::data_E0B76C) break;
    }
}

// 0x874C90 TickRegistry_FlushPendingGroups (no args), ret 0. Moves every node of the pending list (first [E0B6D8],
// sentinel E0B704, node +4 prev, +8 next, +14h group) to the tail of group list F876C0 + 68h*group (sentinel +34h,
// tail +38h), then resets the pending list words E0B6D4/D8/0C/08 like the exe.
template <class E>
void tickreg_flush_pending_874c90(E& e) {
    u32 n = e.r32(::game::exe::var::data::data_E0B6D8);
    if (n != ::game::exe::var::data::data_E0B704) {
        for (;;) {
            const u32 nx = e.r32(n + 8);
            const u32 pv = e.r32(n + 4);
            e.w32(pv + 8, nx);
            const u32 nx2 = e.r32(n + 8);
            const u32 pv2 = e.r32(n + 4);
            e.w32(nx2 + 4, pv2);
            const u32 g = e.r32(n + 0x14) * 0x68u + ::game::exe::var::data::data_F876C0;
            e.w32(n + 4, e.r32(g + 0x38));
            e.w32(n + 8, g + 0x34);
            const u32 tail = e.r32(g + 0x38);
            e.w32(tail + 8, n);
            e.w32(g + 0x38, n);
            n = nx;
            if (nx == ::game::exe::var::data::data_E0B704) break;
        }
    }
    e.w32(::game::exe::var::data::data_E0B6D4, 0);
    e.w32(::game::exe::var::data::data_E0B6D8, ::game::exe::var::data::data_E0B704);
    e.w32(::game::exe::var::data::data_E0B70C, 0);
    e.w32(::game::exe::var::data::data_E0B708, ::game::exe::var::data::data_E0B6D0);
}

// 0x875160 StepJobInterpolation_Run (thiscall desc, job), ret 4: job->vt[4](desc+8 as float). Frame job D of 0x875BB0.
template <class E>
void stepjob_interp_run_875160(E& e, u32 s, u32 job) {
    const u32 a = x87copy(e.r32(s + 8));
    call_v(e, vfn(e, job, 4), job, {a});
}

// 0x929460 EntityThinkList_RunDue (float dt), ret 4, ECX unused. Global think timer [F89A04] -= dt. List F89AB0
// (count +0, head +4, tail +8; node +0 prev, +4 next, +8 entity). Dead / disabled entities (+5Ch == 0 or +5Dh/+60h/
// +5Eh set or no script +1D8h) are unlinked and freed. Per-entity timer (+1DCh flag, +1E0h > 0): -= dt, fire at <= 0;
// otherwise fire when the global timer < 0. Fire = 0x929150 (ecx = entity). Then a global tick (timer += 3.0, vt[0Ch]
// of [109CEFC], Lua string D19480 through 0x6B8AD0), 0x928380 append F89ABC into F89AB0, 0x928330 clear F89ABC.
template <class E>
void think_list_run_due_929460(E& e, u32 dt) {
    const float fdt = fbits(dt);
    e.wf(::game::exe::var::data::data_F89A04, e.rf(::game::exe::var::data::data_F89A04) - fdt);
    u32 n = e.r32(::game::exe::var::data::data_F89AB4);
    while (n) {
        const u32 ent = e.r32(n + 8);
        const u32 nx = e.r32(n + 4);
        const bool alive = e.r8(ent + 0x5C) && !e.r8(ent + 0x5D) && !e.r8(ent + 0x60) && !e.r8(ent + 0x5E) &&
                           e.r32(ent + 0x1D8);
        if (alive) {
            const float t = e.rf(ent + 0x1E0);
            bool fire;
            if (e.r8(ent + 0x1DC) && t > 0.0f) {
                const float v = t - fdt;
                e.wf(ent + 0x1E0, v);
                fire = v <= 0.0f;
            } else {
                fire = e.rf(::game::exe::var::data::data_F89A04) < 0.0f;
            }
            if (fire) call_v(e, ::game::exe::fn::script::BSP_EntityThink_CallScriptFunction, ent, {});
        } else {
            const u32 pv = e.r32(n);
            if (pv) e.w32(pv + 4, nx);
            else e.w32(::game::exe::var::data::data_F89AB4, nx);
            if (e.r32(n + 4)) {
                const u32 q = e.r32(n + 4);
                e.w32(q, e.r32(n));
            } else {
                e.w32(::game::exe::var::data::data_F89AB8, e.r32(n));
            }
            e.w32(::game::exe::var::data::data_F89AB0, e.r32(::game::exe::var::data::data_F89AB0) - 1u);
            call_v(e, kFree, 0, {n});
        }
        n = nx;
    }
    if (e.rf(::game::exe::var::data::data_F89A04) < 0.0f) {
        e.wf(::game::exe::var::data::data_F89A04, e.rf(::game::exe::var::data::data_F89A04) + 3.0f);
        const u32 x = e.r32(::game::exe::var::data::data_109CEFC);
        if (call_i(e, vfn(e, x, 0x0C), x, {}) & 0xFFu) {
            const u32 L = e.r32(e.r32(e.r32(kGame) + 0x1A08) + 4);
            call_v(e, ::game::exe::fn::script::runString, L, {::game::exe::var::text::collectgarbage, 0u, 0u, 2u});
        }
    }
    call_v(e, ::game::exe::fn::camera_and_input::EntityList_AppendCopiesOf, ::game::exe::var::data::data_F89AB0, {::game::exe::var::data::data_F89ABC});
    call_v(e, ::game::exe::fn::other::BSP_EntityList_Clear, ::game::exe::var::data::data_F89ABC, {});
}

// 0x928330 EntityList_Clear (thiscall list: count +0, head +4, tail +8), ret 0: unlink + free the head until count 0.
template <class E>
void entity_list_clear_928330(E& e, u32 s) {
    while (e.r32(s)) {
        const u32 n = e.r32(s + 4);
        const u32 pv = e.r32(n);
        if (pv) e.w32(pv + 4, e.r32(n + 4));
        else e.w32(s + 4, e.r32(n + 4));
        if (e.r32(n + 4)) {
            const u32 q = e.r32(n + 4);
            e.w32(q, e.r32(n));
        } else {
            e.w32(s + 8, e.r32(n));
        }
        e.w32(s, e.r32(s) - 1u);
        call_v(e, kFree, 0, {n});
    }
}

// ------------------------------------------------------------------ spatial index
// 0x98AD60 SpatialIndex_CellOfPoint: ECX = int[2] out, EDX = vec3 point, no stack args, ret 0 (fits __fastcall).
// cell = low dword of (int64)floor((float)(p / 400.0)) + 75 for x (+0) and z (+8). CRT floor 0xBF85B0 + _ftol 0xBF7420
// (FISTP QWORD, EAX = low dword; probed in Unicorn 11/12: 1e18 -> A000004Bh, +-inf -> 4Bh) replaced by std::floor + an
// int64 conversion; out of int64 range / inf -> 0x8000000000000000 (low dword 0). NaN: the exe CRT floor goes to
// ___libm_error_support (not runnable in Unicorn); the port gives 4Bh (low dword of the integer indefinite).
// ---- the grid's cell size follows the scene (22.12, B20.51 smoke IJN12 STOP in 98A310). The exe's grid: 150 x 150 cells of 400 m around 0
// (+-30 km), cell = floor(p / 400) + 75, never clamped when a node is registered (98A310 writes grid + 84h + 4 * (150 x + z); 98B450 reads
// unclamped). Maps of the scale plan reach 99 km (IJN12, border 80000 x 99000) and 200 km: a unit at z -47 km wrote cell -44 far outside
// the grid. Every position -> cell of the game goes through 0x98AD60 (its 12 calls all sit in 98ADD0 98B130 98B450 98BA10 98BC70 98C630;
// 0x98A3D0 unregisters by the stored cell bytes): so the cell SIZE is chosen here from the scene's border (Map BorderSizeX/Y, full widths
// around 0, E0826C / E08270 written by 0x4E6C00): size = 400 m, or the border * 1.1 / 150 rounded up to 100 m when that is more. The
// grid keeps its 150 x 150 lists (the array is the exe's). Nodes registered before the size changed are moved to their new cells at once
// (grid_rebin). A point still beyond the grid is clamped to the edge cell and counted (grid_outside): a safety, not the way big maps work.
constexpr i32 kGridCells = 150;
constexpr float kGridCell = 400.0f;                                // the exe's cell (double 400.0 at 0xCE3D90)
inline float grid_cell_for(float borderX, float borderY) {        // the cell size the border needs (pure: tests/spatial_grid)
    float b = borderX > borderY ? borderX : borderY;
    if (!(b > 0.0f) || b > 1.0e7f) return kGridCell;              // no border / NaN / nonsense: the exe's grid
    const float need = std::ceil(b * 1.1f / static_cast<float>(kGridCells) / 100.0f) * 100.0f;
    return need > kGridCell ? need : kGridCell;
}
struct GridState { float cell = kGridCell; u32 borderX = 0, borderY = 0; u32 outside = 0, rebins = 0, moved = 0; };
inline GridState g_grid;
inline u32 cell_in_grid(i32 c, float p) {
    if (c >= 0 && c < kGridCells) return static_cast<u32>(c);
    if (++g_grid.outside <= 8 && grid_log) grid_log("spatial grid: point %.0f m lies outside the grid (cell %.0f m, %d cells): put in the edge cell", p, g_grid.cell, kGridCells);
    return c < 0 ? 0u : static_cast<u32>(kGridCells - 1);
}
inline u32 cell_coord(u32 bits) {
    const float p = fbits(x87copy(bits));
    if (g_grid.cell == kGridCell) {                                // the exe's own numbers: p / 400.0 as float, CRT floor, _ftol low dword
        const float q = p / 400.0f;
        const double f = (double)(float)std::floor((double)q);
        const uint64_t v = (f >= -9223372036854775808.0 && f < 9223372036854775808.0) ? (uint64_t)(int64_t)f
                                                                                      : 0x8000000000000000ull;
        if (p != p) return (u32)v + 0x4Bu;                         // NaN: the exe's 4Bh (see above), no count
        return cell_in_grid(static_cast<i32>((u32)v + 0x4Bu), p);
    }
    if (p != p) return 0x4Bu;
    const float f = std::floor(p / g_grid.cell);
    const i32 c = f < -1.0e6f ? -1 : f > 1.0e6f ? kGridCells : static_cast<i32>(f) + kGridCells / 2;
    return cell_in_grid(c, p);
}
// the nodes in the cell lists move to the cells of the new size (records: node + Ch + 12 i {prev, next, node}; heads grid + 84h)
template <class E>
void grid_rebin(E& e) {
    const u32 si = call_i(e, ::game::exe::fn::hit::space, 0, {});
    if (!si) return;
    static u32 nodes[8192];
    u32 n = 0, lost = 0;
    for (u32 c = 0; c < static_cast<u32>(kGridCells * kGridCells); ++c)
        for (u32 r = e.r32(si + 0x84 + 4 * c), guard = 0; r && guard < 100000; r = e.r32(r + 4), ++guard) {
            const u32 node = e.r32(r + 8);
            bool seen = false;
            for (u32 i = 0; i < n && !seen; ++i) seen = nodes[i] == node;
            if (!seen) { if (n < 8192) nodes[n++] = node; else ++lost; }
        }
    for (u32 i = 0; i < n; ++i) {
        const u32 s = nodes[i], mk = e.local_mark(), lo = e.local(8), hi = e.local(8);
        e.call(::game::exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells, si, nullptr, 0, RET_VOID, s);
        e.w32(lo, cell_coord(e.r32(s + 0x13C))); e.w32(lo + 4, cell_coord(e.r32(s + 0x144)));
        e.w32(hi, cell_coord(e.r32(s + 0x148))); e.w32(hi + 4, cell_coord(e.r32(s + 0x150)));
        const u32 a[2] = {lo, hi};
        e.call(::game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, si, a, 2, RET_VOID, s);
        e.local_release(mk);
    }
    g_grid.moved += n;
    if (grid_log) grid_log("spatial grid: %u nodes moved to cells of %.0f m%s", n, g_grid.cell, lost ? " (MORE THAN 8192: some not moved)" : "");
}
// the size for the scene's border: read on every cell (two loads), changed only when the border changes
template <class E>
void grid_follow_border(E& e) {
    const u32 bx = e.r32(::game::exe::var::data::data_E0826C), by = e.r32(::game::exe::var::data::data_E08270);
    if (bx == g_grid.borderX && by == g_grid.borderY) return;
    g_grid.borderX = bx; g_grid.borderY = by;
    const float cell = grid_cell_for(fbits(bx), fbits(by));
    if (cell == g_grid.cell) return;
    const float was = g_grid.cell;
    g_grid.cell = cell; ++g_grid.rebins;
    if (grid_log) grid_log("spatial grid: border %.0f x %.0f m -> cell %.0f m (was %.0f), grid +-%.0f km", fbits(bx), fbits(by), cell, was, cell * kGridCells / 2000.0f);
    grid_rebin(e);
}
template <class E>
void spatial_cell_of_point_98ad60(E& e, u32 out, u32 pt) {
    grid_follow_border(e);
    e.w32(out, cell_coord(e.r32(pt)));
    e.w32(out + 4, cell_coord(e.r32(pt + 8)));
}

// 0x98A750 SpatialNode_RebuildWorldBounds (thiscall node), ret 0. Once per world stamp (Game+648h vs node+154h):
// half extents = sum over the 3 rows of the node matrix (+50h, stride 10h) of |row| * scale (+130h..+138h) via 0x722C20,
// center = 0x4142E0(local center +124h, matrix +50h); AABB min +13Ch = c - h, max +148h = c + h.
template <class E>
void spatial_node_rebuild_bounds_98a750(E& e, u32 s) {
    const u32 stamp = e.r32(e.r32(kGame) + 0x648);
    if (e.r32(s + 0x154) == stamp) return;
    const u32 mk = e.local_mark();
    const u32 acc = e.local(12);
    const u32 out = e.local(12);
    const u32 sc0 = x87copy(e.r32(s + 0x130));
    e.w32(s + 0x154, stamp);
    const u32 z0 = x87copy(e.r32(s + 0x58)), y0 = x87copy(e.r32(s + 0x54)), x0 = x87copy(e.r32(s + 0x50));
    e.w32(acc, 0);
    e.w32(acc + 4, 0);
    e.w32(acc + 8, 0);
    call_v(e, ::game::exe::fn::network::Vector3f_AccumulateAbsScaled, acc, {x0, y0, z0, sc0});
    for (u32 r = 1; r < 3; ++r) {
        const u32 sc = x87copy(e.r32(s + 0x130 + 4 * r));
        const u32 row = s + 0x50 + 0x10 * r;
        const u32 z = x87copy(e.r32(row + 8)), y = x87copy(e.r32(row + 4)), x = x87copy(e.r32(row));
        call_v(e, ::game::exe::fn::network::Vector3f_AccumulateAbsScaled, acc, {x, y, z, sc});
    }
    call_v(e, ::game::exe::fn::ship::showImpact, s + 0x124, {out, s + 0x50});
    e.w32(s + 0x13C, e.r32(out));
    e.w32(s + 0x140, e.r32(out + 4));
    e.w32(s + 0x144, e.r32(out + 8));
    e.w32(s + 0x148, x87copy(e.r32(s + 0x13C)));
    e.w32(s + 0x14C, x87copy(e.r32(s + 0x140)));
    e.w32(s + 0x150, x87copy(e.r32(s + 0x144)));
    const float ha = e.rf(acc), hb = e.rf(acc + 4), hc = e.rf(acc + 8);
    e.wf(s + 0x13C, e.rf(s + 0x13C) - ha);
    e.wf(s + 0x140, e.rf(s + 0x140) - hb);
    e.wf(s + 0x144, e.rf(s + 0x144) - hc);
    e.wf(s + 0x148, e.rf(s + 0x148) + ha);
    e.wf(s + 0x14C, hb + e.rf(s + 0x14C));
    e.wf(s + 0x150, hc + e.rf(s + 0x150));
    e.local_release(mk);
}

// 0x98BC70 SpatialIndex_RefreshNode (thiscall spatial node), ret 0. Pull the owner pose (+4Ch: refresh 0x414DB0 when
// +C8h clear; world matrix +CCh -> node +50h; inverse +110h built once, flag +10Ch), copy the inverse to +90h, rebuild
// bounds (0x98A750). Registered nodes (+40h) whose cell key (4 bytes: min x, min z, max x, max z from 0x98AD60) differs
// from +3Ch are moved: 0x98A3D0 unregister, 0x98A310 register(min, max) on the spatial singleton 0x42E630. Children
// (+FCh array, +100h count) recurse.
template <class E>
void spatial_refresh_node_98bc70(E& e, u32 s) {
    u32 p = e.r32(s + 0x4C);
    if (!e.r8(p + 0xC8)) call_v(e, ::game::exe::fn::entity::refreshWorld, p, {});
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x50, {p + 0xCC});
    p = e.r32(s + 0x4C);
    if (!e.r8(p + 0x10C)) {
        call_v(e, ::game::exe::fn::entity::refreshWorld, p, {});
        e.w8(p + 0x10C, 1);
        e.call(::game::exe::fn::math::invertAffine, p + 0x110, nullptr, 0, RET_VOID, p + 0xCC);
    }
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x90, {p + 0x110});
    call_v(e, ::game::exe::fn::other::BSP_SpatialNode_RebuildWorldBounds, s, {});
    if (e.r32(s + 0x40)) {
        const u32 mk = e.local_mark();
        const u32 hi = e.local(8);    // exe [esp+8]  (max cell)
        const u32 lo = e.local(8);    // exe [esp+10h] (min cell)
        e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, lo, nullptr, 0, RET_VOID, s + 0x13C);
        e.call(::game::exe::fn::other::BSP_SpatialIndex_CellOfPoint, hi, nullptr, 0, RET_VOID, s + 0x148);
        u32 k = e.r32(hi + 4);
        k = (k << 8) + e.r32(hi);
        k = (k << 8) + e.r32(lo + 4);
        k = (k << 8) + e.r32(lo);
        if (k != e.r32(s + 0x3C)) {
            u32 si = call_i(e, ::game::exe::fn::hit::space, 0, {});
            e.call(::game::exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells, si, nullptr, 0, RET_VOID, s);
            si = call_i(e, ::game::exe::fn::hit::space, 0, {});
            const u32 a[2] = {lo, hi};
            e.call(::game::exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, si, a, 2, RET_VOID, s);
        }
        e.local_release(mk);
    }
    const u32 b = e.r32(s + 0xFC);
    const u32 end = b + e.r32(s + 0x100) * 4u;
    for (u32 q = b; q != end; q += 4) spatial_refresh_node_98bc70(e, e.r32(q));
}

// 0x9043A0 SpatialIndex_QuerySegmentExcluding (stdcall a0..a4, ECX unused), ret 14h, returns 0x98ADD0's EAX.
// a3 = object to exclude: its vt[B0h]() (no stack args; a2/a4 are already pushed for 0x98ADD0 around it) gives the
// exclusion value; then 0x98ADD0(singleton; a0, a1, excl, a2, a4). a3 == 0: tail jump with (a0, a1, 0, a2, a4) (the exe
// rewrites its own argument slots a2/a3 for that).
template <class E>
u32 spatial_query_segment_excl_9043a0(E& e, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    if (a3) {
        const u32 si = call_i(e, ::game::exe::fn::hit::space, 0, {});
        const u32 x = call_i(e, vfn(e, a3, 0xB0), a3, {});
        return call_i(e, ::game::exe::fn::hit::lineThroughTree, si, {a0, a1, x, a2, a4});
    }
    const u32 si = call_i(e, ::game::exe::fn::hit::space, 0, {});
    return call_i(e, ::game::exe::fn::hit::lineThroughTree, si, {a0, a1, 0u, a2, a4});
}

// ------------------------------------------------------------------ scene nodes / small helpers
// 0xB6E0A0 Node_CopyLocalPosition (thiscall node, vec3* out), ret 4, EAX = out.
template <class E>
u32 node_copy_local_position_b6e0a0(E& e, u32 s, u32 out) {
    e.w32(out, x87copy(e.r32(s + 0xE0)));
    e.w32(out + 4, x87copy(e.r32(s + 0xE4)));
    e.w32(out + 8, x87copy(e.r32(s + 0xE8)));
    return out;
}

// 0xB6F570 Node_IsType (type id), ret 4, AL: id in the 2-entry table 108FF90.
template <class E>
u32 node_is_type_b6f570(E& e, u32 t) {
    for (u32 p = ::game::exe::var::describeType::base; p != ::game::exe::var::data::data_108FF98; p += 4)
        if (e.r32(p) == t) return 1;
    return 0;
}

// 0xB721F0 NodeRootList_Prepend (thiscall scene, node), ret 4, EAX = node: node+3Ch = old first, node+40h = 0,
// old first+40h = node, scene+0Ch = node.
template <class E>
u32 rootlist_prepend_b721f0(E& e, u32 s, u32 node) {
    e.w32(node + 0x3C, e.r32(s + 0x0C));
    e.w32(node + 0x40, 0);
    const u32 f = e.r32(s + 0x0C);
    if (f) e.w32(f + 0x40, node);
    e.w32(s + 0x0C, node);
    return node;
}

// 0xB75F00 Node_HasAncestor (ECX node, EDX candidate), ret 0, AL: walk the +30h parent chain.
template <class E>
u32 node_has_ancestor_b75f00(E& e, u32 s, u32 t) {
    for (u32 a = e.r32(s + 0x30); a; a = e.r32(a + 0x30))
        if (a == t) return 1;
    return 0;
}

// 0x445DB0 GameDynamicsList_PendingCount (thiscall vector of 8-byte records), ret 0: begin +4 ? (end +8 - begin) >> 3
// (arithmetic shift) : 0.
template <class E>
u32 dynlist_pending_count_445db0(E& e, u32 s) {
    const u32 b = e.r32(s + 4);
    if (!b) return 0;
    return (u32)((i32)(e.r32(s + 8) - b) >> 3);
}

// 0x57D430 Game_IsLoadingState (no args), ret 0: game state [E08874] in {2, 3, 0Bh}.
template <class E>
u32 game_is_loading_state_57d430(E& e) {
    const u32 v = e.r32(::game::exe::var::menu::menuState);
    return (v == 2 || v == 3 || v == 0x0B) ? 1u : 0u;
}

}  // namespace gw
