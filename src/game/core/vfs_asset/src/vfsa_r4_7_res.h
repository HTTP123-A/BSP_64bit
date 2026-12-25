// vfsa_r4_7_res.h - vfs/asset port round 4, worker 7 (tag res): resource manager / registry / game resource parsers.
// port_vfs_asset_1211 luot 4, claude3, 11/12/2026. CHUA THU trong game.
// Read with capstone from bsp_vanilla.exe (== bsp_hybrid.exe for every function here, tools/fdis.py). Same rules as
// rounds 1-3: every exe child stays in the exe (Env::call), same order and arguments; exe stack locals (and by-value
// argument slots the exe reuses as locals: iterators, node handles, the copied Type54 value) are Env locals.
// SEH frames of the exe are not rebuilt (only EH states for local destructors; no C++ exception crosses the port).
#pragma once
#include "vfsa_r3.h"

namespace vfsa {
namespace w7 {

constexpr u32 kStricmp = ::game::exe::fn::other::stricmp;          // __stricmp cdecl(a, b) -> EAX
constexpr u32 kLifeMgr = ::game::exe::fn::shared::getSingletons;          // BSP_SingletonLifetime_GetManager () -> EAX
constexpr u32 kLifeRegister = ::game::exe::fn::scene::endSingleton;     // BSP_SingletonLifetime_Register thiscall(mgr, obj) ret 4
constexpr u32 kNodeHasRemaining = ::game::exe::fn::scene::fileHasMore; // BSP_StructuredNode_HasRemaining thiscall(node) -> AL
constexpr u32 kNodeCreateChild = ::game::exe::fn::scene::fileOpenPart;  // BSP_StructuredNode_CreateChild thiscall(node, &handle) ret 4
constexpr u32 kNodeSkip = ::game::exe::fn::scene::fileSkip;         // BSP_StructuredNode_SkipAndDetach thiscall(&handle)
constexpr u32 kNodeRelease = ::game::exe::fn::scene::fileClosePart;      // BSP_StructuredNodeHandle_Release thiscall(&handle)
constexpr u32 kNodeReadFloat = ::game::exe::fn::physics::readFloat;    // BSP_StructuredNodeHandle_ReadFloat thiscall(&handle, float*) ret 4 -> EAX
constexpr u32 kNodeReadU32 = ::game::exe::fn::physics::readNumber;      // BSP_StructuredNode_ReadU32ToOutParam thiscall(&handle, u32*) ret 4
constexpr u32 kNodeReadString = ::game::exe::fn::other::BSP_StructuredNode_ReadCharacterString;   // BSP_StructuredNode_ReadCharacterString(ECX &handle, EDX std::string*) -> EAX

inline bool al(u32 v) { return (v & 0xFFu) != 0; }

// name of the current child (handle -> node, +14h = const char* tag) == lit (stricmp == 0); null name -> false.
// Re-read from the handle on every test like the exe.
template <class E>
bool tag_is(E& e, u32 h, u32 lit) {
    const u32 nm = e.r32(e.r32(h) + 0x14);
    if (!nm) return false;
    return call_i(e, kStricmp, 0, {nm, lit}) == 0;
}

// ------------------------------------------------------------------ 00717250 / 007175D0 singletons
// ZoneDescResourceParser_GetSingleton (g = E19B8C, vt CFD830 / CFD7F0 -> CFD82C) and GameResourceFactory_GetSingleton
// (g = E19B90, vt CFD850 / CFD7F8 -> CFD84C). Exe order: [g] != 0 -> return it. Else lock = [GetManager()+10h]
// (EnterCriticalSection + [cs+18h]++ when != 0), re-test [g] (double-checked); still 0 -> p = new(8): [p+4] = vtA,
// [p] = vt0, [p+4] = vtB, [g] = p (new == 0 -> [g] = 0); Register(ECX GetManager(), [g] ? [g]+4 : 0); unlock
// ([cs+18h]--, LeaveCriticalSection); EAX = [g].
template <class E>
u32 singleton_get(E& e, u32 g, u32 vt4a, u32 vt0, u32 vt4b) {
    const u32 cur = e.r32(g);
    if (cur) return cur;
    const u32 cs = e.r32(call_i(e, kLifeMgr, 0, {}) + 0x10);
    if (cs) cs_enter(e, cs);
    if (e.r32(g) == 0) {
        const u32 p = call_i(e, kNew, 0, {8});
        if (p) {
            e.w32(p + 4, vt4a);
            e.w32(p, vt0);
            e.w32(p + 4, vt4b);
            e.w32(g, p);
        } else {
            e.w32(g, 0);
        }
        const u32 x = e.r32(g);
        const u32 arg = x ? x + 4 : 0;
        const u32 mgr = call_i(e, kLifeMgr, 0, {});
        call_v(e, kLifeRegister, mgr, {arg});
    }
    if (cs) cs_leave(e, cs);
    return e.r32(g);
}

// ------------------------------------------------------------------ 00B89DB0 ResourceInstance_Destroy()
// vt = D63244; owner [+8]: InterlockedDecrement(owner+4) == 0 -> owner->vt[0]() ; [+8] = 0 (only when owner != 0);
// [+0Ch] != 0 -> Node_UnlinkAndRelease(ECX [+0Ch]) (tail jmp child, no stack arg); type tree at +30h:
// EraseRange(ECX t, &tmp, t, [head], t, head) (ret 14h), free(head), [+34h] = [+38h] = 0; vectors +24h / +14h:
// free(begin) if != 0, 3 dwords = 0; RefCounted_DestroyBase(ECX this) (EAX of it).
template <class E>
u32 resinstance_destroy_b89db0(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::ConstructInstanceTable);
    const u32 o = e.r32(s + 8);
    if (o) {
        if (iat_call(e, kIatInterlockedDec, {o + 4}) == 0) call_v(e, vfn(e, o, 0), o, {});
        e.w32(s + 8, 0);
    }
    const u32 n = e.r32(s + 0xC);
    if (n) call_v(e, ::game::exe::fn::effects::endNode, n, {});
    const u32 t = s + 0x30;
    const u32 head = e.r32(s + 0x34);
    const u32 m = e.local_mark();
    const u32 tmp = e.local(8);
    call_v(e, ::game::exe::fn::files::STL_ResourceInstanceTypeTree_EraseRange, t, {tmp, t, e.r32(head), t, head});
    e.local_release(m);
    call_v(e, kFree, 0, {e.r32(t + 4)});
    e.w32(t + 4, 0);
    e.w32(t + 8, 0);
    for (u32 off : {0x24u, 0x14u}) {
        const u32 b = e.r32(s + off);
        if (b) call_v(e, kFree, 0, {b});
        e.w32(s + off, 0);
        e.w32(s + off + 4, 0);
        e.w32(s + off + 8, 0);
    }
    return call_i(e, kRefDestroyBase, s, {});
}

// ------------------------------------------------------------------ 00B805D0 ResourceNameTree_EraseRange(out, first, last)
// ret 14h; first = {cont a1, node a2} (by value, the exe increments it IN ITS ARG SLOT -> Env local here), last =
// {a3, a4}. first == begin && last == end -> DestroySubtree(root), reset head, size 0, out = {this, begin}; else
// loop: checked-iterator tests (invalid_param), Increment(&first) (0B7CE80), EraseIterator(ECX this, &tmp, old first)
// (0B7FA60 ret 0Ch). EAX = out.
template <class E>
u32 nametree_erase_range_b805d0(E& e, u32 s, u32 out, u32 c1, u32 n1, u32 c2, u32 n2) {
    const u32 m = e.local_mark();
    const u32 it = e.local(8), tmp = e.local(8);
    e.w32(it, c1);
    e.w32(it + 4, n1);
    u32 edi = c1;
    const u32 begin = e.r32(e.r32(s + 4));
    if (!(edi && edi == s)) invalid_param(e);
    u32 ebx = e.r32(it + 4);
    if (ebx == begin) {
        const u32 head = e.r32(s + 4);
        if (!(c2 && c2 == s)) invalid_param(e);
        if (n2 == head) {
            call_v(e, ::game::exe::fn::scene::loadedFree, s, {e.r32(e.r32(s + 4) + 4)});
            u32 h = e.r32(s + 4);
            e.w32(h + 4, h);
            h = e.r32(s + 4);
            e.w32(s + 8, 0);
            e.w32(h, h);
            h = e.r32(s + 4);
            e.w32(h + 8, h);
            h = e.r32(s + 4);
            const u32 b = e.r32(h);
            e.w32(out, s);
            e.w32(out + 4, b);
            e.local_release(m);
            return out;
        }
    }
    for (;;) {
        if (!(edi && edi == c2)) invalid_param(e);
        if (ebx == n2) break;
        call_v(e, ::game::exe::fn::files::BSP_ResourceCacheIterator_Increment, it, {});
        call_v(e, ::game::exe::fn::scene::loadedErase, s, {tmp, edi, ebx});
        ebx = e.r32(it + 4);
        edi = e.r32(it);
    }
    e.w32(out, edi);
    e.w32(out + 4, ebx);
    e.local_release(m);
    return out;
}

// ------------------------------------------------------------------ 00718000 GameResource_FindLastNamedPointGroup(name, id)
// ret 8. vector<Item*> at this+64h ({?, begin, end}); for every item (checked iterator tests kept): name compare
// (std::string: +4 buf / ptr when cap +18h >= 10h, size +14h; item string at +0Ch, size +1Ch, cap +20h) through
// 004B3FC0 (memcmp-like, cdecl) on min(size) bytes, equal sizes, [item+24h] == id -> remember item. EAX = last match.
template <class E>
u32 find_last_named_718000(E& e, u32 s, u32 name, u32 id) {
    const u32 v = s + 0x64;
    u32 found = 0;
    const u32 b = e.r32(s + 0x68);
    if (b > e.r32(s + 0x6C)) invalid_param(e);
    u32 p = b;
    for (;;) {
        const u32 end = e.r32(v + 8);
        if (e.r32(v + 4) > end) invalid_param(e);
        if (p == end) break;
        if (p >= e.r32(v + 8)) invalid_param(e);
        const u32 it = e.r32(p);
        const u32 nlen = e.r32(name + 0x14);
        const u32 nd = e.r32(name + 0x18) >= 0x10 ? e.r32(name + 4) : name + 4;
        const u32 ilen = e.r32(it + 0x1C);
        const u32 n = ilen < nlen ? ilen : nlen;
        const u32 id_ = e.r32(it + 0x20) >= 0x10 ? e.r32(it + 0xC) : it + 0xC;
        const u32 c = call_i(e, ::game::exe::fn::other::STL_UnsignedByteSequence_Compare_004b3fc0, 0, {id_, nd, n});
        if (c == 0 && ilen >= nlen && ilen == nlen && e.r32(it + 0x24) == id) found = it;
        if (p >= e.r32(v + 8)) invalid_param(e);
        p += 4;
    }
    return found;
}

// ------------------------------------------------------------------ 00B1AF90 ResourceRegistry_InsertUniquePair(out, key)
// ret 8. std::map<NativeString (case-insensitive), ...>::insert: node +0 left +4 parent +8 right, key {len +0Ch,
// ptr +10h}, nil +19h. Descend: key.len == 0 -> less = node.len != 0; node.len == 0 -> not less; else
// stricmp(key.ptr, node.ptr) < 0. Then the usual _Insert: leftmost -> Link(ECX this, &it, 1, where, key) (0B1ADA0
// ret 10h); else Decrement(&it) (0B1AB40); LessCaseInsensitive(ECX this, node+0Ch, key) (0443D00 ret 8, AL) ->
// Link(&it, addleft, where, key) where addleft is pushed as a DWORD whose upper 3 bytes are exe stack garbage
// (port: 0/1); else out = {it, false}. out = {it.cont, it.node, bool +8}; EAX = out.
template <class E>
u32 registry_insert_unique_b1af90(E& e, u32 s, u32 out, u32 key) {
    const u32 m = e.local_mark();
    const u32 it = e.local(8);
    u32 where = e.r32(s + 4);
    u32 x = e.r32(where + 4);
    bool lt = true;
    while (e.r8(x + 0x19) == 0) {
        where = x;
        i32 c;
        if (e.r32(key) == 0) c = e.r32(x + 0xC) ? -1 : 0;
        else if (e.r32(x + 0xC) == 0) c = 1;
        else c = (i32)call_i(e, kStricmp, 0, {e.r32(key + 4), e.r32(x + 0x10)});
        lt = c < 0;
        x = lt ? e.r32(x) : e.r32(x + 8);
    }
    e.w32(it + 4, where);
    e.w32(it, s);
    auto link = [&](u32 addleft) {
        const u32 r = call_i(e, ::game::exe::fn::files::BSP_ResourceRegistry_LinkNodeAndRebalance, s, {it, addleft, where, key});
        const u32 a = e.r32(r), b = e.r32(r + 4);
        e.w32(out + 4, b);
        e.w8(out + 8, 1);
        e.w32(out, a);
        e.local_release(m);
        return out;
    };
    if (lt) {
        if (where == e.r32(e.r32(s + 4))) return link(1);
        call_v(e, ::game::exe::fn::files::BSP_ResourceRegistry_IteratorDecrement, it, {});
    }
    const u32 node = e.r32(it + 4);
    if (al(call_i(e, ::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, s, {node + 0xC, key}))) return link(lt ? 1 : 0);
    e.w32(out + 4, node);
    e.w8(out + 8, 0);
    e.w32(out, e.r32(it));
    e.local_release(m);
    return out;
}

// ------------------------------------------------------------------ 00B7E970 ResourceManager_DispatchItems(node) ret 4
// while HasRemaining(node): CreateChild(node, &h); key = [h]+10h; lb = ParserMap_LowerBound(ECX this+8, key)
// (0B7DF40 ret 4); found = lb != head && !(key < lb.key) (same empty/stricmp rule as B1AF90); checked-iterator
// tests; found -> item = parser->vt[8](&h) (parser = [lb+14h]); else item = new(8) ? UnknownResourceItem(ECX p)
// : 0, SkipAndDetach(&h); [this+24h]->vt[0Ch](item); Release(&h).
template <class E>
void resman_dispatch_items_b7e970(E& e, u32 s, u32 node) {
    if (!al(call_i(e, kNodeHasRemaining, node, {}))) return;
    const u32 map = s + 8;
    const u32 m = e.local_mark();
    const u32 h = e.local(4);
    do {
        call_v(e, kNodeCreateChild, node, {h});
        const u32 key = e.r32(h) + 0x10;
        const u32 lb = call_i(e, ::game::exe::fn::files::BSP_ResourceParserMap_LowerBound, map, {key});
        if (map == 0) invalid_param(e);
        bool found = false;
        if (lb != e.r32(map + 4)) {
            i32 c;
            if (e.r32(key) == 0) c = e.r32(lb + 0xC) ? -1 : 0;
            else if (e.r32(lb + 0xC) == 0) c = 0;
            else c = (i32)call_i(e, kStricmp, 0, {e.r32(key + 4), e.r32(lb + 0x10)});
            found = c >= 0;
        }
        const u32 cont = map;
        const u32 nd = found ? lb : e.r32(map + 4);
        const u32 head = e.r32(map + 4);
        if (!(cont && cont == map)) invalid_param(e);
        u32 item;
        if (nd == head) {
            const u32 p = call_i(e, kNew, 0, {8});
            item = p ? call_i(e, ::game::exe::fn::files::BSP_UnknownResourceItem_Construct, p, {}) : 0;
            call_v(e, kNodeSkip, h, {});
        } else {
            if (!cont) invalid_param(e);
            if (nd == e.r32(cont + 4)) invalid_param(e);
            const u32 parser = e.r32(nd + 0x14);
            item = call_i(e, vfn(e, parser, 8), parser, {h});
        }
        const u32 sink = e.r32(s + 0x24);
        call_v(e, vfn(e, sink, 0xC), sink, {item});
        call_v(e, kNodeRelease, h, {});
    } while (al(call_i(e, kNodeHasRemaining, node, {})));
    e.local_release(m);
}

// ------------------------------------------------------------------ 00B7F430 ResourceManager_DispatchRoot(node) ret 4
// renderer->vt[50h](); ReadControlWord(ECX node); while HasRemaining: CreateChild(node, &h) (exe: handle = the node
// ARG SLOT); tag D63108 -> DispatchItems(ECX this, &h) (exe 0B7E970); D6311C -> ParseHierarchy(ECX this, &h)
// (0B7F100 ret 4); D630E4 -> ReadBoundingBox(ECX &h, EDX box[6]) then 6 floats -> [[this+24h]+28h..3Ch] (movss =
// bit copy); else SkipAndDetach; Release(&h). renderer->vt[54h]().
template <class E>
void resman_dispatch_root_b7f430(E& e, u32 s, u32 node) {
    u32 r = e.r32(kRenderer);
    call_v(e, vfn(e, r, 0x50), r, {});
    call_v(e, ::game::exe::fn::other::BSP_StructuredNode_ReadControlWord, node, {});
    const u32 m = e.local_mark();
    const u32 h = e.local(4), box = e.local(0x18);
    if (al(call_i(e, kNodeHasRemaining, node, {}))) {
        do {
            call_v(e, kNodeCreateChild, node, {h});
            if (tag_is(e, h, ::game::exe::var::text::Resource)) {
                call_v(e, ::game::exe::fn::files::BSP_ResourceManager_DispatchItems, s, {h});
            } else if (tag_is(e, h, ::game::exe::var::text::Hierarchy)) {
                call_v(e, ::game::exe::fn::models::BSP_StructuredResource_ParseHierarchy, s, {h});
            } else if (tag_is(e, h, ::game::exe::var::text::BoundingBox)) {
                e.call(::game::exe::fn::scene::fileReadBox, h, nullptr, 0, RET_VOID, box);
                const u32 d = e.r32(s + 0x24);
                for (u32 i = 0; i < 0x18; i += 4) e.w32(d + 0x28 + i, e.r32(box + i));
            } else {
                call_v(e, kNodeSkip, h, {});
            }
            call_v(e, kNodeRelease, h, {});
        } while (al(call_i(e, kNodeHasRemaining, node, {})));
    }
    e.local_release(m);
    r = e.r32(kRenderer);
    call_v(e, vfn(e, r, 0x54), r, {});
}

// ------------------------------------------------------------------ 0071B3E0 GameResource_ReadPointsItem(node) ret 4
// while HasRemaining: CreateChild(node, &h) (handle = node ARG SLOT in the exe); tag CFD930 -> ReadCharacterString(
// ECX &h, EDX this+8) then ReadU32ToOutParam(ECX that EAX, this+24h); CFD924 -> ReadCharacterString(&h, this+28h);
// CFD91C -> while ([h] && [[h]+20h]) { 3 chained ReadFloat into vec3 local; Vector12_PushBack(ECX this+44h, &v) };
// else SkipAndDetach; Release(&h).
template <class E>
void gameres_read_points_71b3e0(E& e, u32 s, u32 node) {
    if (!al(call_i(e, kNodeHasRemaining, node, {}))) return;
    const u32 m = e.local_mark();
    const u32 h = e.local(4), v = e.local(12);
    do {
        call_v(e, kNodeCreateChild, node, {h});
        if (tag_is(e, h, ::game::exe::var::text::Identifier)) {
            const u32 r = e.call(kNodeReadString, h, nullptr, 0, RET_EAX, s + 8).eax;
            call_v(e, kNodeReadU32, r, {s + 0x24});
        } else if (tag_is(e, h, ::game::exe::var::text::Category)) {
            e.call(kNodeReadString, h, nullptr, 0, RET_EAX, s + 0x28);
        } else if (tag_is(e, h, ::game::exe::var::text::Points)) {
            for (;;) {
                const u32 x = e.r32(h);
                if (!x || !e.r32(x + 0x20)) break;
                const u32 r1 = call_i(e, kNodeReadFloat, h, {v});
                const u32 r2 = call_i(e, kNodeReadFloat, r1, {v + 4});
                call_i(e, kNodeReadFloat, r2, {v + 8});
                call_v(e, ::game::exe::fn::effect::appendMuzzle, s + 0x44, {v});
            }
        } else {
            call_v(e, kNodeSkip, h, {});
        }
        call_v(e, kNodeRelease, h, {});
    } while (al(call_i(e, kNodeHasRemaining, node, {})));
    e.local_release(m);
}

// ------------------------------------------------------------------ 00719080 ZoneDescResourceParser_ReadItem(node) ret 4
// while HasRemaining: CreateChild(node, &h); tag CE8ED0 -> ReadCharacterString(&h, EDX this+18h); index of that
// string in the null-terminated const char* table E08138 (CString_CompareInsensitive(ECX str, EDX entry) == 0,
// 0438E10 register args), -1 when absent -> [this+34h]; CE55B4 -> ReadU32(&h, this+38h); CFD8F4 -> ReadU32(&h,
// this+3Ch); CFD8EC -> chained ReadFloat this+8, +0Ch, +10h, then ReadFloat(&h, this+14h); else SkipAndDetach;
// Release(&h).
template <class E>
void zonedesc_read_item_719080(E& e, u32 s, u32 node) {
    if (!al(call_i(e, kNodeHasRemaining, node, {}))) return;
    const u32 m = e.local_mark();
    const u32 h = e.local(4);
    do {
        call_v(e, kNodeCreateChild, node, {h});
        if (tag_is(e, h, ::game::exe::var::text::Name)) {
            const u32 str = s + 0x18;
            e.call(kNodeReadString, h, nullptr, 0, RET_EAX, str);
            const u32 txt = e.r32(str + 0x18) >= 0x10 ? e.r32(str + 4) : str + 4;
            u32 i = 0;
            if (e.r32(::game::exe::var::data::meshCategoryWords) == 0) {
                i = 0xFFFFFFFFu;
            } else {
                for (;;) {
                    if (e.call(::game::exe::fn::cString::compareInsensitive, txt, nullptr, 0, RET_EAX, e.r32(::game::exe::var::data::meshCategoryWords + 4 * i)).eax == 0) break;
                    ++i;
                    if (e.r32(::game::exe::var::data::meshCategoryWords + 4 * i) == 0) {
                        i = 0xFFFFFFFFu;
                        break;
                    }
                }
            }
            e.w32(s + 0x34, i);
        } else if (tag_is(e, h, ::game::exe::var::text::Index)) {
            call_v(e, kNodeReadU32, h, {s + 0x38});
        } else if (tag_is(e, h, ::game::exe::var::text::Armor)) {
            call_v(e, kNodeReadU32, h, {s + 0x3C});
        } else if (tag_is(e, h, ::game::exe::var::text::Sphere)) {
            const u32 r1 = call_i(e, kNodeReadFloat, h, {s + 8});
            const u32 r2 = call_i(e, kNodeReadFloat, r1, {s + 0xC});
            call_i(e, kNodeReadFloat, r2, {s + 0x10});
            call_i(e, kNodeReadFloat, h, {s + 0x14});
        } else {
            call_v(e, kNodeSkip, h, {});
        }
        call_v(e, kNodeRelease, h, {});
    } while (al(call_i(e, kNodeHasRemaining, node, {})));
    e.local_release(m);
}

// ------------------------------------------------------------------ 0071B710 GameResourceInstance_PublishItem(item, aux) ret 8
// PublishTypedPair(ECX this, item, aux) (0B89E90 ret 8); item != 0: for (token, list, insert) in
// (Type44Token(), +3Ch, 071AF30), (Type54Token(), +4Ch, 071AFC0), ([E19B74], +5Ch, 071B050), ([E19B64], +6Ch,
// 071B0E0), ([E19B54], +7Ch, 071B170): item->vt[0Ch](token) (AL) -> pair local = {item, aux}; insert(ECX this+list,
// &pair) (ret 4). Token getters are called before the vt call, in this order.
template <class E>
void gameres_publish_item_71b710(E& e, u32 s, u32 item, u32 aux) {
    call_v(e, ::game::exe::fn::files::BSP_ResourceInstance_PublishTypedPair, s, {item, aux});
    if (!item) return;
    const u32 m = e.local_mark();
    const u32 pr = e.local(8);
    struct Slot {
        u32 tok_fn, tok_glob, list, ins;
    };
    static constexpr Slot slots[] = {{::game::exe::fn::files::BSP_GameResource_Type44Token, 0, 0x3C, 0x71AF30}, {::game::exe::fn::files::BSP_GameResource_Type54Token, 0, 0x4C, 0x71AFC0}, {0, ::game::exe::var::data::data_E19B74, 0x5C, 0x71B050},
                                 {0, ::game::exe::var::data::data_E19B64, 0x6C, 0x71B0E0}, {0, ::game::exe::var::data::data_E19B54, 0x7C, 0x71B170}};
    for (const Slot& t : slots) {
        const u32 tok = t.tok_fn ? call_i(e, t.tok_fn, 0, {}) : e.r32(t.tok_glob);
        if (al(call_i(e, vfn(e, item, 0xC), item, {tok}))) {
            e.w32(pr, item);
            e.w32(pr + 4, aux);
            call_v(e, t.ins, s + t.list, {pr});
        }
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 0071A760 GameResource_Type54List_InsertCopies(?, where, n, &val)
// ret 10h. std::vector<T*>::_Insert_n (begin +4, end +8, cap end +0Ch). val is copied first (exe: into the &val ARG
// SLOT -> Env local); n == 0 -> return; size > 3FFFFFFFh - n -> 0719EC0 (length_error, never returns, kept as exe
// call). Grow: cap += cap/2 (0 on overflow), at least size + n; nb = Allocate(ECX cap, EDX 0) (0714180);
// CopyRange(ECX this, begin, where, nb) -> FillCopies(r, n, &val) -> CopyRange(where, end, r); free(old begin);
// begin/cap end/end updated (size re-read after the copies). In place: tail < n -> CopyRange(where, end,
// where+4n), FillCopies(end, n - tail, &val), end += 4n, FillRange(where, end - 4n, &val) (cdecl); else
// end = CopyRange(end-4n, end, end), CopyBackward(where, end-4n, old end) (cdecl), FillRange(where, where+4n, &val).
template <class E>
void type54_insert_copies_71a760(E& e, u32 s, u32 where, u32 count, u32 pval) {
    const u32 m = e.local_mark();
    const u32 val = e.local(4);
    e.w32(val, e.r32(pval));
    const u32 first = e.r32(s + 4);
    u32 cap = first ? (u32)((i32)(e.r32(s + 0xC) - first) >> 2) : 0;
    if (count == 0) {
        e.local_release(m);
        return;
    }
    auto size0 = [&]() { return first ? (u32)((i32)(e.r32(s + 8) - first) >> 2) : 0u; };
    if (0x3FFFFFFFu - size0() < count) call_v(e, ::game::exe::fn::scene::function_719EC0, first, {});
    if (cap < size0() + count) {
        const u32 half = cap >> 1;
        if (0x3FFFFFFFu - half < cap) cap = 0;
        else cap += half;
        if (cap < size0() + count) cap = size0() + count;
        const u32 nb = e.call(::game::exe::fn::files::BSP_GameResource_Type54Pointers_Allocate, cap, nullptr, 0, RET_EAX, 0).eax;
        u32 r = call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_CopyRange, s, {e.r32(s + 4), where, nb});
        r = call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_FillCopies, s, {r, count, val});
        call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_CopyRange, s, {where, e.r32(s + 8), r});
        const u32 f2 = e.r32(s + 4);
        const u32 sz2 = f2 ? (u32)((i32)(e.r32(s + 8) - f2) >> 2) : 0u;
        const u32 n2 = count + sz2;
        if (f2) call_v(e, kFree, 0, {f2});
        e.w32(s + 4, nb);
        e.w32(s + 0xC, nb + cap * 4);
        e.w32(s + 8, nb + n2 * 4);
    } else {
        const u32 last = e.r32(s + 8);
        const u32 k = (u32)((i32)(last - where) >> 2);
        const u32 c4 = count * 4;
        if (k < count) {
            call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_CopyRange, s, {where, last, where + c4});
            const u32 l2 = e.r32(s + 8);
            const u32 k2 = (u32)((i32)(l2 - where) >> 2);
            call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_FillCopies, s, {l2, count - k2, val});
            e.w32(s + 8, e.r32(s + 8) + c4);
            call_v(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_FillRange, 0, {where, e.r32(s + 8) - c4, val});
        } else {
            const u32 b = last - c4;
            const u32 r = call_i(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_CopyRange, s, {b, last, last});
            e.w32(s + 8, r);
            call_v(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_CopyBackward, 0, {where, b, last});
            call_v(e, ::game::exe::fn::files::BSP_GameResource_Type54Pointers_FillRange, 0, {where, where + c4, val});
        }
    }
    e.local_release(m);
}

