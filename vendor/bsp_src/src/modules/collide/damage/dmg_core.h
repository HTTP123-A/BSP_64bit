// dmg_core.h - B6 (08/12, collide-cpp): sat thuong / vung trung / giap bang C++ (dung cho ca 32 va 64-bit).
// Nguon: repo decompile docs UNIT_HIT_PATH (0x8777D0, 0x470510, 0x4705C0), CC13_HIT_DEFERRED_DISPATCH (0x926E80 push,
// 0x926700 drain, 0x9239A0 dispatch), EXPLOSION_RADIAL_DAMAGE (0x84BAD0, record 54h). CHUA doi chieu byte exe.
// Phep tinh la float (luong chinh x87 PC24: moi phep lam tron float, kieu C++ float + /fp:precise la dung).
#pragma once
#include <cstdint>
#include <cstddef>
#include <deque>
#include <vector>

#pragma pack(push, 4)
// Ban ghi trung 54h (0x470470 dung, 0x926E80 chep vao node+8h). Con tro = so 32-bit (chi nhan dien, khong deref o 64-bit).
struct Legacy32_HitRecord {
    uint32_t entity;          // +00h doi tuong bi trung (subject cua drain)
    uint32_t shot;            // +04h shot/vu khi (vt[58h] he so, vt[108h]+ACh chu)
    float pos[3];             // +08h diem trung (no: tam no); pos[1] = +0Ch < 0 -> giap thay the (duoi nuoc)
    float hull_base;          // +14h sat thuong than (rut tu 0x6E7C60 / 0x470350)
    float centre[3];          // +18h tam no (0x904470)
    float radius;             // +24h ban kinh suy giam bo phan
    float part_base;          // +28h sat thuong bo phan / no
    uint8_t ignore_falloff;   // +2Ch
    uint8_t pad2D[3];
    int32_t kind;             // +30h ma loai shape (0Ah = traced), -1
    int32_t hull_segment;     // +34h -1 = khong trung than
    uint32_t seg_rec;         // +38h ban ghi doan than (+4h -> unit+800h)
    uint32_t parts;           // +3Ch mang Legacy32_PartHit (con tro 32-bit)
    int32_t part_count;       // +40h
    uint32_t unk44;           // +44h
    float applied;            // +48h ghi lai: sat thuong da ap
    uint32_t unk4C, unk50;    // +4Ch, +50h chua doc
};
struct Legacy32_PartHit {     // 10h
    int32_t kind;             // +0 (4 = giap thay the)
    int32_t part;             // +4 chi so bo phan (-1 bo qua)
    uint32_t unk8;            // +8
    float distance;           // +0C khoang cach (suy giam)
};
#pragma pack(pop)
static_assert(sizeof(Legacy32_HitRecord) == 0x54, "record 54h");
static_assert(offsetof(Legacy32_HitRecord, hull_base) == 0x14 && offsetof(Legacy32_HitRecord, radius) == 0x24 &&
              offsetof(Legacy32_HitRecord, ignore_falloff) == 0x2C && offsetof(Legacy32_HitRecord, hull_segment) == 0x34 &&
              offsetof(Legacy32_HitRecord, parts) == 0x3C && offsetof(Legacy32_HitRecord, applied) == 0x48, "offsets");
static_assert(sizeof(Legacy32_PartHit) == 0x10, "part hit 10h");

namespace dmg {

// Cac gia tri ma ban goc lay qua virtual / global; adapter 32-bit doc that, ban thu dien tay.
struct HitContext {
    float weapon_scale = 1.0f;     // [shot]->vt[58h](), 1.0f khi shot = 0
    float owner_mod_dmg = 1.0f;    // ProductForUnit(1, chu) khi bat bo dieu chinh, khong thi 1.0f
};
struct UnitArmour {
    float armour = 0.0f;           // unit+368h (Armour cua class)
    float alt_armour = 0.0f;       // [unit+354h]->vt[24h]() (giap thay the)
    bool has_alt = false;          // unit->vt[5Ch](6)
    float armour_mod = 1.0f;       // ProductForUnit(2, ...) hoac 1.0f
};

float hull_damage(const Legacy32_HitRecord& r, float armour_scaled, const HitContext& c);                     // 0x470510
float part_damage(const Legacy32_HitRecord& r, const Legacy32_PartHit& e, float armour_scaled, const HitContext& c);   // 0x4705C0

struct HandleResult { int add_damage_calls = 0; float hull = 0; bool hull_applied = false; int best_part = -1; float best = 0; bool part_applied = false; float applied = 0; };
// 0x8777D0: luot than (neu hull_segment != -1) + luot bo phan (giu ket qua lon nhat), moi luot > 0 -> AddDamage
HandleResult handle_hit(Legacy32_HitRecord& r, const Legacy32_PartHit* parts, const UnitArmour& u, const HitContext& c);

// Hang doi trung hoan (0x926E80 day, 0x926700 xa): LIFO, cong +5Eh/+5Fh cua subject, xa 2 lan moi buoc (hang 6, 14).
struct QueuedHit { Legacy32_HitRecord rec; std::vector<Legacy32_PartHit> parts; float dir[3]; HitContext ctx; };
class HitQueue {
public:
    void push(const QueuedHit& h) { q_.push_back(h); }
    size_t size() const { return q_.size(); }
    // gate(entity) = false khi subject = 0 hoac +5Eh/+5Fh; dispatch co the day them (ban goc: node moi bi pop ma khong chay)
    template <class Gate, class Dispatch> size_t drain(Gate gate, Dispatch dispatch) {
        size_t n = 0;
        while (!q_.empty()) {
            QueuedHit h = q_.back();                 // node = head[+4h], moi nhat
            const size_t before = q_.size();
            if (h.rec.entity && gate(h.rec.entity)) { dispatch(h); ++n; }
            (void)before;
            q_.pop_back();                           // 0x92675B: pop phan tu cuoi doc lai (giu dung nguy co re-entrancy cua exe)
        }
        return n;
    }
private:
    std::deque<QueuedHit> q_;
};

}  // namespace dmg
