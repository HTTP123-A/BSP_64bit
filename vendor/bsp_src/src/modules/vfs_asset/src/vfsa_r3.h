// vfsa_r3.h - vfs/asset port, round 3 (port_vfs_asset_1211 luot 3, claude3, 11/12/2026). CHUA THU trong game.
// Read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here, tools/sites.py). Same rules as
// rounds 1-2: every exe child stays in the exe (Env::call), same order and arguments; exe stack locals handed to
// children are Env locals.
#pragma once
#include "vfsa_common.h"
#include "vfsa_r2.h"   // str_lit, kStrCtor

namespace vfsa {

constexpr u32 kFreeB = ::game::exe::fn::crt::free;           // _free (second CRT free entry used by the resource code) cdecl(p)
constexpr u32 kNewB = ::game::exe::fn::memory::takeBytes;            // operator new (second entry) cdecl(n) -> EAX
constexpr u32 kExceptionCtor = ::game::exe::fn::other::exception;   // std::exception::exception(const char* const&) thiscall ret 4
constexpr u32 kCxxThrow = ::game::exe::fn::other::fn_BF6885;        // _CxxThrowException(obj, info) stdcall 8, NEVER returns
constexpr u32 kBadAllocVt = ::game::exe::var::rdata::rdata_D6923C, kBadAllocInfo = ::game::exe::var::rdata::rdata_E03CC0;
constexpr u32 kRefDestroyBase = ::game::exe::fn::counted::end;  // BSP_RefCounted_DestroyBase thiscall ret

// ------------------------------------------------------------------ bad_alloc (BE4FA0 / 7141E0)
// Exe: bad_alloc b = exception(&null_what) (ctor 0BF6340), vt = D6923C; _CxxThrowException(&b, E03CC0); int3.
// In the game the throw never returns and unwinds THROUGH the C++ frames between the exe caller and this call, so:
// the x86 entry does the overflow test BEFORE VFSA_ENTER (no PcScope / no object with a destructor is alive) and
// calls vfsa32_throw_bad_alloc (vfsa_game32.cpp), a plain function whose only local is a trivially destructible
// Game32Env -> nothing to unwind, no C++ exception crosses a frame that has cleanup. In the harness kCxxThrow is a
// logged stub that returns; the port then returns 0 (exe side: the case stub ends the exe call, cases_r3.py).
template <class E>
void throw_bad_alloc(E& e) {
    const u32 m = e.local_mark();
    const u32 what = e.local(4), obj = e.local(0xC);
    e.w32(what, 0);
    call_v(e, kExceptionCtor, obj, {what});
    e.w32(obj, kBadAllocVt);
    call_v(e, kCxxThrow, 0, {obj, kBadAllocInfo});   // noreturn in the game
    e.local_release(m);
}
// count * elem overflows 32 bit (exe: n != 0 && 0xFFFFFFFF / n < elem)
inline bool alloc_overflows(u32 n, u32 elem) { return n != 0 && 0xFFFFFFFFu / n < elem; }

// 00BE4FA0 FileStoreTree_AllocateNodes(ECX n) ret: new(n * 1Ch); 007141E0 Type64Pointers_Allocate(ECX n): new(n * 4).
template <class E>
u32 alloc_array(E& e, u32 n, u32 elem) {
    if (alloc_overflows(n, elem)) {
        throw_bad_alloc(e);
        return 0;
    }
    return call_i(e, kNew, 0, {n * elem});
}

// ------------------------------------------------------------------ 007F9500 PlayerProfile_OnArchiveWriteComplete()
// Callback signature (capstone, every reader of [0F87458]: 7F7430, 7F8947, 7FF01A, 7FA145, 7FA254, 7FA6A4): called
// `call eax` with NO stack argument, the callers keep using ESP-relative slots right after (callee pops 0) and the
// result is never read; 7FA254/7FA6A4 call it with ECX = 0 -> void(void), ECX unused. 7F9500 itself is queued as a
// continuation (7FA29C: RunContinuation(ECX = 7F9500)). Exe: if ([[109CECC]+8] == 1) ClearSaveName([E188A8]+650h);
// cb = [F87458]; [F87458] = 0; cb ? tail jmp cb : ret. Port calls cb (no args) and returns its EAX (tail jmp).
template <class E>
u32 profile_on_write_complete_7f9500(E& e) {
    if (e.r32(e.r32(::game::exe::var::mission::storage) + 8) == 1) call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_ClearSaveName, e.r32(::game::exe::var::theGame) + 0x650, {});
    const u32 cb = e.r32(::game::exe::var::mission::whenDone);
    e.w32(::game::exe::var::mission::whenDone, 0);
    if (!cb) return 0;
    return call_i(e, cb, 0, {});
}