// ------------------------------------------------------------------ 00B19F90 ResourceRegistryTree_EraseIterator(out, it)
// ret 0Ch. std::map::erase(iterator): it.node nil -> std::out_of_range("invalid map/set<T> iterator") thrown through
// the exe (AssignCounted / LogicError ctor / vt D6926C / _CxxThrowException(ex, D863A8), never returns; kept as exe
// calls like B7FF80). Else it (exe: ARG SLOT -> Env local) = ++it (0B19890); unlink + MSVC red-black fixup written
// in exe order; rotations 0B19830 (left) / 0B19640 (right), Minimum 0B196F0 / Maximum 0B196D0 stay in the exe; key
// NativeString of the node (len +0Ch, ptr +10h) -> pool return (ptr, len + 1, 1); free(node); size-- if != 0;
// out = it; EAX = out.
template <class E>
u32 registry_erase_b19f90(E& e, u32 s, u32 out, u32 cont, u32 node) {
    const u32 m = e.local_mark();
    if (e.r8(node + 0x19)) {
        const u32 str = e.local(0x1C), ex = e.local(0x24);
        e.w32(str + 0x18, 0xF);
        e.w32(str + 0x14, 0);
        e.w8(str + 4, 0);
        call_v(e, ::game::exe::fn::other::BSP_CharacterString_AssignCounted, str, {::game::exe::var::text::invalid_map_set_T_iterator, 0x1B});
        call_v(e, ::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, ex, {str});
        e.w32(ex, ::game::exe::var::rdata::logicErrorVtable);
        call_v(e, kCxxThrow, 0, {ex, ::game::exe::var::rdata::logicErrorThrowInfo});   // _CxxThrowException: does not return in the game
        e.local_release(m);
        return 0;
    }
    const u32 it = e.local(8);
    e.w32(it, cont);
    e.w32(it + 4, node);
    const u32 z = node;   // erased node (EBP)
    auto nil = [&](u32 n) { return e.r8(n + 0x19) != 0; };
    auto red = [&](u32 n) { return e.r8(n + 0x18); };
    call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_IncrementIterator, it, {});
    const u32 zl = e.r32(z);
    u32 x, xp;   // EDI (fix node), ESI (its parent)
    bool simple = true;
    u32 y = 0;
    if (nil(zl)) {
        x = e.r32(z + 8);
    } else if (nil(e.r32(z + 8))) {
        x = zl;
    } else {
        y = e.r32(it + 4);
        x = e.r32(y + 8);
        simple = y == z;
    }
    if (simple) {
        xp = e.r32(z + 4);
        if (!nil(x)) e.w32(x + 4, xp);
        u32 h = e.r32(s + 4);
        if (e.r32(h + 4) == z) e.w32(h + 4, x);
        else if (e.r32(xp) == z) e.w32(xp, x);
        else e.w32(xp + 8, x);
        h = e.r32(s + 4);
        if (e.r32(h) == z) e.w32(h, nil(x) ? xp : call_i(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_Minimum, x, {}));
        h = e.r32(s + 4);
        if (e.r32(h + 8) == z) e.w32(h + 8, nil(x) ? xp : call_i(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_Maximum, x, {}));
    } else {
        e.w32(zl + 4, y);
        e.w32(y, e.r32(z));
        if (y == e.r32(z + 8)) {
            xp = y;
        } else {
            xp = e.r32(y + 4);
            if (!nil(x)) e.w32(x + 4, xp);
            e.w32(xp, x);
            e.w32(y + 8, e.r32(z + 8));
            e.w32(e.r32(z + 8) + 4, y);
        }
        const u32 h = e.r32(s + 4);
        if (e.r32(h + 4) == z) {
            e.w32(h + 4, y);
        } else {
            const u32 p = e.r32(z + 4);
            if (e.r32(p) == z) e.w32(p, y);
            else e.w32(p + 8, y);
        }
        e.w32(y + 4, e.r32(z + 4));
        const u8 dl = red(z), al_ = red(y);
        e.w8(y + 0x18, dl);
        e.w8(z + 0x18, al_);
    }
    if (red(z) == 1) {
        if (x != e.r32(e.r32(s + 4) + 4)) {
            for (;;) {
                if (red(x) != 1) break;
                u32 w = e.r32(xp);
                bool up = false;
                if (x == w) {
                    w = e.r32(xp + 8);
                    if (red(w) == 0) {
                        e.w8(w + 0x18, 1);
                        e.w8(xp + 0x18, 0);
                        call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateLeft, s, {xp});
                        w = e.r32(xp + 8);
                    }
                    if (nil(w)) {
                        up = true;
                    } else if (red(e.r32(w)) == 1 && red(e.r32(w + 8)) == 1) {
                        e.w8(w + 0x18, 0);
                        up = true;
                    } else {
                        if (red(e.r32(w + 8)) == 1) {
                            e.w8(e.r32(w) + 0x18, 1);
                            e.w8(w + 0x18, 0);
                            call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateRight, s, {w});
                            w = e.r32(xp + 8);
                        }
                        e.w8(w + 0x18, red(xp));
                        e.w8(xp + 0x18, 1);
                        e.w8(e.r32(w + 8) + 0x18, 1);
                        call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateLeft, s, {xp});
                        break;
                    }
                } else {
                    if (red(w) == 0) {
                        e.w8(w + 0x18, 1);
                        e.w8(xp + 0x18, 0);
                        call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateRight, s, {xp});
                        w = e.r32(xp);
                    }
                    if (nil(w)) {
                        up = true;
                    } else if (red(e.r32(w + 8)) == 1 && red(e.r32(w)) == 1) {
                        e.w8(w + 0x18, 0);
                        up = true;
                    } else {
                        if (red(e.r32(w)) == 1) {
                            e.w8(e.r32(w + 8) + 0x18, 1);
                            e.w8(w + 0x18, 0);
                            call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateLeft, s, {w});
                            w = e.r32(xp);
                        }
                        e.w8(w + 0x18, red(xp));
                        e.w8(xp + 0x18, 1);
                        e.w8(e.r32(w) + 0x18, 1);
                        call_v(e, ::game::exe::fn::files::BSP_ResourceRegistryTree_RotateRight, s, {xp});
                        break;
                    }
                }
                (void)up;
                const u32 root = e.r32(e.r32(s + 4) + 4);
                x = xp;
                xp = e.r32(xp + 4);
                if (x == root) break;
            }
        }
        e.w8(x + 0x18, 1);
    }
    str_free(e, z + 0xC);
    call_v(e, kFree, 0, {z});
    const u32 sz = e.r32(s + 8);
    if (sz) e.w32(s + 8, sz - 1);
    e.w32(out, e.r32(it));
    e.w32(out + 4, e.r32(it + 4));
    e.local_release(m);
    return out;
}

