// scd_port.h - scene_data port (port_scene_data_1211, claude3, 11/12/2026). CHUA THU trong game.
// Every function = translation of the capstone listing MOD\agents\claude3\port_scene_data_1211\asm\<addr>_*.asm
// (bsp_vanilla.exe == bsp_hybrid.exe bytes for all of them). Template over an Env (scd_env.h): exe memory by u32 address,
// unported children through e.call (harness: logged stubs), imports through e.imp(IAT). No SEH frame is rebuilt.
// CRT (memcpy, strncpy, _splitpath, tolower, memmove_s, free, operator new) = "thay thu vien": the hybrid calls the exe
// copy; strlen is inlined (the exe inlines it too). Save writers (6AD4D0, 6FBFD0, 7B0F00) only forward integers / float
// bits to the archive vcalls: the harness compares the stream calls bit-exact (format = bit-exact rule).
#pragma once
#include "scd_env.h"

namespace scd {

constexpr u32 kOperatorNew = ::game::exe::fn::crt::newMemory;   // cdecl
constexpr u32 kOperatorNew2 = ::game::exe::fn::memory::takeBytes;  // cdecl (jmp operator_new_00bf681b)
constexpr u32 kFree = ::game::exe::fn::ship::deleteSlot;
constexpr u32 kFree2 = ::game::exe::fn::crt::free;
constexpr u32 kMemcpy = ::game::exe::fn::other::memcpy;
constexpr u32 kStringResize = ::game::exe::fn::other::BSP_NativeString_Resize;  // thiscall (len, keep) ret 8
constexpr u32 kPoolGetSingleton = ::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton;
constexpr u32 kPoolReturnBlock = ::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock;

template <class E>
inline u32 strlen_(E& e, u32 s) {
    u32 n = 0;
    while (e.r8(s + n)) ++n;
    return n;
}
template <class E>
inline void str_assign_body(E& e, u32 dst, u32 src) {
    call_v(e, kStringResize, dst, {e.r32(src), 1});
    if (e.r32(src) != 0) call_v(e, kMemcpy, 0, {e.r32(dst + 4), e.r32(src + 4), e.r32(dst)});
}
template <class E>
inline void pool_release(E& e, u32 data, u32 len) {
    if (!data) return;
    const u32 pool = call_i(e, kPoolGetSingleton, 0, {});
    call_v(e, kPoolReturnBlock, pool, {data, len + 1, 1});
}
template <class E>
inline u32 call_edx(E& e, u32 target, u32 ecx, u32 edx, std::initializer_list<u32> a) {
    return e.call(target, ecx, a.begin(), (int)a.size(), RET_EAX, edx).eax;
}

// ================================================================== SceneNode
// 0042ED50 BSP_SceneNode_InvalidateSubtreePose (ret 0)
template <class E>
void node_invalidate_pose_42ed50(E& e, u32 n) {
    const u32 c0 = e.r32(n + 0x48);
    e.w8(n + 0xC8, 0);
    e.w8(n + 0x10C, 0);
    for (u32 c = c0; c; c = e.r32(c + 0x44)) node_invalidate_pose_42ed50(e, c);
}

// 00922FD0 BSP_SceneNode_Kill (ret 0 = tail `jmp [vt+84h]` with the node in ECX)
template <class E>
u32 node_kill_922fd0(E& e, u32 n) {
    const u32 c0 = e.r32(n + 0x48);
    e.w8(n + 0x5E, 1);
    e.w8(n + 0x5D, 1);
    e.w8(n + 0x5C, 0);
    e.w32(n + 0x6C, 1);
    for (u32 c = c0; c; c = e.r32(c + 0x44))
        if (e.r32(c + 0x6C) == 0) node_kill_922fd0(e, c);
    return call_i(e, vfn(e, n, 0x84), n, {});
}

// 009258F0 BSP_SceneNode_AttachToParents (ret 0Ch): (parentNode, scene, matrix)
template <class E>
void node_attach_9258f0(E& e, u32 s, u32 parent, u32 scene, u32 mtx) {
    if (e.r8(s + 0xBC) != 0) return;
    e.w32(s + 0x30, scene);
    {
        const u32 L = e.r32(scene + 4);
        if (e.r32(L + 8) != 0) e.w32(e.r32(L + 4) + 0x38, s);
        else e.w32(L, s);
        e.w32(s + 0x34, e.r32(L + 4));
        e.w32(L + 4, s);
        e.w32(s + 0x38, 0);
        e.w32(L + 8, e.r32(L + 8) + 1);
    }
    e.w32(s + 0x3C, parent);
    if (parent) {
        if (e.r32(parent + 0x50) != 0) e.w32(e.r32(parent + 0x4C) + 0x44, s);
        else e.w32(parent + 0x48, s);
        e.w32(s + 0x40, e.r32(parent + 0x4C));
        e.w32(parent + 0x4C, s);
        e.w32(s + 0x44, 0);
        e.w32(parent + 0x50, e.r32(parent + 0x50) + 1);
    } else {
        const u32 L = e.r32(e.r32(s + 0x30) + 8);
        if (e.r32(L + 8) != 0) e.w32(e.r32(L + 4) + 0x44, s);
        else e.w32(L, s);
        e.w32(s + 0x40, e.r32(L + 4));
        e.w32(L + 4, s);
        e.w32(s + 0x44, 0);
        e.w32(L + 8, e.r32(L + 8) + 1);
    }
    const u32 b8 = e.r32(s + 0xB8);
    if (b8 != 0 || e.r32(s + 0xB4) != 0) {
        const u32 b4 = e.r32(s + 0xB4);
        e.w32(s + 0xB4, 0);
        e.w32(s + 0xB8, 0);
        call_v(e, ::game::exe::fn::scene::EntityAdjustWorldListCounters, s, {b8, b4});
    }
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {mtx});            // Matrix_Copy4x4X87
    const u32 c0 = e.r32(s + 0x48);
    e.w8(s + 0xC8, 0);
    e.w8(s + 0x10C, 0);
    for (u32 c = c0; c; c = e.r32(c + 0x44)) node_invalidate_pose_42ed50(e, c);
    e.w8(s + 0xBC, 1);
}

// 00B6ED80 BSP_SceneNode_SetScene (ret 8): ref-counted scene pointer at +170h, light registration, optional children
template <class E>
void node_set_scene_b6ed80(E& e, u32 s, u32 scene, u32 recurse) {
    const u32 cur = e.r32(s + 0x170);
    if (cur != scene) {
        if (cur) call_v(e, ::game::exe::fn::scene::lightLeaves, cur, {s});
        const u32 old = e.r32(s + 0x170);
        if (old != scene) {
            e.w32(s + 0x170, scene);
            if (scene) e.xinc(scene + 4, kIatInterlockedIncrement);
            if (old && e.xdec(old + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, old, 0), old, {});
        }
        const u32 c2 = e.r32(s + 0x170);
        if (c2) call_v(e, ::game::exe::fn::scene::lightEnters, c2, {s});
    }
    if ((u8)recurse == 0) return;
    for (u32 c = e.r32(s + 0x34); c; c = e.r32(c + 0x3C)) call_v(e, vfn(e, c, 0x50), c, {scene, 1});
}

// 0047F200 BSP_SceneNode_SetHeading (ret 4): local = Translation(pos +A4h) ; local = RotY(-0 - a) * local ; copy to +74h
template <class E>
u32 node_set_heading_47f200(E& e, u32 s, u32 angle_bits) {
    const u32 ang = e.local(4), M = e.local(64), R = e.local(64), C = e.local(64), O = e.local(64);
    const u32 one = 0x3F800000u;
    for (u32 i = 0; i < 16; ++i) e.w32(M + 4 * i, 0);
    e.w32(M + 0x30, e.r32(s + 0xA4));
    e.w32(M + 0x34, e.r32(s + 0xA8));
    e.w32(M + 0x38, e.r32(s + 0xAC));
    e.wf(ang, -0.0f - fbits(angle_bits));                       // subss: (-0) - a
    e.w32(M + 0x00, one);
    e.w32(M + 0x14, one);
    e.w32(M + 0x28, one);
    e.w32(M + 0x3C, one);
    const u32 r = call_edx(e, ::game::exe::fn::matrix::buildRotationY, R, ang, {});            // Matrix_BuildRotationY(out ecx, &angle edx)
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, C, {r});                                // Matrix_Copy4x4X87
    const u32 m = call_i(e, ::game::exe::fn::ship::multiplied, C, {O, M});               // Matrix_Multiply4x4
    return call_i(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {m});
}

// 00888FC0 scene_node_set_alpha_recursive (ret 4): vt[0Ch](type) -> CloudInstance_SetAlpha, then every child
template <class E>
void node_set_alpha_888fc0(E& e, u32 n, u32 alpha) {
    const u32 slot = e.r32(n) + 0xC;
    const u32 g = call_i(e, ::game::exe::fn::script::cloudKindCall, n, {});
    if ((u8)call_i(e, e.r32(slot), n, {g}) != 0) call_v(e, ::game::exe::fn::cloudInstance::setAlpha, n, {x87copy(alpha)});
    for (u32 c = e.r32(n + 0x34); c; c = e.r32(c + 0x3C)) node_set_alpha_888fc0(e, c, x87copy(alpha));
}

// 00B72000 BSP_Scene_BuildQuadTreeIfType (ret 4): ECX passes through to the 0B916F0 getter unchanged
template <class E>
void scene_build_quadtree_b72000(E& e, u32 ecx, u32 node) {
    const u32 vt = e.r32(node);
    const u32 t = call_i(e, ::game::exe::fn::scene::typeQuadTree, ecx, {});
    if ((u8)call_i(e, e.r32(vt + 0xC), node, {t}) != 0) call_v(e, ::game::exe::fn::scene::buildQuadTree, node, {});
}

// 00472540 BSP_SceneObject_ForwardSlotD8 (ret 4): `call [vt+D8h]` with no push (the stack arg is not forwarded)
template <class E>
u32 object_forward_d8_472540(E& e, u32 s) { return call_i(e, vfn(e, s, 0xD8), s, {}); }

// ================================================================== property bag / tokenizer
// 0047E480 BSP_ScenePropertyBag_IteratorNext (ret 0): {table, cur, bucket}; 64 buckets at table+8
template <class E>
u32 bag_iter_next_47e480(E& e, u32 it) {
    u32 cur = e.r32(it + 4);
    if (cur) {
        u32 nx = e.r32(cur + 0xC);
        if (!nx) {
            e.w32(it + 8, e.r32(it + 8) + 1);
            u32 b = e.r32(it + 8);
            if (b < 0x40) {
                const u32 t = e.r32(it);
                while (e.r32(t + b * 4 + 8) == 0) {
                    ++b;
                    e.w32(it + 8, b);
                    if (!(b < 0x40)) break;
                }
            }
            b = e.r32(it + 8);
            if (b >= 0x40) {
                e.w32(it + 4, 0);
                return e.r32(it + 4) != 0;
            }
            nx = e.r32(e.r32(it) + b * 4 + 8);
        }
        e.w32(it + 4, nx);
    }
    return e.r32(it + 4) != 0;
}

