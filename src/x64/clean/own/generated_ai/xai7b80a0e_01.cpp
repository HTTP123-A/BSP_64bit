// xai7b80a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai7b80a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai7b80a0e {
namespace {
// 7B80A0
bool Target_FlagE4SetOrGlobalF874FD(Target* self) {
    if (self->field_E4 == 0 && g_F874FD == 0) return false;
    return true;
}

// 7B8EE0
u8 function_7B8EE0(Object_2* self) {
    return self->field_C40;
}

// 7B9000
void function_7B9000(Object_3* self) {
    self->field_C01 = 2;
}

// 7B96D0
bool Unit_FriendlyInLineOfFire(Unit* self) {
    auto* neighbours = self->neighbours.get();
    if (neighbours && exe::PlaneNeighbours_FriendlyInLineOfFire(neighbours)) return true;
    return false;
}

// 7BCC20
float Plane_FormationWaitValue(Plane* self) {
    if (self->removed != 0 || self->dead != 0 || self->squadron == 0 || self->rank == 0 || !self->pilot) return -1.0f;
    if (call<bool>(u32(self->wheels->field_38), &self->wheels)) return exe::PilotBot_FirstTaskWaitValue(self->pilot);
    return 0.0f;
}

// 7C2610
// to be polished: plain form, because: plain form asked for
void enter_7C2610(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    wordC = esi;
    esi = memory<u32>(ecx + 0x48);
    { const u32 result = u32(esi); zero = result == 0; }
    word8 = x0.u[0];
    if (zero) goto at7C266C;
at7C2629:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x5C);
    word10 = 0x21u;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::other::BSP_Unit_MinKind21ComponentSpeed + 0x24);
    if (u8(eax) == 0) goto at7C2665;
    eax = memory<u32>(esi + 0x3F8);
    eax = memory<u32>(eax + 0x34);
    fpu.push(memory<float>(eax + 0x50));
    eax += 0x50u;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at7C2665;
    { const u32 bits = word4; x0 = {}; x0.u[0] = bits; }
    word8 = x0.u[0];
at7C2665:
    esi = memory<u32>(esi + 0x44);
    if (esi != 0) goto at7C2629;
at7C266C:
    fpu.push(part<float>(word8, 0));
    esi = wordC;
    c.esp = entry + 4; return;
}

// 7ECFD0
s32 PlaneSquadron_GetAiCommandBlock(PlaneSquadron* self) {
    return self->field_348;
}

// 7F1D90
void PlaneSquadron_SelectAvoidZoneLayers(PlaneSquadron* self, float x1, s32 arg2) {
    self->field_350 = exe::AvoidZoneRegistry_SelectLayerBySlope(exe::AvoidZoneRegistry_GetSingleton(self), x1, arg2);
    self->field_34C = exe::AvoidZoneRegistry_SelectLayerBySlope(exe::AvoidZoneRegistry_GetSingleton(0), 1.5f, 1);
}

// 7F2BD0
PilotBotSettings* PilotBotSettings_Init(PilotBotSettings* self) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    const float x_53C = singleton->field_53C;
    self->field_20 = x_53C;
    self->field_18 = x_53C;
    self->field_1C = x_53C;
    self->field_24 = 61.111115f;
    self->field_2F = 0;
    self->field_30 = 0;
    self->field_2D = 0;
    self->field_2E = 0;
    self->field_28 = 255;
    self->field_31 = 1;
    self->field_4 = -1.0f;
    self->field_0 = -1.0f;
    self->field_8 = -1.0f;
    self->field_C = -1.0f;
    self->field_11 = 0;
    self->field_10 = 0;
    self->field_13 = 0;
    self->field_12 = 0;
    auto* singleton2 = exe::GameTuning_GetSingleton(0);
    const float x_5F4 = singleton2->field_5F4;
    self->field_32 = 0;
    self->field_14 = x_5F4;
    self->field_2C = 0;
    return self;
}

// 80E190
void UnitOrderRing_SetWriteSlotParamB(UnitOrderRing* self, float x1) {
    at<float>(self, self->field_97C * 32 + 2108) = x1;
}