// 007FA220 PlayerProfile_OnSettingsWriteComplete() ret: state == 1 -> ClearSaveName, cb = [F87458], [F87458] = 0,
// cb(); else op = {CE4104, 0} (stack object) -> WriteArchive(ECX profile, &op); op.vt = CE3784 (dtor);
// RunContinuation(ECX = 7F9500 = OnArchiveWriteComplete).
template <class E>
void profile_on_settings_written_7fa220(E& e) {
    if (e.r32(e.r32(::game::exe::var::mission::storage) + 8) == 1) {
        call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_ClearSaveName, e.r32(::game::exe::var::theGame) + 0x650, {});
        const u32 cb = e.r32(::game::exe::var::mission::whenDone);
        e.w32(::game::exe::var::mission::whenDone, 0);
        if (cb) call_v(e, cb, 0, {});
        return;
    }
    const u32 m = e.local_mark();
    const u32 op = e.local(8);
    e.w32(op, ::game::exe::vtable::FileWriter);
    e.w32(op + 4, 0);
    call_v(e, ::game::exe::fn::files::BSP_PlayerProfile_WriteArchive, e.r32(::game::exe::var::theGame) + 0x650, {op});
    e.w32(op, ::game::exe::var::rdata::rdata_CE3784);
    call_v(e, ::game::exe::fn::mission::afterStorage, ::game::exe::fn::files::BSP_PlayerProfile_OnArchiveWriteComplete, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 00685C80 InterfaceManager_UpdateMusicStreams(dt)
// ret 4. Skip when [[E198B8]+40h] has byte +4 set. For s = [this+50h], [this+54h] (stop at first null):
// SoundStream_SetGain(ECX s, [F889A8]), SoundStream_Update(ECX s, dt). fld/fstp copies (sNaN quieted).
template <class E>
void ui_update_music_685c80(E& e, u32 s, u32 dt) {
    const u32 im = e.r32(::game::exe::var::menus::options);
    if (im && e.r32(im + 0x40) && e.r8(e.r32(im + 0x40) + 4)) return;
    for (u32 off = 0x50; off <= 0x54; off += 4) {
        if (!e.r32(s + off)) return;
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_SetGain, e.r32(s + off), {x87copy(e.r32(::game::exe::var::data::data_F889A8))});
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_Update, e.r32(s + off), {x87copy(dt)});
    }
}