// ------------------------------------------------------------------ 00B80720 ResourceManager_LoadAndCache(name, factory) ret 8
// [this+20h] = factory; FindEquivalent(ECX this+14h, &it, name) (0B7E7B0 ret 8); checked tests; found ->
// [this+24h] = [node+14h], InterlockedIncrement(+4), EAX = it. Else: t0 = [109CEFC]->vt[4](); [this+24h] =
// factory->vt[4](name); A = copy(name); VFS_ResolveExistingName(ECX [109CEEC], &A); stream = vfs->vt[4](&A, 2);
// StructuredReader_Construct(reader) / AssignStream(reader, stream); reader name (+68h) = Resize(A.len) + memcpy
// (no self test, exe order); InterlockedDecrement(stream+4) == 0 -> stream->vt[0](); CreateRoot(reader, &h);
// DispatchRoot(ECX this, &h) (exe 0B7F430); C = copy(name) BUILT IN THE OUTGOING ARG AREA (by value), pair =
// ResourceCachePair_ConstructFromOwnedName(ECX P, EDX res, C by value) (0B7F290 ret 8, callee owns C);
// D = copy(pair) (D.ptr cached BEFORE InsertUnique like the exe), D.res = pair+8; InsertUnique(ECX this+14h, &out,
// &D) (0B803B0 ret 8); pool return D (cached ptr, current len), P; [this+20h] = 0; [[this+24h]+40h] = t0 -
// [109CEFC]->vt[4](); Release(&h); StructuredReader_Destroy(reader); pool return A; EAX = [this+24h] (read before
// Release, like the exe). Reader object = 0x68 + 8 bytes (exe frame esp+3Ch..+ACh).
// memreview: a model file that is not there. The exe counted down the users of the stream at address 0 (write to 4). Instead the resource gets one node
// without a picture, so that all who build an instance of it find a root (shipped class tables name 125 models that do not exist; no shipped scene uses them).
template <class E>
void stand_in_for_missing_model(E& e, u32 resource, u32 name) {
    x32::glog("model file missing: %s, an empty model is used", e.r32(name) ? reinterpret_cast<const char*>((uintptr_t)e.r32(name + 4)) : "(no name)");
    const u32 item = call_i(e, ::game::exe::fn::scene::takeHierarchyItem, 0x84, {});
    if (!item) return;
    for (u32 k = 0; k < 0x84; k += 4) e.w32(item + k, 0);
    e.w32(item, 0xFFFFFFFFu);                                             // below nobody
    for (u32 k = 0; k < 4; ++k) e.w32(item + 0xC + 20 * k, bitsf(1.0f));  // its place: the middle of the model
    call_v(e, ::game::exe::fn::scene::appendHierarchyItem, resource, {item});
}
template <class E>
u32 resman_load_and_cache_b80720(E& e, u32 s, u32 name, u32 factory) {
    const u32 m = e.local_mark();
    const u32 it = e.local(8);
    e.w32(s + 0x20, factory);
    call_v(e, ::game::exe::fn::scene::loadedFind, s + 0x14, {it, name});
    const u32 head = e.r32(s + 0x14 + 4);
    const u32 cont = e.r32(it);
    if (!(cont && cont == s + 0x14)) invalid_param(e);
    if (e.r32(it + 4) != head) {
        if (!cont) invalid_param(e);
        if (e.r32(it + 4) == e.r32(cont + 4)) invalid_param(e);
        const u32 r = e.r32(e.r32(it + 4) + 0x14);
        e.w32(s + 0x24, r);
        iat_call(e, kIatInterlockedInc, {r + 4});
        const u32 ret = e.r32(s + 0x24);
        e.local_release(m);
        return ret;
    }
    const u32 A = e.local(8), h = e.local(4), reader = e.local(0x70), C = e.local(8), P = e.local(0xC),
              D = e.local(0xC), out = e.local(0x10);
    u32 clk = e.r32(::game::exe::var::data::data_109CEFC);
    const u32 t0 = call_i(e, vfn(e, clk, 4), clk, {});
    const u32 f = e.r32(s + 0x20);
    e.w32(s + 0x24, call_i(e, vfn(e, f, 4), f, {name}));
    e.w32(A, 0);
    e.w32(A + 4, 0);
    str_copy(e, A, name);
    call_v(e, ::game::exe::fn::effects::resolveName, e.r32(::game::exe::var::mission::fileSystem), {A});
    const u32 vfs = e.r32(::game::exe::var::mission::fileSystem);
    const u32 stream = call_i(e, vfn(e, vfs, 4), vfs, {A, 2});
    call_v(e, ::game::exe::fn::other::BSP_StructuredReader_Construct, reader, {});
    if (!stream) stand_in_for_missing_model(e, e.r32(s + 0x24), name);
    else {
    call_v(e, ::game::exe::fn::files::BSP_StreamReader_AssignStream, reader, {stream});
    const u32 B = reader + 0x68;
    call_v(e, kStrResize, B, {e.r32(A), 1});
    if (e.r32(A) != 0) crt_memcpy(e, e.r32(B + 4), e.r32(A + 4), e.r32(B));
    if (iat_call(e, kIatInterlockedDec, {stream + 4}) == 0) call_v(e, vfn(e, stream, 0), stream, {});
    call_v(e, ::game::exe::fn::other::BSP_StructuredReader_CreateRoot, reader, {h});
    call_v(e, ::game::exe::fn::files::BSP_ResourceManager_DispatchRoot, s, {h});
    }
    const u32 res = e.r32(s + 0x24);
    e.w32(C, 0);
    e.w32(C + 4, 0);
    str_copy(e, C, name);
    const u32 cargs[2] = {e.r32(C), e.r32(C + 4)};
    const u32 pr = e.call(::game::exe::fn::scene::ResourceCachePair_ConstructFromOwnedName, P, cargs, 2, RET_EAX, res).eax;
    e.w32(D, 0);
    e.w32(D + 4, 0);
    u32 dptr = 0;
    if (D != pr) {
        call_v(e, kStrResize, D, {e.r32(pr), 1});
        dptr = e.r32(D + 4);
        if (e.r32(pr) != 0) crt_memcpy(e, dptr, e.r32(pr + 4), e.r32(D));
    }
    e.w32(D + 8, e.r32(pr + 8));
    call_v(e, ::game::exe::fn::files::BSP_ResourceNameTree_InsertUnique, s + 0x14, {out, D});
    if (dptr) {
        const u32 n = e.r32(D);
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {dptr, n + 1, 1});
    }
    str_free(e, P);
    e.w32(s + 0x20, 0);
    clk = e.r32(::game::exe::var::data::data_109CEFC);
    const u32 t1 = call_i(e, vfn(e, clk, 4), clk, {});
    e.w32(e.r32(s + 0x24) + 0x40, t0 - t1);
    const u32 ret = e.r32(s + 0x24);
    if (stream) call_v(e, kNodeRelease, h, {});
    call_v(e, ::game::exe::fn::other::BSP_StructuredReader_Destroy, reader, {});
    str_free(e, A);
    e.local_release(m);
    return ret;
}

