// xai9ab500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ab500e_calls.h"
#include "../auto/plain_support.h"
#include "own/script/dead_unit.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ab500e {
namespace {
// 9AB500
s32 BotTaskDogfight_Create(BotTaskDogfight* self, Object_2* object) {
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_Construct(allocate2, self, object);
}

// 9AB570
s32 BotTask_MakeDogfight(BotTask* self, Object_2* object) {
    if (object) {
        if (callVirtual<bool>(object, 23, {15})) return exe::BotTaskDogfight_CreateForSquadron(self, object);
        if (callVirtual<bool>(object, 23, {24})) return exe::BotTaskDogfight_Create(self, object);
    }
    ::script::gone(nullptr, "dogfight", "the target is no plane and no squadron");   // memreview: the task reads its target at once (9A6C10)
    return 0;
}

// 9AB630
s32 BotTaskDogfightFactory_Create(s32 arg1, s32 arg2) {
    auto* allocate2 = as<BotTaskDogfight>(allocate(1880u));
    if (!allocate2) return 0;
    return exe::BotTaskDogfight_ConstructFromStream(allocate2, arg1, arg2);
}

// 9AB740
void BotTaskDropKamikaze_RegisterStateNames(BotTaskDropKamikaze* self) {
    auto* botStateRegistry = &self->field_C4;
    exe::BotStateRegistry_Add(botStateRegistry, kText_moveto_DropKamikaze, &self->field_D8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_follow_DropKamikaze, &self->field_114);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_done, &self->field_26C);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_goAway, &self->field_334);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_attackrun, &self->field_1AC);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_prepare, &self->field_1C8);
    exe::BotStateRegistry_Add(botStateRegistry, kText_DropKamikaze_release, &self->field_310);
}

// 9AB850
void BotApproachKamikaze_RedrawAltitudes(BotApproachKamikaze* self) {
    self->field_48 = self->inRange5c * self->climbAlt4c;
    const float x_398 = self->precisionMul24->field_398;
    float x = exe::Random_UniformFloatRange(1, -4e+01f, 8e+01f) + x_398;
    if (15.0f > x) x = 15.0f;
    self->field_4C = x;
    const float x_394 = self->precisionMul24->field_394;
    const float x2 = exe::Random_UniformFloatRange(1, -8e+01f, 8e+01f) + x_394;
    if (!(2e+01f > x2)) {
        self->field_50 = x2;
        return;
    }
    self->field_50 = 2e+01f;
}

// 9AB920
BotApproachKamikaze* BotApproachKamikaze_ConstructBase(BotApproachKamikaze* self, Object_9* object, s32 arg2) {
    float x_474{};
    if (callVirtual<bool>(object, 23, {23}) && object->field_C24 == 0) {
        auto* singleton = exe::GameTuning_GetSingleton(0);
        x_474 = singleton->field_474;
    }
    else {
        auto* singleton2 = exe::GameTuning_GetSingleton(0);
        x_474 = singleton2->field_490;
    }
    exe::BotApproach_ConstructSpeedReference(self, object, x_474);
    self->field_48 = self->climbAlt4c * 1.2e+03f;
    self->table = kTable_BotApproachKamikaze;
    self->field_5C = 0;
    exe::BotApproachTargetRef_Construct(&self->field_68, arg2);
    self->field_64 = 0.0f;
    s32 value{};
    if (callVirtual<bool>(object, 23, {23}) && object->field_C24 == 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    self->field_5D = u8(value);
    void* p{};
    if (u8(value) == 0) {
        p = &exe::GameTuning_GetSingleton(0)->field_478;
    }
    else {
        p = &exe::GameTuning_GetSingleton(0)->field_45C;
    }
    std::memcpy(&self->planarDist54, p, 28u);
    exe::BotApproachKamikaze_RedrawAltitudes(self);
    return self;
}

// 9ABAB0
BotApproachDropKamikaze* BotApproachDropKamikaze_ConstructBase(BotApproachDropKamikaze* self, Object_9* object, s32 arg2) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object, singleton->field_458);
    auto* botApproachTargetRef = &self->field_30;
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    self->field_2C = 0;
    exe::BotApproachTargetRef_Construct(botApproachTargetRef, arg2);
    self->field_A4 = self->ref->field_18C;
    self->field_A8 = 1.2e+03f;
    self->field_C0.field_0 = 0;
    self->field_B4 = 99999.0f;
    const float x = self->field_24 * 2e+03f;
    self->field_AC = x;
    self->field_B8 = 0.0f;
    self->field_BC = 255;
    self->field_B0 = x * 1.4f;
    self->field_C0.field_1 = 1;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &g_F87574);
    botApproachTargetRef->field_41 = 1;
    botApproachTargetRef->field_50 = 0.5f;
    botApproachTargetRef->field_4C = 0.5f;
    botApproachTargetRef->field_48 = 0.5f;
    return self;
}

