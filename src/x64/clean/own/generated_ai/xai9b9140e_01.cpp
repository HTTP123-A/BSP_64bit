// xai9b9140e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9b9140e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai9b9140e {
namespace {
// 9B9140
float BotTaskPullUp_Slot68() {
    return 1e+01f;
}

// 9B93D0
void BotTaskConditioned_Tick(BotTaskConditioned* self, u32) {
    if (callVirtual<bool>(self->field_3F8.get(), 0)) exe::BotTask_Retire(self);
}

// 9B93F0
float BotTaskTightTurn_Slot68(BotTaskTightTurn* self) {
    return self->field_2F8->field_1AC * 3.1415927f + 1.0f;
}

// 9B9420
void BotTaskLeaveAlone_UpdateCruiseProfile(BotTaskLeaveAlone* self) {
    self->field_414 = 0;
    self->unit_2F4->activity->field_80 = 0.0f;
    auto* pilotControl_2FC = self->pilotControl_2FC.get();
    if (pilotControl_2FC) exe::PilotControl_ClearReleaseOrders(pilotControl_2FC);
    auto* unit_2F4 = self->unit_2F4.get();
    if (unit_2F4) {
        exe::Unit_SetQueuedReleaseOrders(unit_2F4, 0);
        self->unit_2F4->activity->field_80 = 0.0f;
    }
}

// 9B9480
void BotTaskLeaveAlone_Flush(BotTaskLeaveAlone* self) {
    self->field_414 = 0;
    auto* pilotControl_2FC = self->pilotControl_2FC.get();
    if (pilotControl_2FC) exe::PilotControl_RaiseForceReleaseFlag(pilotControl_2FC);
}

// 9B9590
s32 BotTaskStop_StillValid(BotTask* self) {
    if (!self->field_2FC) return 2;
    return exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(self->field_2FC.get(), 69)) == game::exe::var::ai::patrol;
}

// 9B95D0
bool BotTaskStop_Tick(BotTaskStop* self, u32) {
    self->field_27C = 0.0f;
    self->field_280 = 1;
    self->field_2AC = 1.0f;
    self->field_2B0 = 1;
    self->field_2DC = 0;
    self->field_288 = 0.0f;
    self->field_28C = 1;
    self->field_2D8 = 0;
    self->field_2A0 = 0.0f;
    self->field_2A4 = 1;
    self->field_2D4 = 0;
    self->field_294 = 0.0f;
    self->field_298 = 1;
    self->field_2D0 = 0;
    return true;
}

// 9B9680
bool BotTaskManeuver_RollCompleted(BotTaskManeuver* self) {
    auto* child_2F4 = self->field_2F4.get();
    if (0.0f > self->field_400 - child_2F4->field_C64 && 0.34906587f > std::fabs(child_2F4->field_C68)) return true;
    self->field_2C8 = 0.0f;
    self->field_2D0 = 1;
    const float x = std::fabs(self->field_2F4->field_C68);
    self->field_2A4 = 1;
    self->field_2A0 = 0.0f - (1.0f - 0.0f) * (x - 1.0471976f) / 0.87266465f;
    self->field_2D4 = 0;
    return false;
}

// 9B9740
// to be polished: plain form, because: plain form asked for
void enter_9B9740(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    x2 = {};
    word14 = ebx;
    word18 = esi;
    esi = ecx;
    memory<u32>(esi + 0x2E4) &= 0xFBu;
    memory<u32>(esi + 0x27C) = x1.u[0];
    setLow(ebx, 1);
    memory<u8>(esi + 0x280) = u8(u8(ebx));
    memory<u32>(esi + 0x2AC) = x2.u[0];
    memory<u8>(esi + 0x2B0) = u8(u8(ebx));
    word1C = edi;
    edi = 0;
    memory<u32>(esi + 0x2DC) = edi;
    memory<u32>(esi + 0x288) = x2.u[0];
    memory<u8>(esi + 0x28C) = u8(u8(ebx));
    memory<u32>(esi + 0x2D8) = edi;
    { const u8 left = memory<u8>(esi + 0x404), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x2F8);
    fpu.push(memory<float>(eax + 0x1EC));
    ecx = memory<u32>(esi + 0x2F4);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D78));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 0xC64));
    part<float>(word8, 0) = float(fpu.pop());
    if (!zero) goto at9B97D7;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::ai::BSP_BotTaskManeuver_RollCompleted, game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick + 0x89);  // BotTaskManeuver_RollCompleted
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esi + 0x404) = u8(u8(eax));
    if (zero) goto at9B99BE;
