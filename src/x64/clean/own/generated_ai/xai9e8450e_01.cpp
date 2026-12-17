// xai9e8450e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9e8450e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9e8450e {
namespace {
// 9E8450
// to polish: 6 places without a name
ShipAi* ShipAi_AttackMoveConstruct(ShipAi* self, s32 arg1) {
    at<s32>(self, 4) = arg1;
    at<s32>(self, 0) = kTable_ShipAi;
    exe::ShipAi_AttackMoveApproachConstruct(advance(self, 8), arg1);
    self->field_14C4 = arg1;
    self->field_14C0 = kTable_ShipAi_;
    self->field_14C8 = 0;
    self->field_14D0 = arg1;
    self->field_14CC = kTable_ShipAi__;
    self->field_14E4 = arg1;
    self->field_14E0 = kTable_ShipAi___;
    auto* shipAi = advance(self, 5364);
    at<s32>(shipAi, 4) = arg1;
    at<s32>(shipAi, 0) = kTable_ShipAi____;
    self->field_14FC = 1.0f;
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_1504 = kText_x;
    self->field_1500 = -uniformFloatRange;
    self->shipAi_1508.address = addressOf(shipAi);
    callVirtual(shipAi, 1 /* body */);
    return self;
}

// 9E8900
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_9E8900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    u32 &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::ShipAi_DebugDrawStateLabel;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word28 = ebx;
    word2C = ebp;
    word30 = esi;
    word34 = edi;
    ebx = 0;
    edi = ecx;
    word24 = edi;
    word20 = ebx;
    word1C = ebx;
    eax = memory<u32>(edi + 0x1508);
    ecx = edi + 8;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (!zero) goto at9E899C;
    word38 = game::exe::var::text::move;  // " move"
    ecx = entry - 0x18;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x4B);  // NativeString_Assign
    part<u8>(word4, 0) = u8(1);
at9E8950:
    esi = word18;
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word14;
    if (zero) goto at9E8977;
    word38 = 1;
    word3C = esi;
    ecx = entry - 0x20;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x68);  // NativeString_Resize
    ebx = word1C;
    word38 = esi;
    word3C = ebp;
    word40 = ebx;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x74);  // _memcpy
at9E8977:
    { const u32 result = u32(ebp); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at9E8A2D;
    word38 = 1;
    esi += 1;
    word3C = esi;
    word40 = ebp;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x90);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x97);  // SizedStoragePool_ReturnBlock
    goto at9E8A2D;
at9E899C:
    edx = edi + 0x14C0;
    if (eax != edx) goto at9E89BB;
    word38 = game::exe::var::text::kamikaze;  // " kamikaze"
    ecx = entry - 0x18;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0xB4);  // NativeString_Assign
    part<u8>(word4, 0) = u8(2);
    goto at9E8950;
at9E89BB:
    ecx = edi + 0x14CC;
    if (eax != ecx) goto at9E89DA;
    word38 = game::exe::var::text::submerged;  // " submerged"
    ecx = entry - 0x18;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0xD3);  // NativeString_Assign
    part<u8>(word4, 0) = u8(3);
    goto at9E89F7;
at9E89DA:
    ecx = edi + 0x14E0;
    if (eax != ecx) goto at9E8A2D;
    word38 = game::exe::var::text::wandering;  // " wandering"
    ecx = entry - 0x18;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0xF2);  // NativeString_Assign
    part<u8>(word4, 0) = u8(4);
at9E89F7:
    edx = entry - 0x18;
    word38 = edx;
    ecx = entry - 0x20;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x105);  // NativeString_Append
    ecx = word14;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at9E8A29;
    eax = word18;
    word38 = 1;
    eax += 1;
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x122);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x129);  // SizedStoragePool_ReturnBlock
at9E8A29:
    ebx = word1C;
at9E8A2D:
    eax = memory<u32>(edi + 4);
    if (memory<u8>(eax + 0xB28) != 0) goto at9E8A9B;
    word38 = game::exe::var::text::target_lost;  // " (target lost)"
    ecx = entry - 0x18;
    enter(c, entry - 0x38, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x147);  // NativeString_Assign
    esi = word18;
    { const u32 result = u32(esi); zero = result == 0; }
    ebp = word14;
    part<u8>(word4, 0) = u8(5);
    if (zero) goto at9E8A7F;
    edi = word20;
    eax = edi;
    ecx = esi + eax;
    word38 = 1;
    word3C = ecx;
    ecx = entry - 0x20;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x16D);  // NativeString_Resize
    ebx = word1C;
    word38 = esi;
    edx = ebx + edi;
    word3C = ebp;
    word40 = edx;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x17C);  // _memcpy
at9E8A7F:
    { const u32 result = u32(ebp); zero = result == 0; }
    part<u8>(word4, 0) = u8(0);
    if (zero) goto at9E8A9B;
    word38 = 1;
    esi += 1;
    word3C = esi;
    word40 = ebp;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x194);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x19B);  // SizedStoragePool_ReturnBlock
at9E8A9B:
    { const u32 result = u32(ebx); zero = result == 0; }
    eax = ebx;
    if (!zero) goto at9E8AA6;
    eax = game::exe::var::data::data_F8A718;
at9E8AA6:
    ebp = arg2;
    edi = arg1;
    word38 = eax;
    eax = memory<u32>(game::exe::var::theGame);
    word3C = game::exe::var::rdata::rdata_CEB484;
    x0.f[0] = float(s32(ebp));
    word40 = x0.u[0];
    x0.f[0] = float(s32(edi));
    word44 = x0.u[0];
    word48 = eax;
    enter(c, entry - 0x48, game::exe::fn::other::BSP_DiagnosticPrintf, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x1D5);  // DiagnosticPrintf
    if ((memory<u8>(game::exe::var::data::data_F8A714) & 1) != 0) goto at9E8B1B;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(game::exe::var::data::data_F8A714) |= 1;
    memory<u32>(game::exe::var::data::data_F8A708) = x1.u[0];
    x1 = {};
    memory<u32>(game::exe::var::data::data_F8A704) = x0.u[0];
    memory<u32>(game::exe::var::data::data_F8A70C) = x1.u[0];
    memory<u32>(game::exe::var::data::data_F8A710) = x0.u[0];
at9E8B1B:
    ecx = word24;
    eax = memory<u32>(ecx + 4);
    { const u32 bits = memory<u32>(eax + 0xB2C); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0xB30); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(eax + 0xB34); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    esi = memory<u32>(eax + 0xAA8);
    if (memory<u8>(esi + 0xC8) != 0) goto at9E8B62;
    ecx = esi;
    enter(c, entry - 0x34, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x262);  // EntityPose_RefreshWorld