// 9ABBC0
Vec3* BotPointAt4C_Get(BotApproachDropKamikaze* self, Vec3* out) {
    out->x = self->field_30.field_1C;
    out->y = self->field_30.field_20;
    out->z = self->field_30.field_24;
    return out;
}

// 9ABBE0
BotApproachDropKamikaze* BotApproachDropKamikaze_ConstructBaseFromBag(BotApproachDropKamikaze* self, Object_9* object, ArchiveReaderRef* archiveReaderRef) {
    auto* singleton = exe::GameTuning_GetSingleton(self);
    exe::BotApproach_ConstructSpeedReference(self, object, singleton->field_458);
    self->speedRatio24 = kTable_BotApproachDropKamikaze;
    self->field_2C = 0;
    Object_15 local{};
    exe::ArchiveReaderRef_Open(archiveReaderRef, &local, 0, kText_targetLock);
    exe::BotApproachTargetRef_ConstructFromStream(&self->field_30, local.field_0, local.field_4, local.field_8);
    self->field_A4 = self->ref->field_18C;
    self->field_A8 = 1.2e+03f;
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_startDist, 2, &self->field_AC});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_attackDist, 2, &self->field_B0});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetDist, 2, &self->field_B4});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_insideAttackRange, 3, &self->field_C0});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_targetHdg, 2, &self->field_B8});
    callVirtual(archiveReaderRef, 4 /* ForwardSlot10 */, {0, kText_currentAvoidFlag, 1, &self->field_BC});
    return self;
}

// 9ABF60
void BotApproachKamikaze_RedrawAimError(BotApproachKamikaze* self) {
    const float x_90 = self->field_14->field_90;
    auto* botApproachTargetRef = &self->field_68;
    botApproachTargetRef->field_50 = x_90;
    botApproachTargetRef->field_4C = x_90;
    botApproachTargetRef->field_48 = x_90;
    botApproachTargetRef->field_41 = 1;
    auto* child_14 = self->field_14.get();
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -0.0f - child_14->field_94, child_14->field_94);
    auto* child_142 = self->field_14.get();
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, -0.0f - child_142->field_98, child_142->field_98);
    auto* child_143 = self->field_14.get();
    self->field_64 = exe::Random_UniformFloatRange(1, -0.0f - child_143->field_9C, child_143->field_9C);
    botApproachTargetRef->field_54 = uniformFloatRange2;
    botApproachTargetRef->field_58 = 0.0f;
    botApproachTargetRef->field_5C = uniformFloatRange;
    botApproachTargetRef->field_41 = 1;
    auto* child_144 = self->field_14.get();
    const float x_84 = child_144->field_84;
    const float x_88 = child_144->field_88;
    const float x_8C = child_144->field_8C;
    botApproachTargetRef->field_64 = child_144->field_80;
    botApproachTargetRef->field_68 = x_84;
    Vec3 place{};
    place.y = 0.0f;
    botApproachTargetRef->field_6C = x_88;
    botApproachTargetRef->field_70 = x_8C;
    place.x = uniformFloatRange;
    place.z = uniformFloatRange2;
    exe::BotApproachTargetRef_SetAimError(botApproachTargetRef, &place);
    exe::BotApproachTargetRef_PickBodyFrameAimOffset(botApproachTargetRef);
}

