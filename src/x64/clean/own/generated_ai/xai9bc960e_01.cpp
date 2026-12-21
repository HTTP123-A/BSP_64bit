// xai9bc960e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9bc960e_calls.h"
#include "own/weapons/director/state/orders.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9bc960e {
namespace {
// 9BC960
BotStateMoveOnPathCircle* BotStateMoveOnPathCircle_Construct(BotStateMoveOnPathCircle* self, BotApproachMoveOnPath* botApproachMoveOnPath) {
    self->field_4.botApproachMoveOnPath_0.address = addressOf(botApproachMoveOnPath);
    self->field_C = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_8 = 0;
    self->field_0 = kTable_BotStateMoveOnPathCircle;
    s32 value{};
    if (exe::Random_UniformFloatRange(1, 0, 1.0f) >= 0.5f) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_18 = u8(value);
    return self;
}

// 9BC9F0
void BotStateMoveOnPathCircle_DebugDraw(BotStateMoveOnPathCircle* self) {
    auto* botApproachMoveOnPath_0 = self->field_4.botApproachMoveOnPath_0.get();
    DebugDraw debugDraw{};
    debugDraw.field_C = 1.0f;
    debugDraw.field_10 = 1.0f;
    debugDraw.field_14 = 1.0f;
    debugDraw.field_18 = 1.0f;
    auto* child_8 = botApproachMoveOnPath_0->field_8.get();
    callVirtual(botApproachMoveOnPath_0, 0, {&debugDraw});
    exe::DebugDraw_Circle64(&debugDraw, &debugDraw.field_C, child_8->field_268);
}

// 9BCA50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9BCA50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    esp -= 0x1Cu;
    push(c, esi);
    push(c, edi);
    edi = ecx;
    ecx = memory<u32>(edi + 4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax);
    esi = edi + 4;
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0x18);
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx + 0x18);
    ecx = memory<u32>(ecx + 8);
    fpu.push(memory<float>(ecx + 0x18C));
    esp -= 8;
    memory<float>(eax + 0x2B4) = float(fpu.pop());
    memory<u8>(eax + 0x2B0) = u8(0);
    fpu.push(1.0);
    memory<u32>(eax + 0x2D8) = 1;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = esi;
    fpu.push(memory<float>(esp + 0x24));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::planes::BSP_PilotBot_CommandPitchFromAltitude, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0x54);  // PilotBot_CommandPitchFromAltitude
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 8);
    edx = memory<u8>(edi + 0x18);
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    ecx = esp + 0x10;
    push(c, ecx);
    memory<u32>(esp + 0xC) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    push(c, edx);
    push(c, ecx);
    memory<u32>(esp + 0x18) = x0.u[0];
    fpu.push(memory<float>(eax + 0x268));
    eax = esp + 0x14;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_BotApproach_CircleSteer, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0x91);  // BotApproach_CircleSteer
     fpu.drop();
    ecx = memory<u32>(esi);
    ecx = memory<u32>(ecx + 0xC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    enter(c, esp, eax, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xA2);
    if (eax == 0) goto at9BCB13;
    ecx = memory<u32>(esi);
    ecx = memory<u32>(ecx + 0xC);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x114);
    push(c, 1);
    push(c, game::exe::var::ai::followPath);
    enter(c, esp, eax, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xBC);
    ecx = eax;
    enter(c, esp, game::exe::fn::weaponDirector::endCommand, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xC3);  // WeaponDirector_EndCommand
at9BCB13:
    enter(c, esp, game::exe::fn::settings::tuning, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xC8);  // GameTuning_GetSingleton
    fpu.push(memory<float>(eax + 0x670));
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx + 0x1C);
    memory<float>(edx + 0x40) = float(fpu.pop());
    esi = memory<u32>(esi);
    edi = memory<u32>(esi + 0x18);
    esi = memory<u32>(esi + 0x1C);
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::BSP_PilotCommand_GetPitchTargetOrLive, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xE5);  // PilotCommand_GetPitchTargetOrLive
    push(c, ecx);
    ecx = edi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_BotTask_CommandedHeading, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xF0);  // BotTask_CommandedHeading
    push(c, ecx);
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::ai::BSP_Bot_SetDirectionFromHeadingPitch, game::exe::fn::ai::BotStateMoveOnPathCircle_Tick + 0xFB);  // Bot_SetDirectionFromHeadingPitch
    edi = pop(c);
    esi = pop(c);
    esp += 0x1Cu;
    c.esp = esp + 8; return;
}