// ------------------------------------------------------------------ small constructors / factories
// 00719000 NoteResourceParser_Parse(node) ret 4: p = new(28h); p -> ResourceItem_ConstructReferenceBase(p),
// vt = CFD860, std::string at +0Ch reset (cap 0Fh, size 0, buf[0] = 0); ReadCharacterString(ECX node, EDX p+8)
// (p == 0 -> EDX = 8 like the exe). EAX = p.
template <class E>
u32 note_parser_parse_719000(E& e, u32 node) {
    u32 p = call_i(e, kNew, 0, {0x28});
    if (p) {
        call_v(e, ::game::exe::fn::physics::startResource, p, {});
        e.w32(p, ::game::exe::var::rdata::rdata_CFD860);
        e.w32(p + 0x20, 0xF);
        e.w32(p + 0x1C, 0);
        e.w8(p + 0xC, 0);
    }
    e.call(::game::exe::fn::other::BSP_StructuredNode_ReadCharacterString, node, nullptr, 0, RET_VOID, p + 8);
    return p;
}
// 0071B5C0 AuxResourceParser_CreateItem(node) / 006FAF00 ConvexObjectResourceParser_Create(node) ret 4:
// p = new(size); p = p ? ctor(ECX p) : 0; read(ECX p, node); EAX = p.
template <class E>
u32 new_ctor_read(E& e, u32 node, u32 size, u32 ctor, u32 read) {
    u32 p = call_i(e, kNew, 0, {size});
    if (p) p = call_i(e, ctor, p, {});
    call_v(e, read, p, {node});
    return p;
}
// 0071ACD0 GameResourceInstance_Construct(owner) ret 4: ResourceInstance_Construct(this, owner); vt = CFD8E0;
// 15 dwords zeroed (+40h..+88h minus +4Ch/+5Ch/+6Ch/+7Ch); EAX = this.
template <class E>
u32 gameres_instance_construct_71acd0(E& e, u32 s, u32 owner) {
    call_i(e, ::game::exe::fn::files::BSP_ResourceInstance_Construct, s, {owner});
    e.w32(s, ::game::exe::var::rdata::rdata_CFD8E0);
    static const u8 offs[] = {0x40, 0x44, 0x48, 0x50, 0x54, 0x58, 0x60, 0x64, 0x68, 0x70, 0x74, 0x78, 0x80, 0x84, 0x88};
    for (u8 o : offs) e.w32(s + o, 0);
    return s;
}
// 00BBA950 ArchiveEntryRecord_CopyConstruct(src) ret 4: NativeString copy (zeroed first) + 4 dwords/byte; EAX = this.
template <class E>
u32 archive_entry_copy_bba950(E& e, u32 s, u32 src) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    str_copy(e, s, src);
    e.w32(s + 8, e.r32(src + 8));
    e.w32(s + 0xC, e.r32(src + 0xC));
    e.w8(s + 0x10, e.r8(src + 0x10));
    e.w32(s + 0x14, e.r32(src + 0x14));
    return s;
}
// 009C2D00 BotStateMoveTo_ConstructFromStream(a0, ref{vt, ptr, x}) ret 10h: copy = {CE3768, ptr, x}, ++[ptr];
// BotState_ConstructBase(ECX this, a0, copy by value) (callee pops 10h); vt = D20B24, [+18h] = D20B0C;
// ArchiveReaderRef_Destroy(ECX &ref ARG SLOT). ptr/x = a2/a3 by value; refslot = address of the exe's by-value
// argument (entry: &a1).
template <class E>
u32 botstate_moveto_ctor_9c2d00(E& e, u32 s, u32 a0, u32 ptr, u32 x, u32 refslot) {
    e.w32(ptr, e.r32(ptr) + 1);
    call_v(e, ::game::exe::fn::other::BSP_BotState_ConstructBase, s, {a0, ::game::exe::vtable::ReadPart, ptr, x});
    e.w32(s, ::game::exe::var::rdata::rdata_D20B24);
    e.w32(s + 0x18, ::game::exe::var::rdata::rdata_D20B0C);
    call_v(e, ::game::exe::fn::files::BSP_ArchiveReaderRef_Destroy, refslot, {});
    return s;
}
// 00991CE0 std::basic_istream ctor(sb, isstd, vbase) ret 0Ch: vbase -> [this] = D1D530, [this+8] = D1D210;
// [this + vbtable[1]] = D1D20C; [this+4] = 0; basic_ios::init(ECX this + vbtable[1], sb, isstd); EAX = this.
template <class E>
u32 istream_ctor_991ce0(E& e, u32 s, u32 sb, u32 isstd, u32 vbase) {
    if (vbase) {
        e.w32(s, ::game::exe::var::rdata::rdata_D1D530);
        e.w32(s + 8, ::game::exe::var::rdata::rdata_D1D210);
    }
    e.w32(s + e.r32(e.r32(s) + 4), ::game::exe::var::rdata::rdata_D1D20C);
    e.w32(s + 4, 0);
    call_v(e, ::game::exe::fn::app::std_basic_ios_init_00991970, s + e.r32(e.r32(s) + 4), {sb, isstd});
    return s;
}
// 00BE1A20 VfsSearchGroupList_BuyNode(next, prev, payload) ret 0Ch (ECX unused): p = new(28h); [p] = next (p != 0),
// [p+4] = prev (p+4 != 0); p+8 != 0 -> SearchGroupPayload_CopyConstruct(ECX p+8, payload); EAX = p.
template <class E>
u32 search_list_buy_node_be1a20(E& e, u32 next, u32 prev, u32 payload) {
    const u32 p = call_i(e, kNew, 0, {0x28});
    if (p) e.w32(p, next);
    if (p + 4) e.w32(p + 4, prev);
    if (p + 8) call_v(e, ::game::exe::fn::scene::VfsSearchGroupPayload_CopyConstruct, p + 8, {payload});
    return p;
}

