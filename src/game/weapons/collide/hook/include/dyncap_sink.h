// dyncap_sink.h - collide-cpp B7 (08/12): cho mot module khac trong bsp_ultra.dll (adapter ring 64-bit
// hook\lg_dyn_adapter.cpp) nhan cung anh chup Dyn ma hook\dyncap.cpp lay o 3 diem substep, KHONG dat hook lan hai
// (HookJmp lan hai se thay byte da doi va tu choi). Chi la con tro ham: dyncap.cpp khong phu thuoc module nhan, nen ban
// MOD\native (khong co adapter) van build nhu cu.
//   frame = than chunk DC_FRAME (World + Body[] + Shape[] + Manifold[]), khong kem Legacy32_DynCapChunk
//   lib   = mot chunk day du {Legacy32_DynCapChunk, than} DC_HULL / DC_TERRAIN, phat lan dau gap key (truoc pre() cung buoc)
// Goi tren main thread, trong thunk (x87 rong). Con tro frame chi song trong luc goi.
#pragma once
#include <cstddef>
#include <cstdint>

namespace ultra::dyncap {
struct Sink {
    void (*lib)(const uint8_t* chunk, size_t bytes);
    void (*pre)(const uint8_t* frame, size_t bytes, uint32_t step);      // phase 0, 0xC5BB66 (truoc pha va cham)
    bool (*want_solved)(uint32_t step);                                   // nullptr = moi buoc; false = bo chup phase 2
    void (*solved)(const uint8_t* frame, size_t bytes, uint32_t step);   // phase 2, 0xC5C491 (sau solver)
    void (*apply)(uint32_t step);   // phase 2, ngay sau solved() (09/12): adapter replace ghi de van toc motion; nullptr = bo
};
void SetSink(const Sink* s);   // goi truoc InstallHooks; nullptr = bo
bool InstallHooks();           // 3 hook (mot lan, dung chung voi [dyncap] enabled); false neu byte goc khac
}  // namespace ultra::dyncap