// 9BCC60
BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStates(BotApproachMoveOnPath* self, Object_14* object) {
    exe::BotApproachMoveOnPath_Construct(self, object->field_50);
    auto* botStateRegistry = &self->field_40;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_54;
    self->table = kTable_BotApproachMoveOnPath;
    botStateRegistry->profileWord00 = kTable_BotApproachMoveOnPath_;
    botStateFollow->botApproachMoveOnPath_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotApproachMoveOnPath__;
    auto* botStateFollow2 = &self->field_6C;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveOnPathCircle_Construct(as<BotStateMoveOnPathCircle>(self->items_104), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_path_path, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_path, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_path, as<BotStateMoveOnPathCircle>(self->items_104));
    return self;
}

// 9BCD50
BotApproachMoveOnPath* BotApproachMoveOnPath_ConstructWithStatesFromStream(BotApproachMoveOnPath* self, Object_15* object, s32 arg2) {
    exe::BotApproachMoveOnPath_ConstructFromStream(self, object->field_50, arg2);
    auto* botStateRegistry = &self->field_40;
    exe::BotStateRegistry_Construct(botStateRegistry);
    auto* botStateFollow = &self->field_54;
    self->table = kTable_BotApproachMoveOnPath;
    botStateRegistry->profileWord00 = kTable_BotApproachMoveOnPath_;
    botStateFollow->botApproachMoveOnPath_4.address = addressOf(self);
    botStateFollow->field_C = 0;
    botStateFollow->field_10 = 0;
    botStateFollow->field_14 = 0;
    botStateFollow->field_8 = 0;
    botStateFollow->field_0 = kTable_BotApproachMoveOnPath__;
    auto* botStateFollow2 = &self->field_6C;
    exe::BotStateFollow_Construct(botStateFollow2, self, 1e+02f);
    exe::BotStateMoveOnPathCircle_Construct(as<BotStateMoveOnPathCircle>(self->items_104), self);
    exe::BotStateRegistry_Add(botStateRegistry, kText_path_path, botStateFollow);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_path, botStateFollow2);
    exe::BotStateRegistry_Add(botStateRegistry, kText_circle_path, as<BotStateMoveOnPathCircle>(self->items_104));
    return self;
}

// 9BCE50
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_9BCE50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_BotTaskMoveOnPath_Construct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    ebx = arg1;
    word18 = esi;
    word1C = edi;
    word20 = 6;
    esi = ecx;
    word24 = ebx;
    word10 = esi;
    enter(c, entry - 0x24, game::exe::fn::ai::BSP_BotTask_ConstructBase, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0x2B);  // BotTask_ConstructBase
    edi = esi + 0x3F8;
    word20 = ebx;
    ecx = edi;
    word4 = 0;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_BotApproachMoveOnPath_ConstructWithStates, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0x41);  // BotApproachMoveOnPath_ConstructWithStates
    fpu.push(1.0);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    part<float>(word20, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(0.0);
    memory<u32>(esi) = game::exe::var::rdata::rdata_D20910;
    memory<u32>(edi) = game::exe::var::rdata::rdata_D20904;
    part<float>(word24, 0) = float(fpu.pop());
    memory<u32>(esi + 0x438) = game::exe::var::rdata::rdata_D20900;
    part<u8>(word4, 0) = u8(u8(ecx));
    memory<u32>(esi + 0x518) = x0.u[0];
    enter(c, entry - 0x24, game::exe::fn::random::between, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0x83);  // Random_UniformFloatRange
    fpu[0] = -fpu[0];
    memory<float>(esi + 0x51C) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x3FC);
    enter(c, entry - 0x1C, game::exe::fn::plane::isLeader, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0x96);  // Unit_IsSquadronFlightLeader
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esi + 0x44C;
    if (!zero) goto at9BCEF6;
    ecx = esi + 0x464;