// ------------------------------------------------------------------ destructors
// 00A85500 SoundResourceOwner_DestroyBase(): vt = D5B1E8; SoundResourceCache_ClearResources(this);
// ResizeRecords(ECX this+4, 0); free([this+4]) (0BF6989).
template <class E>
void soundowner_destroy_a85500(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D5B1E8);
    call_v(e, ::game::exe::fn::sound::SoundResourceCache_ClearResources, s, {});
    call_v(e, ::game::exe::fn::files::BSP_SoundResourceCache_ResizeRecords_Provisional, s + 4, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 4)});
}
// 00BB3F50 PakArchiveRegistryReferenceBase_Destructor(): vt = D64178; tail jmp RefCounted_DestroyBase (EAX of it).
template <class E>
u32 pak_ref_base_dtor_bb3f50(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D64178);
    return call_i(e, kRefDestroyBase, s, {});
}
// 00BD8FE0 VfsNameProbeVisitor_ResetBase(): vt = D68380 (EAX untouched by the exe: callers do not read it).
template <class E>
void name_probe_reset_bd8fe0(E& e, u32 s) { e.w32(s, ::game::exe::var::rdata::rdata_D68380); }
// 00991310 std::basic_ifstream vbase dtor (ECX = this + 58h, MSVC vbase adjustor): vtables through the vbtable
// offsets; basic_filebuf dtor(ECX this-50h).
template <class E>
void ifstream_dtor_991310(E& e, u32 c) {
    e.w32(e.r32(e.r32(c - 0x58) + 4) + c - 0x58, ::game::exe::var::rdata::rdata_D1D50C);
    const u32 fb = c - 0x50;
    call_v(e, ::game::exe::fn::scene::std_basic_filebuf_dtor, fb, {});
    e.w32(e.r32(e.r32(fb - 8) + 4) + fb - 8, ::game::exe::var::rdata::rdata_D1D20C);
}
// 00BF09B0 StreamReader_Destroy(): p = [this]; p -> InterlockedDecrement(p+4) == 0 -> p->vt[0]() (no stack arg),
// [this] = 0; ResourceReaderBuffer_Resize(ECX this+4, 0); free([this+4]).
template <class E>
void stream_reader_destroy_bf09b0(E& e, u32 s) {
    const u32 p = e.r32(s);
    if (p) {
        if (iat_call(e, kIatInterlockedDec, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
        e.w32(s, 0);
    }
    call_v(e, ::game::exe::fn::resourceReaderBuffer::resize, s + 4, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 4)});
}
// 00BB5000 PakArchiveRegistry_Destructor(): Slots_Resize(ECX this+10h, 0); free([this+10h]); [10904D8] = 0;
// [(this ? this+8 : 0)] = CE3818; vt = D64178; RefCounted_DestroyBase(this) -> EAX.
template <class E>
u32 pak_registry_dtor_bb5000(E& e, u32 s) {
    call_v(e, ::game::exe::fn::files::BSP_PakArchiveRegistrySlots_Resize, s + 0x10, {0});
    call_v(e, kFreeB, 0, {e.r32(s + 0x10)});
    const u32 b = s ? s + 8 : 0;
    e.w32(::game::exe::var::data::data_10904D8, 0);
    e.w32(b, ::game::exe::vtable::NoTable);
    e.w32(s, ::game::exe::var::rdata::rdata_D64178);
    return call_i(e, kRefDestroyBase, s, {});
}