// 9AC160
s32 BotStateKamikazeGoTowards_Enter(BotApproachKamikaze* self) {
    self->field_1D = 0;
    self->field_1C = 0;
    self->attackRange48 = 0.0f;
    exe::BotApproachKamikaze_RedrawAltitudes(self->profile);
    return exe::BotApproachKamikaze_RedrawAimError(self->profile);
}

// 9AC190
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9AC190(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    esp -= 0x44u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 4);
    push(c, edi);
    edi = memory<u32>(eax + 4);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x17u);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x19);
    if (u8(eax) == 0) goto at9AC1BA;
    if (memory<u8>(edi + 0xC24) != 0) goto at9AC1BA;
    setLow(ebx, 1);
    goto at9AC1BC;
at9AC1BA:
    setLow(ebx, 0);
at9AC1BC:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx);
    eax = esp + 0x38;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x3A);
    eax = memory<u32>(esi + 4);
    edi = memory<u32>(eax + 4);
    if (memory<u8>(edi + 0xC8) != 0) goto at9AC1E0;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x50);  // EntityPose_RefreshWorld
at9AC1E0:
    fpu.push(memory<float>(esp + 0x38));
    ecx = memory<u32>(esi + 4);
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0xFC));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edi + 0x104));
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_BotApproachKamikaze_DistanceToAimPoint, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x74);  // BotApproachKamikaze_DistanceToAimPoint
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC222;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38B8); x0 = {}; x0.u[0] = bits; }
    goto at9AC228;
at9AC222:
    { const u32 bits = memory<u32>(esp + 0x20); x0 = {}; x0.u[0] = bits; }
at9AC228:
    fpu.push(memory<float>(esp + 0x34));
    memory<u32>(esi + 0x18) = x0.u[0];
    fpu.push(memory<float>(esp + 0x2C));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(memory<double>(game::exe::var::rdata::rdata_CE3830), fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9AC262;
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3828));
    memory<float>(esp + 0xC) = float(fpu.pop());
    goto at9AC264;
at9AC262:
     fpu.drop();
at9AC264:
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 4);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(edx + 0x50);
    memory<u32>(esp + 0x18) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0xED);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x100);  // Math_SubtractWrappedAngle
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0x14));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC2A8;
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    goto at9AC2B6;
at9AC2A8:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0x14);
at9AC2B6:
    fpu.push(memory<float>(esi + 0x18));
    edi = memory<u32>(esi + 4);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D10));
    push(c, ebp);
    ebp = memory<u32>(edi + 4);
    { const u8 left = memory<u8>(ebp + 0xC8), right = 0, result = u8(left - right); zero = result == 0; }
    memory<float>(esp + 0x30) = float(fpu.pop());
    memory<u32>(esp + 0x24) = x0.u[0];
    if (!zero) goto at9AC2E0;
    ecx = ebp;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x150);  // EntityPose_RefreshWorld
at9AC2E0:
    edx = memory<u32>(edi);
    fpu.push(memory<float>(ebp + 0x100));
    edx = memory<u32>(edx);
    memory<double>(esp + 0x28) = fpu.pop();
    eax = esp + 0x48;
    push(c, eax);
    ecx = edi;
    enter(c, esp, edx, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x167);
    fpu.push(memory<float>(eax + 4));
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    fpu[0] = fpu.sub(memory<double>(esp + 0x28), fpu[0]);
    ebp = pop(c);
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at9AC311;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3814); x0 = {}; x0.u[0] = bits; }
    goto at9AC319;