// 00484D20 BSP_ScenePropertyBag_IteratorKeyCString (ret 0)
template <class E>
u32 bag_iter_key_484d20(E& e, u32 it) {
    const u32 v = e.r32(e.r32(it + 4) + 4);
    return v ? v : ::game::exe::var::data::data_E186ED;
}

// 008F08E0 BSP_ScenePropertyBag_ResolveReferences (ret 8, AL): type 5 (unresolved ref) -> fn(ecx = name, edx = ctx)
template <class E>
u32 bag_resolve_refs_8f08e0(E& e, u32 bag, u32 fn, u32 ctx) {
    const u32 it = e.local(12);
    e.w32(it, bag + 4);
    call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin, it, {});                       // IteratorBegin
    u8 ok = 1;
    if (e.r32(it + 4) == 0) return ok;
    do {
        const u32 p = e.r32(e.r32(it + 4) + 8);
        const u32 t = e.r32(p + 4);
        if (t == 5 && e.r32(p + 0x18) == 0) {
            if (ok) {
                const u32 r = call_edx(e, fn, e.r32(p + 0x1C), ctx, {});
                e.w32(p + 0x18, r);
                ok = r ? 1 : 0;
            } else {
                ok = 0;
            }
        } else if (t == 6) {
            bag_resolve_refs_8f08e0(e, e.r32(p + 0xC), fn, ctx);
        }
        call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext, it, {});                   // IteratorNext (exe entry; ported as 47E480)
    } while (e.r32(it + 4) != 0);
    return ok;
}

// common SceneProperty init (type, value) of 8F3710 / 8F38A0
template <class E>
inline u32 prop_new(E& e) { return call_i(e, kOperatorNew, 0, {0x38}); }

// 008F3710 BSP_ScenePropertyBag_AddIntProperty (ret 8)
template <class E>
u32 bag_add_int_8f3710(E& e, u32 bag, u32 key, u32 val) {
    const u32 p = prop_new(e);
    if (p) {
        e.w32(p + 4, 0);
        e.w32(p, ::game::exe::var::text::scenePropertyTable);
        e.w32(p + 0xC, val);
        e.w32(p + 0x18, 0);
        e.w32(p + 0x1C, 0);
        e.w32(p + 0x20, 0);
        e.w32(p + 0x24, 0);
        e.w32(p + 0x30, 0);
        e.w32(p + 0x34, 0);
        e.w8(p + 0x2C, 1);
    }
    return call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Insert, bag, {key, p});
}

// 008F38A0 BSP_ScenePropertyBag_AddStringProperty (ret 8)
template <class E>
u32 bag_add_string_8f38a0(E& e, u32 bag, u32 key, u32 str) {
    u32 p = prop_new(e);
    if (p) {
        e.w32(p, ::game::exe::var::text::scenePropertyTable);
        e.w32(p + 4, 2);
        e.w32(p + 0x18, 0);
        e.w32(p + 0x1C, 0);
        e.w32(p + 0x20, 0);
        e.w32(p + 0x24, 0);
        e.w32(p + 0x30, 0);
        e.w32(p + 0xC, call_i(e, ::game::exe::fn::text::duplicateOnHeap, str, {}));   // NativeString_Duplicate
        e.w32(p + 0x34, 0);
        e.w8(p + 0x2C, 1);
    }
    return call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Insert, bag, {key, p});
}

// 008EF460 BSP_SceneProperty_ConstructType11RawStorage (ret 0Ch): (count of 12-byte items, src, copy)
template <class E>
u32 prop_construct_type11_8ef460(E& e, u32 s, u32 count, u32 src, u32 copy) {
    const u32 n = count * 12;
    e.w32(s, ::game::exe::var::text::scenePropertyTable);
    e.w32(s + 4, 0xB);
    e.w32(s + 0x18, 0);
    e.w32(s + 0x1C, 0);
    e.w32(s + 0x24, n);
    if ((u8)copy) {
        const u32 p = call_i(e, kOperatorNew2, 0, {n});
        e.w32(s + 0x20, p);
        call_v(e, kMemcpy, 0, {p, src, n});
    } else {
        e.w32(s + 0x20, src);
    }
    e.w32(s + 0x34, 0);
    e.w8(s + 0x2C, 1);
    return s;
}

// 008F04C0 BSP_SceneProperty_AssignFourByteArrayA (ret 0Ch)
template <class E>
u32 prop_assign_dwords_8f04c0(E& e, u32 s, u32 count, u32 src, u32 copy) {
    const u32 n = count * 4;
    if (e.r32(s + 0x20)) {
        call_v(e, kFree2, 0, {e.r32(s + 0x20)});
        e.w32(s + 0x20, 0);
    }
    e.w32(s + 0x24, n);
    if ((u8)copy) {
        const u32 p = call_i(e, kOperatorNew2, 0, {n});
        e.w32(s + 0x20, p);
        call_v(e, kMemcpy, 0, {p, src, n});
    } else {
        e.w32(s + 0x20, src);
    }
    return s;
}

// 008F3F30 BSP_ScenePropertyRecordMap_ClearOwnedValues (ret 0): 64 buckets; records go back to the global 14h-byte
// record pool (critical section 00E175BC, block table 00E175D8, lowest free block 00E175E4, u16 free list at +500h)
template <class E>
void recordmap_clear_8f3f30(E& e, u32 map) {
    u32 slot = map + 8;
    for (u32 k = 0x40; k; --k, slot += 4) {
        u32 n = e.r32(slot);
        while (n) {
            const u32 nx = e.r32(n + 0xC);
            const u32 v = e.r32(n + 8);
            if (v) {
                call_v(e, vfn(e, v, 0), v, {1});
                e.w32(n + 8, 0);
            }
            pool_release(e, e.r32(n + 4), e.r32(n));
            imp_v(e, ::game::exe::var::imports::enterCriticalSection, {::game::exe::var::data::data_E175BC});
            e.w32(::game::exe::var::data::data_E175D4, e.r32(::game::exe::var::data::data_E175D4) + 1);
            const u32 bi = e.r32(n + 0x10);
            const u32 blk = e.r32(e.r32(::game::exe::var::data::data_E175D8) + bi * 4);
            const i32 idx = (i32)(n - blk) / 20;
            const u32 c = e.r16(blk + 0x580);
            e.w16(blk + c * 2 + 0x500, (u16)idx);
            e.w16(blk + 0x580, (u16)(e.r16(blk + 0x580) + 1));
            if (bi < e.r32(::game::exe::var::data::data_E175E4)) e.w32(::game::exe::var::data::data_E175E4, bi);
            e.w32(::game::exe::var::data::data_E175D4, e.r32(::game::exe::var::data::data_E175D4) - 1);
            imp_v(e, ::game::exe::var::imports::leaveCriticalSection, {::game::exe::var::data::data_E175BC});
            n = nx;
        }
        e.w32(slot, 0);
    }
    e.w32(map + 4, 0);
}

// 008EFB00 BSP_SceneTokenizer_ReadQuotedStringRuns (ret 4): concatenates consecutive quoted tokens
template <class E>
u32 tokenizer_read_quoted_8efb00(E& e, u32 tok) {
    const u32 O = e.local(0x20);                  // SceneTextChunkList (vtable D162CC)
    e.w32(O + 8, 0);
    e.w32(O + 0xC, 2);
    e.w8(O + 0x10, 0x20);
    e.w8(O + 4, 0);
    e.w32(O, ::game::exe::var::rdata::rdata_D162CC);
    e.w32(O + 0x18, 0);
    e.w32(O + 0x14, 0);
    e.w32(O + 0x1C, 0);
    call_v(e, ::game::exe::fn::text::beginChunks, O, {});
    call_v(e, ::game::exe::fn::text::peekWord, tok, {});
    while (e.r8(tok + 4) != 0) {
        const u32 t = call_i(e, ::game::exe::fn::text::readWord, tok, {});
        const u32 f = call_i(e, ::game::exe::fn::text::decodeEscapes, t, {});
        call_v(e, ::game::exe::fn::menu::scene_text_writer_write_string, O, {f});
        call_v(e, ::game::exe::fn::text::peekWord, tok, {});
    }
    const u32 r = call_i(e, ::game::exe::fn::text::joinChunks, O, {});
    e.w32(O, ::game::exe::var::rdata::rdata_D162CC);
    call_v(e, ::game::exe::fn::text::clearChunks, O, {});
    return r;
}

// ================================================================== names / enums / hash
// 00453260 BSP_Path_StripExtensionStatic (ECX = path, ret 0): static buffers 00E18400 (result) / 00E18500 (ext)
template <class E>
u32 path_strip_ext_453260(E& e, u32 path) {
    const u32 len = strlen_(e, path);
    if (len == 0) {
        e.w8(::game::exe::var::data::data_E18400, 0);
        return ::game::exe::var::data::data_E18400;
    }
    call_v(e, ::game::exe::fn::other::fn_BF8D35, 0, {path, 0, 0, 0, ::game::exe::var::data::data_E18500});    // _splitpath(path, 0, 0, 0, ext)
    const u32 n = len - strlen_(e, ::game::exe::var::data::data_E18500);
    call_v(e, ::game::exe::fn::other::strncpy, 0, {::game::exe::var::data::data_E18400, path, n});          // strncpy
    e.w8(::game::exe::var::data::data_E18400 + n, 0);
    return ::game::exe::var::data::data_E18400;
}

// 00468ED0 BSP_SceneNameHash_FindNode (ret 8): (name, &bucket out)
template <class E>
u32 namehash_find_468ed0(E& e, u32 tbl, u32 name, u32 out) {
    const u32 b = call_i(e, ::game::exe::fn::scene::SceneNameHash_BucketInsensitive, tbl, {name});
    e.w32(out, b);
    u32 n = e.r32(tbl + b * 4 + 8);
    if (!n) return 0;
    const u32 len = e.r32(name);
    for (; n; n = e.r32(n + 0xC)) {
        if (e.r32(n) != len) continue;
        u32 s = e.r32(n + 4);
        if (!s) s = ::game::exe::var::data::data_E18560;
        const u32 d = call_i(e, ::game::exe::fn::other::BSP_NativeString_DataOrEmpty, name, {});
        if (call_edx(e, ::game::exe::fn::cString::compareInsensitive, d, s, {}) == 0) return n;
    }
    return 0;
}

