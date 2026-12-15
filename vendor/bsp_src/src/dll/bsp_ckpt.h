// bsp_ckpt.h - checkpoint ring (user 11/12: "ở những chỗ critical, bạn add log checkpoint luôn ... dùng mấy cái như macro
// khi built! Khi stable cần build sạch, chúng ta sẽ rút nó đi từ build ... cái gì cần bật thì bật, cần tắt thì tắt";
// and: encode with a map table, print little, keep test time low).
//
// BSP_CKPT(id, a, b) records {tsc, a, b, caller, category, id} (24 bytes) into a per-thread in-memory ring (4096
// entries, lock-free, no strings, no formatting, no I/O). id = a line of bsp_ckpt_ids.def (the map table: name,
// category, meaning of a/b); its category is folded in at compile time. Off = one load + AND + branch.
//   build switch : BSP_CHECKPOINTS (default 1 = dev). A clean build defines BSP_CHECKPOINTS=0: the macro is empty.
//   run switch   : [ckpt] mask=<hex> in bsp_ultra.ini (default 0 = all off; categories below);
//                  [ckpt] sample_<cat>=N keeps 1 record in N for that category (hot paths), e.g. sample_alloc=8.
//   dump         : ckpt::Dump(reason) writes _ultra_tools\ckpt\ckpt_<pid>_<n>_<reason>.bin with every thread's ring,
//                  only on CRASH / UNHANDLED / EXIT / detach / heapcheck BAD: no disk I/O while the game runs.
//                  tools\ckpt_dump.py decodes it with bsp_ckpt_ids.def + MOD\migrate\bsp_names.tsv.
// Crash-safe: Dump uses only CreateFileA/WriteFile and static memory.
#pragma once
#include <cstdint>

#ifndef BSP_CHECKPOINTS
#define BSP_CHECKPOINTS 1
#endif

namespace ckpt {
enum Cat : uint32_t {          // [ckpt] mask bits
    kInit   = 1u << 0,         // hook install order, init steps
    kAlloc  = 1u << 1,         // pool / small_replace allocate + release
    kTable  = 1u << 2,         // objtab register/unregister, lockit table
    kLoad   = 1u << 3,         // mission / model / VFS load phases
    kIpc    = 1u << 4,         // 64-bit round trips (send, answer, timeout, breaker)
    kExit   = 1u << 5,         // ExitProcess / TerminateProcess paths
    kPort   = 1u << 6,         // port entry points (sampled)
    kRender = 1u << 7,
    kHeap   = 1u << 8,         // heapcheck clean / BAD
};
enum Id : uint16_t {           // from bsp_ckpt_ids.def
#define X(name, id, cat, desc, a, b) name = id,
#include "bsp_ckpt_ids.def"
#undef X
};
constexpr uint32_t CatOf(uint32_t id) {   // compile-time category of an id (unknown id = 0 = never recorded)
#define X(name, idv, cat, desc, a, b) id == idv ? uint32_t(cat) :
    return
#include "bsp_ckpt_ids.def"
        0u;
#undef X
}
extern volatile uint32_t g_mask;
void Rec(uint32_t cat, uint32_t id, uint32_t a, uint32_t b, void* caller);
void Install();                                   // reads [ckpt] mask / sample_<cat> (call once at init)
void Dump(const char* reason);                    // crash-safe; no-op when the mask is 0
}  // namespace ckpt

#if BSP_CHECKPOINTS
#include <intrin.h>
#define BSP_CKPT(id, a, b)                                                                                     \
    do {                                                                                                       \
        constexpr uint32_t ckpt_cat_ = ::ckpt::CatOf(::ckpt::id);                                              \
        if (::ckpt::g_mask & ckpt_cat_)                                                                        \
            ::ckpt::Rec(ckpt_cat_, ::ckpt::id, static_cast<uint32_t>(a), static_cast<uint32_t>(b), _ReturnAddress()); \
    } while (0)
#else
#define BSP_CKPT(id, a, b) do {} while (0)
#endif