// ------------------------------------------------------------------ raw arrays (signed counts like the exe)
// 00B872F0 ResourceItemArray_ReserveRawPointers(n) ret 4: n = max(n, 16); cap [+8] < n -> b = new(4n) (0BF55BE),
// copy [+4] pointers (each only if the destination address != 0), free old (0BF6989), [this] = b, [+8] = n.
template <class E>
void raw_ptr_reserve_b872f0(E& e, u32 s, u32 n) {
    if ((i32)n < 16) n = 16;
    if ((i32)e.r32(s + 8) >= (i32)n) return;
    const u32 b = call_i(e, kNewB, 0, {n * 4});
    for (u32 i = 0; (i32)i < (i32)e.r32(s + 4); ++i) {
        const u32 d = b + 4 * i;
        if (d) e.w32(d, e.r32(e.r32(s) + 4 * i));
    }
    call_v(e, kFreeB, 0, {e.r32(s)});
    e.w32(s, b);
    e.w32(s + 8, n);
}
// 00B873C0 ResourceItemArray_ResizeRawPointers(n) ret 4: n > cap -> Reserve(n) (exe child); zero new slots
// (address != 0), shrink by decrementing [+4] one by one (same final value), [+4] = n. EAX = last loop value.
template <class E>
u32 raw_ptr_resize_b873c0(E& e, u32 s, u32 n) {
    if ((i32)n > (i32)e.r32(s + 8)) call_v(e, ::game::exe::fn::files::BSP_ResourceItemArray_ReserveRawPointers, s, {n});
    u32 i = e.r32(s + 4);
    for (; (i32)i < (i32)n; ++i) {
        const u32 d = e.r32(s) + 4 * i;
        if (d) e.w32(d, 0);
    }
    if ((i32)n < (i32)e.r32(s + 4)) {
        i = 0xFFFFFFFFu;
        do e.w32(s + 4, e.r32(s + 4) - 1); while ((i32)n < (i32)e.r32(s + 4));
    }
    e.w32(s + 4, n);
    return i;
}
// 00B7D6A0 ResourceDumpEntries_Reserve(n) ret 4: n = max(n, 1); cap < n -> b = new(12n), copy [+4] entries of 12
// bytes (destination != 0), free old, [this] = b, [+8] = n.
template <class E>
void dump_entries_reserve_b7d6a0(E& e, u32 s, u32 n) {
    if ((i32)n < 1) n = 1;
    if ((i32)e.r32(s + 8) >= (i32)n) return;
    const u32 b = call_i(e, kNewB, 0, {n * 12});
    for (u32 i = 0; (i32)i < (i32)e.r32(s + 4); ++i) {
        const u32 d = b + 12 * i;
        if (!d) continue;
        const u32 src = e.r32(s) + 12 * i;
        e.w32(d, e.r32(src));
        e.w32(d + 4, e.r32(src + 4));
        e.w32(d + 8, e.r32(src + 8));
    }
    call_v(e, kFreeB, 0, {e.r32(s)});
    e.w32(s, b);
    e.w32(s + 8, n);
}