// 00489610 BSP_EnumTable_Bucket (ret 4, ECX unused): sampled case-insensitive hash & 63
template <class E>
u32 enum_bucket_489610(E& e, u32 str) {
    u32 h = e.r32(str);
    u32 p = e.r32(str + 4);
    const u32 step = (h | 0x20) >> 5;
    if (!p) p = ::game::exe::var::data::data_E186ED;
    u32 left = h;
    if (h >= step) {
        do {
            const u32 c = call_i(e, ::game::exe::fn::other::fn_BF924E, 0, {(u32)(i32)(int8_t)e.r8(p)}) & 0xFF;   // tolower
            const u32 x = c + (h << 5) + (h >> 2);
            left -= step;
            h ^= x;
            ++p;
        } while (left >= step);
    }
    return h & 0x3F;
}

// 0048E8D0 BSP_EnumSymbol_Contains (ret 4, AL): FindNode(NativeString(name), &name_slot)
template <class E>
u32 enum_contains_48e8d0(E& e, u32 s, u32 name) {
    const u32 L = e.local(8), slot = e.local(4);
    e.w32(slot, name);                                   // the exe passes the address of its own stack argument
    call_v(e, ::game::exe::fn::other::BSP_NativeString_Assign, L, {name});                      // NativeString_Assign
    const u8 r = call_i(e, ::game::exe::fn::other::BSP_EnumSymbol_FindNode, s + 4, {L, slot}) != 0;
    pool_release(e, e.r32(L + 4), e.r32(L));
    return r;
}

// ================================================================== scene db / records / units
// 00469610 BSP_SceneDatabase_QueueEntityCommand (ret 0Ch)
template <class E>
void scenedb_queue_command_469610(E& e, u32 s, u32 a0, u32 a1, u32 a2) {
    const u32 p = call_i(e, kOperatorNew, 0, {0x14});
    const u32 r = p ? call_i(e, ::game::exe::fn::scene::SceneCommandRecord_Construct, p, {a0, a1, a2}) : 0u;
    call_v(e, ::game::exe::fn::scene::SceneCommandList_PushBack, s + 0x14C, {r});
}

// 004C6750 BSP_SceneRecordSlotUnit_Construct (ret 0)
template <class E>
u32 slot_unit_construct_4c6750(E& e, u32 s) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x14, 0);
    return s;
}

// 004C8AA0 BSP_Scene_ClearPendingClassIds (ret 0): checked vector F8A09C {.., begin A0, end A4} erase + list F8A0B0
template <class E>
void scene_clear_pending_ids_4c8aa0(E& e) {
    u32 end = e.r32(::game::exe::var::data::data_F8A0A4);
    u32 beg = e.r32(::game::exe::var::data::data_F8A0A0);
    const u32 end0 = end;
    if (beg > end) {
        invalid_param(e);
        end = e.r32(::game::exe::var::data::data_F8A0A4);
        beg = e.r32(::game::exe::var::data::data_F8A0A0);
    }
    if (beg > end) invalid_param(e);
    const u32 tmp = e.local(8);
    call_v(e, ::game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004685A0, ::game::exe::var::data::data_F8A09C, {tmp, ::game::exe::var::data::data_F8A09C, beg, ::game::exe::var::data::data_F8A09C, end0});
    u32 head = e.r32(::game::exe::var::data::data_F8A0B0);
    u32 n = e.r32(head);
    e.w32(head, head);
    head = e.r32(::game::exe::var::data::data_F8A0B0);
    e.w32(head + 4, head);
    const bool empty = n == e.r32(::game::exe::var::data::data_F8A0B0);
    e.w32(::game::exe::var::data::data_F8A0B4, 0);
    if (empty) return;
    do {
        const u32 nx = e.r32(n);
        call_v(e, kFree, 0, {n});
        n = nx;
    } while (n != e.r32(::game::exe::var::data::data_F8A0B0));
}

// 004F0520 BSP_SceneUnit_CreateDestroyerGen / 004F06C0 BSP_SceneUnit_CreateTBoatGen (same bytes; EDX = name, ret 10h)
template <class E>
u32 unit_finish(E& e, u32 u, u32 bag, u32 a0, u32 a1) {
    const u32 jp = call_i(e, ::game::exe::fn::app::BSP_FrameJobPool_GetSingleton, 0, {});                         // FrameJobPool_GetSingleton
    if ((u8)call_i(e, vfn(e, jp + 4, 0x10), jp + 4, {}) == 0) {
        const u32 v = e.r32(e.r32(::game::exe::var::theGame) + 0x19CC);
        call_v(e, vfn(e, u, 0x98), u, {a0, v, a1});
    } else {
        e.call(::game::exe::fn::models::BSP_SceneUnit_DeferHierarchyToProperties, bag, std::initializer_list<u32>{a1}.begin(), 1, RET_VOID, a0);   // DeferHierarchyToProperties
    }
    return u;
}
template <class E>
void unit_set_name(E& e, u32 u, u32 name) {
    const u32 str = u + 0x154;
    const u32 len = name ? strlen_(e, name) : 0u;
    call_v(e, kStringResize, str, {len, 0});
    const u32 d = e.r32(str + 4);
    if (d) call_v(e, kMemcpy, 0, {d, name, e.r32(str)});
}
// memreview: the class behind the key "Type" of a unit of a scene; 0 = the scene goes on without the unit
template <class E>
u32 unit_class_of(E& e, u32 type) {
    if (!type) { x32::glog("scene: a unit without its \"Type\", it is left out"); return 0; }
    return call_edx(e, ::game::exe::fn::unitClass::byNumber, e.r32(type + 0xC), 1, {});
}
template <class E>
u32 unit_create_gen_4f0520(E& e, u32 name, u32 a0, u32 a1, u32 bag) {
    const u32 p = call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameType});                 // PropertyBag_Find("class")
    const u32 cls = unit_class_of(e, p);       // VehicleClass_GetOrCreate (DL = 1)
    if (!cls) return 0;                                                     // memreview: no such class (its row said why): the scene goes on without the unit
    const u32 u = call_i(e, vfn(e, cls, 0x28), cls, {0});
    unit_finish(e, u, bag, a0, a1);
    unit_set_name(e, u, name);
    call_edx(e, ::game::exe::fn::other::BSP_SceneUnit_ApplyCommandProperty, u, bag, {});                                  // SceneUnit_ApplyCommandProperty
    return u;
}
// 004F0FB0 BSP_SceneUnit_CreateLandFort (EDX = name, ret 10h)
template <class E>
u32 unit_create_landfort_4f0fb0(E& e, u32 name, u32 a0, u32 a1, u32 bag) {
    u32 u;
    if ((u8)call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Contains, bag, {::game::exe::var::text::Stationary}) != 0 &&
        e.r8(call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::text::Stationary}) + 0xC) != 0) {
        const u32 p = call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameType});
        const u32 cls = unit_class_of(e, p);
        if (!cls) return 0;                                                 // memreview: as in 4F0520
        u = call_i(e, ::game::exe::fn::other::BSP_LandFort_AllocateStationaryProp, cls, {});                               // LandFort_AllocateStationaryProp
        // FIX of a fault in the original game (USN05 crash, 13/12): 84F7F0 copies class+13Ch to fort+184h as the explosion effect,
        // whatever the class is. In a land vehicle class +13Ch is a WreckClass, whose bytes +0Dh..+0Fh are never set, so 86A650 read
        // them as a child count: harmless while the memory was zero, a crash later in a session. Only LandFortClass has an effect there.
        const u32 fx = u ? e.r32(u + 0x184) : 0;
        if (fx != 0 && e.r32(cls) != ::game::exe::var::rdata::rdata_CFF790) {
            e.w32(u + 0x184, 0);
            if (e.xdec(fx + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, fx, 0), fx, {});   // 84F7F0 took a reference
        }
    } else {
        const u32 p = call_i(e, ::game::exe::fn::scenePropertyBag::find, bag, {::game::exe::var::planes::nameType});
        const u32 cls = unit_class_of(e, p);
        if (!cls) return 0;
        u = call_i(e, vfn(e, cls, 0x28), cls, {0});
    }
    unit_finish(e, u, bag, a0, a1);
    unit_set_name(e, u, name);
    return u;
}

// 006D9140 BSP_NamedValue_Construct / 00A82FF0 BSP_NamedValue_CopyConstruct (same bytes, ret 8)
template <class E>
u32 named_value_construct_6d9140(E& e, u32 s, u32 name, u32 pv) {
    e.w32(s, 0);
    e.w32(s + 4, 0);
    if (s != name) str_assign_body(e, s, name);
    e.w32(s + 8, e.r32(pv));
    return s;
}

// ================================================================== polygon partition
// 004F6710 BSP_PolygonPartition_AppendCutPair (ret 4): vector<8-byte> at +4/+8/+0C
template <class E>
void partition_append_cut_4f6710(E& e, u32 s, u32 v) {
    const u32 b = e.r32(s + 4);
    const u32 size = b ? (u32)((i32)(e.r32(s + 8) - b) >> 3) : 0u;
    if (b && size < (u32)((i32)(e.r32(s + 0xC) - b) >> 3)) {
        const u32 end = e.r32(s + 8);
        e.call(::game::exe::fn::scene::function_4F5AD0, end, std::initializer_list<u32>{v, s, v, 0}.begin(), 4, RET_VOID, 1);   // byte local = 0
        e.w32(s + 8, end + 8);
        return;
    }
    const u32 end = e.r32(s + 8);
    if (b > end) invalid_param(e);
    const u32 loc = e.local(8);
    call_v(e, 0x4F6410, s, {loc, s, end, v});
}

// ================================================================== save writers / paths
// 006AD4D0 BSP_write_entity_id_registries (ret 4)
template <class E>
void write_entity_id_registries_6ad4d0(E& e, u32 s, u32 w) {
    call_v(e, vfn(e, w, 4), w, {0, ::game::exe::var::text::cont0});
    call_v(e, ::game::exe::fn::scene::EntityIdTable_SaveUsed, s, {w});
    call_v(e, vfn(e, w, 8), w, {});
    call_v(e, vfn(e, w, 4), w, {0, ::game::exe::var::text::cont1});
    call_v(e, ::game::exe::fn::scene::EntityIdTable_SaveUsed, s + 0x54, {w});
    call_v(e, vfn(e, w, 8), w, {});
}

// 006FBFD0 BSP_ElevatorPlatform_WriteState (ret 0Ch): by-value ArchiveWriterRef {vptr, x, inner writer}, destroyed here
template <class E>
void elevator_write_state_6fbfd0(E& e, u32 s, u32 a0, u32 a1, u32 a2) {
    const u32 ref = e.local(12);                 // the exe uses its own argument slots: same contents
    e.w32(ref, a0);
    e.w32(ref + 4, a1);
    e.w32(ref + 8, a2);
    // the plane on the lift keeps the address of its watcher, and the one who writes it also ends it: it is built where that one takes it
    e.call_object(::game::exe::fn::other::BSP_FollowObserverMember_CopyConstruct, s + 0x20, 24, ::game::exe::vtable::Watcher,
                  0, ::game::exe::var::text::cargoEntity, ::game::exe::fn::other::BSP_SaveWriter_WriteObserverRef, ref);
    u32 inner = e.r32(ref + 8);
    call_v(e, vfn(e, inner, 0xC), inner, {0, ::game::exe::var::text::cargoRelPos, 5, s + 0x38});
    inner = e.r32(ref + 8);
    call_v(e, vfn(e, inner, 0xC), inner, {0, ::game::exe::var::text::curFloor, 2, e.r32(s + 0x18)});   // movss copy: bit-exact
    call_v(e, vfn(e, ref, 0xC), ref, {0, ::game::exe::var::text::state, 1, e.r32(s + 0x50)});
    call_v(e, ::game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, ref, {});                // ArchiveWriterRef_Destroy
}

