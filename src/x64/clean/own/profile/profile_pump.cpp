#include "own/shared/owners.h"
#include "profile_pump_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka40020e {
namespace {
// A40020
void XenonSystemManager_ResetSignInState(XenonSystemManager* self) {
    s32 value_20 = self->field_20;
    if (value_20 != 0 && self->field_8C != 0) value_20 = call<s32>(u32(value_20), 0);
    if (self->field_3BD == 0) {
        self->field_119 = 0;
        self->field_11C = 1;
        self->field_11A = 0;
    }
    self->field_2F = 0;
    self->field_2D = 0;
    self->field_2E = 0;
    self->field_120 = 0;
    self->field_124 = -1;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_35C = 0;
    self->field_358 = 0;
    const s32 value_368 = self->field_368;
    const s32 value_364 = self->field_364;
    if (value_364 != value_368) {
        const s32 value = self->field_368 - value_368 >> 2;
        const s32 value2 = value * 4;
        value_20 = value2 + value_364;
        if (value > 0) exe::memmove_s(value_364, value2, value_368, value2);
        self->field_368 = value_20;
    }
    self->field_3B0 = 0;
    exe::function_4254B0(value_20, game::exe::var::text::XenonSystemManager_ChangeState_To_d, 0);
    self->field_3B4 = 1;
    self->field_3B8 = 1;
}

// A409F0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_A409F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 20u;
    push(c, esi);
    esi = ecx;
    enter(c, esp, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications, game::exe::fn::network::BSP_XLiveSystem_Pump + 11);  // XenonSystemManager_DrainNotifications
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_PumpSigninUi, game::exe::fn::network::BSP_XLiveSystem_Pump + 18);  // XLiveSystem_PumpSigninUi
    ecx = owners::timer<u32>();
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 32);
    edx = esp + 8;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::network::BSP_XLiveSystem_Pump + 36);
    push(c, 0);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, game::exe::fn::network::BSP_XLiveSystem_Pump + 77);  // XLiveSystem_PumpAchievements
    ecx = owners::timer<u32>();
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 32);
    eax = esp + 8;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::network::BSP_XLiveSystem_Pump + 95);
    fpu.push(double(memory<int64_t>(eax)));
    { const u8 left = memory<u8>(game::exe::var::data::data_E0E3EC), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(double(memory<int64_t>(eax + 8)));
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 4) = float(fpu.pop());
    if (zero) goto atA40A71;
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8ABFC) = x0.u[0];
atA40A71:
    fpu.push(memory<float>(esp + 4));
    memory<u8>(game::exe::var::data::data_E0E3EC) = u8(0);
    fpu[0] = fpu.sub(fpu[0], memory<float>(game::exe::var::data::data_F8ABFC));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atA40ACB;
    setLow(eax, (memory<u32>(esi + 140) != 0) ? 1 : 0);
    if (memory<u8>(esi + 281) == 0) goto atA40AAE;
    if (memory<u32>(esi + 284) != 0) goto atA40AAE;
    setLow(eax, 0);
atA40AAE:
    esi = memory<u32>(esi + 32);
    if (esi == 0) goto atA40ABD;
    if (u8(eax) == 0) goto atA40ABD;
    ecx = 0;
    enter(c, esp, esi, game::exe::fn::network::BSP_XLiveSystem_Pump + 205);
atA40ABD:
    { const u32 bits = memory<u32>(esp + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8ABFC) = x0.u[0];
atA40ACB:
    esi = pop(c);
    esp += 20u;
    c.esp = esp + 4; return;
}

// A410A0
// to polish: 2 places without a name
void OnlineAwards_GrantIfSessionActive(OnlineAwards* self, s32 arg1) {
    s32 local{};
    local = arg1;
    if (at<u8>(&self->items_8C[35], 1) != 0) {
        const s32 value_8C = self->items_8C[36];
        auto* p = &self->items_8C[value_8C];
        if ((self->items_8C[value_8C] == 2 || *p == 1) && at<u8>(&self->items_8C[35], 2) != 0) {
            exe::StlVectorInt_PushBack(&self->field_360, &local);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_XenonSystemManager_ResetSignInState), "auto_network", "XenonSystemManager_ResetSignInState", GAME_MEMBER(XenonSystemManager_ResetSignInState)},
    {EXE_ROW(fn::network::BSP_XLiveSystem_Pump), "auto_network", "XLiveSystem_Pump", enter_A409F0},
    {EXE_ROW(fn::network::BSP_OnlineAwards_GrantIfSessionActive), "auto_network", "OnlineAwards_GrantIfSessionActive", GAME_MEMBER(OnlineAwards_GrantIfSessionActive)},
};
extern "C" const x32::Fn k3a_00A40020 = GAME_MEMBER(XenonSystemManager_ResetSignInState); extern "C" void k3_00A40020(x32::Cpu& c) { k3a_00A40020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A410A0 = GAME_MEMBER(OnlineAwards_GrantIfSessionActive); extern "C" void k3_00A410A0(x32::Cpu& c) { k3a_00A410A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