at9BCEF6:
    memory<u32>(esi + 0x310) = ecx;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 4);
    enter(c, entry - 0x1C, edx, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0xB3);
    word20 = esi;
    ecx = edi;
    enter(c, entry - 0x20, game::exe::fn::ai::BSP_BotApproach_BindToTask, game::exe::fn::ai::BSP_BotTaskMoveOnPath_Construct + 0xBB);  // BotApproach_BindToTask
    ecx = wordC;
    edi = word1C;
    eax = esi;
    esi = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 9BCF70
// where the squadron is on its path, when its first order is to follow one
Object_20* BotApproachMoveOnPath_CommandPathCursor(BotApproachMoveOnPath* self) {
    auto* child_C = self->field_C.get();
    if (!child_C) return nullptr;
    if (::weapons::director::ordersOf(callVirtual<WeaponDirector*>(child_C, 69)).slots[0].order.address != game::exe::var::ai::followPath) return nullptr;
    return exe::WeaponDirector_CommandPathCursor(callVirtual<WeaponDirector*>(self->field_C.get(), 69), 0);
}

// 9BCFB0
s32 BotTaskMoveOnPath_Slot5C() {
    return s32(game::exe::var::data::data_F8A534);
}

// 9BCFC0
s32 BotTaskMoveOnPath_GetCommandClass() {
    return s32(game::exe::var::ai::followPath);
}

// 9BD0B0
s32 BotApproachMoveOnPath_PathEntity(BotApproachMoveOnPath* self) {
    auto* child_C = self->field_C.get();
    if (child_C) {
        auto* result = callVirtual<WeaponDirector*>(child_C, 69);
        if (::weapons::director::ordersOf(result).slots[0].order.address == game::exe::var::ai::followPath) {
            auto* commandPathCursor = exe::WeaponDirector_CommandPathCursor(callVirtual<WeaponDirector*>(self->field_C.get(), 69), 0);
            if (commandPathCursor) {
                auto* child_4 = commandPathCursor->field_4.get();
                if (child_4 && callVirtual<s32>(child_4, 10) != 0) {
                    return exe::PathObject_GetEntity(callVirtual<PathObject*>(commandPathCursor->field_4.get(), 10));
                }
            }
        }
    }
    return 0;
}

// 9BD120
s32 BotTaskMoveOnPath_Stop(BotTaskMoveOnPath* self) {
    const s32 refreshPathLeg = exe::BotApproach_RefreshPathLeg(as<BotApproachMoveOnPath>(self->items_3F8), -1.0f, game::exe::var::nowhere);
    auto* child_310 = self->field_310.get();
    if (!child_310) return refreshPathLeg;
    return callVirtual<s32>(child_310, 2);
}

// 9BD150
// to polish: 2 places without a name
void BotTaskMoveOnPath_StateRule(BotTaskMoveOnPath* self, float dt) {
    const float x_51C = self->field_51C;
    if (!(dt >= x_51C)) {
        self->field_51C = x_51C - dt;
        return;
    }
    self->field_51C = x_51C + self->field_518 - dt;
    const bool isSquadronFlightLeader = exe::Unit_IsSquadronFlightLeader(part<s32>(self->items_3F8, 4));
    auto* object = as<Object_17>(advance(self, 1100));
    if (!isSquadronFlightLeader) object = as<Object_17>(advance(self, 1124));
    auto* child_310 = self->field_310.get();
    if (object != child_310) {
        if (child_310) callVirtual(child_310, 2);
        self->field_310.address = addressOf(object);
        callVirtual(object, 1);
    }
}

