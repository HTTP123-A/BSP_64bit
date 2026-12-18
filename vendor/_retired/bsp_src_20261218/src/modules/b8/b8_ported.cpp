// b8_ported.cpp (big8 13/12, class 8): exe functions that had no C++ yet, written as plain C++ from the exe's code. CHUA THU in game.
// Every body is complete: nothing jumps back into the middle of an exe function.
#include "b8.h"
#include "../weapon64/weapon64_hooks.h"
#include <cmath>
using namespace b8;
namespace {
constexpr u32 kGame = ::game::exe::var::theGame;            // Game*; +18CC: player slots 0..7, +18EC: local player index
struct V3 { float x, y, z; };
inline V3 Vec(u32 a) { return M<V3>(a); }
inline float Length(const V3& v) {         // 419440 (the exe sums y, x, z)
    return static_cast<float>(std::sqrt(static_cast<double>(static_cast<float>(double(v.y) * v.y + double(v.x) * v.x + double(v.z) * v.z))));
}
inline V3 Scaled(const V3& v, float k) { return {v.x * k, v.y * k, v.z * k}; }   // 414260
inline V3 Normalized(const V3& v) { const float n = Length(v); return Scaled(v, n > 0.0f ? 1.0f / n : 0.0f); }
inline float Dot(const V3& a, const V3& b) { return static_cast<float>(double(a.x) * b.x + double(a.y) * b.y + double(a.z) * b.z); }
inline V3 Cross(const V3& a, const V3& b) {                                      // 4F9B30
    return {static_cast<float>(double(b.z) * a.y - double(b.y) * a.z), static_cast<float>(double(b.x) * a.z - double(b.z) * a.x),
            static_cast<float>(double(b.y) * a.x - double(b.x) * a.y)};
}

// ---- small ones
B8_FN(f942130);
float __fastcall f942130(u32 side, u32) {   // team_support_points_cap: 1200 points shared by the manned slots of the side's team
    B8_IN(f942130);
    const u32 slots = M(kGame) + 0x18CC, team = M(M(slots + side * 4) + 0x28);
    int n = 0;
    for (u32 i = 0; i < 8; ++i) {
        const u32 s = M(slots + i * 4);
        if (B(s + 8) && (!B(s + 9) || B(s + 0xA)) && M(s + 0x28) == team) ++n;
    }
    return n ? static_cast<float>(F(::game::exe::var::data::data_E0CFB4) * M<double>(::game::exe::var::rdata::rdata_D7A280)) / static_cast<float>(n) : 0.0f;
}

B8_FN(f843FD0);
u32 __cdecl f843FD0(u32 first, u32 last, u32 destEnd) {   // copy_backward of 16-byte hangar records; word 0 (vtable) is not copied
    B8_IN(f843FD0);
    const u32 dest = destEnd - ((last - first) & ~15u);
    while (last != first) {
        last -= 16; destEnd -= 16;
        M(destEnd + 4) = M(last + 4); M(destEnd + 8) = M(last + 8); M(destEnd + 0xC) = M(last + 0xC);
    }
    return dest;
}

B8_FN(f9CFF40);
u32 __fastcall f9CFF40(u32 bot, u32 arg) {   // PilotBot_CreateTakeoffTask
    B8_IN(f9CFF40);
    struct Block { u32 p; ~Block() { if (p) Cdecl<void>(::game::exe::fn::ship::deleteSlot, p); } } mem{Cdecl<u32>(::game::exe::fn::crt::newMemory, 0x4D4u)};   // freed if the constructor throws
    if (!mem.p) return 0;
    const u32 task = This(::game::exe::fn::planes::TakeoffTask_Construct, mem.p, bot, arg);
    mem.p = 0;
    return task;
}

B8_FN(f6EDB40);
u32 __cdecl f6EDB40() {   // Debug_SwapLocalSide: the local player changes the side, every unit's recon listener hears about it
    B8_IN(f6EDB40);
    const auto localSlot = [] { const u32 g = M(kGame); return M(g + 0x18CC + M(g + 0x18EC) * 4); };
    u32 slot = localSlot();
    const u32 side = M(slot + 0x28) == 0;
    M(slot + 0x28) = side;
    slot = localSlot();
    M(slot + 0x30) = This(::game::exe::fn::entity::knowledgeOf, side);              // Recon_EnsureSlot(ECX = side)
    This<void>(::game::exe::fn::planes::rebuildSightings, M(localSlot() + 0x30));        // Recon_RebuildSlotLists
    for (u32 n = M(M(M(kGame) + 0x19CC) + 0x34); n; n = M(n + 4)) {
        const u32 u = M(n + 8);
        if (!B(u + 0x5C) || B(u + 0x5D) || B(u + 0x60) || B(u + 0x5E)) continue;
        const u32 e = u + 0x1E8 + side * 0x34, level = B(e + 0x10) ? M(e + 8) : M(e + 4);
        Virt<void>(u + 0x1E4, 0, side, level, level);
    }
    const u32 g = M(kGame);
    B(g + 0x193C) = 0;
    This<void>(::game::exe::fn::mission::listLocalUnits, g);                            // Game_BuildLocalPlayerUnitLists
    return This(::game::exe::fn::inGameHudRoot::forceSelectUnit, M(M(::game::exe::var::view) + 0x40));       // InGameHudRoot_ForceSelectUnit
}

B8_FN(f757FE0);
u32 __fastcall f757FE0(u32 self, u32) {   // MetricsSystem_Construct
    B8_IN(f757FE0);
    This<void>(::game::exe::fn::app::BSP_Singleton_Register_00e1aed4, self);                         // Singleton_Register
    struct Undo {                                        // what the exe's EH frame destroys if something below throws
        u32 self; int state = 0;
        ~Undo() {
            if (state < 0) return;
            if (state == 2) { This<void>(::game::exe::fn::other::BSP_NativeString_DestroyStorage, self + 0x18); This<void>(::game::exe::fn::other::STL_inst_00757e60, self + 4); }
            This<void>(::game::exe::fn::app::BSP_Singleton_Unregister_00e1aed4, self);
        }
    } undo{self};
    M(self) = ::game::exe::var::rdata::rdata_D015C0;
    const u32 head = Cdecl(::game::exe::fn::other::STL_inst_00751fb0);                   // std::map head node
    M(self + 8) = head;
    B(head + 0x21) = 1;
    M(head + 4) = head; M(head) = head; M(head + 8) = head;
    M(self + 0xC) = 0;
    M(self + 0x18) = 0; M(self + 0x1C) = 0;              // empty string
    undo.state = 2;
    B(self + 0x238) = 0;
    This<void>(::game::exe::fn::app::BSP_MetricsSystem_Init, self);                         // MetricsSystem_Init
    undo.state = -1;
    return self;
}

B8_FN(f757CE0);
void __fastcall f757CE0(u32 self, u32, u32) {   // MetricsSystem_UploadTick: hands one metric group per tick to the uploader
    B8_IN(f757CE0);
    const auto invalid = [] { Cdecl<void>(::game::exe::fn::crt::invalidParameter); };   // checked iterators: _invalid_parameter_noinfo, returns
    const auto groupName = [](u32 i) { return M(::game::exe::var::data::data_E0A544 + i * 4); };
    if (!B(self + 0x238)) return;
    const u32 pIndex = self + 0x22C;
    if (M(pIndex) == 10) return;
    Cdecl<void>(::game::exe::fn::planes::complain, ::game::exe::var::text::Metrics_System_UpLoading_s_Metrics, groupName(M(pIndex)));            // "UpLoading %s Metrics"
    if (!Virt<u8>(M(self + 0x230), 4)) return;                          // uploader not ready
    const u32 index = M(pIndex);
    if (!B(self + 0x1C4 + index)) { M(pIndex) = index + 1; return; }    // group not used
    const u32 metric = Virt(M(self + 0x230), 0xC, groupName(index));
    if (!metric) return;
    struct { u32 vec, pos; } first;
    const u32 begin = This(::game::exe::fn::mission::STL_inst_7526D0, This(::game::exe::fn::mission::STL_inst_755520, self + 4, pIndex), A(&first));   // map[index].begin()
    const u32 vec = M(begin);
    for (u32 pos = M(begin + 4);; pos += 0x18) {                        // records: name string +0, value string +C
        const u32 v = This(::game::exe::fn::mission::STL_inst_755520, self + 4, pIndex), end = M(v + 8);
        if (M(v + 4) > end) invalid();
        if (!vec || vec != v) invalid();
        if (pos == end) break;
        if (!vec) invalid();
        if (pos >= M(vec + 8)) { invalid(); if (pos >= M(vec + 8)) invalid(); }
        This<void>(::game::exe::fn::mission::Metric_AddString, metric, pos, pos + 0xC);                  // Metric_AddString
        if (pos >= M(vec + 8)) invalid();
    }
    if (This<u8>(0xA4F4D0u, M(self + 0x230), metric)) { ++M(pIndex); return; }
    Cdecl<void>(::game::exe::fn::planes::complain, ::game::exe::var::text::Metrics_System_Error_Add_s_Metrics_to_Q, groupName(M(pIndex)));            // "Error Add %s Metrics to Q"
    Cdecl<void>(0xA52320u, 0xFu);
}

B8_FN(f7F0030);
u8 __fastcall f7F0030(u32 self, u32, u32 msg) {   // PilotControl_HandleMessage: 1 = handled. Squadron: +3CC member count, +3D0 members
    B8_IN(f7F0030);
    const auto members = [self](auto&& f) { for (i32 i = 0; i < M<i32>(self + 0x3CC); ++i) f(M(self + 0x3D0 + i * 4)); };
    switch (B(msg + 0x10)) {
    case 0x4B:
        members([=](u32 m) { This<void>(::game::exe::fn::network::Session_DispatchEntityMessageToMember, m, msg); });                        // Session_DispatchEntityMessageToMember
        if (!B(msg + 0x20) && !M(msg + 0x2C)) This<void>(::game::exe::fn::effects::PlaneSquadron_PromoteArmedLeader, self);             // PromoteArmedLeader
        return 1;
    case 0x4C:
        members([=](u32 m) { Virt<void>(m, 0x148, M(msg + 0x20), M(msg + 0x24)); });
        return 1;
    case 0x7F: {                                                                       // slot +2C(from, to, &result)
        u32 result = 0;
        Virt<void>(self, 0x2C, M(msg + 0x1C), M(self + 0x58), A(&result));
        members([=](u32 m) { u32 r = 0; Virt<void>(m, 0x2C, M(msg + 0x1C), M(self + 0x58), A(&r)); });
        return 1;
    }
    case 0x80: {
        u32 result = 0;
        Virt<void>(self, 0x2C, M(self + 0x54), M(msg + 0x1C), A(&result));
        members([=](u32 m) { u32 r = 0; Virt<void>(m, 0x2C, M(self + 0x54), M(msg + 0x1C), A(&r)); });
        return 1;
    }
    case 0xBC: M(self + 0x370) = B(msg + 0x20) ? 2 : 0; return 1;
    case 0xBE: This<void>(::game::exe::fn::render::BSP_PlaneSquadron_PromoteFlightLeader, self, M(msg + 0x1C)); return 1;                   // PromoteFlightLeader
    default: return 0;
    }
}

// ---- convex hull: triangle a and its back to back twin b share all three edges; join the neighbours across each edge
B8_FN(nC38F90);
void __fastcall C38F90Body(u32 a, u32 b) {
    B8_IN(nC38F90);
    const auto slot = [](u32 tri, u32 v0, u32 v1) { return Std(::game::exe::fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730, tri, v0, v1); };   // FindNeighborSlot -> int*
    for (u32 i = 1; i <= 3; ++i) {
        const u32 p = M(a + (i % 3) * 4), q = M(a + ((i + 1) % 3) * 4);
        u32 mine = slot(b, q, p);
        u32 other = slot(M(M(::game::exe::var::data::data_109EA00) + M(slot(a, p, q)) * 4), q, p);
        M(other) = M(mine);
        mine = slot(a, p, q);
        other = slot(M(M(::game::exe::var::data::data_109EA00) + M(slot(b, q, p)) * 4), p, q);
        M(other) = M(mine);
    }
}
__declspec(naked) void fC38F90() {   // EBX = a, stack: b, ret 4
    __asm {
        mov edx, [esp + 4]
        mov ecx, ebx
        call C38F90Body
        ret 4
    }
}

// ---- std::map::erase(iterator) of the physical file index. Node: +0 left, +4 parent, +8 right, +C pair of strings, +1C colour (1 = black), +1D nil
B8_FN(fBDFD80);
__declspec(noinline) void ThrowBadIterator() {   // std::out_of_range("invalid map/set<T> iterator"), never returns
    struct NativeString { u32 w[7]; ~NativeString() { This<void>(::game::exe::fn::other::BSP_LegacySboString_Destroy, A(this)); } } s;   // allocator, 16 bytes of text, length, capacity
    s.w[6] = 15; s.w[5] = 0; B(A(&s) + 4) = 0;
    This<void>(::game::exe::fn::other::BSP_CharacterString_AssignCounted, A(&s), ::game::exe::var::text::invalid_map_set_T_iterator, 0x1Bu);
    u32 error[10];
    This<void>(::game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, A(error), A(&s));
    error[0] = ::game::exe::var::rdata::logicErrorVtable;
    Std<void>(::game::exe::fn::other::fn_BF6885, A(error), ::game::exe::var::rdata::logicErrorThrowInfo);   // _CxxThrowException
}
u32 __fastcall fBDFD80(u32 self, u32, u32 ret, u32 itMap, u32 node) {
    B8_IN(fBDFD80);
    const auto left = [](u32 n) -> u32& { return M(n); };
    const auto parent = [](u32 n) -> u32& { return M(n + 4); };
    const auto right = [](u32 n) -> u32& { return M(n + 8); };
    const auto colour = [](u32 n) -> u8& { return B(n + 0x1C); };
    const auto nil = [](u32 n) { return B(n + 0x1D) != 0; };
    const auto head = [self] { return M(self + 4); };
    const auto rotateLeft = [self](u32 n) { This<void>(::game::exe::fn::other::BSP_NativePhysicalIndex_RotateLeft_00BDA090, self, n); };
    const auto rotateRight = [self](u32 n) { This<void>(::game::exe::fn::other::BSP_NativePhysicalIndex_RotateRight_00BD93E0, self, n); };
    if (nil(node)) ThrowBadIterator();
    struct { u32 map, node; } next{itMap, node};
    This<void>(::game::exe::fn::other::BSP_PhysicalDirectory_AdvanceIndexIterator, A(&next));                     // ++iterator: the successor
    const u32 succ = next.node;
    u32 fix, fixParent;
    if (nil(left(node))) fix = right(node);
    else if (nil(right(node))) fix = left(node);
    else fix = right(succ);
    if (nil(left(node)) || nil(right(node)) || succ == node) {   // at most one child: it takes the node's place
        fixParent = parent(node);
        if (!nil(fix)) parent(fix) = fixParent;
        if (parent(head()) == node) parent(head()) = fix;
        else if (left(fixParent) == node) left(fixParent) = fix;
        else right(fixParent) = fix;
        const u32 h = head();
        if (left(h) == node) left(h) = nil(fix) ? fixParent : This(::game::exe::fn::other::BSP_NativePhysicalIndex_Minimum_00BD93A0, fix);     // smallest
        if (right(h) == node) right(h) = nil(fix) ? fixParent : This(::game::exe::fn::other::BSP_NativePhysicalIndex_Maximum_00BD9380, fix);   // largest
    } else {                                             // two children: the successor takes the node's place and colour
        parent(left(node)) = succ;
        left(succ) = left(node);
        if (succ == right(node)) fixParent = succ;
        else {
            fixParent = parent(succ);
            if (!nil(fix)) parent(fix) = fixParent;
            left(fixParent) = fix;
            right(succ) = right(node);
            parent(right(node)) = succ;
        }
        if (parent(head()) == node) parent(head()) = succ;
        else if (left(parent(node)) == node) left(parent(node)) = succ;
        else right(parent(node)) = succ;
        parent(succ) = parent(node);
        const u8 c = colour(succ); colour(succ) = colour(node); colour(node) = c;
    }
    if (colour(node) == 1) {                             // a black node went: restore the balance
        for (; fix != parent(head()) && colour(fix) == 1; fix = fixParent, fixParent = parent(fixParent)) {
            if (fix == left(fixParent)) {
                u32 w = right(fixParent);
                if (!colour(w)) { colour(w) = 1; colour(fixParent) = 0; rotateLeft(fixParent); w = right(fixParent); }
                if (nil(w)) continue;
                if (colour(left(w)) == 1 && colour(right(w)) == 1) { colour(w) = 0; continue; }
                if (colour(right(w)) == 1) { colour(left(w)) = 1; colour(w) = 0; rotateRight(w); w = right(fixParent); }
                colour(w) = colour(fixParent); colour(fixParent) = 1; colour(right(w)) = 1;
                rotateLeft(fixParent);
                break;
            }
            u32 w = left(fixParent);
            if (!colour(w)) { colour(w) = 1; colour(fixParent) = 0; rotateRight(fixParent); w = left(fixParent); }
            if (nil(w)) continue;
            if (colour(right(w)) == 1 && colour(left(w)) == 1) { colour(w) = 0; continue; }
            if (colour(left(w)) == 1) { colour(right(w)) = 1; colour(w) = 0; rotateLeft(w); w = left(fixParent); }
            colour(w) = colour(fixParent); colour(fixParent) = 1; colour(left(w)) = 1;
            rotateRight(fixParent);
            break;
        }
        colour(fix) = 1;
    }
    This<void>(::game::exe::fn::other::BSP_TrafficStringPair_Destroy, node + 0xC);                   // the two strings
    Cdecl<void>(::game::exe::fn::ship::deleteSlot, node);
    if (M(self + 8)) --M(self + 8);
    M(ret) = next.map; M(ret + 4) = next.node;
    return ret;
}

// ---- view matrix: rows x = right, y = up, z = forward in columns 0..2, translation in row 3
B8_FN(fB63F10);
u32 __fastcall fB63F10(u32 out, u32 pEye, u32 pTarget, V3 up) {
    B8_IN(fB63F10);
    up = Normalized(up);
    const V3 eye = Vec(pEye), target = Vec(pTarget);
    const V3 fwd = Normalized({target.x - eye.x, target.y - eye.y, target.z - eye.z});
    if (std::fabs(Dot(up, fwd)) > M<double>(::game::exe::var::rdata::rdata_D62BA0)) {   // looking along up (> 0.999): tilt up a little
        const float ax = std::fabs(fwd.x), ay = std::fabs(fwd.y), az = std::fabs(fwd.z);
        const double k = M<double>(::game::exe::var::rdata::rdata_D7A3A0);              // 0.1
        if (ax > ay && ax > az) up.z = static_cast<float>(fwd.x * k + up.z);
        else if (ay > ax && ay > az) up.x = static_cast<float>(fwd.y * k + up.x);
        else if (az > ax && az > ay) up.x = static_cast<float>(fwd.z * k + up.x);
    }
    const V3 r = Normalized(Cross(up, fwd)), u = Normalized(Cross(fwd, r));
    const float m[16] = {r.x, u.x, fwd.x, 0.0f, r.y, u.y, fwd.y, 0.0f, r.z, u.z, fwd.z, 0.0f, -Dot(eye, r), -Dot(eye, u), -Dot(eye, fwd), 1.0f};
    memcpy(reinterpret_cast<void*>(out), m, sizeof m);
    return out;
}

// ---- gun bots. +34 skill, +38 command target, +50 own unit; vtable +38 SetTarget, +44 Target
inline u32 Target(u32 bot) { return Virt(bot, 0x44); }
inline bool IsKind(u32 entity, u32 kind) { return Virt<u8>(entity, 0x5C, kind) != 0; }
inline u32 WorldPos(u32 entity) { if (!B(entity + 0xC8)) This<void>(::game::exe::fn::entity::refreshWorld, entity); return entity + 0xFC; }   // 427EB0
void DropInvalidTarget(u32 bot) {           // the ordered target must live, we must live, and it must not be of our party
    const u32 t = This(::game::exe::fn::crew::orderedTarget, bot + 0x38), unit = M(bot + 0x50);
    if (t && !B(t + 0x5D) && unit) {
        const u32 owner = M(unit + 0x3C);
        if (owner && !B(owner + 0x5D) && Fast(::game::exe::fn::entity::areHostile, M(unit + 0x54), M(t + 0x54))) return;
    }
    Virt<void>(bot, 0x38, 0u);
}
inline bool SlotIsAiHeld(u32 bot) {         // 8 = no player slot; else 927F10
    const u32 slot = M(M(bot + 0x50) + 0x1AC);
    return slot == 8 || B(M(M(kGame) + 0x18CC + slot * 4) + 9);
}
// The gun's trigger slot +1E8 gets a whole stack word whose low byte is the flag; the rest is what the exe's word held before.
inline void Trigger(u32 gun, u32 word, bool fire) { Virt<void>(gun, 0x1E8, (word & ~0xFFu) | (fire ? 1u : 0u)); }
inline u32 Bits(float f) { return M(A(&f)); }

B8_FN(f8FC080);
void __fastcall old_f8FC080(u32 bot, u32, float dt) {   // GunBot_DepthChargeTick. +58 launcher, +5C time to next look, +60 pause after a drop
    B8_IN(f8FC080);
    DropInvalidTarget(bot);
    This<void>(::game::exe::fn::crew::rest, bot, dt, M(bot + 0x58));   // IdleRestTimer
    const bool paused = F(bot + 0x60) > 0.0f;
    if (paused) F(bot + 0x60) -= dt;
    if (!SlotIsAiHeld(bot) || !M(bot + 0x58) || !Target(bot)) return;
    if ((F(bot + 0x5C) -= dt) > 0.0f) return;
    F(bot + 0x5C) = 0.1f;
    const float sinkSpeed = F(M(M(M(bot + 0x58) + 0x3F8) + 0x34) + 0xDC);
    const V3 own = Vec(WorldPos(M(bot + 0x50)));
    const V3 sub = Vec(WorldPos(Target(bot)));
    if (sub.y > -2.0f) { Virt<void>(M(bot + 0x58), 0x1E8, 0u); return; }   // surfaced: no depth charges
    const float sinkTime = static_cast<float>((double(own.y) - sub.y - 15.0) / sinkSpeed);
    V3 buf;
    const u32 moving = Target(bot);
    const V3 lead = Scaled(Vec(Virt(moving, 0x34, A(&buf))), 0.0f > sinkTime ? 0.0f : sinkTime);   // slot +34: velocity
    const V3 now = Vec(WorldPos(Target(bot)));
    const auto flat2 = [](float x, float z) { return static_cast<float>(double(x) * x + double(z) * z); };
    const float toAim2 = flat2(own.x - (lead.x + now.x), own.z - (lead.z + now.z)), toSub2 = flat2(own.x - sub.x, own.z - sub.z);
    const u32 skill = M(::game::exe::var::skills::depthCharge) + M(bot + 0x34) * 20;                     // +C radius, +14 limit, +18 / +1C pause from / to
    const float radius2 = F(skill + 0xC) * F(skill + 0xC);
    const float dist2 = toSub2 > toAim2 ? toAim2 : toSub2, reach2 = 10000.0f > radius2 ? 10000.0f : radius2;
    bool fire = reach2 > dist2 && !(F(bot + 0x60) > 0.0f);
    if (fire)
        if (const u32 ship = M(M(bot + 0x58) + 0x3F0); ship && (M(ship + 0x634) & 8)) fire = false;   // weapon group locked
    Trigger(M(bot + 0x58), Bits(toAim2), fire);
    if (!fire) return;
    if (!paused) F(bot + 0x60) -= dt;
    const u32 s = M(::game::exe::var::skills::depthCharge) + M(bot + 0x34) * 20;
    if (F(s + 0x14) > F(bot + 0x60)) F(bot + 0x60) = This<float>(::game::exe::fn::random::between, 1u, F(s + 0x18), F(s + 0x1C));   // Random_UniformFloatRange
}

void __fastcall f8FC080(u32 bot, u32, float dt) {   // clean weapon code (modules\weapon64), if it is switched on
    const Weapon64Hooks* const h = weapon64_weapon_hooks;
    if (h && h->depthCharge) h->depthCharge(bot, dt, &old_f8FC080); else old_f8FC080(bot, 0, dt);
}

B8_FN(f9030C0);
void __fastcall old_f9030C0(u32 bot, u32, float dt) {   // GunBot_BallisticAimAndFireTick. +58 / +5C aim error yaw / pitch, +64 roll limit, +68 gun
    B8_IN(f9030C0);
    const auto gun = [bot] { return M(bot + 0x68); };
    const auto shell = [](u32 g) { return M(M(g + 0x3F8) + 0x34); };        // bullet class: +50 speed, +58 / +60 range from / to
    DropInvalidTarget(bot);
    This<void>(::game::exe::fn::crew::rest, bot, dt, gun());           // IdleRestTimer
    if (!SlotIsAiHeld(bot) || !gun() || !Target(bot)) return;

    float dist = dt;                                 // the exe uses its argument word for it
    V3 aim, velBuf;
    u32 unit = M(bot + 0x50);
    if (unit && !IsKind(unit, 5)) unit = 0;
    if (const u32 g = gun(), cls = shell(g); B(M(g + 0x3F4) + 0x95) && unit) {   // the shell inherits the ship's velocity
        const u32 vel = Virt(unit, 0x34, A(&velBuf)), t = Target(bot);
        const float speed = F(cls + 0x50);
        Fast<void>(::game::exe::fn::crew::leadTarget, WorldPos(gun()), t, speed, vel, A(&aim), A(&dist));
    } else {
        const u32 from = WorldPos(g), t = Target(bot);
        Fast<void>(::game::exe::fn::crew::leadTarget, from, t, F(cls + 0x50), ::game::exe::var::nowhere, A(&aim), A(&dist));   // F87574: zero vector
    }

    const u32 mount = M(gun() + 0x3CC);
    if (!(B(mount + 0x5C) & 2)) This<void>(::game::exe::fn::node::refreshWorld, mount);               // Transform_RefreshWorldMatrix
    const V3 mountPos = Vec(mount + 0x120);
    float angle[2];
    const u32 toShip = This(::game::exe::fn::entity::inverseOf, M(gun() + 0x3F0));                   // inverse of the ship's pose
    Fast<void>(::game::exe::fn::weapons::BSP_GunBot_WorldDirectionToGunAngles, A(&aim), A(&mountPos), toShip, A(angle));         // WorldDirectionToGunAngles
    const float yaw = F(bot + 0x58) + angle[0];
    float pitch = F(bot + 0x5C) + angle[1];
    if (0.0f > pitch) {
        if (IsKind(Target(bot), 0xF)) pitch = 0.0f;
        else if (-0.02f > pitch) pitch = static_cast<float>(pitch - (M<double>(::game::exe::var::rdata::rdata_D7A2F8) + pitch) * 0.5);   // D7A2F8: 0.02
    }
    This<void>(::game::exe::fn::turningGun::orderAngles, gun(), yaw, pitch);                               // TurningGun_SetTargetAngles
    if (F(gun() + 0x474) > F(bot + 0x64)) This<void>(::game::exe::fn::crew::newError, bot);       // new aim error

    bool fire = false;
    u32 word = Bits(dist);
    const u32 g = gun(), cls = shell(g);
    if (dist > F(cls + 0x58) && F(cls + 0x60) > dist) {
        const float oneDegree = F(::game::exe::var::rdata::rdata_CE3984);
        const auto off = [&word](u32 pAngle, float want) { const float d = std::fabs(Std<float>(::game::exe::fn::math::turnBetween, F(pAngle), want)); word = Bits(d); return d; };
        if (oneDegree > off(g + 0x480, yaw) && oneDegree > off(gun() + 0x484, pitch)) {
            const u32 ship = M(gun() + 0x3F0);
            fire = !ship || !(B(ship + 0x634) & 1);                         // weapon group not locked
        }
    }
    if (const u32 t = Target(bot)) IsKind(t, 2);                            // the exe asks and drops the answer
    Trigger(gun(), word, fire);
}

void __fastcall f9030C0(u32 bot, u32, float dt) {   // clean weapon code (modules\weapon64), if it is switched on
    const Weapon64Hooks* const h = weapon64_weapon_hooks;
    if (h && h->naval) h->naval(bot, dt, &old_f9030C0); else old_f9030C0(bot, 0, dt);
}

const Row kRows[] = {
    {::game::exe::fn::other::BSP_Debug_SwapLocalSide, 5, {0xA1, 0xA8, 0x88, 0xE1, 0x00}, B8_ENTRY(f6EDB40), &n_f6EDB40, "Debug_SwapLocalSide"},
    {::game::exe::fn::other::BSP_MetricsSystem_UploadTick, 6, {0x83, 0xEC, 0x14, 0x57, 0x8B, 0xF9}, B8_ENTRY(f757CE0), &n_f757CE0, "MetricsSystem_UploadTick"},
    {::game::exe::fn::other::BSP_MetricsSystem_Construct, 7, {0x6A, 0xFF, 0x68, 0x9E, 0x88, 0xC8, 0x00}, B8_ENTRY(f757FE0), &n_f757FE0, "MetricsSystem_Construct"},
    {::game::exe::fn::planes::BSP_PilotControl_HandleMessage, 5, {0x83, 0xEC, 0x0C, 0x53, 0x55}, B8_ENTRY(f7F0030), &n_f7F0030, "PilotControl_HandleMessage"},
    {::game::exe::fn::ships::STL_CopyBackwardShipyardHangars_00843FD0, 5, {0x53, 0x8B, 0x5C, 0x24, 0x10}, B8_ENTRY(f843FD0), &n_f843FD0, "STL_CopyBackwardShipyardHangars"},
    {::game::exe::fn::scene::GunBot_DepthChargeTick, 5, {0x83, 0xEC, 0x48, 0x53, 0x56}, B8_ENTRY(f8FC080), &n_f8FC080, "GunBot_DepthChargeTick"},
    {::game::exe::fn::ai::GunBot_BallisticAimAndFireTick, 5, {0x83, 0xEC, 0x20, 0x53, 0x56}, B8_ENTRY(f9030C0), &n_f9030C0, "GunBot_BallisticAimAndFireTick"},
    {::game::exe::fn::units::highestPoints, 5, {0xA1, 0xA8, 0x88, 0xE1, 0x00}, B8_ENTRY(f942130), &n_f942130, "team_support_points_cap"},
    {::game::exe::fn::planes::BSP_PilotBot_CreateTakeoffTask, 7, {0x6A, 0xFF, 0x68, 0xBB, 0x01, 0xCB, 0x00}, B8_ENTRY(f9CFF40), &n_f9CFF40, "PilotBot_CreateTakeoffTask"},
    {::game::exe::fn::cameraInput::lookAt, 6, {0x83, 0xEC, 0x34, 0x56, 0x8B, 0xF1}, B8_ENTRY(fB63F10), &n_fB63F10, "Matrix_BuildLookAt"},
    {::game::exe::fn::other::BSP_NativePhysicalIndex_EraseIterator_00BDFD80, 6, {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00}, B8_ENTRY(fBDFD80), &n_fBDFD80, "NativePhysicalIndex_EraseIterator"},
    {::game::exe::fn::ships::DYN_ConvexHull_SpliceBackToBack_00C38F90, 5, {0x83, 0xEC, 0x08, 0x55, 0x56}, B8_ENTRY(fC38F90), &n_nC38F90, "ConvexHull_SpliceBackToBack"},
};
}
const Table b8::kPortedRows = {kRows, sizeof kRows / sizeof *kRows};