// ------------------------------------------------------------------ 008FAFC0 CommonResourceCache_Preload() (x87)
// ret. Vectors of ref pointers A = this+4 (begin +8, end +0Ch), B = this+14h, C = this+24h. A non empty -> return.
// S = Assign(D17D18) (exe: uninitialised stack string, the child fills it); FileBlock_Construct(FB, &S, 1)
// (0BE0A30 ret 8); pool return S. A.resize(54h, null) (08FA640 ret 8, value by value = 0); for i < 54h:
// T = copy of cstr table E0C988[i] (inline strlen, Resize, memcpy len+1); checked index test; r =
// renderer->vt[64h](&T, 0); A[i] = r (old: InterlockedDecrement -> vt[0] when 0, slot = 0 first); pool return T;
// LoadingProgress_ReportPhase(ECX 1, float(i / 153.0)). B.resize(9) (08FAD80); for i < 9: T = E0CAD8[i];
// ref = SoundSampleCache_AcquireByName(ECX [F8BBE8], &out, &T) (0A83FD0 ret 8, exe out slot = dead i slot);
// B[i] = *ref with refcount (Inc new, Dec old -> vt[0]); release out (Dec -> vt[0]; out = 0); pool return T;
// ReportPhase((i + 54h) / 153). C.resize(3Ch) (08FAE80); for i < 3Ch: T = E0CB00[i]; r =
// Resource_LoadWithGameFactory(ECX &T) (07188A0); C[i] = r (old released as for A); pool return T;
// ReportPhase((i + 5Dh) / 153). FileBlock_Destroy(FB). x87: fild i; fdiv qword 153.0; fstp dword (R = float PC24
// -> one rounding of the exact quotient; double PC53 -> double then float).
template <class R, class E>
void cache_preload_8fafc0(E& e, u32 s) {
    const u32 vb = e.r32(s + 8);
    if (vb != 0 && (u32)((i32)(e.r32(s + 0xC) - vb) >> 2) != 0) return;
    const u32 m = e.local_mark();
    const u32 S = e.local(8), FB = e.local(0x20), T = e.local(8), out = e.local(4);
    call_v(e, kStrAssign, S, {::game::exe::var::text::IngamePrecache});
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Construct, FB, {S, 1});
    str_free(e, S);
    auto release = [&](u32 p) {
        if (iat_call(e, kIatInterlockedDec, {p + 4}) == 0) call_v(e, vfn(e, p, 0), p, {});
    };
    auto copy_cstr = [&](u32 src) {
        e.w32(T, 0);
        e.w32(T + 4, 0);
        u32 n = 0;
        while (e.r8(src + n)) ++n;
        call_v(e, kStrResize, T, {n, 1});
        if (e.r32(T + 4)) crt_memcpy(e, e.r32(T + 4), src, e.r32(T) + 1);
    };
    auto check = [&](u32 vec, u32 i) {
        const u32 b = e.r32(vec + 4);
        if (!(b && i < (u32)((i32)(e.r32(vec + 8) - b) >> 2))) invalid_param(e);
    };
    auto report = [&](u32 i) {
        const float f = st<R>((R)(i32)i / (R)153.0);
        call_v(e, ::game::exe::fn::other::BSP_LoadingProgress_ReportPhase, 1, {bitsf(f)});
    };
    const u32 A = s + 4, B = s + 0x14, C = s + 0x24;
    call_v(e, ::game::exe::fn::scene::function_8FA640, A, {0x54, 0});
    for (u32 i = 0; i < 0x54; ++i) {
        copy_cstr(e.r32(::game::exe::var::data::data_E0C988 + 4 * i));
        const u32 rd = e.r32(kRenderer);
        check(A, i);
        const u32 slot = e.r32(A + 4) + 4 * i;
        const u32 r = call_i(e, vfn(e, rd, 0x64), rd, {T, 0});
        const u32 old = e.r32(slot);
        if (old) {
            release(old);
            e.w32(slot, 0);
        }
        e.w32(slot, r);
        str_free(e, T);
        report(i);
    }
    call_v(e, ::game::exe::fn::scene::function_8FAD80, B, {9, 0});
    for (u32 i = 0; i < 9; ++i) {
        copy_cstr(e.r32(::game::exe::var::data::data_E0CAD8 + 4 * i));
        const u32 ref = call_i(e, ::game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, e.r32(::game::exe::var::data::soundSamples), {out, T});
        check(B, i);
        const u32 slot = e.r32(B + 4) + 4 * i;
        const u32 nv = e.r32(ref);
        const u32 old = e.r32(slot);
        if (old != nv) {
            e.w32(slot, nv);
            if (nv) iat_call(e, kIatInterlockedInc, {nv + 4});
            if (old) release(old);
        }
        const u32 o = e.r32(out);
        if (o) {
            release(o);
            e.w32(out, 0);
        }
        str_free(e, T);
        report(i + 0x54);
    }
    call_v(e, ::game::exe::fn::scene::function_8FAE80, C, {0x3C, 0});
    for (u32 i = 0; i < 0x3C; ++i) {
        copy_cstr(e.r32(::game::exe::var::data::data_E0CB00 + 4 * i));
        check(C, i);
        const u32 slot = e.r32(C + 4) + 4 * i;
        const u32 r = call_i(e, ::game::exe::fn::effect::load, T, {});
        const u32 old = e.r32(slot);
        if (old) {
            release(old);
            e.w32(slot, 0);
        }
        e.w32(slot, r);
        str_free(e, T);
        report(i + 0x5D);
    }
    call_v(e, ::game::exe::fn::other::BSP_FileBlock_Destroy, FB, {});
    e.local_release(m);
}