at9E8B62:
    edx = memory<u32>(game::exe::var::data::data_F8A704);
    ecx = memory<u32>(game::exe::var::data::data_F8A708);
    eax = (entry - 0x44);
    memory<u32>(eax) = edx;
    edx = memory<u32>(game::exe::var::data::data_F8A70C);
    memory<u32>(eax + 4) = ecx;
    ecx = memory<u32>(game::exe::var::data::data_F8A710);
    memory<u32>(eax + 8) = edx;
    memory<u32>(eax + 0xC) = ecx;
    ecx = esi + 0xFC;
    edx = entry - 0x18;
    enter(c, entry - 0x44, game::exe::fn::render::BSP_DebugDraw_ArrowRgbaFloatsOneColour, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x299);  // DebugDraw_ArrowRgbaFloatsOneColour
    edx = word24;
    ecx = memory<u32>(edx + 0x1508);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    word38 = ebp;
    word3C = edi;
    enter(c, entry - 0x3C, edx, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x2AC);
    { const u32 result = u32(ebx); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at9E8BCF;
    eax = word20;
    word38 = 1;
    eax += 1;
    word3C = eax;
    word40 = ebx;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x2C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ai::ShipAi_DebugDrawStateLabel + 0x2CF);  // SizedStoragePool_ReturnBlock
at9E8BCF:
    ecx = wordC;
    edi = word34;
    esi = word30;
    ebp = word2C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word28;
    c.esp = entry + 0xC; return;
}


// 9E8C10
void ShipAiBrain_Destruct(ShipAiBrain* self) {
    auto* botStateRegistry = &self->field_B5C;
    self->field_0 = kTable_ShipAi_____;
    botStateRegistry->profileWord00 = kTable_ShipAi______;
    self->field_21FC = kTable_Vt00D056D0;
    exe::ShipAiBrain_DestructMembers(advance(self, 8484));
    exe::ShipAiPlanner_Destruct(&self->field_C18);
    self->field_C0C = kTable_Vt00D056D0;
    self->field_C04 = kTable_Vt00D056D0;
    self->field_BE0 = kTable_Vt00D056D0;
    self->field_B8C = 1.9132926e-38f;
    self->field_B80 = 1.9132926e-38f;
    self->field_B70 = kTable_Vt00D056D0;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::ShipAi_DestructBase(self);
}

// 9E8CD0
ShipAiBrain* function_9E8CD0(ShipAi* self, u32 arg1) {
    auto* shipAiBrain = as<ShipAiBrain>(advance(self, -2908));
    exe::ShipAiBrain_Destruct(shipAiBrain);
    if (arg1 & 1) exe::free(shipAiBrain);
    return shipAiBrain;
}

// 9E8D50
void function_9E8D50() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 9EAAD0
void ShipAiSubAttack_DebugText(ShipAiSubAttack* self, s32 arg1, s32 arg2) {
    if (self->field_D4.get() != &self->field_58) {
        const s32 countReadyAftTubes = exe::ShipAiSubAttack_CountReadyAftTubes(self->countdownCc, 0);
        const s32 countReadyForeTubes = exe::ShipAiSubAttack_CountReadyForeTubes(self->countdownCc, 0);
        const s32 nameOrUndefined = exe::BotStateRegistry_NameOrUndefined(&self->field_20, self->field_D4);
        exe::DiagnosticPrintf(g_E188A8, float(arg1), float(arg2), kText_s_d_d, nameOrUndefined, countReadyForeTubes, countReadyAftTubes);
        return;
    }
    const bool yes = self->field_BC > 0.0f;
    const s32 countReadyAftTubes2 = exe::ShipAiSubAttack_CountReadyAftTubes(self->countdownCc, 0);
    const s32 countReadyForeTubes2 = exe::ShipAiSubAttack_CountReadyForeTubes(self->countdownCc, 0);
    const bool yes2 = self->field_90 != 0;
    const bool yes3 = self->field_88 != 0;
    const s32 nameOrUndefined2 = exe::BotStateRegistry_NameOrUndefined(&self->field_20, self->field_D4);
    exe::DiagnosticPrintf(g_E188A8, float(arg1), float(arg2), kText_s_d_d_fwdt_d_close_d_Yturn_d, nameOrUndefined2, countReadyForeTubes2, countReadyAftTubes2, yes3, yes2, yes);
}

// 9EACA0
// to polish: 7 places without a name
ShipAi* ShipAi_ContactTrackConstruct_Provisional(ShipAi* self, float x1, float x2, float x3, s32 arg4, float x5, float x6, s32 arg7) {
    auto* object = &self->field_34;
    object->field_4 = 0.0f;
    object->field_8 = 0.0f;
    object->field_C = 0.0f;
    object->field_14 = 0.0f;
    part<u8>(object->field_10, 0) = 1;
    object->field_0 = 1.929421e-38f;
    auto* object2 = &self->field_4C;
    object2->field_4 = 0.0f;
    object2->field_8 = 0.0f;
    object2->field_C = 0.0f;
    object2->field_14 = 0.0f;
    part<u8>(object2->field_10, 0) = 1;
    object2->field_0 = 1.9043158e-38f;
    at<float>(self, 0) = x1;
    at<float>(self, 12) = x3;
    at<float>(self, 4) = x2 * 0.5f;
    at<float>(self, 8) = x2;
    at<float>(self, 28) = x6;
    part<u8>(self->field_64, 0) = 0;
    at<float>(self, 16) = x5;
    const s32 singleton = exe::GameSettings_GetSingleton(self);
    const float x = u8(arg7) == 0 ? pointer<Object_5>(singleton)->field_180.field_14 : pointer<Object_5>(singleton)->field_1F0;
    at<float>(self, 20) = x + 1.0f;
    if (u8(arg7) == 0) {
        const s32 value_14 = bitsOf(object2->field_14);
        if (value_14 == arg4) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        if (value_14 != 0) exe::Observer_UnregisterPair(value_14, object2);
        object2->field_14 = floatOf(arg4);
        if (arg4 == 0) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
    }
    else {
        const s32 value_142 = bitsOf(object->field_14);
        if (value_142 == arg4) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        if (value_142 != 0) exe::Observer_UnregisterPair(value_142, object);
        object->field_14 = floatOf(arg4);
        if (arg4 == 0) {
            exe::ShipAi_RefreshContactTrack_Provisional(self);
            return self;
        }
        object2 = object;
    }
    exe::Observer_RegisterPair(arg4, object2);
    exe::ShipAi_RefreshContactTrack_Provisional(self);
    return self;
}

// 9EAE20
// to polish: 16 places without a name
void ShipAi_NeighbourNearBoxRefresh(ShipAi* self, u32) {
    const s32 value = at<s32>(self, 20);
    if (value == 0 || pointer<EntityPose>(value)->field_5E != 0) return;
    self->field_34.field_C = callVirtualFloat(pointer<void>(value), 20);
    const float bodyAxisSpeed = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
    float x = 1.5707964f - self->field_34.field_C;
    if (0.0f > x) x += 6.2831855f;
    at<float>(self, 40) = float(std::cos(double(x)));
    at<float>(self, 44) = float(std::sin(double(x)));
    at<float>(self, 48) = at<float>(self, 44);
    self->field_34.field_0 = -0.0f - at<float>(self, 40);
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    const s32 value2 = at<s32>(self, 20);
    float x2 = pointer<Object_5>(singleton)->field_180.field_28 * bodyAxisSpeed;
    const float x3 = pointer<EntityPose>(value2)->field_9C8.field_0 * 0.25f;
    if (x2 > x3) x2 = x3;
    const float x4 = at<float>(self, 40) * x2;
    const float x5 = x2 * at<float>(self, 44);
    if (pointer<EntityPose>(value2)->worldValid == 0) exe::EntityPose_RefreshWorld(value2, singleton);
    const float x6 = pointer<EntityPose>(value2)->field_104 + x5;
    at<float>(self, 32) = pointer<EntityPose>(value2)->field_FC.field_0 + x4;
    at<float>(self, 36) = x6;
    const s32 value3 = at<s32>(self, 20);
    self->field_34.field_4 = pointer<EntityPose>(value3)->field_9C8.field_0 * 0.55f + std::fabs(x2);
    self->field_34.field_8 = pointer<EntityPose>(value3)->field_9C8.field_4 * 0.6f;
}