// 9BD1D0
void BotTaskMoveOnPath_DebugDraw(BotTaskMoveOnPath* self) {
    exe::function_99B6E0();
    if (!(g_F8A518 & 1)) {
        global<u32>(game::exe::var::data::data_F8A518) |= 1;
        g_F8A508 = 0.0f;
        g_F8A50C = 0.0f;
        g_F8A510 = 1.0f;
        g_F8A514 = 1.0f;
    }
    if (!(g_F8A52C & 1)) {
        global<u32>(game::exe::var::data::data_F8A52C) |= 1;
        g_F8A51C = 1.0f;
        g_F8A520 = 1.0f;
        g_F8A524 = 0.0f;
        g_F8A528 = 1.0f;
    }
    u32 local[3]{};
    exe::DebugDraw_WireSphereMarker(call<DebugDraw*>(u32(at<s32>(pointer<u8>(part<s32>(self->items_3F8, 0)), 0)), as<BotApproachMoveOnPath>(self->items_3F8), {local}), game::exe::var::data::data_F8A51C, 3e+01f, game::exe::var::data::data_F8A508, 1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_BotStateMoveOnPathCircle_Construct), "auto_ai", "BotStateMoveOnPathCircle_Construct", GAME_MEMBER(BotStateMoveOnPathCircle_Construct)},
    {EXE_ROW(fn::ai::BotStateMoveOnPathCircle_DebugDraw), "auto_ai", "BotStateMoveOnPathCircle_DebugDraw", GAME_MEMBER(BotStateMoveOnPathCircle_DebugDraw)},
    {EXE_ROW(fn::ai::BotStateMoveOnPathCircle_Tick), "auto_ai", "BotStateMoveOnPathCircle_Tick", enter_9BCA50},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_ConstructWithStates), "auto_ai", "BotApproachMoveOnPath_ConstructWithStates", GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStates)},
    {EXE_ROW(fn::files::BSP_BotApproachMoveOnPath_ConstructWithStatesFro), "auto_ai", "BotApproachMoveOnPath_ConstructWithStatesFromStream", GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStatesFromStream)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_Construct), "auto_ai", "BotTaskMoveOnPath_Construct", enter_9BCE50},
    {EXE_ROW(fn::ai::BotApproachMoveOnPath_CommandPathCursor), "auto_ai", "BotApproachMoveOnPath_CommandPathCursor", GAME_MEMBER(BotApproachMoveOnPath_CommandPathCursor)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Slot5C), "auto_ai", "BotTaskMoveOnPath_Slot5C", GAME_STDCALL(BotTaskMoveOnPath_Slot5C)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_GetCommandClass), "auto_ai", "BotTaskMoveOnPath_GetCommandClass", GAME_STDCALL(BotTaskMoveOnPath_GetCommandClass)},
    {EXE_ROW(fn::other::BSP_BotApproachMoveOnPath_PathEntity), "auto_ai", "BotApproachMoveOnPath_PathEntity", GAME_MEMBER(BotApproachMoveOnPath_PathEntity)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_Stop), "auto_ai", "BotTaskMoveOnPath_Stop", GAME_MEMBER(BotTaskMoveOnPath_Stop)},
    {EXE_ROW(fn::ai::BSP_BotTaskMoveOnPath_StateRule), "auto_ai", "BotTaskMoveOnPath_StateRule", GAME_MEMBER(BotTaskMoveOnPath_StateRule)},
    {EXE_ROW(fn::ai::BotTaskMoveOnPath_DebugDraw), "auto_ai", "BotTaskMoveOnPath_DebugDraw", GAME_MEMBER(BotTaskMoveOnPath_DebugDraw)},
};
extern "C" const x32::Fn k3a_009BC960 = GAME_MEMBER(BotStateMoveOnPathCircle_Construct); extern "C" void k3_009BC960(x32::Cpu& c) { k3a_009BC960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCC60 = GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStates); extern "C" void k3_009BCC60(x32::Cpu& c) { k3a_009BCC60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCD50 = GAME_MEMBER(BotApproachMoveOnPath_ConstructWithStatesFromStream); extern "C" void k3_009BCD50(x32::Cpu& c) { k3a_009BCD50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BCE50 = enter_9BCE50; extern "C" void k3_009BCE50(x32::Cpu& c) { k3a_009BCE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BD0B0 = GAME_MEMBER(BotApproachMoveOnPath_PathEntity); extern "C" void k3_009BD0B0(x32::Cpu& c) { k3a_009BD0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009BD150 = GAME_MEMBER(BotTaskMoveOnPath_StateRule); extern "C" void k3_009BD150(x32::Cpu& c) { k3a_009BD150(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
