// scd_port5.h - scene_data LUOT 5 (port_scene_data_1211, claude3, 11/12/2026). CHUA THU trong game.
// The other 17 functions of luot 5 are machine-lifted (lift/scd_*.cpp, x32 runtime of ui_menu); 8F54F0 is ported by hand
// as well because the lift harness (garbage-filled memory) cannot walk its bag iterator (INCONCLUSIVE there).
#pragma once

namespace scd {

// ================================================================== 008F54F0 BSP_ScenePropertyBag_MergeFrom (ret 8)
// (src bag a0, keep-existing flag a1 (byte)): for each property of src: key found in this -> type 6: merge the sub-bags
// (recursion), else if !a1: AssignValueFrom; key missing -> Clone + copy +34h + Insert(key, clone). Iterator = new(0Ch)
// {bag+4, node, ?}; new == 0 -> the exe reads [4] (crash) like the port. SEH frame not rebuilt.
// Recursion: the exe calls its own entry; the port recurses directly (like 8F08E0 / 8F5A00).
template <class E>
void bag_merge_from_8f54f0(E& e, u32 s, u32 a0, u32 a1) {
    if (a0 == 0) return;                                              // memreview: a scene names a template that no .props file has (469B60 answers 0)
    const u32 mk = e.local_mark();
    const u32 STR = e.local(8), OUT = e.local(4);
    u32 it = call_i(e, kOperatorNew, 0, {0xC});
    if (it != 0) {
        e.w32(it, a0 + 4);
        call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorBegin, it, {});                                  // IteratorBegin
    } else {
        it = 0;
    }
    u32 slot = a0;                                                    // exe keeps the found property in the a0 slot
    if (e.r32(it + 4) != 0) {
        do {
            const u32 key = call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorKeyCString, it, {});              // IteratorKeyCString
            e.w32(STR, 0);
            e.w32(STR + 4, 0);
            call_v(e, kStringResize, STR, {strlen_(e, key), 1});
            const u32 d = e.r32(STR + 4);
            if (d != 0) call_v(e, kMemcpy, 0, {d, key, e.r32(STR) + 1});
            const u32 node = call_i(e, ::game::exe::fn::other::BSP_PropertyMap_FindBorrowedKeyNode, s + 4, {STR, OUT});  // PropertyMap_FindBorrowedKeyNode
            bool found = false;
            if (node != 0) {
                slot = e.r32(node + 8);
                found = true;
            }
            const u32 prop = slot;
            if (d != 0) pool_release(e, d, e.r32(STR));
            if (found) {
                if (e.r32(prop + 4) == 6) {
                    const u32 src = e.r32(e.r32(it + 4) + 8);
                    bag_merge_from_8f54f0(e, e.r32(prop + 0xC), e.r32(src + 0xC), a1);
                } else if ((u8)a1 == 0) {
                    call_v(e, ::game::exe::fn::other::BSP_SceneProperty_AssignValueFrom, prop, {e.r32(e.r32(it + 4) + 8)});   // AssignValueFrom
                }
            } else {
                const u32 src = e.r32(e.r32(it + 4) + 8);
                const u32 p = call_i(e, ::game::exe::fn::other::BSP_SceneProperty_Clone, src, {});           // SceneProperty_Clone (exe entry)
                e.w32(p + 0x34, e.r32(e.r32(e.r32(it + 4) + 8) + 0x34));
                const u32 k2 = call_i(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorKeyCString, it, {});
                call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_Insert, s, {k2, p});                      // ScenePropertyBag_Insert
            }
            call_v(e, ::game::exe::fn::other::BSP_ScenePropertyBag_IteratorNext, it, {});                              // IteratorNext
        } while (e.r32(it + 4) != 0);
    }
    call_v(e, kFree, 0, {it});
    e.local_release(mk);
}

}  // namespace scd