// 9EAFC0
// to polish: 37 places without a name, long
void ShipAi_NeighbourAvoidBoxRefresh(ShipAi* self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, u32 arg7, s32 arg8, s32 arg9) {
    Geometry& geometry = argumentObject<Geometry>(1);
    Vector2f& vector2f2 = argumentObject<Vector2f>(3);
    Object_18& local = argumentObject<Object_18>(5);
    Math& math3 = argumentObject<Math>(7);
    Object_19 local2{};
    local2.field_0 = floatOf(arg9);
    const s32 value = at<s32>(self, 20);
    if (value == 0 || pointer<EntityPose>(value)->field_5E != 0) {
        self->field_68 = 1;
        self->field_69 = 1;
        return;
    }
    struct { Math part; u8 rest[4]; } math2_{};
    Math& math2 = math2_.part;
    Vector2f vector2f{};
    if (callVirtual<s32>(pointer<void>(value), 8) != 0) {
        exe::CollisionNode_CopyCachedWorldBounds(callVirtual<CollisionNode*>(pointer<void>(at<s32>(self, 20)), 8), &math2, &vector2f);
        self->field_80 = vector2f.field_4;
        self->field_84 = math2.field_4;
    }
    const float x_0 = math3.field_0;
    self->field_69 = part<u8>(local2.field_0, 0) == 0;
    if (self->field_84 > x_0 || math3.field_4 > self->field_80) {
        self->field_68 = 1;
        self->field_34.field_10 = at<float>(self, 32);
        self->field_34.field_14 = at<float>(self, 36);
        self->field_4C.field_14 = 1.0f;
        self->field_4C.field_10 = 1.0f;
        self->field_84 = -1e+03f;
        self->field_80 = -1e+03f;
        return;
    }
    const s32 singleton = exe::GameSettings_GetSingleton(0);
    self->field_4C.field_14 = 1.0f;
    self->field_4C.field_10 = 1.0f;
    self->field_68 = 0;
    Object_6* object = pointer<Object_6>(singleton + 384);
    vector2f.field_0 = at<float>(self, 32) - geometry.field_0;
    vector2f.field_4 = at<float>(self, 36) - geometry.field_4;
    const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(&vector2f);
    local2.field_0 = lengthWithCutoff - self->field_34.field_4;
    const float x_02 = local.field_0;
    local2.field_0 -= x_02;
    math3.field_0 = x_02 * object->field_20.field_4;
    if (local2.field_0 > math3.field_0) {
        vector2f.field_0 = at<float>(self, 32) - geometry.field_0;
        vector2f.field_4 = at<float>(self, 36) - geometry.field_4;
        const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
        const s32 value2 = at<s32>(self, 20);
        math3.field_4 = reciprocalLength;
        const float x_4 = math3.field_4;
        Math math{};
        math.field_0 = x_4 * vector2f.field_0;
        math.field_4 = x_4 * vector2f.field_4;
        auto* result = callVirtual<Vec3*>(pointer<void>(value2), 13, {&vector2f});
        geometry.field_0 = result->x;
        geometry.field_4 = result->z;
        math2.field_0 = vector2f2.field_0 - geometry.field_0;
        math2.field_4 = vector2f2.field_4 - geometry.field_4;
        vector2f.field_0 = exe::Vector2f_LengthWithCutoff(&vector2f2);
        math3.field_4 = math2.field_0 * math.field_0 + math2.field_4 * math.field_4;
        local.field_0 = math3.field_4 + object->field_50;
        if (1.0f > local.field_0) local.field_0 = 1.0f;
        math3.field_0 /= local.field_0;
        math3.field_0 = exe::Math_MaxFloatByRef(&object->field_20, &math3);
        const float x_03 = local2.field_0;
        const float x_04 = local.field_0;
        local2.field_0 = x_03 / x_04;
        const float x_05 = math3.field_0;
        math3.field_0 = local2.field_0 - x_05;
        local2.field_0 = x_03 - x_04 * x_05;
        if (math3.field_0 > 0.0f && local2.field_0 > 0.0f) {
            math3.field_4 = exe::UnitController_GetBodyAxisSpeed(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
            math3.field_4 = math3.field_4 * math3.field_0 * object->field_3C;
            geometry.field_0 = math3.field_4;
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            if (geometry.field_0 > 1.0f) {
                const float referenceSpeed = exe::UnitInstance_GetReferenceSpeed(at<s32>(self, 20));
                UnitController* unitController = pointer<UnitController>(at<s32>(pointer<u8>(at<s32>(self, 20)), 4120));
                math.field_0 = referenceSpeed * 0.05f;
                vector2f2.field_0 = exe::UnitController_GetBodyAxisSpeed(unitController);
                const float x_42 = self->field_34.field_4;
                math2.field_0 = floatOf(bitsOf(vector2f2.field_0) & 0x7FFFFFFFu);
                vector2f2.field_0 = x_42;
                const float maxFloatByRef = exe::Math_MaxFloatByRef(&math2, &math);
                math2.field_0 = maxFloatByRef / vector2f2.field_0 * object->field_40;
                const float minFloatByRef = exe::Math_MinFloatByRef(&object->field_44, &math2);
                math2.field_0 = 1.0f - minFloatByRef * math3.field_0;
                const float x_06 = math2.field_0;
                if (0.0f >= x_06) {
                    self->field_4C.field_14 = 1.0f;
                    self->field_4C.field_10 = 1.0f;
                    self->field_68 = 1;
                }
                else {
                    math2.field_0 = 1.0f;
                    self->field_4C.field_10 = x_06 * vector2f2.field_0;
                    vector2f2.field_0 = x_06 * 6.0f;
                    const float minFloatByRef2 = exe::Math_MinFloatByRef(&math2, &vector2f2);
                    const s32 value3 = at<s32>(self, 20);
                    self->field_4C.field_14 = minFloatByRef2 * self->field_34.field_8;
                    local2.field_0 = object->field_2C * local2.field_0;
                    const float maxFloatByRef2 = exe::Math_MaxFloatByRef(value3 + 2504, &object->field_30);
                    vector2f2.field_0 = maxFloatByRef2 * object->field_30.field_4;
                    float x_07 = local2.field_0;
                    float x_08{};
                    if (x_07 > vector2f2.field_0) {
                        x_08 = vector2f2.field_0;
                        local2.field_0 = x_08;
                        x_07 = local2.field_0;
                    }
                    else {
                        x_08 = local2.field_0;
                    }
                    const float x_09 = local.field_0;
                    const float x_010 = vector2f.field_0;
                    if (x_010 > x_09) {
                        local2.field_0 = x_07 * (x_010 / x_09 + 1.0f) * 0.5f;
                        x_08 = local2.field_0;
                        x_07 = local2.field_0;
                    }
                    const float x_011 = geometry.field_0;
                    if (x_011 > x_07) {
                        geometry.field_0 = x_08;
                        math3.field_0 = x_07 / x_011 * math3.field_0;
                        if (math3.field_4 > 0.0f) {
                            math3.field_4 = x_08;
                        }
                        else {
                            math3.field_4 = -0.0f - x_08;
                        }
                    }
                    if (geometry.field_0 > 0.1f) {
                        local2.field_0 = 1.5707964f;
                        local.field_0 = -1.5707964f;
                        const float currentCommandYawRate = exe::UnitInstance_GetCurrentCommandYawRate(value3);
                        math3.field_0 = -currentCommandYawRate * math3.field_0;
                        local2.field_0 = exe::Math_ClampFloatByRef(&math3, &local, &local2);
                        const float x_012 = local2.field_0;
                        math3.field_0 = x_012;
                        math3.field_0 = floatOf(bitsOf(math3.field_0) & 0x7FFFFFFFu);
                        if (0.05235988f > math3.field_0) {
                            const float x_43 = math3.field_4;
                            geometry.field_0 = at<float>(self, 40) * x_43;
                            geometry.field_4 = x_43 * at<float>(self, 44);
                            vector2f2.field_0 = geometry.field_0 + at<float>(self, 32);
                            vector2f2.field_4 = at<float>(self, 36) + geometry.field_4;
                            self->field_34.field_10 = vector2f2.field_0;
                            self->field_34.field_14 = vector2f2.field_4;
                            self->field_4C.field_0 = at<float>(self, 40);
                            self->field_4C.field_4 = at<float>(self, 44);
                            self->field_4C.field_8 = at<float>(self, 48);
                            self->field_4C.field_C = self->field_34.field_0;
                            return;
                        }
                        math3.field_0 = exe::Math_AddWrappedAngle(self->field_34.field_C, x_012);
                        const float x_013 = math3.field_0;
                        self->field_64 = x_013;
                        auto* headingToDirection = exe::Geometry_HeadingToDirection(&geometry, x_013);
                        self->field_4C.field_0 = headingToDirection->field_0;
                        self->field_4C.field_4 = headingToDirection->field_4;
                        self->field_4C.field_C = -0.0f - self->field_4C.field_0;
                        self->field_4C.field_8 = self->field_4C.field_4;
                        const float x_44 = math3.field_4;
                        geometry.field_0 = at<float>(self, 32);
                        const float x_014 = local2.field_0;
                        geometry.field_4 = at<float>(self, 36);
                        local2.field_0 = x_44 / x_014;
                        local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                        const float x_015 = local2.field_0;
                        vector2f2.field_0 = at<float>(self, 48) * x_015;
                        vector2f2.field_4 = self->field_34.field_0 * x_015;
                        float x{};
                        if (x_44 * x_014 > 0.0f) {
                            geometry.field_0 = vector2f2.field_0 + geometry.field_0;
                            geometry.field_4 = vector2f2.field_4 + geometry.field_4;
                            vector2f2.field_0 = x_015 * self->field_4C.field_8;
                            vector2f2.field_4 = x_015 * self->field_4C.field_C;
                            vector2f.field_0 = geometry.field_0 - vector2f2.field_0;
                            x = geometry.field_4 - vector2f2.field_4;
                        }
                        else {
                            geometry.field_0 -= vector2f2.field_0;
                            geometry.field_4 -= vector2f2.field_4;
                            vector2f2.field_0 = x_015 * self->field_4C.field_8;
                            vector2f2.field_4 = x_015 * self->field_4C.field_C;
                            vector2f.field_0 = vector2f2.field_0 + geometry.field_0;
                            x = vector2f2.field_4 + geometry.field_4;
                        }
                        vector2f.field_4 = x;
                        self->field_34.field_10 = vector2f.field_0;
                        self->field_34.field_14 = vector2f.field_4;
                        return;
                    }
                }
            }
        }
    }
    self->field_34.field_10 = at<float>(self, 32);
    self->field_34.field_14 = at<float>(self, 36);
    self->field_4C.field_0 = at<float>(self, 40);
    self->field_4C.field_4 = at<float>(self, 44);
    self->field_4C.field_8 = at<float>(self, 48);
    self->field_4C.field_C = self->field_34.field_0;
    self->field_4C.field_10 = self->field_34.field_4;
    self->field_4C.field_14 = self->field_34.field_8;
    self->field_64 = self->field_34.field_C;
}

// 9EB660
// to polish: 75 places without a name, block left with break, long
void ShipAi_ScanObstacleSector(ShipAi* self, Object_23* object) {
    const s32 value = at<u8>(self, 20);
    Object_25 local{};
    local.field_2 = 0;
    float x_1D8{};
    if (value == 0) {
        x_1D8 = 0.0f;
    }
    else {
        const s32 singleton = exe::GameSettings_GetSingleton(self);
        x_1D8 = pointer<Object_5>(singleton)->field_1D8;
    }
    Object_26 local2{};
    Object_27 local3{};
    Vector2f vector2f{};
    Object_26 local4{};
    Object_28 local5{};
    bool leave{};
    s32 value_0{};
    Object_24* object2{};
    do {
        vector2f.field_8 = x_1D8;
        at<u8>(self, 20) = 0;
        at<s32>(self, 36) = 0;
        leave = false;
        if (0.0f > at<float>(self, 4)) {
            const s32 value2 = at<u8>(self, 0);
            const float x_0 = object->field_184.field_0;
            vector2f.field_0 = at<float>(self, 16);
            object2 = &object->field_184;
            local3.field_0 = x_0;
            local3.field_4 = object2->field_4;
            float x{};
            float x_1B0{};
            if (value2 == 0) {
                const float x_02 = vector2f.field_0;
                const float x2 = -0.0f - object->field_1AC;
                x_1B0 = -0.0f - object->field_1B0;
                local5.field_0 = object->field_19C * x_02;
                local5.field_4 = x_02 * object->field_1A0;
                const float x3 = local3.field_0 - local5.field_0;
                local5.field_0 = x2;
                local3.field_0 = x3;
                x = local3.field_4 - local5.field_4;
            }
            else {
                const float x_03 = vector2f.field_0;
                const float x_1AC = object->field_1AC;
                local5.field_0 = x_03 * object->field_19C;
                local5.field_4 = x_03 * object->field_1A0;
                const float x_04 = local5.field_0;
                local5.field_0 = x_1AC;
                x_1B0 = object->field_1B0;
                local3.field_0 = x_04 + local3.field_0;
                x = local5.field_4 + local3.field_4;
            }
            const s32 value3 = at<s32>(&object->field_608, 1076);
            local3.field_4 = x;
            const float x4 = at<float>(self, 8);
            local5.field_4 = x_1B0;
            local.field_4 = x4 + vector2f.field_8;
            const float x_4 = local3.field_4;
            const float x_05 = local3.field_0;
            const float x_42 = local5.field_4;
            const float x_06 = local5.field_0;
            if (value3 != 0) {
                const s32 value4 = at<u8>(&object->field_608, 1052);
                vector2f.field_0 = at<float>(self, 12);
                const float x_07 = vector2f.field_0;
                local4.field_0 = x_07 * x_06;
                local4.field_4 = x_07 * x_42;
                local2.field_0 = local4.field_0 + x_05;
                local2.field_4 = local4.field_4 + x_4;
                const float x_43 = local.field_4;
                local4.field_0 = x_06 * x_43;
                local4.field_4 = x_42 * x_43;
                vector2f.field_0 = x_05 + local4.field_0;
                vector2f.field_4 = x_4 + local4.field_4;
                if (value4 != 0 && exe::AvoidZoneSegmentList_NearestHit(advance(&object->field_608, 1076), &local2, &vector2f, &local4) != 0) {
                    local.field_2 = 1;
                    vector2f.field_0 = local4.field_0 - local3.field_0;
                    vector2f.field_4 = local4.field_4 - local3.field_4;
                    local.field_4 = exe::Vector2f_LengthWithCutoff(&vector2f);
                }
            }
            const s32 value_604 = object->field_604;
            vector2f.field_0 = at<float>(self, 12);
            const float x_08 = vector2f.field_0;
            local4.field_0 = x_08 * local5.field_0;
            local4.field_4 = x_08 * local5.field_4;
            local2.field_0 = local4.field_0 + local3.field_0;
            local2.field_4 = local4.field_4 + local3.field_4;
            if (value_604 > 0) {
                vector2f.field_0 = floatOf(addressOf(&object->field_608));
                value_0 = 0;
                s32 value5 = -1;
                bool leave2 = false;
                do {
                    const s32 value6 = at<s32>(pointer<u8>(bitsOf(vector2f.field_0)), 0);
                    const float x_44 = local.field_4;
                    if (exe::ShipAi_ObstacleNodePointInAvoidBox(value6, &local2)) {
                        leave2 = true;
                        break;
                    }
                    if (!exe::ShipAi_ObstacleNodePointInNearBox(value6, object2) && exe::ShipAi_ObstacleNodeClipRay(value6, &local3, &local5, &local.field_4)) {
                        if (local.field_4 > at<float>(self, 12)) {
                            value5 = value_0;
                        }
                        else {
                            local.field_4 = x_44;
                        }
                    }
                    vector2f.field_0 = floatOf(s32(bitsOf(vector2f.field_0)) + 4);
                    ++value_0;
                } while (value_0 < object->field_604);
                if (leave2) {
                    local.field_3 = 0;
                    if (value_0 >= 0) break;
                    leave = true;
                    break;
                }
                value_0 = value5;
                local.field_3 = 0;
                if (value_0 >= 0) break;
                leave = true;
                break;
            }
        }
        else {
            vector2f.field_0 = callVirtualFloat(object->field_3FC.get(), 20);
            local2.field_0 = exe::Math_SubtractWrappedAngle(vector2f.field_0, 0x3fc90fdb);
            local3.field_0 = exe::Math_AddWrappedAngle(vector2f.field_0, 0x3fc90fdb);
            vector2f.field_0 = at<float>(self, 4);
            const float x_09 = vector2f.field_0;
            float x_010 = x_09 + x_09;
            vector2f.field_0 = at<float>(self, 8) + vector2f.field_8;
            if (x_010 > vector2f.field_0) x_010 = vector2f.field_0;
            const s32 value7 = at<u8>(self, 0);
            const float x5 = at<float>(self, 16);
            object2 = &object->field_184;
            vector2f.field_0 = x5;
            const float x_011 = vector2f.field_0;
            s32 value_02{};
            float x6{};
            if (value7 == 0) {
                float subtractWrappedAngle{};
                if (x5 >= 0.0f) {
                    value_02 = bitsOf(local2.field_0);
                    local4.field_0 = x_011 * object->field_1A4;
                    local4.field_4 = x_011 * object->field_1A8;
                    vector2f.field_0 = object2->field_0 + local4.field_0;
                    vector2f.field_4 = object2->field_4 + local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x5 + x_09;
                    const float x_012 = vector2f.field_0;
                    vector2f.field_0 = x_012 * object->field_1A4;
                    vector2f.field_4 = x_012 * object->field_1A8;
                    local3.field_0 = vector2f.field_0 + object2->field_0;
                    local3.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local3.field_0;
                    local5.field_4 = local3.field_4;
                    vector2f.field_0 = -at<float>(self, 12) / x_09;
                    local3.field_0 = x_010 / x_09;
                    subtractWrappedAngle = exe::Math_SubtractWrappedAngle(local2.field_0, local3.field_0);
                }
                else {
                    value_02 = bitsOf(local3.field_0);
                    local4.field_0 = x_011 * object->field_19C;
                    local4.field_4 = x_011 * object->field_1A0;
                    vector2f.field_0 = object2->field_0 - local4.field_0;
                    vector2f.field_4 = object2->field_4 - local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x_09 - x5;
                    const float x_013 = vector2f.field_0;
                    vector2f.field_0 = x_013 * object->field_19C;
                    vector2f.field_4 = x_013 * object->field_1A0;
                    local2.field_0 = vector2f.field_0 + object2->field_0;
                    local2.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local2.field_0;
                    local5.field_4 = local2.field_4;
                    vector2f.field_0 = at<float>(self, 12) / x_09;
                    local2.field_0 = x_010 / x_09;
                    subtractWrappedAngle = exe::Math_AddWrappedAngle(local3.field_0, local2.field_0);
                }
                local.field_4 = subtractWrappedAngle;
                local3.field_0 = at<float>(self, 12);
                const float x_014 = local3.field_0;
                local3.field_0 = x_014 * object->field_1AC;
                local3.field_4 = x_014 * object->field_1B0;
                local4.field_0 -= local3.field_0;
                x6 = local4.field_4 - local3.field_4;
            }
            else {
                float subtractWrappedAngle2{};
                if (x5 >= 0.0f) {
                    value_02 = bitsOf(local3.field_0);
                    local4.field_0 = x_011 * object->field_19C;
                    local4.field_4 = x_011 * object->field_1A0;
                    vector2f.field_0 = object2->field_0 + local4.field_0;
                    vector2f.field_4 = object2->field_4 + local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x5 + x_09;
                    const float x_015 = vector2f.field_0;
                    vector2f.field_0 = object->field_19C * x_015;
                    vector2f.field_4 = x_015 * object->field_1A0;
                    local2.field_0 = vector2f.field_0 + object2->field_0;
                    local2.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local2.field_0;
                    local5.field_4 = local2.field_4;
                    vector2f.field_0 = -at<float>(self, 12) / x_09;
                    local2.field_0 = x_010 / x_09;
                    subtractWrappedAngle2 = exe::Math_SubtractWrappedAngle(local3.field_0, local2.field_0);
                }
                else {
                    value_02 = bitsOf(local2.field_0);
                    local4.field_0 = x_011 * object->field_1A4;
                    local4.field_4 = x_011 * object->field_1A8;
                    vector2f.field_0 = object2->field_0 - local4.field_0;
                    vector2f.field_4 = object2->field_4 - local4.field_4;
                    local4.field_0 = vector2f.field_0;
                    local4.field_4 = vector2f.field_4;
                    vector2f.field_0 = x_09 - x5;
                    const float x_016 = vector2f.field_0;
                    vector2f.field_0 = x_016 * object->field_1A4;
                    vector2f.field_4 = x_016 * object->field_1A8;
                    local3.field_0 = vector2f.field_0 + object2->field_0;
                    local3.field_4 = object2->field_4 + vector2f.field_4;
                    local5.field_0 = local3.field_0;
                    local5.field_4 = local3.field_4;
                    vector2f.field_0 = at<float>(self, 12) / x_09;
                    local3.field_0 = x_010 / x_09;
                    subtractWrappedAngle2 = exe::Math_AddWrappedAngle(local2.field_0, local3.field_0);
                }
                local.field_4 = subtractWrappedAngle2;
                local3.field_0 = at<float>(self, 12);
                const float x_017 = local3.field_0;
                local3.field_0 = x_017 * object->field_1AC;
                local3.field_4 = x_017 * object->field_1B0;
                local4.field_0 = local3.field_0 + local4.field_0;
                x6 = local3.field_4 + local4.field_4;
            }
            const s32 value8 = at<s32>(&object->field_608, 1076);
            local4.field_4 = x6;
            if (value8 != 0) {
                const float addWrappedAngle = exe::Math_AddWrappedAngle(value_02, vector2f.field_0);
                const s32 value9 = at<u8>(&object->field_608, 1052);
                vector2f.field_0 = addWrappedAngle;
                local3.field_0 = at<float>(self, 4);
                if (value9 != 0 && exe::AvoidZone_ClipSelectedArc(advance(&object->field_608, 1076), &local5, local3.field_0, vector2f.field_0, &local.field_4) != 0) {
                    local.field_2 = 1;
                }
            }
            const s32 value_6042 = object->field_604;
            vector2f.field_0 = 0.0f;
            if (value_6042 > 0) {
                local3.field_0 = floatOf(addressOf(&object->field_608));
                value_0 = -1;
                bool leave3 = false;
                s32 value10{};
                s32 value_6043{};
                do {
                    const s32 value11 = at<s32>(pointer<u8>(bitsOf(local3.field_0)), 0);
                    const s32 value12 = at<s32>(pointer<ShipAi>(value11), 20);
                    const float x_45 = local.field_4;
                    if (value12 != 0 && pointer<EntityPose>(value12)->field_5E == 0) {
                        if (exe::ShipAi_ObstacleNodePointInAvoidBox(value11, &local4)) {
                            leave3 = true;
                            break;
                        }
                        if (exe::ShipAi_ObstacleNodeClipArc(value11, &local5, at<s32>(self, 4), value_02, &local.field_4)) {
                            local2.field_0 = exe::Math_SubtractWrappedAngle(local.field_4, value_02);
                            local2.field_0 = floatOf(bitsOf(local2.field_0) & 0x7FFFFFFFu);
                            local2.field_0 = local2.field_0 * at<float>(self, 4);
                            if (local2.field_0 > at<float>(self, 12)) {
                                value_0 = bitsOf(vector2f.field_0);
                            }
                            else {
                                local.field_4 = x_45;
                            }
                        }
                    }
                    local3.field_0 = floatOf(s32(bitsOf(local3.field_0)) + 4);
                    value10 = s32(bitsOf(vector2f.field_0)) + 1;
                    value_6043 = object->field_604;
                    vector2f.field_0 = floatOf(value10);
                } while (value10 < value_6043);
                if (!leave3) {
                    local.field_3 = 0;
                    if (value_0 >= 0) break;
                    leave = true;
                    break;
                }
                value_0 = bitsOf(vector2f.field_0);
                local.field_3 = 0;
                if (value_0 >= 0) break;
                leave = true;
                break;
            }
        }
        value_0 = -1;
        local.field_3 = 0;
        if (value_0 < 0) leave = true;
    } while (false);
    do {
        float x_8{};
        if (!leave) {
            at<u8>(self, 20) = 1;
            const s32 value13 = at<s32>(&object->field_608, value_0 * 4);
            vector2f.field_0 = floatOf(value13);
            at<s32>(self, 36) = value13;
            const s32 singleton2 = exe::GameSettings_GetSingleton(0);
            const s32 value_03 = bitsOf(vector2f.field_0);
            vector2f.field_8 = pointer<Object_5>(singleton2)->field_180.field_14 + 1.0f;
            if (vector2f.field_8 > pointer<ShipAi>(value_03)->field_78) pointer<ShipAi>(value_03)->field_78 = vector2f.field_8;
            vector2f.field_8 = callVirtualFloat(object->field_3FC.get(), 20);
            if (at<u8>(self, 0) == 0) vector2f.field_8 = exe::Math_AddWrappedAngle(vector2f.field_8, 0x40490fdb);
            const s32 value14 = at<s32>(&object->field_608, value_0 * 4);
            auto* result = exe::ShipAi_ObstacleNodeChoosePassingSide(value14, &local5, object2, vector2f.field_8, pointer<ShipAi>(value14)->field_88, &local.field_3);
            at<float>(self, 24) = result->field_0;
            const s32 value_3 = local.field_3;
            at<float>(self, 28) = result->field_4;
            at<s32>(self, 40) = (value_3 != 0) + 1;
            vector2f.field_8 = at<float>(self, 28) - object2->field_4;
            const float x_82 = vector2f.field_8;
            vector2f.field_8 = at<float>(self, 24) - object2->field_0;
            vector2f.field_8 = float(std::atan2(double(x_82), double(vector2f.field_8)));
            vector2f.field_8 = 1.5707964f - vector2f.field_8;
            const float x_83 = vector2f.field_8;
            if (0.0f > x_83) {
                vector2f.field_8 = x_83 + 6.2831855f;
                x_8 = vector2f.field_8;
            }
            else {
                x_8 = vector2f.field_8;
            }
        }
        else {
            if (local.field_2 == 0) break;
            at<u8>(self, 20) = 1;
            local2.field_0 = callVirtualFloat(object->field_3FC.get(), 20);
            if (at<u8>(self, 0) == 0) local2.field_0 = exe::Math_AddWrappedAngle(local2.field_0, 0x40490fdb);
            local5.field_28 = at<s32>(&object->field_608, 1072);
            vector2f.field_0 = 1.5707964f - local2.field_0;
            const float x_018 = vector2f.field_0;
            if (0.0f > x_018) vector2f.field_0 = x_018 + 6.2831855f;
            local3.field_0 = float(std::cos(double(vector2f.field_0)));
            const float x7 = at<float>(self, 8) + vector2f.field_8;
            local5.field_10 = local3.field_0;
            local5.field_14 = float(std::sin(double(vector2f.field_0)));
            const float x_019 = object2->field_0;
            local5.field_20 = x7;
            local5.field_8 = x_019;
            local5.field_C = object2->field_4;
            local5.field_1C = 5.0f;
            local5.field_18 = 5.0f;
            if (exe::ShipAiAvoidZoneSearcher_FreeBearing(advance(&object->field_608, 1052), &local5.field_8)) {
                const float x8 = 1.5707964f - local5.field_24;
                at<float>(self, 32) = local5.field_24;
                vector2f.field_8 = x8;
                const float x_84 = vector2f.field_8;
                if (0.0f > x_84) vector2f.field_8 = x_84 + 6.2831855f;
                vector2f.field_0 = float(std::cos(double(vector2f.field_8)));
                local5.field_0 = vector2f.field_0;
                local3.field_0 = float(std::sin(double(vector2f.field_8)));
                const float x_20 = local5.field_20;
                local5.field_0 *= x_20;
                local5.field_4 = x_20 * local3.field_0;
                local4.field_0 = local5.field_0 + local5.field_8;
                local4.field_4 = local5.field_4 + local5.field_C;
                at<float>(self, 24) = local4.field_0;
                at<float>(self, 28) = local4.field_4;
                break;
            }
            x_8 = local2.field_0;
            const float x_202 = local5.field_20;
            local5.field_0 = local5.field_10 * x_202;
            local5.field_4 = x_202 * local5.field_14;
            local4.field_0 = local5.field_0 + local5.field_8;
            local4.field_4 = local5.field_4 + local5.field_C;
            at<float>(self, 24) = local4.field_0;
            at<float>(self, 28) = local4.field_4;
        }
        at<float>(self, 32) = x_8;
    } while (false);
    if (at<u8>(self, 20) == 0) return;
    local5.field_0 = at<float>(self, 24) - object2->field_0;
    local5.field_4 = at<float>(self, 28) - object2->field_4;
    const float x_020 = local5.field_0;
    const float x_46 = local5.field_4;
    vector2f.field_8 = x_020 * x_020 + x_46 * x_46;
    const float x_85 = vector2f.field_8;
    if (x_85 > 1e-10) {
        vector2f.field_8 = std::sqrt(x_85);
        vector2f.field_8 = vector2f.field_8;
    }
    else {
        vector2f.field_8 = 0.0f;
    }
    vector2f.field_8 = exe::Math_InterpolateClamped(1e+01f, 0, 1.5e+02f, 0x3e0efa35, vector2f.field_8);
    const s32 value_8 = bitsOf(vector2f.field_8);
    const s32 value15 = at<s32>(self, 32);
    if (local.field_3 == 0) {
        at<float>(self, 32) = exe::Math_SubtractWrappedAngle(value15, value_8);
        return;
    }
    at<float>(self, 32) = exe::Math_AddWrappedAngle(value15, value_8);
}

// 9EC280
float ShipAiPathSearch_CostGraph(ShipAiPathSearch* self, float x1) {
    const s32 value_30 = self->field_30;
    auto* math = as<Math>(&self->field_4C.field_4);
    auto* math2 = &self->field_4C;
    self->shipAiPathSearch_4.address = 0;
    math->field_0 = 0.0f;
    math2->field_0 = 0.0f;
    if (value_30 != 0) {
        self->field_3C = 3.4028235e+38f;
        return 3.4028235e+38f;
    }
    Geometry geometry{};
    if (self->field_45 != 0) {
        auto* shipAiPathSearch_20 = self->shipAiPathSearch_20.get();
        if (shipAiPathSearch_20 && 1e+01f > self->field_34) {
            const float x_48 = self->field_48;
            shipAiPathSearch_20->field_45 = 1;
            shipAiPathSearch_20->field_48 = x_48;
        }
        auto* shipAiPathSearch_24 = self->shipAiPathSearch_24.get();
        if (shipAiPathSearch_24 && 1e+01f > self->field_38) {
            const float x_482 = self->field_48;
            shipAiPathSearch_24->field_45 = 1;
            shipAiPathSearch_24->field_48 = x_482;
        }
        const s32 singleton = exe::GameSettings_GetSingleton(self);
        const s32 value_6F0 = pointer<Object_5>(singleton)->field_6F0;
        const s32 singleton2 = exe::GameSettings_GetSingleton(0);
        const s32 value_6F4 = pointer<Object_5>(singleton2)->field_6F4;
        const s32 singleton3 = exe::GameSettings_GetSingleton(0);
        auto* shipAiPathSearch_202 = self->shipAiPathSearch_20.get();
        const s32 value_6F8 = pointer<Object_5>(singleton3)->field_6F8;
        if (shipAiPathSearch_202 && shipAiPathSearch_202->field_45 == 0) {
            geometry.field_0 = shipAiPathSearch_202->field_18 - self->field_18;
            geometry.field_4 = floatOf(shipAiPathSearch_202->field_1C) - floatOf(self->field_1C);
            const s32 value_48 = bitsOf(self->field_48);
            geometry.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&geometry), value_48);
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            math2->field_0 = exe::Math_InterpolateClamped(value_6F0, 0, value_6F4, value_6F8, geometry.field_0);
        }
        auto* shipAiPathSearch_242 = self->shipAiPathSearch_24.get();
        if (shipAiPathSearch_242 && shipAiPathSearch_242->field_45 == 0) {
            auto* shipAiPathSearch_203 = self->shipAiPathSearch_20.get();
            geometry.field_0 = shipAiPathSearch_203->field_18 - self->field_18;
            geometry.field_4 = floatOf(shipAiPathSearch_203->field_1C) - floatOf(self->field_1C);
            const s32 value_482 = bitsOf(self->field_48);
            geometry.field_0 = exe::Math_SubtractWrappedAngle(exe::Geometry_HeadingAngle(&geometry), value_482);
            geometry.field_0 = floatOf(bitsOf(geometry.field_0) & 0x7FFFFFFFu);
            math->field_0 = exe::Math_InterpolateClamped(value_6F0, 0, value_6F4, value_6F8, geometry.field_0);
        }
    }
    auto* shipAiPathSearch_204 = self->shipAiPathSearch_20.get();
    if (!shipAiPathSearch_204) {
        auto* shipAiPathSearch_243 = self->shipAiPathSearch_24.get();
        if (!shipAiPathSearch_243) {
            self->field_3C = 0.0f;
            self->field_38 = 0.0f;
            self->field_34 = 0.0f;
            self->field_45 = addressOf(shipAiPathSearch_243);
            self->shipAiPathSearch_4.address = addressOf(shipAiPathSearch_243);
            return self->field_3C;
        }
        const float costGraph = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_243, x1);
        const float x = costGraph + self->field_38;
        self->field_3C = x;
        geometry.field_0 = x * 0.2f;
        const float minFloatByRef = exe::Math_MinFloatByRef(math, &geometry);
        auto* shipAiPathSearch_244 = self->shipAiPathSearch_24.get();
        geometry.field_0 = minFloatByRef;
        const float x_0 = geometry.field_0;
        const s32 value = s8(self->field_14);
        math->field_0 = x_0;
        geometry.field_0 = x_0 + x;
        const float x_02 = geometry.field_0;
        self->field_3C = x_02;
        if (value * s8(shipAiPathSearch_244->field_14) >= 0) {
            self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
            return self->field_3C;
        }
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
        self->field_3C = x_02 + x1;
        return self->field_3C;
    }
    if (!self->shipAiPathSearch_24) {
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0xFFFFFFFF));
        const float costGraph2 = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_204, x1);
        geometry.field_0 = costGraph2 + self->field_34;
        const float x_03 = geometry.field_0;
        self->field_3C = x_03;
        geometry.field_0 = x_03 * 0.2f;
        const float minFloatByRef2 = exe::Math_MinFloatByRef(math2, &geometry);
        auto* shipAiPathSearch_205 = self->shipAiPathSearch_20.get();
        geometry.field_0 = minFloatByRef2;
        const float x_04 = geometry.field_0;
        const s32 value2 = s8(self->field_14);
        math2->field_0 = x_04;
        geometry.field_0 = x_04 + self->field_3C;
        const float x_05 = geometry.field_0;
        self->field_3C = x_05;
        if (s8(shipAiPathSearch_205->field_14) * value2 < 0) self->field_3C = x_05 + x1;
        return self->field_3C;
    }
    const float costGraph3 = exe::ShipAiPathSearch_CostGraph(shipAiPathSearch_204, x1);
    const float x2 = costGraph3 + self->field_34;
    const float costGraph4 = exe::ShipAiPathSearch_CostGraph(self->shipAiPathSearch_24, x1);
    const float x3 = costGraph4 + self->field_38;
    geometry.field_0 = x2 * 0.2f;
    math2->field_0 = exe::Math_MinFloatByRef(math2, &geometry);
    geometry.field_0 = x3 * 0.2f;
    const float minFloatByRef3 = exe::Math_MinFloatByRef(math, &geometry);
    auto* shipAiPathSearch_206 = self->shipAiPathSearch_20.get();
    geometry.field_0 = minFloatByRef3;
    const float x_06 = geometry.field_0;
    const s32 value3 = s8(self->field_14);
    math->field_0 = x_06;
    float x4 = x2 + math2->field_0;
    float x5 = x_06 + x3;
    if (s8(shipAiPathSearch_206->field_14) * value3 < 0) x4 += x1;
    if (s8(self->shipAiPathSearch_24->field_14) * value3 < 0) x5 += x1;
    if (!(x5 > x4)) {
        self->field_3C = x5;
        self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0x1));
        return self->field_3C;
    }
    self->field_3C = x4;
    self->shipAiPathSearch_4.address = addressOf(pointer<ShipAiPathSearch>(0xFFFFFFFF));
    return self->field_3C;
}