at9AC311:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE74F8); x0 = {}; x0.u[0] = bits; }
at9AC319:
    { const u8 left = memory<u8>(esi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 8);
    memory<u32>(esp + 0x10) = x0.u[0];
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x20));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    fpu[0] = fpu.mul(fpu[0], memory<float>(ecx + 0x188));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    if (zero) goto at9AC367;
     fpu.drop();
    fpu.push(memory<float>(esi + 0x18));
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3938));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC3D8;
    memory<u8>(esi + 0x1D) = u8(0);
    goto at9AC3F9;
at9AC367:
    if (u8(ebx) == 0) goto at9AC375;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x0 = {}; x0.u[0] = bits; }
    goto at9AC37D;
at9AC375:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
at9AC37D:
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A220));
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu[0] = fpu.sub(fpu[1], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC3A9;
    { const u32 bits = memory<u32>(esp + 0x10); x0 = {}; x0.u[0] = bits; }
    goto at9AC3AF;
at9AC3A9:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
at9AC3AF:
    fpu.push(memory<float>(esi + 0x18));
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC3F7;
    if (u8(ebx) == 0) goto at9AC3D2;
    fpu.push(memory<float>(esp + 0x2C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9AC3F9;
    goto at9AC3D4;
at9AC3D2:
     fpu.drop();
at9AC3D4:
    memory<u8>(esi + 0x1D) = u8(1);
at9AC3D8:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::addWrappedAngle, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x261);  // Math_AddWrappedAngle
    memory<float>(esp + 0x18) = float(fpu.pop());
    goto at9AC3F9;
at9AC3F7:
     fpu.drop();
at9AC3F9:
    edx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(edx + 0x18);
    fpu[0] = -fpu[0];
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2C0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3814); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x2CC) = 2;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 0x18);
    memory<u32>(ecx + 0x2E8) = x0.u[0];
    fpu.push(memory<float>(esi + 0x18));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x18) = float(fpu.pop());
    { const u8 left = memory<u8>(esi + 0x1D), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x18));
    edi = memory<u32>(esi + 4);
    memory<float>(esi + 0x20) = float(fpu[0]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    if (zero) goto at9AC4BF;
    fpu.push(memory<float>(edi + 0x4C));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(memory<float>(edi + 0x48));
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x24));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEC728));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC4A1;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEC728); x0 = {}; x0.u[0] = bits; }
at9AC496:
    memory<u32>(esp + 0xC) = x0.u[0];
    goto at9AC5EA;
at9AC4A1:
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE398C); x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at9AC496;
    memory<u32>(esp + 0xC) = x1.u[0];
    goto at9AC5EA;
at9AC4BF:
    fpu.push(memory<float>(edi + 0x3C));
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3DC0));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9AC5E8;
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    { const double copy = fpu[2]; fpu.push(copy); }
    fpu[0] = fpu.div(fpu[0], memory<float>(edi + 0x48));
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x4C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9AC527;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    std::swap(fpu[0], fpu[1]);
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    goto at9AC548;
at9AC527:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEFF98));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
    std::swap(fpu[0], fpu[1]);
    fpu[1] = arcTangent(fpu[1], fpu[0]); fpu.drop();  // atan2
    memory<float>(esp + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x2C));
at9AC548:
    memory<float>(esp + 0xC) = float(fpu.pop());
    esp -= 0x14u;
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D05AA8));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE380C));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x3FB);  // Math_InterpolateClamped
    fpu.push(memory<float>(esp + 0x18));
    { const double copy = fpu[0]; fpu.push(copy); }
    esp -= 0x14u;
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x40) = float(fpu.pop());
    memory<double>(esp + 0x2C) = fpu.pop();
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE398C));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3958));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(0.0);
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(1.0);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x43C);  // Math_InterpolateClamped
    fpu[0] = fpu.sub(memory<double>(esp + 0x18), fpu[0]);
    edx = esp + 0x2C;
    push(c, edx);
    edx = esp + 0x28;
    ecx = esp + 0x10;
    memory<float>(esp + 0x28) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x456);  // Math_ClampInPlace
    goto at9AC5EA;