// 007B0F00 BSP_SimplePathSource_Save (ret 4): header + one record per 12-byte point
template <class E>
void simple_path_save_7b0f00(E& e, u32 s, u32 w) {
    call_v(e, vfn(e, w, 0xC), w, {0, ::game::exe::var::strings::type, 0, ::game::exe::var::text::simple});
    const u32 vec = e.local(12);
    u32 off = 0;
    for (i32 i = 0;; ++i, off += 12) {
        const u32 v = e.r32(s + 8);
        const u32 b = e.r32(v + 4);
        const i32 cnt = b ? (i32)(e.r32(v + 8) - b) / 12 : 0;
        if (i >= cnt) break;
        const u32 b2 = e.r32(v + 4);
        if (!b2 || !((u32)i < (u32)((i32)(e.r32(v + 8) - b2) / 12))) invalid_param(e);
        const u32 p = e.r32(v + 4) + off;
        e.w32(vec, e.r32(p));
        e.w32(vec + 4, e.r32(p + 4));
        e.w32(vec + 8, e.r32(p + 8));
        call_v(e, vfn(e, w, 0xC), w, {1, (u32)i, 5, vec});
    }
}

// 007B1120 BSP_AuthoredPathSource_Load (ret 4)
template <class E>
void authored_path_load_7b1120(E& e, u32 s, u32 rd) {
    const u32 L = e.local(4);
    e.w32(L, s);                                  // `push ecx` slot
    call_v(e, vfn(e, rd, 0x10), rd, {0, ::game::exe::var::text::pathID, 4, L});
    e.w32(s + 8, call_i(e, ::game::exe::fn::entity::pathOf, e.r32(L), {}));
}

// 007B1D90 BSP_PathSourceRef_Release (ret 0, EAX = 1)
template <class E>
u32 pathsource_release_7b1d90(E& e, u32 s) {
    const u32 p = e.r32(s + 4);
    if (p) {
        if (e.xdec(p + 4, kIatInterlockedDecrement) == 0) call_v(e, vfn(e, p, 0), p, {});
        e.w32(s + 4, 0);
    }
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 1);
    e.w8(s + 0x10, 1);
    return 1;
}

// 007B22A0 BSP_EntityPathSource_CreateForEntity (ECX = out ref, EDX = entity, ret 0)
template <class E>
u32 entity_pathsource_create_7b22a0(E& e, u32 out, u32 ent) {
    const u32 p = call_i(e, kOperatorNew, 0, {0xC});
    if (!p) {
        e.w32(out, 0);
        return out;
    }
    e.w32(p, ::game::exe::vtable::EffectsCounted);
    e.w32(p + 8, ent);
    e.w32(out, p);
    e.w32(p + 4, 1);
    e.w32(p, ::game::exe::var::rdata::rdata_D0534C);
    return out;
}

// 007ACA30 BSP_PathObject_GetEntity (ret 0)
template <class E>
u32 path_get_entity_7aca30(E& e, u32 s) { return s ? e.r32(s + 0x14) : 0u; }

// 007AE060 BSP_PathCursor_SetIndexFromMessage (ret 4)
template <class E>
void pathcursor_set_index_7ae060(E& e, u32 s, u32 idx) {
    const u32 c = e.r32(s + 4);
    if (!c) return;                                // neg/sbb/test 00E19B95: nonzero iff c != 0
    if ((i32)call_i(e, vfn(e, c, 0xC), c, {}) <= 0) return;
    const u32 c2 = e.r32(s + 4);
    const i32 n = (i32)call_i(e, vfn(e, c2, 0xC), c2, {});
    if ((i32)idx <= n - 1) e.w32(s + 8, idx);
}

// 0071F570 BSP_DirectorPathObject_ClearPoints (ret 0): keep the first point (12-byte vector at +40h)
template <class E>
u32 director_clear_points_71f570(E& e, u32 s) {
    const u32 v = s + 0x40;
    const u32 b = e.r32(v + 4);
    if (!b) return 0;
    const i32 cnt = (i32)(e.r32(v + 8) - b) / 12;
    if (cnt <= 1) return (u32)cnt;                // EAX = the count (jle exit)
    const u32 b2 = e.r32(v + 4);
    const u32 n = b2 ? (u32)((i32)(e.r32(v + 8) - b2) / 12 - 1) : 0xFFFFFFFFu;
    return call_i(e, ::game::exe::fn::scene::fn_71F3E0, v, {n});
}

// 007AD180 BSP_PathPoints_SetPointLocal (ret 8): world point -> entity local (inverse world), / w, vt[4](idx, &p)
template <class E, class R>
void pathpoints_set_local_body(E& e, u32 s, u32 idx, u32 pt) {
    const u32 ent = e.r32(s + 0x14);
    if (e.r8(ent + 0x10C) == 0) {
        call_v(e, ::game::exe::fn::entity::refreshWorld, ent, {});
        e.call(::game::exe::fn::math::invertAffine, ent + 0x110, nullptr, 0, RET_VOID, ent + 0xCC);
        e.w8(ent + 0x10C, 1);
    }
    const u32 V = e.local(16), O = e.local(16), T = e.local(16), P = e.local(12);
    e.w32(V, e.r32(pt));
    e.w32(V + 4, e.r32(pt + 4));
    e.w32(V + 8, e.r32(pt + 8));
    e.w32(V + 12, 0x3F800000u);
    const u32 r = call_i(e, ::game::exe::fn::other::BSP_Vector4f_Transform, V, {O, ent + 0x110});   // Vector4f_Transform
    for (u32 i = 0; i < 4; ++i) e.w32(T + 4 * i, x87copy(e.r32(r + 4 * i)));
    const float inv = st<R>((R)1 / (R)e.rf(T + 12));         // fld1 / fdivrp, fstp (float) then reloaded
    e.wf(P, st<R>((R)e.rf(T) * (R)inv));
    e.wf(P + 4, st<R>((R)e.rf(T + 4) * (R)inv));
    e.wf(P + 8, st<R>((R)inv * (R)e.rf(T + 8)));
    call_v(e, vfn(e, s, 4), s, {idx, P});
}
template <class E>
void pathpoints_set_local_7ad180(E& e, u32 s, u32 idx, u32 pt) {
    if (pc_mode() == PC53) pathpoints_set_local_body<E, double>(e, s, idx, pt);
    else pathpoints_set_local_body<E, float>(e, s, idx, pt);
}

// ================================================================== watch list / traffic
// 009221E0 BSP_WatchList_Construct (ret 0)
template <class E>
u32 watchlist_construct_9221e0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_D18C24);
    const u32 n = call_i(e, ::game::exe::fn::other::BSP_PooledStringList_AllocateSentinel, s + 4, {});
    e.w32(s + 8, n);
    e.w32(s + 0xC, 0);
    return s;
}

// 00922240 BSP_WatchList_Add (ret 8): by-value NativeString {len, data}, destroyed here
template <class E>
void watchlist_add_922240(E& e, u32 s, u32 len, u32 data) {
    const u32 str = e.local(8);
    e.w32(str, len);
    e.w32(str + 4, data);
    const u32 lst = s + 4;
    call_v(e, ::game::exe::fn::menu::fn_5FE8B0, lst, {str});
    const u32 head = e.r32(lst + 4);
    const u32 node = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, lst, {head, e.r32(head + 4), str});
    call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, lst, {1});
    e.w32(head + 4, node);
    e.w32(e.r32(node + 4), node);
    pool_release(e, e.r32(str + 4), e.r32(str));
}

// 00951160 BSP_TrafficRecordVector_Clear (ret 0): delete every record, then erase [begin, end)
template <class E>
void traffic_vector_clear_951160(E& e, u32 s) {
    u32 it = e.r32(s + 4);
    if (it > e.r32(s + 8)) invalid_param(e);
    for (;;) {
        const u32 end = e.r32(s + 8);
        if (e.r32(s + 4) > end) invalid_param(e);
        if (it == end) break;
        if (it >= e.r32(s + 8)) invalid_param(e);
        const u32 r = e.r32(it);
        if (r) {
            call_v(e, ::game::exe::fn::other::BSP_TrafficRecord_Destruct, r, {});
            call_v(e, kFree, 0, {r});
        }
        if (it >= e.r32(s + 8)) invalid_param(e);
        it += 4;
    }
    const u32 last = e.r32(s + 8);
    if (e.r32(s + 4) > last) invalid_param(e);
    const u32 first = e.r32(s + 4);
    if (first > e.r32(s + 8)) invalid_param(e);
    if (first == last) return;
    const i32 n = (i32)(e.r32(s + 8) - last) >> 2;
    const u32 bytes = (u32)n * 4;
    if (n > 0) call_v(e, ::game::exe::fn::other::memmove_s, 0, {first, bytes, last, bytes});   // memmove_s
    e.w32(s + 8, bytes + first);
}


// ================================================================== round 2 (port_scene_data_1211 luot 2, 11/12)
// 0045CFC0 BSP_SceneRecord_DestroyEightStrings (ret 0): pooled NativeStrings {len, data} at +4Ch, +40h, +38h, +2Ch,
// +20h, +14h, +8, +0 (exe order)
template <class E>
void record_destroy_eight_strings_45cfc0(E& e, u32 s) {
    static const u32 offs[8] = {0x4C, 0x40, 0x38, 0x2C, 0x20, 0x14, 0x8, 0x0};
    for (u32 o : offs) pool_release(e, e.r32(s + o + 4), e.r32(s + o));
}

// STL tree EraseRange(ret*, {tree, first}, {tree, head}) as the exe inlines it before freeing the head node
template <class E>
inline void tree_clear(E& e, u32 t, u32 erase_fn) {
    const u32 head = e.r32(t + 4);
    const u32 tmp = e.local(4);
    call_v(e, erase_fn, t, {tmp, t, e.r32(head), t, head});
    call_v(e, kFree, 0, {e.r32(t + 4)});
    e.w32(t + 4, 0);
    e.w32(t + 8, 0);
}

