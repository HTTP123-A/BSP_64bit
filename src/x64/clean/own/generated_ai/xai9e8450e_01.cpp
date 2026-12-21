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

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_ShipAi_AttackMoveConstruct), "auto_ai", "ShipAi_AttackMoveConstruct", GAME_MEMBER(ShipAi_AttackMoveConstruct)},
    {EXE_ROW(fn::ai::ShipAi_DebugDrawStateLabel), "auto_ai", "ShipAi_DebugDrawStateLabel", enter_9E8900},
    {EXE_ROW(fn::ships::BSP_ShipAiBrain_Destruct), "auto_ai", "ShipAiBrain_Destruct", GAME_MEMBER(ShipAiBrain_Destruct)},
    {EXE_ROW(fn::ai::function_9E8CD0), "auto_ai", "function_9E8CD0", GAME_MEMBER(function_9E8CD0)},
    {EXE_ROW(fn::ai::function_9E8D50), "auto_ai", "function_9E8D50", GAME_STDCALL(function_9E8D50)},
    {EXE_ROW(fn::ai::ShipAiSubAttack_DebugText), "auto_ai", "ShipAiSubAttack_DebugText", GAME_MEMBER(ShipAiSubAttack_DebugText)},
    {EXE_ROW(fn::ships::BSP_ShipAi_ContactTrackConstruct_Provisional), "auto_ai", "ShipAi_ContactTrackConstruct_Provisional", GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional)},
};
extern "C" const x32::Fn k3a_009E8450 = GAME_MEMBER(ShipAi_AttackMoveConstruct); extern "C" void k3_009E8450(x32::Cpu& c) { k3a_009E8450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009E8C10 = GAME_MEMBER(ShipAiBrain_Destruct); extern "C" void k3_009E8C10(x32::Cpu& c) { k3a_009E8C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009EACA0 = GAME_MEMBER(ShipAi_ContactTrackConstruct_Provisional); extern "C" void k3_009EACA0(x32::Cpu& c) { k3a_009EACA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