// ------------------------------------------------------------------ 00B891A0 Resource_BuildNodeInstanceGraph(a0, f) ret 8
// (f unused.) inst = this->vt[10h](); NodeVector_Resize(ECX inst+10h, [this+20h], 0) (0B88B60 ret 8). Three stack
// "default factory" objects = bare vtable pointers: F1 vt D63218 (vt[4] = 0B86720), F2 vt D63220 (vt[4] = 0B86780),
// F3 vt D63210 (never used). For i < [this+20h] (signed): nd = [this+1Ch][i]; factory = &F1, overridden by every
// non-null this.[10h][nd.[4Ch][k]]->vt[1Ch]() for k < [nd+50h]; name = nd+4 when its len != 0, else
// "<node " + FromInt(i) + ">" (U = ">" Resize(1)+memcpy CFD358, V = FromInt (04260B0 ret 4), W = "<node " (D6323C),
// Y = Concat(W, V), Z = Concat(Y, U) (04261A0 ret 8)); N = copy(name); temporaries returned to the pool in exe
// order Z, Y, W, V, U; [nd+58h] & 1 -> factory = &F2; inst.nodes[i] = factory->vt[4](&N) (checked index);
// node->vt[38h](nd+0Ch); i == 0 -> root = node, else Node_SetParent(ECX node, [nd] >= 0 ? inst.nodes[[nd]] : root);
// node->vt[0Ch](GeneratedModel_GetCurrentType()) -> SetLocalBounds(nd+5Ch) + 6 floats nd+6Ch.. -> node+18h..
// (fld/fstp copies); else node->vt[0Ch](Group_GetCurrentType()) -> [nd+58h] & 2 ? EnableAutomaticWorldSphere :
// SetExplicitLocalBox(nd+6Ch), SetExplicitLocalSphere(nd+5Ch); pool return N. [inst+0Ch] = root. For j: node =
// inst.nodes[j] (checked), every k: this.[10h][nd.[4Ch][k]]->vt[18h](inst, nd, node, a0). BindAnimatorsSkin...
// (0B79BC0) and BindMeshBonesAndBounds (0B87E80) on inst. EAX = inst.
template <class E>
void leave_out_missing_items(E& e, u32 s) {   // memreview: "Resource" and "Parent" of a node are numbers from the model file: only those that the file has
    const u32 items = e.r32(s + 0x14), nodes = e.r32(s + 0x20);
    for (u32 i = 0; (i32)i < (i32)nodes; ++i) {
        const u32 node = e.r32(e.r32(s + 0x1C) + 4 * i), list = e.r32(node + 0x4C), count = e.r32(node + 0x50);
        u32 kept = 0;
        for (u32 k = 0; (i32)k < (i32)count; ++k) {
            const u32 number = e.r32(list + 4 * k);
            if (number < items) e.w32(list + 4 * kept++, number);
            else x32::glog("model file: node %u names the resource %d of %u, it is left out", i, (i32)number, items);
        }
        e.w32(node + 0x50, kept);
        if ((i32)e.r32(node) >= (i32)nodes || (i > 0 && e.r32(node) == i)) {
            x32::glog("model file: node %u hangs below the node %d of %u, it goes to the root", i, (i32)e.r32(node), nodes);
            e.w32(node, 0xFFFFFFFFu);
        }
    }
}
template <class E>
u32 build_node_instance_graph_b891a0(E& e, u32 s, u32 a0) {
    const u32 m = e.local_mark();
    const u32 F = e.local(0xC), N = e.local(8), U = e.local(8), V = e.local(8), W = e.local(8), Y = e.local(8),
              Z = e.local(8);
    leave_out_missing_items(e, s);
    const u32 inst = call_i(e, vfn(e, s, 0x10), s, {});
    call_v(e, ::game::exe::fn::files::STL_ResourceNodeVector_Resize_00b88b60, inst + 0x10, {e.r32(s + 0x20), 0});
    const u32 F1 = F, F2 = F + 4, F3 = F + 8;
    e.w32(F3, ::game::exe::var::rdata::rdata_D63210);
    e.w32(F1, ::game::exe::var::rdata::rdata_D63218);
    e.w32(F2, ::game::exe::var::rdata::rdata_D63220);
    u32 root = 0;
    auto check = [&](u32 vec, u32 i) {
        const u32 b = e.r32(vec + 4);
        if (!(b && i < (u32)((i32)(e.r32(vec + 8) - b) >> 2))) invalid_param(e);
    };
    for (u32 i = 0; (i32)i < (i32)e.r32(s + 0x20); ++i) {
        const u32 nd = e.r32(e.r32(s + 0x1C) + 4 * i);
        u32 fac = F1;
        for (u32 k = 0; (i32)k < (i32)e.r32(nd + 0x50); ++k) {
            const u32 x = e.r32(e.r32(nd + 0x4C) + 4 * k);
            const u32 o = e.r32(e.r32(s + 0x10) + 4 * x);
            const u32 r = call_i(e, vfn(e, o, 0x1C), o, {});
            if (r) fac = r;
        }
        u32 name = nd + 4;
        bool built = false;
        if (e.r32(name) == 0) {
            built = true;
            e.w32(U, 0);
            e.w32(U + 4, 0);
            call_v(e, kStrResize, U, {1, 1});
            if (e.r32(U + 4)) crt_memcpy(e, e.r32(U + 4), ::game::exe::var::rdata::rdata_CFD358, e.r32(U) + 1);
            const u32 v = call_i(e, ::game::exe::fn::other::BSP_NativeString_FromInt, V, {i});
            e.w32(W, 0);
            e.w32(W + 4, 0);
            call_v(e, kStrResize, W, {6, 1});
            if (e.r32(W + 4)) crt_memcpy(e, e.r32(W + 4), ::game::exe::var::text::node, e.r32(W) + 1);
            const u32 y = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, W, {Y, v});
            name = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, y, {Z, U});
        }
        e.w32(N, 0);
        e.w32(N + 4, 0);
        str_copy(e, N, name);
        if (built) {
            str_free(e, Z);
            str_free(e, Y);
            str_free(e, W);
            str_free(e, V);
            str_free(e, U);
        }
        if (e.r8(nd + 0x58) & 1) fac = F2;
        check(inst + 0x10, i);
        const u32 slot = e.r32(inst + 0x14) + 4 * i;
        e.w32(slot, call_i(e, vfn(e, fac, 4), fac, {N}));
        check(inst + 0x10, i);
        const u32 node = e.r32(e.r32(inst + 0x14) + 4 * i);
        call_v(e, vfn(e, node, 0x38), node, {nd + 0xC});
        if (i == 0) {
            root = node;
        } else {
            const u32 p = e.r32(nd);
            u32 parent;
            if ((i32)p >= 0) {
                check(inst + 0x10, p);
                parent = e.r32(e.r32(inst + 0x14) + 4 * p);
            } else {
                parent = root;
            }
            call_v(e, ::game::exe::fn::node::putBelow, node, {parent});
        }
        const u32 isa = e.r32(node) + 0xC;   // vtable slot address read before the type getter, slot after
        const u32 t1 = call_i(e, ::game::exe::fn::render::modelType, 0, {});
        if (al(call_i(e, e.r32(isa), node, {t1}))) {
            call_v(e, ::game::exe::fn::render::modelBounds, node, {nd + 0x5C});
            for (u32 k = 0; k < 0x18; k += 4) e.w32(node + 0x18 + k, x87copy(e.r32(nd + 0x6C + k)));
        } else {
            const u32 isa2 = e.r32(node) + 0xC;
            const u32 t2 = call_i(e, ::game::exe::fn::scene::typeGroup, 0, {});
            if (al(call_i(e, e.r32(isa2), node, {t2}))) {
                if (e.r8(nd + 0x58) & 2) {
                    call_v(e, ::game::exe::fn::other::BSP_Group_EnableAutomaticWorldSphere, node, {});
                } else {
                    call_v(e, ::game::exe::fn::other::BSP_Group_SetExplicitLocalBox, node, {nd + 0x6C});
                    call_v(e, ::game::exe::fn::other::BSP_Group_SetExplicitLocalSphere, node, {nd + 0x5C});
                }
            }
        }
        str_free(e, N);
    }
    e.w32(inst + 0xC, root);
    for (u32 j = 0; (i32)j < (i32)e.r32(s + 0x20); ++j) {
        const u32 nd = e.r32(e.r32(s + 0x1C) + 4 * j);
        check(inst + 0x10, j);
        const u32 node = e.r32(e.r32(inst + 0x14) + 4 * j);
        for (u32 k = 0; (i32)k < (i32)e.r32(nd + 0x50); ++k) {
            const u32 x = e.r32(e.r32(nd + 0x4C) + 4 * k);
            const u32 o = e.r32(e.r32(s + 0x10) + 4 * x);
            call_v(e, vfn(e, o, 0x18), o, {inst, nd, node, a0});
        }
    }
    call_v(e, ::game::exe::fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge, inst, {});
    call_v(e, ::game::exe::fn::models::BSP_ResourceInstance_BindMeshBonesAndBounds, inst, {});
    e.local_release(m);
    return inst;
}