// 0046EFB0 BSP_SceneDatabase_Destruct (ret 0)
template <class E>
void scenedb_destruct_46efb0(E& e, u32 s) {
    e.w32(s, ::game::exe::var::rdata::rdata_CE59FC);
    call_v(e, ::game::exe::fn::other::BSP_SceneDatabase_ReleaseRecordsAndPending, s, {});                                   // ReleaseRecordsAndPending
    tree_clear(e, s + 0x164, ::game::exe::fn::other::STL_Tree_EraseRange_0046b170);
    tree_clear(e, s + 0x158, ::game::exe::fn::other::STL_Tree_EraseRange_0046b170);
    call_v(e, ::game::exe::fn::other::BSP_RawList_ClearStorage_004683B0, s + 0x14C, {});                           // RawList_ClearStorage
    pool_release(e, e.r32(s + 0x148), e.r32(s + 0x144));
    pool_release(e, e.r32(s + 0x140), e.r32(s + 0x13C));
    e.w32(s + 0x34, ::game::exe::var::rdata::rdata_CE55B0);
    call_v(e, ::game::exe::fn::scene::SceneClassMap_Destruct, s + 0x34, {});                            // SceneClassMap_Destruct
    if (e.r32(s + 0x28)) call_v(e, kFree, 0, {e.r32(s + 0x28)});
    e.w32(s + 0x28, 0);
    e.w32(s + 0x2C, 0);
    e.w32(s + 0x30, 0);
    tree_clear(e, s + 0x18, ::game::exe::fn::other::STL_Tree_EraseRange_0046b570);
    if (e.r32(s + 0xC)) call_v(e, kFree, 0, {e.r32(s + 0xC)});
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, 0);
    e.w32(s + 0x14, 0);
}

// 0048EFD0 BSP_TrafficPathSet_WriteClassNames (ret 0): for every 50h-byte path entry, walk its class list (+34h) and
// preload vehicle classes (enum CE6710 known) or soldier classes (name from enum CE6700).
template <class E>
void traffic_write_class_names_48efd0(E& e, u32 s) {
    const u32 it = e.local(8), T = e.local(8);
    u32 idx = 0, off = 0;
    for (;;) {
        u32 base = e.r32(s + 0x6E0);
        if (!base) return;
        i32 cnt = (i32)(e.r32(s + 0x6E4) - base) / 0x50;
        if (!(idx < (u32)cnt)) return;
        base = e.r32(s + 0x6E0);
        if (!base) invalid_param(e);
        else {
            cnt = (i32)(e.r32(s + 0x6E4) - base) / 0x50;
            if (!(idx < (u32)cnt)) invalid_param(e);
        }
        const u32 lst = e.r32(s + 0x6E0) + off + 0x34;
        u32 esi = e.r32(e.r32(lst + 4)), edi = lst;
        e.w32(it + 4, esi);
        e.w32(it, edi);
        for (;;) {
            const u32 head = e.r32(lst + 4);
            if (!edi || edi != lst) invalid_param(e);
            if (esi == head) break;
            if (!edi) invalid_param(e);
            if (esi == e.r32(edi + 4)) invalid_param(e);
            const u32 val = e.r32(esi + 0xC);
            const u32 tb = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {::game::exe::var::text::LandVehicleclasses});   // EnumTable_ReadWord
            if (call_i(e, ::game::exe::fn::sceneEnumeration::nameOf, tb, {val}) != 0) {                       // SceneEnumDecl_FindNameByValue
                if (esi == e.r32(edi + 4)) invalid_param(e);
                e.call(::game::exe::fn::unitClass::byNumber, e.r32(esi + 0xC), nullptr, 0, RET_EAX, 1);    // VehicleClass_GetOrCreate(ecx, dl = 1)
            } else {
                if (esi == e.r32(edi + 4)) invalid_param(e);
                const u32 v2 = e.r32(esi + 0xC);
                const u32 tb2 = call_i(e, ::game::exe::fn::namedTable::valueOf, e.r32(::game::exe::var::data::data_E1867C), {::game::exe::var::text::SoldierTypes});
                const u32 name = call_i(e, ::game::exe::fn::sceneEnumeration::nameOf, tb2, {v2});
                e.w32(T, 0);
                e.w32(T + 4, 0);
                call_v(e, kStringResize, T, {strlen_(e, name), 1});
                if (e.r32(T + 4) != 0) call_v(e, kMemcpy, 0, {e.r32(T + 4), name, e.r32(T) + 1});
                call_v(e, ::game::exe::fn::other::SoldierClass_GetOrLoad_004B1400, T, {});                                   // SoldierClass_GetOrLoad
                pool_release(e, e.r32(T + 4), e.r32(T));
            }
            call_v(e, ::game::exe::fn::other::fn_47D090, it, {});                                      // list iterator ++
            esi = e.r32(it + 4);
            edi = e.r32(it);
        }
        ++idx;
        off += 0x50;
    }
}

// 0071FDE0 BSP_DirectorPathObject_AddPoint (ret 0Ch): (const float* pt, bool reset, u32 slot). Point copies are movss
// (bit copies). Locals: P = last point / world default (F87574), Q = new point, R = previous point / unit position,
// M = 1Ch-byte notification, MSG = SessionMessage 57h.
template <class E>
void director_add_point_71fde0(E& e, u32 self, u32 pt, u32 reset_, u32 slot) {
    const bool reset = (u8)reset_ != 0;
    const u32 v = self + 0x40;
    const u32 P = e.local(12), Q = e.local(12), R = e.local(12), T = e.local(12), M = e.local(0x18), MSG = e.local(0x20);
    auto count = [&]() -> i32 {
        const u32 b = e.r32(v + 4);
        return b ? (i32)(e.r32(v + 8) - b) / 12 : 0;
    };
    auto slot_list = [&](u32 owner) -> u32 {
        if (slot <= 9) {
            const u32 p = e.r32(owner + slot * 4 + 0x1A4);
            if (p) return p + 0x10;
        }
        return e.r32(owner + 0x1A4) + 0x10;
    };
    auto cp3 = [&](u32 d, u32 sp) { for (u32 k = 0; k < 12; k += 4) e.w32(d + k, e.r32(sp + k)); };
    if (reset) {
        const u32 end = e.r32(v + 8);
        if (e.r32(v + 4) > end) invalid_param(e);
        const u32 beg = e.r32(v + 4);
        if (beg > e.r32(v + 8)) invalid_param(e);
        call_v(e, ::game::exe::fn::other::STL_CheckedVector12_Erase_004C82B0, v, {T, v, beg, v, end});                          // CheckedVector12_Erase(all)
    } else {
        const i32 n = count();
        const u32 lst = slot_list(e.r32(self + 4));
        if ((i32)(n - (i32)e.r32(lst + 8)) >= 8) return;
    }
    cp3(P, ::game::exe::var::nowhere);
    if (e.r32(v + 4) && count() > 0) cp3(P, call_i(e, ::game::exe::fn::shared::fn_59CAE0, v, {Q, 0}));
    call_v(e, ::game::exe::fn::other::BSP_Point3Vector_ClipToWorldBounds, v, {});                                               // Point3Vector_ClipToWorldBounds
    bool two = false;
    if ((u8)call_i(e, ::game::exe::fn::planes::isOutsideMap, e.r32(::game::exe::var::theGame), {pt}) != 0 &&                // Game_PointOutsideMapBounds
        !(e.r32(v + 4) && count() >= 7)) {
        cp3(Q, pt);
        if (!reset && e.r32(v + 4) && count() != 0) {
            const u32 n = call_i(e, ::game::exe::fn::planes::countPoints, v, {});
            cp3(R, call_i(e, ::game::exe::fn::shared::fn_59CAE0, v, {T, n - 1}));
        } else {
            const u32 u = e.r32(e.r32(self + 4) + 0x34);
            if (u) {
                if (e.r8(u + 0xC8) == 0) call_v(e, ::game::exe::fn::entity::refreshWorld, u, {});         // EntityPose_RefreshWorld
                cp3(R, u + 0xFC);
            } else {
                cp3(R, P);
            }
        }
        call_v(e, ::game::exe::fn::other::BSP_Game_ClipSegmentToWorldBounds, e.r32(::game::exe::var::theGame), {R, Q, P});                     // Game_ClipSegmentToWorldBounds
        call_v(e, ::game::exe::fn::effect::appendMuzzle, v, {Q});                                          // Vector12_PushBack
        two = true;
    }
    call_v(e, ::game::exe::fn::effect::appendMuzzle, v, {two ? P : pt});
    call_v(e, ::game::exe::fn::other::BSP_Point3Vector_PruneFromIndex, v, {e.r32(slot_list(e.r32(self + 4)) + 8)});         // Point3Vector_PruneFromIndex
    if (reset) {
        const u32 o = e.r32(self + 4);
        e.w16(M, 0);
        e.w32(M + 4, 0);
        e.w8(M, 0);
        e.w16(M + 2, 0);
        cp3(M + 8, ::game::exe::var::nowhere);
        e.w32(M + 0x14, 0);
        call_v(e, vfn(e, o, 0x60), o, {::game::exe::var::ai::followPath, M});
    }
    if (e.r32(e.r32(::game::exe::var::theGame) + 0x1FE4) == 2) return;
    {
        const u32 u = e.r32(e.r32(self + 4) + 0x34);
        const u32 r = call_i(e, vfn(e, u, 0x13C), u, {});       // the exe pushes 77C470's arguments before this getter (L 13/12, crash 01:44)
        call_v(e, ::game::exe::fn::message::sendRole, r, {2, 0});                                           // UnitInstance_SendRoleTransfer
    }
    const u32 u = e.r32(e.r32(self + 4) + 0x34);
    call_v(e, ::game::exe::fn::message::construct, MSG, {0x57});                                         // SessionMessage_ConstructBase
    e.w16(MSG + 0x18, 0);
    e.w8(MSG + 0x1A, 0);
    e.w32(MSG + 4, 1);
    e.w8(MSG + 0x1C, 0);
    e.w32(MSG, ::game::exe::var::planes::landedMessage);
    const u32 r = call_i(e, vfn(e, u, 0x13C), u, {});
    call_v(e, ::game::exe::fn::message::sendToHost, r, {MSG, 0, 0});                                               // Session_RouteMessage
}


// ------------------------------------------------------------------ PolygonPartition (ear clipping of map polygons)
// Layout: +0 remaining vertex count, +4 current, +8 points vector* (8-byte {x,y}), +10h next[] (u32 vector),
// +20h prev[] (u32 vector), +2Ch piece (u32 vector), +3Ch head, +40h tail, +44h pieces, +54h cuts, +64h angle limit.
// index check as the exe inlines it: begin && i < (i32)(end - begin) >> shift (unsigned compare)
template <class E>
inline void vec_check(E& e, u32 vec, u32 i, int shift) {
    const u32 b = e.r32(vec);
    if (!b || !(i < (u32)((i32)(e.r32(vec + 4) - b) >> shift))) invalid_param(e);
}
template <class E>
inline u32 part_pt(E& e, u32 s, u32 i) {           // &points[i] after the checked-index test
    const u32 pv = e.r32(s + 8);
    vec_check(e, pv + 4, i, 3);
    return e.r32(e.r32(s + 8) + 4) + i * 8;
}