// 810DD0
s32 Ship_EnsureAiOwners(SubmarineUnit* self) {
    if (self->field_740 == 0) self->field_740 = exe::ShipAi_AllocateBrain(self);
    if (self->field_744 == 0) self->field_744 = self->field_738->field_38;
    if (!self->field_6DC) {
        auto* allocate2 = as<UnitGunneryAi>(allocate(1368u));
        Object_16* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::UnitGunneryAi_Construct(allocate2);
        }
        self->field_6DC.address = addressOf(construct);
        callVirtual(construct, 1, {&self->field_310});
    }
    return call<s32>(u32(*self->field_38C.get()), &self->field_38C, {self->field_390});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_Target_FlagE4SetOrGlobalF874FD), "auto_ai", "Target_FlagE4SetOrGlobalF874FD", GAME_MEMBER(Target_FlagE4SetOrGlobalF874FD)},
    {EXE_ROW(fn::ai::function_7B8EE0), "auto_ai", "function_7B8EE0", GAME_MEMBER(function_7B8EE0)},
    {EXE_ROW(fn::AI::fn_7B9000), "auto_ai", "function_7B9000", GAME_MEMBER(function_7B9000)},
    {EXE_ROW(fn::other::BSP_Unit_FriendlyInLineOfFire), "auto_ai", "Unit_FriendlyInLineOfFire", GAME_MEMBER(Unit_FriendlyInLineOfFire)},
    {EXE_ROW(fn::planes::waitOfWingman), "auto_ai", "Plane_FormationWaitValue", GAME_MEMBER(Plane_FormationWaitValue)},
    {s32(game::exe::fn::other::BSP_Unit_MinKind21ComponentSpeed), "auto_ai", "Unit_MinKind21ComponentSpeed", enter_7C2610},
    {EXE_ROW(fn::ai::PlaneSquadron_GetAiCommandBlock), "auto_ai", "PlaneSquadron_GetAiCommandBlock", GAME_MEMBER(PlaneSquadron_GetAiCommandBlock)},
    {EXE_ROW(fn::planes::BSP_PlaneSquadron_SelectAvoidZoneLayers), "auto_ai", "PlaneSquadron_SelectAvoidZoneLayers", GAME_MEMBER(PlaneSquadron_SelectAvoidZoneLayers)},
    {EXE_ROW(fn::planes::BSP_PilotBotSettings_Init), "auto_ai", "PilotBotSettings_Init", GAME_MEMBER(PilotBotSettings_Init)},
    {EXE_ROW(fn::other::BSP_UnitOrderRing_SetWriteSlotParamB), "auto_ai", "UnitOrderRing_SetWriteSlotParamB", GAME_MEMBER(UnitOrderRing_SetWriteSlotParamB)},
    {EXE_ROW(fn::ai::Ship_EnsureAiOwners), "auto_ai", "Ship_EnsureAiOwners", GAME_MEMBER(Ship_EnsureAiOwners)},
};
extern "C" const x32::Fn k3a_007B96D0 = GAME_MEMBER(Unit_FriendlyInLineOfFire); extern "C" void k3_007B96D0(x32::Cpu& c) { k3a_007B96D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F1D90 = GAME_MEMBER(PlaneSquadron_SelectAvoidZoneLayers); extern "C" void k3_007F1D90(x32::Cpu& c) { k3a_007F1D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F2BD0 = GAME_MEMBER(PilotBotSettings_Init); extern "C" void k3_007F2BD0(x32::Cpu& c) { k3a_007F2BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B80A0 = GAME_MEMBER(Target_FlagE4SetOrGlobalF874FD); extern "C" void k3_007B80A0(x32::Cpu& c) { k3a_007B80A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9000 = GAME_MEMBER(function_7B9000); extern "C" void k3_007B9000(x32::Cpu& c) { k3a_007B9000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0080E190 = GAME_MEMBER(UnitOrderRing_SetWriteSlotParamB); extern "C" void k3_0080E190(x32::Cpu& c) { k3a_0080E190(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007C2610 = &::game::xai7b80a0e::enter_7C2610; extern "C" void k3_007C2610(x32::Cpu& c) { k3a_007C2610(c); }   // K3 direct target (batch 6: adapter of this module)