at9AC5E8:
     fpu.drop();
at9AC5EA:
    if (u8(ebx) == 0) goto at9AC663;
    ecx = memory<u32>(edi + 4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x38);
    edi = memory<u32>(edi + 8);
    enter(c, esp, edx, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x46B);
    memory<double>(esp + 0x2C) = fpu.pop();
    ecx = edi;
    enter(c, esp, game::exe::fn::planes::levelSpeed, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x476);  // PlaneClass_LevelFlightSpeed
    fpu[0] = fpu.div(memory<double>(esp + 0x2C), fpu[0]);
    esp -= 0x14u;
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CEDF5C));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6448));
    memory<float>(esp + 8) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D1F6C8));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::rampThroughTwo, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x4B5);  // Math_InterpolateClamped
    memory<float>(esp + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9AC663;
    { const u32 bits = memory<u32>(esp + 0x24); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0xC) = x0.u[0];
at9AC663:
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    edi = 1;
    memory<u32>(eax + 0x2BC) = x0.u[0];
    memory<u32>(eax + 0x2D0) = edi;
    if (memory<u8>(esi + 0x1D) != 0) goto at9AC6FF;
    fpu.push(memory<float>(esp + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D1F6C0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC6FF;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    fpu.push(memory<float>(edx + 0xC64));
    esp -= 8;
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::math::turnBetween, game::exe::fn::ai::BotStateKamikazeGoTowards_Tick + 0x52F);  // Math_SubtractWrappedAngle
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE398C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC6CF;
    eax = edi;
    goto at9AC6D1;
at9AC6CF:
    eax = 0;
at9AC6D1:
    x0.f[0] = float(s32(eax));
    memory<u32>(esp + 0x2C) = x0.u[0];
    eax = memory<u32>(esp + 0x2C);
    eax &= 0x7FFFFFFFu;
    memory<u32>(esp + 0x2C) = eax;
    { const u32 bits = memory<u32>(esp + 0x2C); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at9AC6FF;
    eax = edi;
    goto at9AC701;
at9AC6FF:
    eax = 0;
at9AC701:
    { const u8 result = u8(u8(ebx)); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0x1C) = u8(u8(eax));
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x278) = x0.u[0];
    x0 = {};
    memory<u8>(eax + 0x27C) = u8(1);
    memory<u32>(eax + 0x2A8) = x0.u[0];
    memory<u8>(eax + 0x2AC) = u8(1);
    memory<u32>(eax + 0x2D8) = 0;
    if (!zero) goto at9AC753;
    if (memory<u8>(esi + 0x1D) == u8(ebx)) goto at9AC753;
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edx + 0x18);
    memory<u8>(eax + 0x2E4) = u8(1);
at9AC753:
    fpu.push(memory<float>(esi + 0x18));
    esi = memory<u32>(esi + 4);
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esi + 0x48));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9AC776;
    memory<u32>(esi + 0x58) = edi;
     fpu.drop();
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x44u;
    c.esp = esp + 8; return;
at9AC776:
    if (u8(ebx) == 0) goto at9AC784;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFA424); x0 = {}; x0.u[0] = bits; }
    goto at9AC78C;
at9AC784:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CFFD60); x0 = {}; x0.u[0] = bits; }
at9AC78C:
    memory<u32>(esp + 0x24) = x0.u[0];
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9AC7AC;
    edi = pop(c);
    memory<u32>(esi + 0x58) = 3;
    esi = pop(c);
    ebx = pop(c);
    esp += 0x44u;
    c.esp = esp + 8; return;