// 004F4CD0 BSP_PolygonPartition_ActiveChainOutsideTriangle (ret 14h): walk next[] from a0 to a1; 0 if a vertex lies
// inside triangle (pts[a2], pts[a3], pts[a4]) (barycentric v >= 0, w >= 0, v + w <= 1), else 1.
template <class E>
u32 partition_chain_outside_4f4cd0(E& e, u32 s, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) {
    u32 b = a0;
    if (a0 == a1) return 1;
    const u32 L = e.local(0x20), V = e.local(4);
    e.w32(V, a0);                                   // v is written into the a0 stack slot by the exe
    do {
        u32 p = part_pt(e, s, a4);
        const u32 ax = e.r32(p), ay = e.r32(p + 4);
        p = part_pt(e, s, a3);
        const u32 bx = e.r32(p), by = e.r32(p + 4);
        p = part_pt(e, s, a2);
        const u32 cx = e.r32(p), cy = e.r32(p + 4);
        p = part_pt(e, s, b);
        const u32 args[9] = {cx, cy, bx, by, ax, ay, e.r32(p), e.r32(p + 4), L};
        e.call(::game::exe::fn::scene::Geometry_BarycentricCoordinates2D, L + 4, args, 9, RET_VOID, V);  // Geometry_BarycentricCoordinates2D(ecx=&u, edx=&v, .., &w)
        const float v = e.rf(V), w = e.rf(L);
        if (v >= 0.0f && w >= 0.0f) {
            const bool in = pc_mode() == PC53 ? (1.0 >= (double)v + (double)w) : (1.0f >= v + w);
            if (in) return 0;
        }
        vec_check(e, s + 0x10, b, 2);
        b = e.r32(e.r32(s + 0x10) + b * 4);
    } while (b != a1);
    return 1;
}

// 004F5790 BSP_PolygonPartition_CanExtendNext (ret 0): both angles >= -limit and the chain stays outside
template <class E>
u32 partition_can_extend_next_4f5790(E& e, u32 s) {
    const float lim = e.rf(s + 0x64);
    auto pt2 = [&](u32 i, u32* o) { const u32 p = part_pt(e, s, i); o[0] = x87copy(e.r32(p)); o[1] = x87copy(e.r32(p + 4)); };
    u32 a[6];
    vec_check(e, s + 0x10, e.r32(s + 0x3C), 2);
    pt2(e.r32(e.r32(s + 0x10) + e.r32(s + 0x3C) * 4), a + 4);
    pt2(e.r32(s + 0x3C), a + 2);
    vec_check(e, s + 0x20, e.r32(s + 0x3C), 2);
    pt2(e.r32(e.r32(s + 0x20) + e.r32(s + 0x3C) * 4), a + 0);
    float t = (float)e.call(::game::exe::fn::other::BSP_Geometry_NormalizedSignedAngle2D, s, a, 6, RET_ST0).st0;   // Geometry_NormalizedSignedAngle2D
    if (-lim > t) return 0;
    vec_check(e, s + 0x10, e.r32(s + 0x40), 2);
    pt2(e.r32(e.r32(s + 0x10) + e.r32(s + 0x40) * 4), a + 4);
    pt2(e.r32(s + 0x40), a + 2);
    vec_check(e, s + 0x10, e.r32(s + 0x3C), 2);
    pt2(e.r32(e.r32(s + 0x10) + e.r32(s + 0x3C) * 4), a + 0);
    t = (float)e.call(::game::exe::fn::other::BSP_Geometry_NormalizedSignedAngle2D, s, a, 6, RET_ST0).st0;
    if (-lim > t) return 0;
    vec_check(e, s + 0x10, e.r32(s + 0x3C), 2);
    const u32 pa = e.r32(s + 0x10) + e.r32(s + 0x3C) * 4;
    vec_check(e, s + 0x10, e.r32(s + 0x3C), 2);
    const u32 n1 = e.r32(e.r32(s + 0x10) + e.r32(s + 0x3C) * 4);
    vec_check(e, s + 0x10, n1, 2);
    const u32 a4 = e.r32(pa), a3 = e.r32(s + 0x3C), a2 = e.r32(s + 0x40), a0 = e.r32(e.r32(s + 0x10) + n1 * 4);
    return call_i(e, ::game::exe::fn::other::BSP_PolygonPartition_ActiveChainOutsideTriangle, s, {a0, a2, a2, a3, a4}) != 0 ? 1u : 0u;
}

// 004F4EC0 BSP_PolygonPartition_SelectAdmissibleSeed (ret 0, AL): over the ring from +4, pick the vertex with the
// largest asin(cross(unit(Q - R), unit(P - R))) whose triangle holds no other vertex; +4 = best (or -1).
template <class E, class R>
u32 partition_select_seed_body(E& e, u32 s) {
    float best = e.rf(::game::exe::var::rdata::rdata_D7A244);
    u32 besti = 0xFFFFFFFFu;
    const u32 start = e.r32(s + 4);
    auto unit_len = [&](float sq) -> float {
        return (double)sq > 1e-10 ? (float)std::sqrt((double)sq) : (float)1.0000000000000001e-05;
    };
    do {
        u32 cur = e.r32(s + 4);
        vec_check(e, s + 0x10, cur, 2);
        u32 p = part_pt(e, s, e.r32(e.r32(s + 0x10) + cur * 4));
        const float px = e.rf(p), py = e.rf(p + 4);
        p = part_pt(e, s, e.r32(s + 4));
        const float qx = e.rf(p), qy = e.rf(p + 4);
        vec_check(e, s + 0x20, e.r32(s + 4), 2);
        p = part_pt(e, s, e.r32(e.r32(s + 0x20) + e.r32(s + 4) * 4));
        const float rx = e.rf(p), ry = e.rf(p + 4);
        float nx = st<R>((R)qx - (R)rx), ny = st<R>((R)qy - (R)ry);
        float len = unit_len(st<R>((R)nx * (R)nx + (R)ny * (R)ny));
        nx = st<R>((R)nx / (R)len);
        ny = st<R>((R)ny / (R)len);
        float mx = st<R>((R)px - (R)rx), my = st<R>((R)py - (R)ry);
        len = unit_len(st<R>((R)mx * (R)mx + (R)my * (R)my));
        mx = st<R>((R)mx / (R)len);
        my = st<R>((R)my / (R)len);
        const float cr = st<R>((R)my * (R)nx - (R)ny * (R)mx);
        const float ang = (float)call_d(e, ::game::exe::fn::other::BSP_Geometry_AsinClamped, 0, {bitsf(cr)});        // Geometry_AsinClamped (stdcall float)
        if (ang > best) {
            cur = e.r32(s + 4);
            vec_check(e, s + 0x10, cur, 2);
            const u32 pa = e.r32(s + 0x10) + cur * 4;
            vec_check(e, s + 0x20, e.r32(s + 4), 2);
            const u32 pb1 = e.r32(s + 0x20) + e.r32(s + 4) * 4;
            vec_check(e, s + 0x20, e.r32(s + 4), 2);
            const u32 pb2 = e.r32(s + 0x20) + e.r32(s + 4) * 4;
            vec_check(e, s + 0x10, e.r32(s + 4), 2);
            const u32 nx1 = e.r32(e.r32(s + 0x10) + e.r32(s + 4) * 4);
            vec_check(e, s + 0x10, nx1, 2);
            const u32 a4 = e.r32(pa), a3 = e.r32(s + 4), a2 = e.r32(pb1), a1 = e.r32(pb2),
                      a0 = e.r32(e.r32(s + 0x10) + nx1 * 4);
            if (call_i(e, ::game::exe::fn::other::BSP_PolygonPartition_ActiveChainOutsideTriangle, s, {a0, a1, a2, a3, a4}) != 0) {
                best = ang;
                besti = e.r32(s + 4);
            }
        }
        vec_check(e, s + 0x10, e.r32(s + 4), 2);
        const u32 nxt = e.r32(e.r32(s + 0x10) + e.r32(s + 4) * 4);
        e.w32(s + 4, nxt);
        if (nxt == start) break;
    } while (true);
    e.w32(s + 4, besti);
    return besti != 0xFFFFFFFFu ? 1u : 0u;
}
template <class E>
u32 partition_select_seed_4f4ec0(E& e, u32 s) {
    return pc_mode() == PC53 ? partition_select_seed_body<E, double>(e, s) : partition_select_seed_body<E, float>(e, s);
}

// 004F6F20 BSP_PolygonPartition_ConstructOrderedPieces (ret 8, returns this): (points vector*, float angle limit)
template <class E>
u32 partition_construct_4f6f20(E& e, u32 s, u32 pts, u32 lim) {
    e.w32(s + 8, pts);
    for (u32 o : {0x10u, 0x14u, 0x18u, 0x20u, 0x24u, 0x28u, 0x30u, 0x34u, 0x38u, 0x48u, 0x4Cu, 0x50u, 0x58u, 0x5Cu, 0x60u})
        e.w32(s + o, 0);
    e.w32(s + 0x64, lim);
    const u32 pv = s + 0x2C;
    call_v(e, ::game::exe::fn::scene::PolygonPartition_InitializeLinks, s, {});                                 // InitializeLinks
    e.w32(s + 4, 0);
    if ((i32)e.r32(s) < 3) return s;
    const u32 tmp = e.local(4), pair = e.local(8);
    do {
        if ((u8)call_i(e, ::game::exe::fn::scene::PolygonPartition_StartPiece, s, {}) == 0) break;         // StartPiece
        i32 k = (i32)e.r32(s) - 3;
        while (k != 0) {
            if (call_i(e, ::game::exe::fn::scene::PolygonPartition_CanExtendPrevious, s, {}) != 0) {              // CanExtendPrevious
                vec_check(e, s + 0x20, e.r32(s + 0x40), 2);
                e.w32(s + 0x40, e.r32(e.r32(s + 0x20) + e.r32(s + 0x40) * 4));
                const u32 b = e.r32(pv + 4);
                if (b > e.r32(pv + 8)) invalid_param(e);
                call_v(e, ::game::exe::fn::other::fn_441F30, pv, {tmp, pv, b, s + 0x40});  // vector insert(begin, &tail)
                --k;
            } else if (call_i(e, ::game::exe::fn::other::BSP_PolygonPartition_CanExtendNext, s, {}) != 0) {       // CanExtendNext
                vec_check(e, s + 0x10, e.r32(s + 0x3C), 2);
                e.w32(s + 0x3C, e.r32(e.r32(s + 0x10) + e.r32(s + 0x3C) * 4));
                call_v(e, ::game::exe::fn::other::fn_442190, pv, {s + 0x3C});            // vector push_back(&head)
                --k;
            } else {
                e.w32(pair + 4, e.r32(s + 0x3C));
                e.w32(pair, e.r32(s + 0x40));
                call_v(e, ::game::exe::fn::other::BSP_PolygonPartition_AppendCutPair, s + 0x54, {pair});          // AppendCutPair
                break;
            }
        }
        vec_check(e, s + 0x10, e.r32(s + 0x40), 2);
        e.w32(e.r32(s + 0x10) + e.r32(s + 0x40) * 4, e.r32(s + 0x3C));
        vec_check(e, s + 0x20, e.r32(s + 0x3C), 2);
        e.w32(e.r32(s + 0x20) + e.r32(s + 0x3C) * 4, e.r32(s + 0x40));
        call_v(e, ::game::exe::fn::other::BSP_PolygonPartition_AppendPieceCopy, s + 0x44, {pv});                    // AppendPieceCopy
        const u32 b0 = e.r32(pv + 4);
        const u32 cnt = b0 ? (u32)((i32)(e.r32(pv + 8) - b0) >> 2) : 0u;
        e.w32(s, e.r32(s) + (2 - cnt));
        const u32 en = e.r32(pv + 8);
        if (e.r32(pv + 4) > en) invalid_param(e);
        const u32 bg = e.r32(pv + 4);
        if (bg > e.r32(pv + 8)) invalid_param(e);
        if (bg != en) {                                         // erase(begin, end)
            const i32 n = (i32)(e.r32(pv + 8) - en) >> 2;
            const u32 bytes = (u32)n * 4;
            if (n > 0) call_v(e, ::game::exe::fn::other::memmove_s, 0, {bg, bytes, en, bytes});
            e.w32(pv + 8, bytes + bg);
        }
        e.w32(s + 4, e.r32(s + 0x3C));
    } while ((i32)e.r32(s) >= 3);
    return s;
}


