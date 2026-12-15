// ship_drive.h - A1: port 0x9F3F80 DriveOrderRing (AI tau: huong -> banh lai, vong ga, thoat ket, sector chan)
// + ham con 0x9DA250, 0x9EC7C0, 0x9D8B90, 0x9D6B40, 0x419010, 0x438AA0/B10, 0x415550/690, 0x92D730, 0x42AC60.
// Khop bit x87 PC24 (harness MOD\migrate\ai\verify\exe_drive.py so TOAN BO anh heap).
#pragma once
#include <cstdint>

namespace sd {
// Khong gian dia chi 32-bit cua game. DLL: base = nullptr, lo = 0 (dia chi = con tro that). Test: anh heap.
// Overlay: dia chi trong [lo, hi) doc/ghi vao buf (ban sao) thay vi bo nho that - de shadow chay lib tren BAN SAO
// cua blk / unit ma khong dong vao game (hook\shipdrive.cpp). Truong cua ham deu canh 4 va nam tron trong 1 vung.
struct Overlay {
    uint32_t lo, hi;
    uint8_t* buf;
};
struct Mem {
    uint8_t* base;
    uint32_t lo;
    const Overlay* ov = nullptr;
    int nov = 0;
    template <class T> T& at(uint32_t a) const {
        for (int i = 0; i < nov; ++i)
            if (a - ov[i].lo < ov[i].hi - ov[i].lo) return *reinterpret_cast<T*>(ov[i].buf + (a - ov[i].lo));
        return *reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(base) + (a - lo));
    }
};
void drive_order_ring_009f3f80(const Mem& m, uint32_t globals, uint32_t blk, float dt);
// Ban PC53 (CW 027F, luong worker): trung gian x87 la double, lam tron float dung tai diem luu cua asm.
void drive_order_ring_009f3f80_pc53(const Mem& m, uint32_t globals, uint32_t blk, float dt);
}  // namespace sd

extern "C" void sd_drive(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt);
extern "C" void sd_drive_pc53(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt);
extern "C" void sd_drive_overlay(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt, uint32_t blkSpan,
                                 uint32_t unit, uint32_t uLo, uint32_t uHi, uint8_t* outBlk, uint8_t* outUnit);
extern "C" void sd_drive_overlay_pc53(uint8_t* base, uint32_t lo, uint32_t globals, uint32_t blk, float dt,
                                      uint32_t blkSpan, uint32_t unit, uint32_t uLo, uint32_t uHi, uint8_t* outBlk,
                                      uint8_t* outUnit);