at9AC7AC:
    edi = pop(c);
    memory<u32>(esi + 0x58) = 0xFFu;
    esi = pop(c);
    ebx = pop(c);
    esp += 0x44u;
    c.esp = esp + 8; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTaskDogfight_Create), "auto_ai", "BotTaskDogfight_Create", GAME_REGISTERS(BotTaskDogfight_Create)},
    {EXE_ROW(fn::ai::BSP_BotTask_MakeDogfight), "auto_ai", "BotTask_MakeDogfight", GAME_REGISTERS(BotTask_MakeDogfight)},
    {EXE_ROW(fn::ai::BotTaskDogfightFactory_Create), "auto_ai", "BotTaskDogfightFactory_Create", GAME_STDCALL(BotTaskDogfightFactory_Create)},
    {EXE_ROW(fn::ai::BSP_BotTaskDropKamikaze_RegisterStateNames), "auto_ai", "BotTaskDropKamikaze_RegisterStateNames", GAME_MEMBER(BotTaskDropKamikaze_RegisterStateNames)},
    {EXE_ROW(fn::render::BSP_BotApproachKamikaze_RedrawAltitudes), "auto_ai", "BotApproachKamikaze_RedrawAltitudes", GAME_MEMBER(BotApproachKamikaze_RedrawAltitudes)},
    {EXE_ROW(fn::other::BSP_BotApproachKamikaze_ConstructBase), "auto_ai", "BotApproachKamikaze_ConstructBase", GAME_MEMBER(BotApproachKamikaze_ConstructBase)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_ConstructBase), "auto_ai", "BotApproachDropKamikaze_ConstructBase", GAME_MEMBER(BotApproachDropKamikaze_ConstructBase)},
    {EXE_ROW(fn::ai::BotPointAt4C_Get), "auto_ai", "BotPointAt4C_Get", GAME_MEMBER(BotPointAt4C_Get)},
    {EXE_ROW(fn::other::BSP_BotApproachDropKamikaze_ConstructBaseFromBag), "auto_ai", "BotApproachDropKamikaze_ConstructBaseFromBag", GAME_MEMBER(BotApproachDropKamikaze_ConstructBaseFromBag)},
    {EXE_ROW(fn::render::BSP_BotApproachKamikaze_RedrawAimError), "auto_ai", "BotApproachKamikaze_RedrawAimError", GAME_MEMBER(BotApproachKamikaze_RedrawAimError)},
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_Enter), "auto_ai", "BotStateKamikazeGoTowards_Enter", GAME_MEMBER(BotStateKamikazeGoTowards_Enter)},
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_Tick), "auto_ai", "BotStateKamikazeGoTowards_Tick", enter_9AC190},
};
extern "C" const x32::Fn k3a_009ABF60 = GAME_MEMBER(BotApproachKamikaze_RedrawAimError); extern "C" void k3_009ABF60(x32::Cpu& c) { k3a_009ABF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB500 = GAME_REGISTERS(BotTaskDogfight_Create); extern "C" void k3_009AB500(x32::Cpu& c) { k3a_009AB500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB570 = GAME_REGISTERS(BotTask_MakeDogfight); extern "C" void k3_009AB570(x32::Cpu& c) { k3a_009AB570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB740 = GAME_MEMBER(BotTaskDropKamikaze_RegisterStateNames); extern "C" void k3_009AB740(x32::Cpu& c) { k3a_009AB740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB850 = GAME_MEMBER(BotApproachKamikaze_RedrawAltitudes); extern "C" void k3_009AB850(x32::Cpu& c) { k3a_009AB850(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009AB920 = GAME_MEMBER(BotApproachKamikaze_ConstructBase); extern "C" void k3_009AB920(x32::Cpu& c) { k3a_009AB920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ABAB0 = GAME_MEMBER(BotApproachDropKamikaze_ConstructBase); extern "C" void k3_009ABAB0(x32::Cpu& c) { k3a_009ABAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009ABBE0 = GAME_MEMBER(BotApproachDropKamikaze_ConstructBaseFromBag); extern "C" void k3_009ABBE0(x32::Cpu& c) { k3a_009ABBE0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