// 004E8BF0 BSP_SceneHeader_Assign (ret 4, returns this): field-by-field copy of a 288h-byte header. Floats go through
// FLD/FSTP dword (x87copy: a signalling NaN comes out quiet), bytes/dwords are plain moves, 13 NativeStrings are
// assigned with the inlined Resize+memcpy (skipped for self-assignment). Body generated from the capstone listing
// (scratch gencopy.py: 136 stores + 13 strings, counts checked against the listing).
template <class E>
u32 scene_header_assign_4e8bf0(E& e, u32 s, u32 src) {
    e.w32(s + 0x0, x87copy(e.r32(src + 0x0)));
    e.w32(s + 0x4, x87copy(e.r32(src + 0x4)));
    e.w32(s + 0x8, x87copy(e.r32(src + 0x8)));
    e.w8(s + 0xC, e.r8(src + 0xC));
    e.w32(s + 0x10, x87copy(e.r32(src + 0x10)));
    e.w32(s + 0x14, x87copy(e.r32(src + 0x14)));
    e.w32(s + 0x18, x87copy(e.r32(src + 0x18)));
    if (s + 0x1C != src + 0x1C) str_assign_body(e, s + 0x1C, src + 0x1C);
    if (s + 0x24 != src + 0x24) str_assign_body(e, s + 0x24, src + 0x24);
    e.w32(s + 0x2C, x87copy(e.r32(src + 0x2C)));
    e.w32(s + 0x30, x87copy(e.r32(src + 0x30)));
    e.w32(s + 0x34, x87copy(e.r32(src + 0x34)));
    e.w32(s + 0x38, x87copy(e.r32(src + 0x38)));
    e.w32(s + 0x3C, x87copy(e.r32(src + 0x3C)));
    e.w32(s + 0x40, x87copy(e.r32(src + 0x40)));
    if (s + 0x44 != src + 0x44) str_assign_body(e, s + 0x44, src + 0x44);
    e.w32(s + 0x4C, x87copy(e.r32(src + 0x4C)));
    e.w32(s + 0x50, x87copy(e.r32(src + 0x50)));
    e.w32(s + 0x54, x87copy(e.r32(src + 0x54)));
    e.w32(s + 0x58, x87copy(e.r32(src + 0x58)));
    e.w32(s + 0x5C, x87copy(e.r32(src + 0x5C)));
    e.w8(s + 0x60, e.r8(src + 0x60));
    e.w32(s + 0x64, e.r32(src + 0x64));
    e.w32(s + 0x68, x87copy(e.r32(src + 0x68)));
    e.w32(s + 0x6C, x87copy(e.r32(src + 0x6C)));
    e.w32(s + 0x70, x87copy(e.r32(src + 0x70)));
    e.w32(s + 0x74, e.r32(src + 0x74));
    e.w32(s + 0x78, x87copy(e.r32(src + 0x78)));
    e.w32(s + 0x7C, x87copy(e.r32(src + 0x7C)));
    e.w32(s + 0x80, e.r32(src + 0x80));
    e.w32(s + 0x84, e.r32(src + 0x84));
    e.w32(s + 0x88, e.r32(src + 0x88));
    e.w32(s + 0x8C, e.r32(src + 0x8C));
    e.w32(s + 0x90, e.r32(src + 0x90));
    e.w32(s + 0x94, e.r32(src + 0x94));
    e.w32(s + 0x98, e.r32(src + 0x98));
    e.w32(s + 0x9C, e.r32(src + 0x9C));
    e.w32(s + 0xA0, e.r32(src + 0xA0));
    e.w32(s + 0xA4, e.r32(src + 0xA4));
    e.w32(s + 0xA8, e.r32(src + 0xA8));
    e.w32(s + 0xAC, e.r32(src + 0xAC));
    e.w32(s + 0xB0, e.r32(src + 0xB0));
    e.w32(s + 0xB4, e.r32(src + 0xB4));
    e.w32(s + 0xB8, e.r32(src + 0xB8));
    e.w32(s + 0xBC, e.r32(src + 0xBC));
    e.w32(s + 0xC0, e.r32(src + 0xC0));
    e.w32(s + 0xC4, e.r32(src + 0xC4));
    e.w32(s + 0xC8, e.r32(src + 0xC8));
    e.w32(s + 0xCC, e.r32(src + 0xCC));
    e.w32(s + 0xD0, x87copy(e.r32(src + 0xD0)));
    e.w32(s + 0xD4, x87copy(e.r32(src + 0xD4)));
    e.w32(s + 0xD8, x87copy(e.r32(src + 0xD8)));
    e.w32(s + 0xDC, x87copy(e.r32(src + 0xDC)));
    e.w32(s + 0xE0, x87copy(e.r32(src + 0xE0)));
    e.w32(s + 0xE4, x87copy(e.r32(src + 0xE4)));
    e.w32(s + 0xE8, x87copy(e.r32(src + 0xE8)));
    e.w32(s + 0xEC, x87copy(e.r32(src + 0xEC)));
    e.w32(s + 0xF0, x87copy(e.r32(src + 0xF0)));
    e.w32(s + 0xF4, x87copy(e.r32(src + 0xF4)));
    e.w32(s + 0xF8, x87copy(e.r32(src + 0xF8)));
    e.w32(s + 0xFC, x87copy(e.r32(src + 0xFC)));
    e.w8(s + 0x100, e.r8(src + 0x100));
    e.w32(s + 0x104, x87copy(e.r32(src + 0x104)));
    e.w32(s + 0x108, x87copy(e.r32(src + 0x108)));
    e.w32(s + 0x10C, x87copy(e.r32(src + 0x10C)));
    e.w32(s + 0x110, x87copy(e.r32(src + 0x110)));
    e.w32(s + 0x114, x87copy(e.r32(src + 0x114)));
    e.w32(s + 0x118, e.r32(src + 0x118));
    e.w32(s + 0x11C, e.r32(src + 0x11C));
    e.w32(s + 0x120, e.r32(src + 0x120));
    e.w32(s + 0x124, e.r32(src + 0x124));
    e.w32(s + 0x128, x87copy(e.r32(src + 0x128)));
    e.w32(s + 0x12C, e.r32(src + 0x12C));
    e.w32(s + 0x130, e.r32(src + 0x130));
    e.w32(s + 0x134, e.r32(src + 0x134));
    e.w32(s + 0x138, e.r32(src + 0x138));
    if (s + 0x13C != src + 0x13C) str_assign_body(e, s + 0x13C, src + 0x13C);
    e.w32(s + 0x144, x87copy(e.r32(src + 0x144)));
    e.w32(s + 0x148, x87copy(e.r32(src + 0x148)));
    e.w32(s + 0x14C, x87copy(e.r32(src + 0x14C)));
    e.w32(s + 0x150, x87copy(e.r32(src + 0x150)));
    e.w32(s + 0x154, e.r32(src + 0x154));
    e.w32(s + 0x158, e.r32(src + 0x158));
    e.w32(s + 0x15C, e.r32(src + 0x15C));
    e.w32(s + 0x160, e.r32(src + 0x160));
    e.w32(s + 0x164, e.r32(src + 0x164));
    e.w32(s + 0x168, e.r32(src + 0x168));
    e.w32(s + 0x16C, e.r32(src + 0x16C));
    e.w32(s + 0x170, e.r32(src + 0x170));
    e.w32(s + 0x174, e.r32(src + 0x174));
    e.w32(s + 0x178, e.r32(src + 0x178));
    e.w32(s + 0x17C, e.r32(src + 0x17C));
    e.w32(s + 0x180, e.r32(src + 0x180));
    e.w32(s + 0x184, e.r32(src + 0x184));
    e.w32(s + 0x188, e.r32(src + 0x188));
    e.w32(s + 0x18C, e.r32(src + 0x18C));
    e.w32(s + 0x190, e.r32(src + 0x190));
    e.w32(s + 0x194, x87copy(e.r32(src + 0x194)));
    e.w32(s + 0x198, x87copy(e.r32(src + 0x198)));
    e.w32(s + 0x19C, x87copy(e.r32(src + 0x19C)));
    e.w32(s + 0x1A0, e.r32(src + 0x1A0));
    e.w32(s + 0x1A4, e.r32(src + 0x1A4));
    e.w32(s + 0x1A8, e.r32(src + 0x1A8));
    e.w32(s + 0x1AC, e.r32(src + 0x1AC));
    e.w32(s + 0x1B0, x87copy(e.r32(src + 0x1B0)));
    e.w32(s + 0x1B4, x87copy(e.r32(src + 0x1B4)));
    e.w32(s + 0x1B8, x87copy(e.r32(src + 0x1B8)));
    e.w32(s + 0x1BC, x87copy(e.r32(src + 0x1BC)));
    e.w32(s + 0x1C0, x87copy(e.r32(src + 0x1C0)));
    e.w32(s + 0x1C4, x87copy(e.r32(src + 0x1C4)));
    e.w32(s + 0x1C8, x87copy(e.r32(src + 0x1C8)));
    e.w32(s + 0x1CC, x87copy(e.r32(src + 0x1CC)));
    e.w32(s + 0x1D0, x87copy(e.r32(src + 0x1D0)));
    e.w32(s + 0x1D4, x87copy(e.r32(src + 0x1D4)));
    e.w32(s + 0x1D8, x87copy(e.r32(src + 0x1D8)));
    e.w32(s + 0x1DC, x87copy(e.r32(src + 0x1DC)));
    e.w32(s + 0x1E0, x87copy(e.r32(src + 0x1E0)));
    e.w32(s + 0x1E4, e.r32(src + 0x1E4));
    e.w32(s + 0x1E8, e.r32(src + 0x1E8));
    e.w32(s + 0x1EC, e.r32(src + 0x1EC));
    e.w32(s + 0x1F0, e.r32(src + 0x1F0));
    e.w32(s + 0x1F4, x87copy(e.r32(src + 0x1F4)));
    e.w32(s + 0x1F8, x87copy(e.r32(src + 0x1F8)));
    e.w32(s + 0x1FC, x87copy(e.r32(src + 0x1FC)));
    e.w32(s + 0x200, x87copy(e.r32(src + 0x200)));
    e.w32(s + 0x204, x87copy(e.r32(src + 0x204)));
    if (s + 0x208 != src + 0x208) str_assign_body(e, s + 0x208, src + 0x208);
    if (s + 0x210 != src + 0x210) str_assign_body(e, s + 0x210, src + 0x210);
    if (s + 0x218 != src + 0x218) str_assign_body(e, s + 0x218, src + 0x218);
    e.w32(s + 0x220, x87copy(e.r32(src + 0x220)));
    e.w32(s + 0x224, x87copy(e.r32(src + 0x224)));
    e.w32(s + 0x228, x87copy(e.r32(src + 0x228)));
    e.w32(s + 0x22C, x87copy(e.r32(src + 0x22C)));
    e.w32(s + 0x230, x87copy(e.r32(src + 0x230)));
    if (s + 0x234 != src + 0x234) str_assign_body(e, s + 0x234, src + 0x234);
    if (s + 0x23C != src + 0x23C) str_assign_body(e, s + 0x23C, src + 0x23C);
    if (s + 0x244 != src + 0x244) str_assign_body(e, s + 0x244, src + 0x244);
    if (s + 0x24C != src + 0x24C) str_assign_body(e, s + 0x24C, src + 0x24C);
    if (s + 0x254 != src + 0x254) str_assign_body(e, s + 0x254, src + 0x254);
    e.w8(s + 0x25C, e.r8(src + 0x25C));
    e.w32(s + 0x260, x87copy(e.r32(src + 0x260)));
    e.w32(s + 0x264, x87copy(e.r32(src + 0x264)));
    e.w32(s + 0x268, x87copy(e.r32(src + 0x268)));
    e.w32(s + 0x26C, x87copy(e.r32(src + 0x26C)));
    e.w32(s + 0x270, x87copy(e.r32(src + 0x270)));
    e.w32(s + 0x274, x87copy(e.r32(src + 0x274)));
    e.w32(s + 0x278, x87copy(e.r32(src + 0x278)));
    e.w32(s + 0x27C, x87copy(e.r32(src + 0x27C)));
    if (s + 0x280 != src + 0x280) str_assign_body(e, s + 0x280, src + 0x280);
    return s;
}