at9B97D7:
    fpu.push(memory<float>(esi + 0x408));
    memory<u8>(esi + 0x298) = u8(u8(ebx));
    memory<float>(esi + 0x294) = float(fpu.pop());
    memory<u32>(esi + 0x2D0) = edi;
    edx = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(edx + 0xC68));
    word10 = x2.u[0];
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CEC730));
    fpu[0] = fpu.div(fpu[1], fpu[0]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B9827;
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    goto at9B9835;
at9B9827:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordC, 0);
at9B9835:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    wordC = x0.u[0];
    if (carry || zero) goto at9B98C9;
    fpu.push(part<float>(wordC, 0));
    eax = memory<u32>(esi + 0x2F8);
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x278));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B988A;
    wordC = x2.u[0];
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9B98CB;
at9B988A:
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9B98AF;
    wordC = x1.u[0];
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9B98CB;
at9B98AF:
    wordC = x0.u[0];
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9B98CB;
at9B98C9:
     fpu.drop();
at9B98CB:
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word20, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    part<float>(word24, 0) = float(fpu.pop());
    enter(c, entry - 0x24, game::exe::fn::math::turnBetween, game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick + 0x1A8);  // Math_SubtractWrappedAngle
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC730));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(wordC, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9B9904;
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    goto at9B9912;
at9B9904:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordC, 0);
at9B9912:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    wordC = x0.u[0];
    if (carry || zero) goto at9B9991;
    fpu.push(part<float>(wordC, 0));
    ecx = memory<u32>(esi + 0x2F8);
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = -fpu[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(ecx + 0x278));
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9B996E;
    x0 = {};
at9B9956:
    wordC = x0.u[0];
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9B9993;
at9B996E:
    { const u32 bits = word8; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9B9956;
    wordC = x1.u[0];
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    goto at9B9993;
at9B9991:
     fpu.drop();
at9B9993:
    fpu.push(part<float>(word10, 0));
    memory<u8>(esi + 0x2A4) = u8(u8(ebx));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<float>(esi + 0x2A0) = float(fpu.pop());
    memory<u32>(esi + 0x2D4) = edi;
    if ((memory<u8>(esi + 0x26C) & u8(ebx)) == 0) goto at9B99BE;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::ai::BSP_BotTask_Retire, game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick + 0x27E);  // BotTask_Retire
at9B99BE:
    ecx = memory<u32>(esi + 0x3F8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    enter(c, entry - 0x1C, eax, game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick + 0x28A);
    if (u8(eax) == 0) goto at9B99D5;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::ai::BSP_BotTask_Retire, game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick + 0x295);  // BotTask_Retire
at9B99D5:
    edi = word1C;
    esi = word18;
    ebx = word14;
    c.esp = entry + 8; return;
}

// 9B99E0
void BotTaskFlikFlak_Tick(BotTaskFlikFlak* self, float x1) {
    const float x = self->field_3FC - x1;
    self->field_3FC = x;
    if (0.0f >= x) {
        const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
        self->field_400 = self->field_400 == 0;
        self->field_3FC = uniformFloatRange + 2.0f + self->field_3FC;
    }
    const float x2 = self->field_400 == 0 ? -1.0f : 1.0f;
    const float x_25C = self->field_2F8->field_25C;
    self->field_2D0 = 1;
    self->field_2C8 = x_25C * x2;
    const float x_1EC = self->field_2F8->field_1EC;
    self->field_2D4 = 2;
    self->field_2C0 = x_1EC;
    self->field_27C = 1.0f;
    self->field_280 = 1;
    self->field_2AC = 0.0f;
    self->field_2B0 = 1;
    self->field_2DC = 0;
    if (callVirtual<bool>(self->field_3F8.get(), 0)) exe::BotTask_Retire(self);
}

