// dmgq_cap.h - B6 S1 (08/12, collide-cpp): dinh dang file dmgq.bin cua hook dmgq (shadow hang doi trung 0x926700 +
// handler 0x8777D0). Chung cho DLL 32-bit (ghi) va cong cu x64 / Python (doc). Khong con tro: "key" = dia chi 32-bit cu.
//   file = DmgqFileHeader, roi lap: DmgqHit (144 B) + nparts_saved x Legacy32_PartHit (16 B)
#pragma once
#include <cstdint>
#include "../damage/dmg_core.h"

#pragma pack(push, 4)
struct Legacy32_DmgqFileHeader {
    char magic[4];            // "DMGQ"
    uint32_t version;         // 1
    uint32_t hit_size;        // sizeof(Legacy32_DmgqHit)
    uint32_t part_size;       // 16
    float one;                // [0xD7A24C] (1.0f) doc trong game
    uint32_t reserved[3];
};
enum : uint32_t {
    DQ_IN_DRAIN = 1u << 0,    // goi trong 0x926700 (qua 0x9239A0)
    DQ_HAS_ALT = 1u << 1,     // unit->vt[5Ch](6)
    DQ_HAS20 = 1u << 2,       // unit->vt[5Ch](20h): ProductForUnit(2, [unit+3F0h]) thay vi unit
    DQ_ARMOUR_MODS = 1u << 3, // [E0C978] && [[F88C30]+A0h]
    DQ_ALT_READ = 1u << 4,    // da goi [unit+354h]->vt[24h]
    DQ_EXE_AL = 1u << 5,      // AL tra ve cua 0x8777D0
    DQ_OWNER = 1u << 6,       // shot->vt[108h]()+ACh != 0 (nhan he so chu)
    DQ_DMG_MODS = 1u << 7,    // [E0C978] && [[F88C30]+94h]
    DQ_READ_FAULT = 1u << 8,  // doc bo nho loi (SEH) -> bo so sanh
    DQ_MISMATCH = 1u << 9,    // C++ != exe
    DQ_PARTS_CUT = 1u << 10,  // part_count > so phan tu da chep
};
struct Legacy32_DmgqHit {
    uint32_t seq;             // so thu tu goi handler
    uint32_t unit;            // key
    uint32_t flags;           // DQ_*
    float armour, alt_armour, armour_mod;     // dmg::UnitArmour
    float weapon_scale, owner_mod;            // dmg::HitContext
    float pre_applied;        // rec+48h truoc khi goi
    float exe_applied;        // rec+48h sau khi goi
    float cpp_hull, cpp_best; // dmg::handle_hit
    int32_t cpp_calls;        // so lan AddDamage C++ du doan
    int32_t cpp_best_idx;
    Legacy32_HitRecord rec;   // ban ghi truoc khi goi (54h)
    uint32_t nparts_saved;
};
#pragma pack(pop)
static_assert(sizeof(Legacy32_DmgqFileHeader) == 32, "dmgq header");
static_assert(sizeof(Legacy32_DmgqHit) == 144, "dmgq hit");