// 0049C9C0 BSP_TrafficPairMap_LookupOrInsert (ret 4): &map[key] (node + 14h), inserting {key, {0, 0}} when missing
template <class E>
u32 traffic_pairmap_lookup_49c9c0(E& e, u32 tree, u32 key) {
    u32 node = call_i(e, ::game::exe::fn::other::STL_TrafficStringTree_LowerBound, tree, {key});                       // STL_TrafficStringTree_LowerBound
    u32 cont = tree;
    if (!tree) invalid_param(e);
    if (node == e.r32(tree + 4) || (u8)call_i(e, ::game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, tree, {key, node + 0xC}) != 0) {   // LessCaseInsensitive
        const u32 V = e.local(8), R = e.local(8), P = e.local(0x10);
        e.w32(V, 0);
        e.w32(V + 4, 0);
        const u32 pr = call_i(e, ::game::exe::fn::scene::TrafficStringPair_Construct, P, {key, V});                // TrafficStringPair_Construct
        const u32 it = call_i(e, ::game::exe::fn::other::STL_TrafficStringTree_InsertHint, tree, {R, tree, node, pr}); // STL_TrafficStringTree_InsertHint
        cont = e.r32(it);
        node = e.r32(it + 4);
        call_v(e, ::game::exe::fn::other::BSP_TrafficStringPair_Destroy, P, {});                                     // TrafficStringPair_Destroy
    }
    if (!cont) invalid_param(e);
    if (node == e.r32(cont + 4)) invalid_param(e);
    return node + 0x14;
}

// 004D4720 BSP_Scene_BuildClassPreloadAliases (ret 0): list = aliases of every Lua class in the global vector F8A09C
template <class E>
void scene_build_preload_aliases_4d4720(E& e, u32 list) {
    constexpr u32 kVec = ::game::exe::var::data::data_F8A09C;
    call_v(e, ::game::exe::fn::other::BSP_PooledStringList_ClearStorage, list, {});                                      // PooledStringList_ClearStorage
    u32 p = e.r32(kVec + 4);
    u32 end = e.r32(kVec + 8);
    if (p > end) {
        invalid_param(e);
        end = e.r32(kVec + 8);
    }
    const u32 S = e.local(8);
    for (;;) {
        if (e.r32(kVec + 4) > end) invalid_param(e);
        if (p == end) return;
        if (p >= e.r32(kVec + 8)) invalid_param(e);
        const u32 nm = e.call(::game::exe::fn::script::Scene_ClassPreloadAliasForLuaClass, S, nullptr, 0, RET_EAX, e.r32(p)).eax;   // ClassPreloadAliasForLuaClass(ecx=&S, edx)
        const u32 head = e.r32(list + 4);
        const u32 node = call_i(e, ::game::exe::fn::render::BSP_NativeRenderResourceAliasNode_AllocateCopy, list, {head, e.r32(head + 4), nm});  // AliasNode_AllocateCopy
        call_v(e, ::game::exe::fn::other::BSP_NativeAliasList_GrowCount, list, {1});                                 // NativeAliasList_GrowCount
        e.w32(head + 4, node);
        e.w32(e.r32(node + 4), node);
        pool_release(e, e.r32(S + 4), e.r32(S));
        if (p >= e.r32(kVec + 8)) invalid_param(e);
        end = e.r32(kVec + 8);
        p += 4;
    }
}


// 008D8F70 BSP_SceneTokenizer_RecoverWhitespace (ret 0): skip characters of the set [E0C940] until one of "<D15F34>";
// +807 current char, +806 previous, +808 char pending, +809 eof, +80A result (= eof), +81C line, +82C buf, +830 len,
// +834 pos.
template <class E>
void tokenizer_recover_ws_8d8f70(E& e, u32 t) {
    auto read = [&]() {
        const u32 pos = e.r32(t + 0x834);
        if (!((i32)pos < (i32)e.r32(t + 0x830))) {
            e.w8(t + 0x809, 1);
            e.w8(t + 0x807, 0);
            return;
        }
        const u8 c = e.r8(pos + e.r32(t + 0x82C));
        e.w8(t + 0x807, c);
        e.w32(t + 0x834, pos + 1);
        e.w8(t + 0x808, 1);
        if (c == 0xA) e.w32(t + 0x81C, e.r32(t + 0x81C) + 1);
    };
    auto cur = [&]() { return (u32)(i32)(int8_t)e.r8(t + 0x807); };
    if (e.r8(t + 0x809) == 0) {
        do {
            if (e.r8(t + 0x808) == 0) read();
            if (call_i(e, ::game::exe::fn::other::strchr, 0, {e.r32(::game::exe::var::text::blanksOfFiles), cur()}) == 0) break;   // strchr(skip set, c)
            if (e.r8(t + 0x808) == 0) read();
            if (call_i(e, ::game::exe::fn::other::strchr, 0, {::game::exe::var::rdata::rdata_D15F34, cur()}) != 0) break;
            e.w8(t + 0x806, e.r8(t + 0x807));
            e.w8(t + 0x808, 0);
            read();
        } while (e.r8(t + 0x809) == 0);
    }
    e.w8(t + 0x80A, e.r8(t + 0x809));
}

// 00925CE0 BSP_SceneNode_Construct (ret 0, returns this)
template <class E>
u32 node_construct_925ce0(E& e, u32 s) {
    e.w32(s, ::game::exe::vtable::ObserversWatched);
    e.w32(s + 4, 0);
    e.w32(s + 8, 0);
    e.w32(s + 0xC, 0);
    e.w32(s + 0x10, ::game::exe::vtable::Observer);
    e.w32(s + 0x14, 0);
    e.w32(s + 0x18, 0);
    e.w32(s + 0x1C, 0);
    e.w8(s + 0x20, 0);
    call_v(e, ::game::exe::fn::render::startLinked, s + 0x24, {});                                 // WeakOwner_Construct
    const u32 M = e.local(64);
    auto ident = [&]() {
        const u32 one = e.r32(::game::exe::var::rdata::rdata_D7A24C);
        for (u32 k = 0; k < 16; ++k) e.w32(M + 4 * k, (k % 5 == 0) ? one : 0u);
    };
    e.w32(s, ::game::exe::var::rdata::rdata_D19120);
    e.w32(s + 0x10, ::game::exe::var::rdata::rdata_D19104);
    e.w32(s + 0x24, ::game::exe::var::rdata::rdata_D190FC);
    e.w32(s + 0x4C, 0);
    e.w32(s + 0x48, 0);
    e.w32(s + 0x50, 0);
    ident();
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {M});                                // Matrix_Copy4x4X87
    for (u32 o : {0x154u, 0x158u, 0x15Cu, 0x160u, 0xC0u, 0xC4u}) e.w32(s + o, 0);
    for (u32 o : {0xBDu, 0x60u, 0x5Fu, 0x5Cu, 0x5Eu, 0x5Du}) e.w8(s + o, 0);
    e.w32(s + 0x6C, 0);
    e.w32(s + 0x70, 0);
    e.w32(s + 0x54, 2);
    e.w32(s + 0x58, 0xFFFFFFFFu);
    e.w8(s + 0xBC, 0);
    e.w32(s + 0x150, 0);
    ident();
    call_v(e, ::game::exe::fn::other::BSP_Matrix_Copy4x4X87, s + 0x74, {M});
    call_v(e, kStringResize, s + 0x154, {0, 0});
    if (e.r32(s + 0x158)) call_v(e, kMemcpy, 0, {e.r32(s + 0x158), 0, e.r32(s + 0x154)});
    e.w32(s + 0x16C, 0);
    e.w32(s + 0x168, 0);
    e.w8(s + 0x61, 0);
    e.w8(s + 0x62, 0);
    e.w8(s + 0x68, 0);
    e.w32(s + 0x64, 0);
    return s;
}

}  // namespace scd

#include "scd_port3.h"   // LUOT 3
#include "scd_port4.h"   // LUOT 4
#include "scd_port5.h"   // LUOT 5 (8F54F0 by hand; the rest is lifted: lift/scd_*.cpp)