// 9B9CA0
void BotTaskSplitS_Tick(BotTaskSplitS* self, u32) {
    self->field_2B8 = self->field_400;
    self->field_2B4 = 0;
    self->field_2DC = 1;
    const s32 value_3F8 = self->field_3F8;
    if (value_3F8 == 0) {
        self->field_294 = self->field_3FC;
        self->field_298 = 1;
        self->field_2D0 = 0;
        self->field_2A0 = 0.0f;
        self->field_2A4 = 1;
        self->field_2D4 = 0;
        float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(0x40490fdb, self->field_2F4->field_C68);
        if (!(subtractWrappedAngle > 0.0f)) subtractWrappedAngle = -0.0f - subtractWrappedAngle;
        auto* child_2F8 = self->field_2F8.get();
        const float x = child_2F8->field_1A8 / child_2F8->field_1BC;
        if (x + x > subtractWrappedAngle) self->field_3F8 = 1;
    }
    else {
        const u32 value = value_3F8 - 1;
        if (value <= 1u) {
            self->field_2A0 = 1.0f;
            self->field_2A4 = 1;
            self->field_2D4 = 0;
            exe::BotTaskSplitS_RollStep(self, (value & 0xFFFFFF00u) | (self->field_3F8 == 1));
            if (self->field_3F8 == 1) {
                if (-1.0471976f > self->field_2F4->field_C64) {
                    self->field_2E4 &= 0xFBu;
                    self->field_3F8 = 2;
                    return;
                }
            }
            else if (self->field_2F4->field_C64 > -0.17453294f) exe::BotTask_Retire(self);
        }
    }
    self->field_2E4 &= 0xFBu;
}

// 9B9EA0
void BotTaskConditioned_Save(BotTaskConditioned* self, ArchiveWriterRef* archiveWriterRef) {
    struct { ArchiveWriterRef part; u8 rest[8]; } archiveWriterRef2_{};
    ArchiveWriterRef& archiveWriterRef2 = archiveWriterRef2_.part;
    exe::ArchiveWriterRef_Open(archiveWriterRef, &archiveWriterRef2, 0, kText_condition);
    callVirtual(self->field_3F8.get(), 3, {&archiveWriterRef2});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotTaskPullUp_Slot68), "auto_ai", "BotTaskPullUp_Slot68", GAME_STDCALL(BotTaskPullUp_Slot68)},
    {EXE_ROW(fn::ai::BotTaskConditioned_Tick), "auto_ai", "BotTaskConditioned_Tick", GAME_MEMBER(BotTaskConditioned_Tick)},
    {EXE_ROW(fn::ai::BotTaskTightTurn_Slot68), "auto_ai", "BotTaskTightTurn_Slot68", GAME_MEMBER(BotTaskTightTurn_Slot68)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_UpdateCruiseProfile), "auto_ai", "BotTaskLeaveAlone_UpdateCruiseProfile", GAME_MEMBER(BotTaskLeaveAlone_UpdateCruiseProfile)},
    {EXE_ROW(fn::ai::BotTaskLeaveAlone_Flush), "auto_ai", "BotTaskLeaveAlone_Flush", GAME_MEMBER(BotTaskLeaveAlone_Flush)},
    {EXE_ROW(fn::ai::BotTaskStop_StillValid), "auto_ai", "BotTaskStop_StillValid", GAME_MEMBER(BotTaskStop_StillValid)},
    {EXE_ROW(fn::ai::BotTaskStop_Tick), "auto_ai", "BotTaskStop_Tick", GAME_MEMBER(BotTaskStop_Tick)},
    {EXE_ROW(fn::ai::BSP_BotTaskManeuver_RollCompleted), "auto_ai", "BotTaskManeuver_RollCompleted", GAME_MEMBER(BotTaskManeuver_RollCompleted)},
    {s32(game::exe::fn::ai::BSP_BotTaskBarrelRoll_Tick), "auto_ai", "BotTaskBarrelRoll_Tick", enter_9B9740},
    {EXE_ROW(fn::ai::BotTaskFlikFlak_Tick), "auto_ai", "BotTaskFlikFlak_Tick", GAME_MEMBER(BotTaskFlikFlak_Tick)},
    {EXE_ROW(fn::ai::BotTaskSplitS_Tick), "auto_ai", "BotTaskSplitS_Tick", GAME_MEMBER(BotTaskSplitS_Tick)},
    {EXE_ROW(fn::ai::BSP_BotTaskConditioned_Save), "auto_ai", "BotTaskConditioned_Save", GAME_MEMBER(BotTaskConditioned_Save)},
};
extern "C" const x32::Fn k3a_009B9EA0 = GAME_MEMBER(BotTaskConditioned_Save); extern "C" void k3_009B9EA0(x32::Cpu& c) { k3a_009B9EA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009B9680 = GAME_MEMBER(BotTaskManeuver_RollCompleted); extern "C" void k3_009B9680(x32::Cpu& c) { k3a_009B9680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
