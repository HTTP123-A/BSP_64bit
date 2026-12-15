// lg_choice.h - BSP.exe picks the targets of the guns that shoot on their own. CHUA THU in game.
//   OP_AI64_CHOICE_IN   DLL -> BSP.exe, right after the mirror frame `frame` of a fixed step: the sides' lists of known enemies (facts only, no positions)
//                       and the guns that choose in this step
//   OP_AI64_CHOICE_OUT  back, per gun: the target and its score
// The positions come from BSP.exe's own world, from exactly that frame. The rule is modules/ai/clean/gun_target.h on both sides.
#pragma once
#include <cstring>
#include <vector>
#include "lg_ai64.h"
#include "../../ai/clean/gun_target.h"

namespace lg {
enum : uint16_t { OP_AI64_CHOICE_IN = 0x305, OP_AI64_CHOICE_OUT = 0x306 };
constexpr uint32_t kChoiceMagic = 0x324F4843u;       // 'CHO2'
constexpr uint32_t kChoiceMaxRows = 4096, kChoiceMaxGuns = 1024, kChoiceMaxWishes = 12;
enum : uint32_t { CS_OK = 0, CS_OWNER = 1, CS_ROW = 2, CS_UNKNOWN = 3 };   // owner without a usable row | one of the enemies without | outside of the map, order unknown
#pragma pack(push, 1)
struct ChoiceHdr { uint32_t magic, rows, guns, frame, step, waitUs; float map[4]; };            // map: min x, min z, max x, max z
struct ChoiceRow { uint32_t unit, facts, classes; float depthA, depthB; };                      // ai::TargetRow without the position
struct ChoiceWish { uint8_t classBit, flag; };
struct ChoiceGun { uint32_t owner, firstRow, rowCount; float range; uint32_t hitsSubmerged, wishCount; ChoiceWish wish[kChoiceMaxWishes]; };
struct ChoiceOutHdr { uint32_t magic, guns, step, result, haveFrame, waitedUs, ns, _pad; };     // result: wacc::kFrame*
struct ChoiceAnswer { uint32_t state, unit; float score; uint8_t flag, _pad[3]; };
#pragma pack(pop)
static_assert(sizeof(ChoiceHdr) == 40 && sizeof(ChoiceRow) == 20 && sizeof(ChoiceGun) == 48 && sizeof(ChoiceOutHdr) == 32 && sizeof(ChoiceAnswer) == 16, "lg_choice.h layouts");

// number of guns of a well-formed question, 0 = refuse it
inline uint32_t ChoiceGuns(const uint8_t* p, uint32_t size) {
    ChoiceHdr h;
    if (size < sizeof h) return 0;
    std::memcpy(&h, p, sizeof h);
    if (h.magic != kChoiceMagic || h.rows > kChoiceMaxRows || h.guns > kChoiceMaxGuns ||
        size - sizeof h < uint64_t(h.rows) * sizeof(ChoiceRow) + uint64_t(h.guns) * sizeof(ChoiceGun)) return 0;
    return h.guns;
}
}  // namespace lg

#ifdef BSP_CHOICE_HOST                                // BSP.exe only
#include <chrono>
#include "../../../entry_x64/common/world_wait.h"
namespace ai64 {
template <class T> inline T ReadAt(const uint8_t* p, size_t index) {        // the message has no alignment
    T v;
    std::memcpy(&v, p + index * sizeof v, sizeof v);
    return v;
}
class ChoiceTable {                                                         // the enemies of the question with the positions of `world`
    const w64::World& world;
    std::vector<ai::TargetRow> rows;
    std::vector<uint8_t> usable;
    const ai::MapRect map;
public:
    ChoiceTable(const w64::World& w, const lg::ChoiceHdr& h, const uint8_t* p) : world(w), rows(h.rows), usable(h.rows), map{h.map[0], h.map[1], h.map[2], h.map[3]} {
        for (uint32_t i = 0; i < h.rows; ++i) {
            const auto r = ReadAt<lg::ChoiceRow>(p, i);
            uint32_t why = 0;
            const float* const at = wacc::RowPos(world, r.unit, why);
            rows[i] = {r.unit, r.facts, r.classes, r.depthA, r.depthB, at ? ai::Vec3{at[0], at[1], at[2]} : ai::Vec3{}};
            usable[i] = at || !(r.facts & ai::kIsShip) || (r.facts & (ai::kDead | ai::kUntouchable));       // nobody looks at the others' places
        }
    }
    lg::ChoiceAnswer Answer(const lg::ChoiceGun& g) const {
        lg::ChoiceAnswer a{};
        uint32_t why = 0;
        const float* const own = wacc::RowPos(world, g.owner, why);
        if (!own) { a.state = lg::CS_OWNER; return a; }
        bool ok = uint64_t(g.firstRow) + g.rowCount <= rows.size() && g.wishCount <= lg::kChoiceMaxWishes;
        for (uint32_t k = 0; ok && k < g.rowCount; ++k) ok = usable[g.firstRow + k] != 0;
        if (!ok) { a.state = lg::CS_ROW; return a; }
        ai::GunQuery q{};
        q.position = {own[0], own[1], own[2]};
        q.range = g.range;
        q.hitsSubmerged = g.hitsSubmerged != 0;
        q.wishCount = int(g.wishCount);
        for (uint32_t k = 0; k < g.wishCount; ++k) q.wishes[k] = {uint8_t(g.wish[k].classBit & 31), g.wish[k].flag};
        const ai::GunChoice c = ai::chooseGunTarget(q, map, rows.data() + g.firstRow, int(g.rowCount));
        a.state = c.unknown ? lg::CS_UNKNOWN : lg::CS_OK;
        a.unit = c.id;
        a.score = c.score;
        a.flag = c.flag;
        return a;
    }
};
// p = payload of OP_AI64_CHOICE_IN, guns = ChoiceGuns(p), dst = room for ChoiceOutHdr + guns x ChoiceAnswer
inline void AnswerChoices(const uint8_t* p, uint32_t guns, uint8_t* dst) {
    lg::ChoiceHdr h{};
    if (guns) std::memcpy(&h, p, sizeof h);
    struct Work { const lg::ChoiceHdr& h; const uint8_t* rows; uint32_t guns; uint8_t* out; uint32_t ns; } work{h, p + sizeof h, guns, dst + sizeof(lg::ChoiceOutHdr), 0};
    if (guns) std::memset(work.out, 0, guns * sizeof(lg::ChoiceAnswer));
    const wacc::FrameWait f = wacc::ReadFrame(h.frame, h.waitUs, [](const w64::World& world, void* ctx) {
        Work& w = *static_cast<Work*>(ctx);
        const auto start = std::chrono::steady_clock::now();
        const ChoiceTable table(world, w.h, w.rows);
        const uint8_t* const gunsAt = w.rows + size_t(w.h.rows) * sizeof(lg::ChoiceRow);
        for (uint32_t i = 0; i < w.guns; ++i) {
            const lg::ChoiceAnswer a = table.Answer(ReadAt<lg::ChoiceGun>(gunsAt, i));
            std::memcpy(w.out + i * sizeof a, &a, sizeof a);
        }
        w.ns = uint32_t(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now() - start).count());
    }, &work);
    const lg::ChoiceOutHdr o{lg::kChoiceMagic, guns, h.step, f.result, f.haveFrame, f.waitedUs, work.ns, 0};
    std::memcpy(dst, &o, sizeof o);
}
}  // namespace ai64
#endif
