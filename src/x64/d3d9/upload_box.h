// upload_box.h - the part of a texture level that one upload record of the ring fills (renderer/src/host_dx11/bsp_r4host.cpp uploadTex). The level of the graphics
// card can be larger than the level of the game: for block formats the texture is rounded up to whole blocks first and halved then (1025 -> 1028 -> 514 -> 516,
// 129 blocks; the game has 512 -> 128 blocks). The card reads as many rows and blocks as the box says, so the box may not be larger than what the record holds.
#pragma once
#include <algorithm>
#include <cstdint>
template <class BOX> inline void keepInRecord(BOX& box, uint32_t rowBytes, uint32_t rowCount, uint32_t bytesPerBlock, uint32_t blockSize) {
    if (!bytesPerBlock) return;
    box.right = std::min<uint32_t>(box.right, box.left + rowBytes / bytesPerBlock * blockSize);
    box.bottom = std::min<uint32_t>(box.bottom, box.top + rowCount * blockSize);
}