// ------------------------------------------------------------------ tree iterators (std::map, nil flag +19h)
// 00B19890 ResourceRegistryTree_IncrementIterator / 00B7CF80 ResourceParserMap_IteratorIncrement (same code):
// it = {cont, node}; cont == 0 -> invalid_param (continues); node nil -> invalid_param (tail jmp, ends);
// right subtree -> leftmost; else climb while node == parent.right.
template <class E>
void tree_iter_inc(E& e, u32 it) {
    auto nil = [&](u32 n) { return e.r8(n + 0x19) != 0; };
    if (e.r32(it) == 0) invalid_param(e);
    const u32 n = e.r32(it + 4);
    if (nil(n)) {
        invalid_param(e);
        return;
    }
    u32 r = e.r32(n + 8);
    if (!nil(r)) {
        u32 l = e.r32(r);
        while (!nil(l)) {
            r = l;
            l = e.r32(r);
        }
        e.w32(it + 4, r);
        return;
    }
    u32 p = e.r32(n + 4);
    while (!nil(p) && e.r32(it + 4) == e.r32(p + 8)) {
        e.w32(it + 4, p);
        p = e.r32(p + 4);
    }
    e.w32(it + 4, p);
}
// 00BE4DB0 DecrementNativeFileStorePendingIterator: node nil -> node = nil.right (max), still nil -> invalid_param;
// left subtree -> rightmost; else climb while node == parent.left; ends on nil -> invalid_param (no store).
template <class E>
void tree_iter_dec_be4db0(E& e, u32 it) {
    auto nil = [&](u32 n) { return e.r8(n + 0x19) != 0; };
    if (e.r32(it) == 0) invalid_param(e);
    const u32 n = e.r32(it + 4);
    if (nil(n)) {
        const u32 m = e.r32(n + 8);
        e.w32(it + 4, m);
        if (nil(m)) invalid_param(e);
        return;
    }
    u32 c = e.r32(n);
    if (!nil(c)) {
        u32 a = e.r32(c + 8);
        while (!nil(a)) {
            c = a;
            a = e.r32(c + 8);
        }
        e.w32(it + 4, c);
        return;
    }
    u32 p = e.r32(n + 4);
    while (!nil(p) && e.r32(it + 4) == e.r32(p)) {
        e.w32(it + 4, p);
        p = e.r32(p + 4);
    }
    if (nil(e.r32(it + 4))) {
        invalid_param(e);
        return;
    }
    e.w32(it + 4, p);
}

// ------------------------------------------------------------------ 0084F1A0 Stationaries_WriteArchive() ret
// For i < ([F87564] - [F87560]) / 4 (re-read each pass; stop when [F87560] == 0): st = vec[i];
// ar->vt[4]({1, i}); ar->vt[0Ch]({0, CFD7C8}, {2, st[+1A0h] (movss: exact bits)}); ar->vt[8](). Callee pops.
template <class E>
void stationaries_write_84f1a0(E& e, u32 s) {
    for (u32 i = 0;; ++i) {
        const u32 b = e.r32(::game::exe::var::data::data_F87560);
        if (!b) return;
        if (i >= (u32)((i32)(e.r32(::game::exe::var::data::data_F87564) - b) >> 2)) return;
        const u32 st = e.r32(b + 4 * i);
        call_v(e, vfn(e, s, 4), s, {1, i});
        const u32 f = e.r32(st + 0x1A0);
        call_v(e, vfn(e, s, 0xC), s, {0, ::game::exe::var::text::damage, 2, f});
        call_v(e, vfn(e, s, 8), s, {});
    }
}