// 9EC680
// to polish: 2 places without a name
void ShipAiPathSearch_Tick(ShipAiPathSearch* self, float x1) {
    const s32 value_1C = self->field_1C;
    at<float>(self, 20) -= x1;
    if (value_1C != 0 && value_1C != 2 && value_1C != 7) {
        if (bitsOf(self->field_3C) == 0u) {
            self->field_1C = 2;
        }
        else {
            const s32 value = value_1C - 1;
            const s32 global_E0E304 = g_E0E304;
            switch (value) {
            case 0: case 4: {
                exe::ShipAiPathSearch_CostGraph(self->shipAiPathSearch_20, self->field_2C);
                exe::ShipAiPathSearch_ExpandEdge(self->shipAiPathSearch_20, global_E0E304, 0);
                if (exe::ShipAiPathNode_RouteResolved(self->shipAiPathSearch_20)) {
                    self->field_1C = 3;
                    return;
                }
                break;
            }
            case 2: {
                exe::ShipAiPathSearch_PruneToChain(self->shipAiPathSearch_20);
                self->field_1C = 4;
                self->field_34 = 0.0f;
                return;
            }
            case 3: {
                self->field_1C = (exe::ShipAiPathSearch_SmoothOnce(self->shipAiPathSearch_20) ? -1 : 0) + 6;
                return;
            }
            case 5: {
                self->field_1C = 7;
                return;
            }
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_AttackMoveConstruct), "auto_ai", "ShipAi_AttackMoveConstruct", GAME_MEMBER(ShipAi_AttackMoveConstruct)},
    {EXE_ROW(fn::ai::ShipAi_DebugDrawStateLabel), "auto_ai", "ShipAi_DebugDrawStateLabel", enter_9E8900},
    {EXE_ROW(fn::ships::BSP_ShipAiBrain_Destruct), "auto_ai", "ShipAiBrain_Destruct", GAME_MEMBER(ShipAiBrain_Destruct)},
    {EXE_ROW(fn::ai::function_9E8CD0), "auto_ai", "function_9E8CD0", GAME_MEMBER(function_9E8CD0)},
    {EXE_ROW(fn::ai::function_9E8D50), "auto_ai", "function_9E8D50", GAME_STDCALL(function_9E8D50)},
    {EXE_ROW(fn::ai::ShipAiSubAttack_DebugText), "auto_ai", "ShipAiSubAttack_DebugText", GAME_MEMBER(ShipAiSubAttack_DebugText)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ContactTrackConstruct_Provisional), "auto_ai", "ShipAi_ContactTrackConstruct_Provisional", GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourNearBoxRefresh), "auto_ai", "ShipAi_NeighbourNearBoxRefresh", GAME_MEMBER(ShipAi_NeighbourNearBoxRefresh)},
    {EXE_ROW(fn::ships::BSP_ShipAi_NeighbourAvoidBoxRefresh), "auto_ai", "ShipAi_NeighbourAvoidBoxRefresh", GAME_MEMBER(ShipAi_NeighbourAvoidBoxRefresh)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ScanObstacleSector), "auto_ai", "ShipAi_ScanObstacleSector", GAME_MEMBER(ShipAi_ScanObstacleSector)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_CostGraph), "auto_ai", "ShipAiPathSearch_CostGraph", GAME_MEMBER(ShipAiPathSearch_CostGraph)},
    {EXE_ROW(fn::ships::BSP_ShipAiPathSearch_Tick), "auto_ai", "ShipAiPathSearch_Tick", GAME_MEMBER(ShipAiPathSearch_Tick)},
};
extern "C" const x32::Fn k3a_009E8450 = GAME_MEMBER(ShipAi_AttackMoveConstruct); extern "C" void k3_009E8450(x32::Cpu& c) { k3a_009E8450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EAE20 = GAME_MEMBER(ShipAi_NeighbourNearBoxRefresh); extern "C" void k3_009EAE20(x32::Cpu& c) { k3a_009EAE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC280 = GAME_MEMBER(ShipAiPathSearch_CostGraph); extern "C" void k3_009EC280(x32::Cpu& c) { k3a_009EC280(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E8C10 = GAME_MEMBER(ShipAiBrain_Destruct); extern "C" void k3_009E8C10(x32::Cpu& c) { k3a_009E8C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EACA0 = GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional); extern "C" void k3_009EACA0(x32::Cpu& c) { k3a_009EACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EC680 = GAME_MEMBER(ShipAiPathSearch_Tick); extern "C" void k3_009EC680(x32::Cpu& c) { k3a_009EC680(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
