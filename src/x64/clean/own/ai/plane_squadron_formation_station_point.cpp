#include "own/planes/squadron_record.h"
// plane_squadron_formation_station_point.cpp - where wingman number "index" flies in its squadron's formation (7F23A0). The station
// takes the leader's heading and pitch; its offset comes from the formation shape (spacing from the tuning, scaled by the rank
// (index + 1) / 2 and the squadron's tightness), mirrored to the other side for odd numbers, and is turned into the world by the
// leader's matrix (level flight: a rotation about y only, at the leader's place).
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/shared/vectors.h"

namespace ai_plane_squadron_formation_station_point {
namespace {
using namespace ::game;
namespace fn = ::game::exe::fn;
namespace rdata = ::game::exe::var::rdata;

struct Matrix44 { float rows[3][4]; Vec3 place; float one; };
static_assert(sizeof(Matrix44) == 0x40 && offsetof(Matrix44, place) == 0x30);
struct Leader { u8 unknown00[0xC8]; u8 worldFresh; u8 unknownC9[3]; Matrix44 world; u8 unknown10C[0xB64]; float pitch; };   // C8, CC, C70
static_assert(offsetof(Leader, worldFresh) == 0xC8 && offsetof(Leader, world) == 0xCC && offsetof(Leader, pitch) == 0xC70);
struct Shape { u8 unknown00[0xA4]; float size; };                                         // A4
static_assert(offsetof(Shape, size) == 0xA4);
struct Squadron {
    u8 unknown00[0x35C]; Ref<Shape> shape; u8 unknown360[0x70]; Ref<Leader> leader;          // 35C, 3D0
    u8 unknown3D4[0x10]; s32 formation; float tightness;                                     // 3E4 1..5, 3E8
};
static_assert(offsetof(Squadron, shape) == 0x35C && offsetof(Squadron, leader) == 0x3D0);
static_assert(offsetof(Squadron, formation) == 0x3E4 && offsetof(Squadron, tightness) == 0x3E8);
struct Station { Vec3 place; float heading; float pitch; };
static_assert(sizeof(Station) == 0x14 && offsetof(Station, heading) == 0xC && offsetof(Station, pitch) == 0x10);
struct Tuning { u8 unknown00[0x3D0]; Vec3 spacing; Vec3 spacingLevel; u8 keepHeight; u8 keepSide; };   // 3D0, 3DC, 3E8, 3E9
static_assert(offsetof(Tuning, spacing) == 0x3D0 && offsetof(Tuning, spacingLevel) == 0x3DC);
static_assert(offsetof(Tuning, keepHeight) == 0x3E8 && offsetof(Tuning, keepSide) == 0x3E9);

// the exe's frame words (from entry - 176): the min / max / matrix callees get their addresses and see the words behind them
struct Work {
    float scratch;                                              // -B0
    union { s32 rank; float word; } half;                       // -AC the rank (index + 1) / 2, or a float in passing
    u8 unknownA8[3]; u8 closeUp;                                   // -A5 1 = tight formation: the height keeps its sign
    float scratch2;                                             // -A4
    float rankF;                                                // -A0
    Vec3 offset;                                                // -9C
    float width;                                                // -90
    Vec3 spacing;                                               // -8C the spacing, at the end the world place
    Matrix44 basis;                                             // -80
    Matrix44 turned;                                            // -40
};
static_assert(sizeof(Work) == 176 && offsetof(Work, closeUp) == 11 && offsetof(Work, offset) == 0x14 && offsetof(Work, basis) == 0x30);

constexpr u32 kFrameBytes = 192;                                // sub esp,0B0h and four pushed registers
constexpr s32 kWorkAt = -176;
constexpr int kHeadingSlot = 20, kIsLevelSlot = 23;
constexpr u32 kLevelFlag = 16, kLevelFlag2 = 20;
enum Formation : s32 { kLine = 1, kVee = 2, kEchelon = 3, kWedge = 4, kAbreast = 5 };

float fl(u32 address) { return global<float>(address); }
double dbl(u32 address) { return global<double>(address); }
float rounded(double v) { return static_cast<float>(v); }
float maxByRef(float* a, float* b) { return callFloatRegisters(fn::other::BSP_Math_MaxFloatByRef, a, b); }   // *a when *a > *b, else *b
float minByRef(float* a, float* b) { return callFloatRegisters(fn::other::BSP_Math_MinFloatByRef, a, b); }   // *a when *b > *a, else *b
const game::planes::Roster& roster(Squadron* self) {
    return game::planes::rosterOf(reinterpret_cast<game::planes::Squadron*>(self));
}
Leader* leaderOf(Squadron* self) {
    return reinterpret_cast<Leader*>(roster(self).items[0]);
}
Leader* freshLeader(Squadron* self) {
    Leader* leader = leaderOf(self);
    if (leader->worldFresh == 0) call(fn::entity::refreshWorld, leader);
    return leader;
}

// the height of the vee and wedge: (2.2 or 2.4) - (1.2 or 1.4) * tightness, held to 0 .. 1; tight formations keep its sign
void heightFromTightness(Work& w, double height, bool& closeUp) {
    w.scratch = rounded(height);
    w.scratch2 = fl(rdata::rdata_D7A24C);
    w.scratch = minByRef(&w.scratch2, &w.scratch);
    w.scratch2 = 0.0f;
    const float share = maxByRef(&w.scratch2, &w.scratch);
    w.offset.y = rounded(double(share) * (double(w.rankF) * w.spacing.y));
    if (dbl(rdata::rdata_CE3D10) > double(w.half.word)) {
        closeUp = true;
        w.closeUp = 1;
    }
}

// 7F23A0
u32 stationPoint(Squadron* self, s32 index, Station* out) {
    Cpu& c = cpu();
    if (index == 0) return c.eax;                               // the leader itself: nothing is written
    const u32 entry = c.esp;
    ExeFrame frame(kFrameBytes);
    Work& w = frameWord<Work>(entry, kWorkAt);

    // the leader's heading and pitch, and its frame: level flight turns about y only
    out->heading = callVirtualFloat(leaderOf(self), kHeadingSlot);
    out->pitch = x87Copy(leaderOf(self)->pitch);
    const bool level = (callVirtual(leaderOf(self), kIsLevelSlot, {kLevelFlag}) & 255) != 0 ||
                       (callVirtual(leaderOf(self), kIsLevelSlot, {kLevelFlag2}) & 255) != 0;
    if (!level) {
        w.spacing = call<const Tuning*>(fn::settings::tuning, 0)->spacing;
        Leader* leader = freshLeader(self);
        call(fn::other::BSP_Matrix_Copy4x4X87, &w.basis, {&leader->world});
    } else {
        w.spacing = call<const Tuning*>(fn::settings::tuning, 0)->spacingLevel;
        w.half.word = callVirtualFloat(leaderOf(self), kHeadingSlot);   // negated twice by the exe
        const u32 turn = callRegisters(fn::matrix::buildRotationY, &w.basis, &w.half.word);
        call(fn::other::BSP_Matrix_Copy4x4X87, &w.turned, {turn});
        call(fn::other::BSP_Matrix_Copy4x4X87, &w.basis, {&w.turned});
        w.basis.place = freshLeader(self)->world.place;
    }

    // the side spacing: at least the shape's size times 1.8
    w.width = w.spacing.x;
    w.half.word = rounded(double(self->shape.get()->size) * dbl(rdata::rdata_D049A8));
    if (!(w.spacing.x > w.half.word)) w.width = w.half.word;
    w.half.rank = (index + 1) / 2;
    bool closeUp = false;
    w.closeUp = 0;

    switch (roster(self).formation()) {
    case kLine: {
        w.rankF = static_cast<float>(w.half.rank);
        w.half.word = x87Copy(roster(self).tightness());
        const double rank = w.rankF, tight = w.half.word;
        w.offset.z = rounded(rank * w.spacing.z * tight);
        w.offset.x = rounded(rank * w.width * tight);
        w.offset.y = rounded(rank * w.spacing.y * tight);
        break;
    }
    case kVee: {
        w.rankF = static_cast<float>(w.half.rank);
        w.scratch2 = fl(rdata::rdata_D7A24C);
        const float tightness = roster(self).tightness();
        const double shrink = 1.0 / (w.scratch2 > tightness ? w.scratch2 : tightness);
        w.scratch = fl(rdata::rdata_CE74F8);
        w.offset.z = rounded(shrink * (double(w.rankF) * w.spacing.z));
        w.half.word = x87Copy(roster(self).tightness());
        w.scratch2 = rounded(1.0 + (double(w.half.word) - 1.0) * 2.0);
        const float spread = maxByRef(&w.scratch, &w.scratch2);
        w.offset.x = rounded(double(spread) * (double(w.rankF) * w.width));
        heightFromTightness(w, dbl(rdata::rdata_D05AC8) - double(w.half.word) * dbl(rdata::rdata_CEC160), closeUp);
        break;
    }
    case kEchelon: {
        const Tuning* tuning = call<const Tuning*>(fn::settings::tuning, 0);
        const double tight = roster(self).tightness();
        if (tuning->keepHeight != 0) {
            w.scratch = rounded(tight);
            const double loose = 1.0 - double(w.scratch);
            w.scratch = static_cast<float>(index);
            w.rankF = static_cast<float>(w.half.rank);
            const double number = w.scratch, rank = w.rankF;
            w.scratch = rounded(number * w.width * dbl(rdata::rdata_CE6618));
            const double side = double(w.scratch) * loose;
            w.scratch = rounded(double(w.width) * rank);
            w.offset.x = rounded(side + double(w.scratch) * tight);
            w.scratch = rounded(number * w.spacing.z * dbl(rdata::rdata_CE3D40));
            const double back = loose * w.scratch;
            w.scratch = rounded(double(w.spacing.z) * rank);
            w.offset.z = rounded(back + tight * w.scratch);
            w.offset.y = rounded(rank * w.spacing.y * roster(self).tightness());
        } else {
            w.scratch = rounded(tight);
            w.rankF = static_cast<float>(w.half.rank);
            const double t = w.scratch, rank = w.rankF;
            w.offset.x = rounded((t * dbl(rdata::rdata_CEFFA0) + dbl(rdata::rdata_CE3DC8)) * (rank * w.width));
            w.offset.z = rounded((t * dbl(rdata::rdata_D7A348) + dbl(rdata::rdata_CEC9D8)) * (rank * w.spacing.z));
            w.offset.y = rounded(rank * w.spacing.y * roster(self).tightness());
        }
        break;
    }
    case kWedge: {
        w.scratch = x87Copy(roster(self).tightness());
        w.scratch2 = fl(rdata::rdata_CE7804);
        w.rankF = static_cast<float>(w.half.rank);
        const double t = w.scratch, eight = dbl(rdata::rdata_CE3D40);
        w.offset.z = rounded((t * eight + dbl(rdata::rdata_CE3D10)) * (double(w.rankF) * w.spacing.z));
        w.scratch = rounded(1.0 + eight * (t - 1.0));
        const float spread = maxByRef(&w.scratch2, &w.scratch);
        w.offset.x = rounded(double(spread) * (double(w.rankF) * w.width));
        w.half.word = x87Copy(roster(self).tightness());
        heightFromTightness(w, dbl(rdata::rdata_D08B20) - double(w.half.word) * dbl(rdata::rdata_D045F0), closeUp);
        break;
    }
    case kAbreast:
        w.offset.z = 0.0f;
        w.offset.y = 0.0f;
        w.offset.x = rounded(double(w.half.rank) * w.width);
        break;
    default:
        break;                                                  // the offset stays as the frame held it
    }

    // odd numbers fly on the other side (height and depth too, unless the tuning keeps them or the formation is tight)
    if ((index & 1) != 0) {
        w.offset.x = fl(rdata::rdata_D7A208) - w.offset.x;
        if (!closeUp && call<const Tuning*>(fn::settings::tuning, 0)->keepSide == 0) w.offset.y = fl(rdata::rdata_D7A208) - w.offset.y;
        if (w.closeUp == 0 && call<const Tuning*>(fn::settings::tuning, 0)->keepHeight == 0) w.offset.z = fl(rdata::rdata_D7A208) - w.offset.z;
    }

    // into the world by the leader's frame
    call(fn::ship::showImpact, &w.offset, {&w.spacing, &w.basis});   // 4142E0 = Vector3f_TransformAffinePoint (misnamed in addresses.h)
    const u32 answer = c.eax;
    out->place = w.spacing;
    return answer;
}

x32::Rep rows[] = {
    {0x7F23A0, "ai_plane_squadron_formation_station_point", "stationPoint", GAME_MEMBER(stationPoint)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace ai_plane_squadron_formation_station_point
