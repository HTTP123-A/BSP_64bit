// ops.h - registry of record op ranges (ROADMAP step B "definition of done" (3)). Each protocol keeps its own enum in its own
// header; this file only says which range belongs to whom, so a new service never takes ops that another one uses.
// Created by claude2 x64_rest_1312 (13/12/2026) for B2. Add a line here BEFORE using a new range.
//
//   0x000..0x1FF  r4 render ring (shared\r4_ipc.h; < 0x40 D3D9 records, 0x100.. R7, 0x180..0x182 ocean)
//   0x200..0x3FF  lg logic64 / audio64 channels (shared\ipc\lg_ipc.h lists the blocks inside this range)
//   0x400..0x40F  B2 VFS link worker -> BSP.exe (src\entry_x64\common\vfs_link.h): 0x400 hint open, 0x401 hint archive entry,
//                 0x402..0x40F reserved for it
//   0x410..0x41F  C1 world mirror worker -> BSP.exe (src\entry_x64\common\world_link.h, claude2 world64_1412): 0x410 frame
//   0x420..0xFFFF free (step B services in BSP.exe: take the next 16-op block and write it here)
#pragma once
#include <stdint.h>

namespace bspops {
constexpr uint16_t kR4First = 0x000, kR4Last = 0x1FF;
constexpr uint16_t kLgFirst = 0x200, kLgLast = 0x3FF;
constexpr uint16_t kVfsLinkFirst = 0x400, kVfsLinkLast = 0x40F;
constexpr uint16_t kWorldLinkFirst = 0x410, kWorldLinkLast = 0x41F;
constexpr uint16_t kFreeFirst = 0x420;
static_assert(kR4Last < kLgFirst && kLgLast < kVfsLinkFirst && kVfsLinkLast < kWorldLinkFirst && kWorldLinkLast < kFreeFirst, "op ranges must not overlap");
}  // namespace bspops