// ------------------------------------------------------------------ 00BE5FA0 FileStore_Open(name, flags) ret 8
// flags & 1 -> 0. it = open-map find (BE5E90, this+14h); checked iterator (cont != 0 && cont == map, else
// invalid_param); end -> 0; debug printf(D688D0, name); checks again; EAX = Stream_ConvertToMemory(ECX
// [node+14h]) (0BEF750 = VFS64 hook target, called through the exe address -> VFS64 still applies).
template <class E>
u32 filestore_open_be5fa0(E& e, u32 s, u32 name, u32 flags) {
    if (flags & 1) return 0;
    const u32 m = e.local_mark();
    const u32 it = e.local(8);
    const u32 map = s + 0x14;
    call_i(e, ::game::exe::fn::files::BSP_FileStore_FindNativeOpenName, map, {it, name});
    const u32 c = e.r32(it);
    const u32 head = e.r32(map + 4);
    if (c == 0 || c != map) invalid_param(e);
    const u32 node = e.r32(it + 4);
    if (node == head) {
        e.local_release(m);
        return 0;
    }
    u32 p = e.r32(name + 4);
    if (!p) p = ::game::exe::var::data::data_109DB6C;
    call_v(e, kLogPrintf, 0, {::game::exe::var::text::cFileStore_opened_s, p});
    if (c == 0) invalid_param(e);
    if (node == e.r32(c + 4)) invalid_param(e);
    const u32 r = call_i(e, ::game::exe::fn::scene::toMemory, e.r32(node + 0x14), {});
    e.local_release(m);
    return r;
}

}  // namespace vfsa

#include "vfsa_738360_tab.h"
namespace vfsa {
// ------------------------------------------------------------------ 00738360 Application_RegisterResourceSearchPaths()
// 4310 insns, straight line (capstone: 8 call targets, only `je` = inline "ptr != 0" tests around memcpy / pool
// return). Table kOps738360 generated by tools/gen_738360.py from a trace of the real exe body (390 ops, 4 string
// slots, 78 VFS Register* calls, each with ECX = [109CEEC] re-read). Null-buffer paths are checked by the harness.
template <class E>
void register_search_paths_738360(E& e) {
    const u32 m = e.local_mark();
    u32 slot[VFSA_738360_NSLOT];
    for (u32& s : slot) {
        s = e.local(8);
        e.w32(s, 0);
        e.w32(s + 4, 0);
    }
    for (const Op738& op : kOps738360) {
        const u32 s = slot[op.a];
        switch (op.kind) {
        case 0:
            e.w32(s, 0);
            e.w32(s + 4, 0);
            str_lit(e, s, op.x, op.y);
            break;
        case 1: call_v(e, kStrCtor, s, {op.x}); break;
        case 2: call_v(e, op.x, e.r32(::game::exe::var::mission::fileSystem), {s, slot[op.b]}); break;
        default: str_free(e, s); break;
        }
    }
    e.local_release(m);
}
}  // namespace vfsa