// ------------------------------------------------------------------ 00B811C0 ResourceManager_DumpCsv(NativeString prefix by value) ret 8
// Debug dump "ResourceDump_<prefix>.csv". Table T (exe esp+1Ch, 12 bytes); cell(r, c) = NativeStringVector_GrowToIndex(
// ECX NativeStringVectorArray_GrowToIndex(ECX &T, r), c) (0BF0C60 / 0BF0AC0, ret 4 each). Header row 0: Resize(cell,
// len, 0) + memcpy(len) of "Name" / "Size" / "RefCounter" / "Size / RefCounter". Map this+14h (std::map, it = {cont,
// node}, checked iterator tests kept): entries vector E = {ptr, count, cap} of {name ([value+0Ch] or 010901C8 ""),
// size [value+40h], refs [value+4]} (count == cap -> Reserve(max(2 cap, 1)) 0B7D6A0), ++it (0B7CE80). qsort(E, n,
// 12, 0B7C920) (cdecl, exe comparator). Row r = 1..n: sprintf(buf[400h], "%8d Name:%s", size, name) (result unused,
// NO bound: name > ~1000 chars overflows the exe stack buffer - port: Env local of the same size); cell(r,0) =
// inline assign of the C string (pool Allocate 0BD1120 / ReturnBlock, len 0 -> free + clear, then memcpy len);
// cells 1..3 = copy of FromInt(size), FromInt(refs), FromInt(size / refs) (IDIV: refs == 0 raises #DE in the exe
// and in the port alike - x86 build compiles the same idiv), temporaries pool-returned. E: cap < 0 -> Reserve(0);
// count < 0 -> zero -count records; free(E.ptr) (0BF6989). H = ".csv" (Resize(4,1) + memcpy len+1; ptr/len cached);
// P = ConstructPrefixedHeader(ECX P, EDX "ResourceDump_", &prefix) (043C130 ret 4); Q = Concat(P, H);
// CsvTable_SaveStub(ECX &T, Q) (0BF0A30 ret 4); pool return Q, P, H (cached); StringTableRows_Resize(&T, 0)
// (0B80E10); free(T.ptr) (0BF6989); pool return prefix (by-value arg: {len a0, ptr a1}; Env local copy).
template <class E>
void resman_dump_csv_b811c0(E& e, u32 s, u32 plen, u32 pptr) {
    const u32 m = e.local_mark();
    const u32 T = e.local(0xC), Ev = e.local(0xC), it = e.local(8), V1 = e.local(8), V2 = e.local(8), V3 = e.local(8),
              H = e.local(8), P = e.local(8), Q = e.local(8), pre = e.local(8), buf = e.local(0x400);
    e.w32(pre, plen);
    e.w32(pre + 4, pptr);
    e.w32(T, 0);
    e.w32(T + 4, 0);
    e.w32(T + 8, 0);
    auto cell = [&](u32 r, u32 c) {
        const u32 row = call_i(e, ::game::exe::fn::scene::NativeStringVectorArray_GrowToIndex, T, {r});
        return call_i(e, ::game::exe::fn::scene::NativeStringVector_GrowToIndex, row, {c});
    };
    static constexpr u32 hdr[4][2] = {{::game::exe::var::text::Name, 4}, {::game::exe::var::text::Size, 4}, {::game::exe::var::text::RefCounter, 10}, {::game::exe::var::text::Size_RefCounter, 0x11}};
    for (u32 c = 0; c < 4; ++c) {
        const u32 x = cell(0, c);
        call_v(e, kStrResize, x, {hdr[c][1], 0});
        const u32 p = e.r32(x + 4);
        if (p) crt_memcpy(e, p, hdr[c][0], e.r32(x));
    }
    if (e.r32(s + 0x1C) != 0) {
        e.w32(Ev, 0);
        e.w32(Ev + 4, 0);
        e.w32(Ev + 8, 0);
        const u32 map = s + 0x14;
        e.w32(it + 4, e.r32(e.r32(s + 0x18)));
        e.w32(it, map);
        u32 cont = map, node = e.r32(it + 4), count = 0;
        for (;;) {
            const u32 head = e.r32(map + 4);
            if (!(cont && cont == map)) invalid_param(e);
            if (node == head) break;
            if (!cont) invalid_param(e);
            if (node == e.r32(cont + 4)) invalid_param(e);
            const u32 refs = e.r32(e.r32(node + 0x14) + 4);
            const u32 nd = e.r32(it + 4);
            if (nd == e.r32(cont + 4)) invalid_param(e);
            if (nd == e.r32(cont + 4)) invalid_param(e);
            const u32 size = e.r32(e.r32(nd + 0x14) + 0x40);
            u32 name = e.r32(e.r32(nd + 0x14) + 8 + 4);
            if (!name) name = ::game::exe::var::data::data_10901C8;
            u32 cnt = e.r32(Ev + 4);
            if (cnt == e.r32(Ev + 8)) {
                u32 n = cnt * 2;
                if ((i32)n <= 1) n = 1;
                call_v(e, ::game::exe::fn::files::BSP_ResourceDumpEntries_Reserve, Ev, {n});
                cnt = e.r32(Ev + 4);
            }
            const u32 slot = e.r32(Ev) + cnt * 12;
            if (slot) {
                e.w32(slot, name);
                e.w32(slot + 4, size);
                e.w32(slot + 8, refs);
            }
            ++cnt;
            e.w32(Ev + 4, cnt);
            call_v(e, ::game::exe::fn::files::BSP_ResourceCacheIterator_Increment, it, {});
            node = e.r32(it + 4);
            cont = e.r32(it);
            count = e.r32(Ev + 4);
        }
        call_v(e, ::game::exe::fn::other::qsort, 0, {e.r32(Ev), count, 0xC, ::game::exe::fn::files::BSP_ResourceDumpEntry_CompareSizeDescending});
        if ((i32)count > 0) {
            u32 rec = e.r32(Ev) + 4;
            u32 r = 1;
            for (u32 k = count; k != 0; --k, ++r, rec += 0xC) {
                call_v(e, ::game::exe::fn::other::sprintf, 0, {buf, ::game::exe::var::text::n8d_Name_s, e.r32(rec), e.r32(rec - 4)});
                const u32 nm = e.r32(rec - 4);
                const u32 c0 = cell(r, 0);
                u32 n = 0;
                if (nm)
                    while (e.r8(nm + n)) ++n;
                if (n != e.r32(c0)) {
                    if (n == 0) {
                        str_free(e, c0);
                        e.w32(c0 + 4, 0);
                        e.w32(c0, 0);
                    } else {
                        const u32 pool = call_i(e, kPoolGet, 0, {});
                        const u32 nb = call_i(e, ::game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, pool, {n + 1, 1});
                        str_free(e, c0);
                        e.w32(c0 + 4, nb);
                        e.w32(c0, n);
                        e.w8(n + nb, 0);
                    }
                }
                if (e.r32(c0 + 4)) crt_memcpy(e, e.r32(c0 + 4), nm, e.r32(c0));
                auto put = [&](u32 V, u32 c, u32 val) {
                    const u32 src = call_i(e, ::game::exe::fn::other::BSP_NativeString_FromInt, V, {val});
                    const u32 dst = cell(r, c);
                    if (dst != src) {
                        call_v(e, kStrResize, dst, {e.r32(src), 1});
                        if (e.r32(src)) crt_memcpy(e, e.r32(dst + 4), e.r32(src + 4), e.r32(dst));
                    }
                    str_free(e, V);
                };
                put(V1, 1, e.r32(rec));
                put(V2, 2, e.r32(rec + 4));
                put(V3, 3, (u32)((i32)e.r32(rec) / (i32)e.r32(rec + 4)));
            }
            count = e.r32(Ev + 4);
        }
        if ((i32)e.r32(Ev + 8) < 0) {
            call_v(e, ::game::exe::fn::files::BSP_ResourceDumpEntries_Reserve, Ev, {0});
            count = e.r32(Ev + 4);
        }
        if ((i32)count < 0) {
            u32 a = e.r32(Ev) + count * 12;
            for (u32 c = 0u - count; c != 0; --c, a += 12) {
                if (a) {
                    e.w32(a, 0);
                    e.w32(a + 4, 0);
                    e.w32(a + 8, 0);
                }
            }
        }
        call_v(e, kFreeB, 0, {e.r32(Ev)});
    }
    e.w32(H, 0);
    e.w32(H + 4, 0);
    call_v(e, kStrResize, H, {4, 1});
    const u32 hp = e.r32(H + 4), hl = e.r32(H);
    if (hp) crt_memcpy(e, hp, ::game::exe::var::text::csv, hl + 1);
    const u32 pr = e.call(::game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, P, &pre, 1, RET_EAX, ::game::exe::var::text::ResourceDump).eax;
    const u32 q = call_i(e, ::game::exe::fn::other::BSP_NativeString_Concat, pr, {Q, H});
    call_v(e, ::game::exe::fn::scene::CsvTable_SaveStub, T, {q});
    str_free(e, Q);
    str_free(e, P);
    if (hp) {
        const u32 pool = call_i(e, kPoolGet, 0, {});
        call_v(e, kPoolReturn, pool, {hp, hl + 1, 1});
    }
    call_v(e, ::game::exe::fn::stringTableRows::resize, T, {0});
    call_v(e, kFreeB, 0, {e.r32(T)});
    str_free(e, pre);
    e.local_release(m);
}

}  // namespace w7
}  // namespace vfsa