namespace vfsa {
// ------------------------------------------------------------------ 00BA4EB0 OceanWaveField_BindHeightStream() ret
// Children ret N (hookcheck.flow_returns): B74640 GetGeometry ret 4, B732C0 GetElement ret 4, B72B40 GetCount58 ret 0,
// B189F0 SetTextureSlot ret 8, B86500 SetVertexStream ret 8 (the exe pushes GetElement's index before GetGeometry's arg).
// ReadByte0010(this) ? textures 8 <- ReadDword0044 for [+12Ch], [+130h]; element 0 of [+4A0h] geometry: [el+20h]
// slot 0 <- ReadDword0044 : leaf->vt[8](); for i < GetCount58(GetGeometry([+11Ch], 0)) (re-evaluated, unsigned):
// GetElement(GetGeometry([+11Ch], 0), i)->SetVertexStream(1, GetCurrentStream([+2BCh])).
template <class E>
void ocean_bind_height_ba4eb0(E& e, u32 s) {
    const u32 ok = call_i(e, ::game::exe::fn::other::BSP_TaggedLeaf_ReadByte0010_00b9a500, s, {}) & 0xFF;
    const u32 leaf = e.r32(s + 0x2BC);
    if (ok) {
        u32 v = call_i(e, ::game::exe::fn::ocean::TaggedLeaf_ReadDword0044, leaf, {});
        call_v(e, ::game::exe::fn::material::setTextureSlot, e.r32(s + 0x12C), {8, v});
        v = call_i(e, ::game::exe::fn::ocean::TaggedLeaf_ReadDword0044, e.r32(s + 0x2BC), {});
        call_v(e, ::game::exe::fn::material::setTextureSlot, e.r32(s + 0x130), {8, v});
        const u32 g = call_i(e, ::game::exe::fn::effects::geometry, e.r32(s + 0x4A0), {0});
        const u32 el = call_i(e, ::game::exe::fn::effects::part, g, {0});
        const u32 mat = e.r32(el + 0x20);
        v = call_i(e, ::game::exe::fn::ocean::TaggedLeaf_ReadDword0044, e.r32(s + 0x2BC), {});
        call_v(e, ::game::exe::fn::material::setTextureSlot, mat, {0, v});
        return;
    }
    call_v(e, vfn(e, leaf, 8), leaf, {});
    u32 g = call_i(e, ::game::exe::fn::effects::geometry, e.r32(s + 0x11C), {0});
    u32 n = call_i(e, ::game::exe::fn::menu::elements, g, {});
    for (u32 i = 0; i < n;) {
        g = call_i(e, ::game::exe::fn::effects::geometry, e.r32(s + 0x11C), {0});
        const u32 el = call_i(e, ::game::exe::fn::effects::part, g, {i});
        const u32 st = call_i(e, ::game::exe::fn::files::BSP_OceanHeightGenerator_GetCurrentStream, e.r32(s + 0x2BC), {});
        call_v(e, ::game::exe::fn::render::BSP_DrawSection_SetVertexStream, el, {1, st});
        ++i;
        g = call_i(e, ::game::exe::fn::effects::geometry, e.r32(s + 0x11C), {0});
        n = call_i(e, ::game::exe::fn::menu::elements, g, {});
    }
}

// ------------------------------------------------------------------ 00A86B40 SoundStream_QueryOpenState() ret -> EAX
// h = [this+40h]; state = 2; h -> FMOD::Sound::getOpenState(h, &state, &pct, &starving(bool*)) (fmodex import thunk
// 0C2DED8, stdcall 10h); state == 2 (FMOD_OPENSTATE_ERROR) -> Sound::release([+40h]) (0C2DEC6), [+40h] = 0,
// StringBuilder log (426500 / BD1A60(D5B288) / BD1A20(this+2Ch) / 425F80), SoundStream_Stop(this). EAX = state.
template <class E>
u32 sound_query_open_state_a86b40(E& e, u32 s) {
    const u32 h = e.r32(s + 0x40);
    if (!h) return 2;
    const u32 m = e.local_mark();
    const u32 st = e.local(4), pct = e.local(4), starv = e.local(4), sb = e.local(0x20);
    e.w32(st, 2);
    call_i(e, 0xC2DED8, h, {h, st, pct, starv});
    u32 r = e.r32(st);
    if (r == 2) {
        const u32 h2 = e.r32(s + 0x40);
        call_i(e, ::game::exe::fn::other::fn_C2DEC6, h2, {h2});
        e.w32(s + 0x40, 0);
        const u32 b = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_Construct, sb, {});
        const u32 b2 = call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendCString, b, {::game::exe::var::text::Stream_open_error});
        call_i(e, ::game::exe::fn::other::BSP_StringBuilder_AppendHeader, b2, {s + 0x2C});
        call_v(e, ::game::exe::fn::other::BSP_StringBuilder_Destroy, sb, {});
        call_v(e, ::game::exe::fn::files::BSP_SoundStream_Stop, s, {});
        r = e.r32(st);
    }
    e.local_release(m);
    return r;
}
}  // namespace vfsa
