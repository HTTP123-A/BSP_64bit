// xai99c8b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai99c8b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xai99c8b0e {
namespace {
// 99C8B0
// to polish: 20 places without a name
BotTask* BotTask_ConstructBaseFromStream(BotTask* self, Object_7* bot, Object_8* archive, s32 zero) {
    const s32 value_4 = bot->field_4;
    const s32 value = value_4 == 0 ? 0 : value_4 - 784;
    exe::PilotPlan_Construct(&self->ownerBot, value);
    self->kind = kTable_BotTask;
    self->field_300 = zero;
    self->field_304 = 1.0f;
    self->field_308 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_30C = kText_x;
    self->field_310 = 0;
    auto* botTaskGun = &self->field_314;
    exe::BotTaskGun_Construct(botTaskGun, self);
    exe::PilotBot_OpportunisticRocketConstruct(&self->field_38C, self);
    at<float>(&self->field_38C.items_4[0], 88) = exe::Random_UniformFloatRange(0, -1.0f, 0);
    at<float>(&self->field_38C.items_4[0], 92) = -1.0f;
    at<u8>(&self->field_38C.items_4[0], 96) = 1;
    at<s32>(&self->field_38C.items_4[0], 100) = addressOf(bot);
    callVirtual(archive, 4, {0, kText_avoidFlags, 1, &self->field_2E4});
    Object_9* object = pointer<Object_9>(at<s32>(pointer<u8>(at<s32>(&self->field_38C.items_4[0], 100)), 52) * 584 + g_F8A30C + 12);
    if (!object) return self;
    const s32 value_228 = object->field_228;
    exe::BotTaskGun_InitAimParameters(botTaskGun, value_228, object->field_220, object->field_224, object->field_22C);
    float x = object->field_220 * 3.0f;
    if (0.08f > x) x = 0.08f;
    const float x_230 = object->field_230;
    botTaskGun->f38 = x;
    botTaskGun->f34 = x_230;
    const float x_2302 = object->field_230;
    self->field_314.f2c = 0.4f;
    self->field_314.f30 = x_2302 + 6.5e+02f;
    return self;
}

// 99CAB0
// to polish: block left with break
void PilotBot_ShapeTerrainBand(PilotBot* self, s32 arg1, float x2, float x3, float x4, float x5, float x6, s32 arg7) {
    float local{};
    local = floatOf(arg7);
    if (x2 >= x3) return;
    const s32 local2 = bitsOf(local);
    s32 value{};
    s32 value2{};
    s32 value3{};
    float x_264{};
    if (arg1 == 0) {
        x_264 = self->field_264;
        value3 = 0;
        value2 = floatBits(0.35f);
        value = 0x3f800000;
    }
    else {
        x_264 = 1.3f;
        value3 = 0x3f800000;
        value2 = floatBits(1.7f);
        value = 0;
    }
    local = exe::Math_InterpolateClamped(x_264, value3, value2, value, local2);
    if (1.0f > local) {
        const float local3 = local;
        x2 = (x2 - 1.1f) * local3 + 1.1f;
        x3 = local3 * (x3 + 1.1f) - 1.1f;
        if (x2 >= x3) return;
    }
    local = x4 / x5;
    if (local > 1.8f) {
        x4 = 1.8f * x5;
    }
    else if (0.56f > local) x5 = x4 / 0.56f;
    const bool yes = 0.0f >= x2 && x3 >= 0.0f;
    bool leave = false;
    float x{};
    do {
        if (!yes) {
            x = 0.0f;
        }
        else {
            local = -x2;
            x = !(x3 > local) ? x3 : local;
            if (arg1 == 1) {
                if (!(x > 0.3f)) break;
                const float levelFlightSpeed = exe::PlaneClass_LevelFlightSpeed(self->planeClass_2F8);
                auto* planeClass_2F8 = self->planeClass_2F8.get();
                local = levelFlightSpeed + 2e+01f;
                const s32 local4 = bitsOf(local);
                local = planeClass_2F8->topSpeed * 1.8f;
                const float interpolateClamped = exe::Math_InterpolateClamped(s32(floatBits(0.3f)), local, s32(floatBits(0.7f)), local4, x);
                auto* plane_2F4 = self->plane_2F4.get();
                local = interpolateClamped;
                const float local5 = local;
                local = local5 - callVirtualFloat(plane_2F4, 129);
                const float local6 = local;
                if (!(3e+01f > local6)) break;
                local = exe::Math_InterpolateClamped(-2e+01f, -1.0f, 3e+01f, 1.0f, local6);
                auto* math = &self->field_25C;
                math->field_0 = exe::Math_MinFloatByRef(math, &local);
                break;
            }
            if (arg1 == 0) {
                if (!(x > 0.4f)) {
                    x6 *= 0.7f;
                    leave = true;
                    break;
                }
                float bank = self->plane_2F4->bank;
                if (!(bank > 0.0f)) bank = -0.0f - bank;
                local = float(std::sin(double(bank)));
                const float x7 = (x - 0.4f) * local;
                exe::Plane_LatchYawRateMultiplier(self->plane_2F4, x7 + x7 + 1.0f);
                x6 *= 0.7f;
                leave = true;
                break;
            }
        }
        if (arg1 != 1) {
            if (arg1 != 0) {
                leave = true;
                break;
            }
            x6 *= 0.7f;
            leave = true;
            break;
        }
    } while (false);
    if (!leave) {
        if (x4 > x6 && x5 > x6) return;
        x6 = 1.1f * x6;
    }
    if (x2 > -1.0f) {
        const float x8 = !(2e+02f > x6) ? 2e+02f : x6;
        local = x5 / x8;
        float interpolateClamped2{};
        if (!yes) {
            interpolateClamped2 = 0.3f;
        }
        else {
            interpolateClamped2 = exe::Math_InterpolateClamped(0, s32(floatBits(0.3f)), s32(floatBits(0.08f)), 0.5f, x);
        }
        local -= interpolateClamped2;
        const float local7 = local;
        if (0.0f > local7) {
            if (!yes) {
                local = -0.001f;
                x2 = local + x2;
            }
            else {
                const float interpolateClamped3 = exe::Math_InterpolateClamped(0, s32(floatBits(0.001f)), s32(floatBits(0.1f)), s32(floatBits(1.1f)), x);
                local = interpolateClamped3 * local;
                x2 = local + x2;
            }
        }
        else {
            local = local7 * local7;
            x2 = local + x2;
        }
    }
    if (1.0f > x3) {
        if (!(2e+02f > x6)) x6 = 2e+02f;
        local = x5 / x6;
        float interpolateClamped4{};
        if (!yes) {
            interpolateClamped4 = 0.3f;
        }
        else {
            interpolateClamped4 = exe::Math_InterpolateClamped(0, s32(floatBits(0.3f)), s32(floatBits(0.08f)), 0.5f, x);
        }
        local -= interpolateClamped4;
        const float local8 = local;
        if (0.0f > local8) {
            if (!yes) {
                local = -0.001f;
                x3 -= local;
            }
            else {
                const float interpolateClamped5 = exe::Math_InterpolateClamped(0, s32(floatBits(0.001f)), s32(floatBits(0.1f)), s32(floatBits(1.1f)), x);
                local = interpolateClamped5 * local;
                x3 -= local;
            }
        }
        else {
            local = local8 * local8;
            x3 -= local;
        }
    }
    if (!(x2 >= x3)) exe::PilotAvoidBands_Insert(&self->items_4[arg1], x2, x3);
}

// 99D060
void BotTask_SaveBase(BotTaskRocket* self, Object_14* archive) {
    callVirtual(archive, 3, {0, kText_avoidFlags, 1, self->field_2E4});
}

// 99D0A0
// to be polished: plain form, because: plain form asked for
void enter_99D0A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    word20 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x2F0) != 0) goto at99D0BC;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    esi = word20;
    c.esp = entry + 8; return;
at99D0BC:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    if (!(x0.f[0] > memory<float>(game::exe::var::rdata::rdata_D7A218))) goto at99D0D3;
    word1C = x0.u[0];
    goto at99D0E5;
at99D0D3:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x1 = {}; x1.u[0] = bits; }
    x1.f[0] -= x0.f[0];
    word1C = x1.u[0];
at99D0E5:
    fpu.push(part<float>(word1C, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D102;
    fpu.push(part<float>(arg1, 0));
    esi = word20;
    fpu[0] = -fpu[0];
    c.esp = entry + 8; return;
at99D102:
    word24 = ebx;
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::settings::tuning, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc + 0x69);  // GameTuning_GetSingleton
    ebx = memory<u32>(esi + 0x2F0);
    { const u32 bits = memory<u32>(ebx + 0xC64); x0 = {}; x0.u[0] = bits; }
    edi = eax;
    edi += 0x538u;
    { const u8 left = memory<u8>(esi + 0x2A0), right = 0, result = u8(left - right); zero = result == 0; }
    word8 = x0.u[0];
    if (zero) goto at99D138;
    { const u32 bits = memory<u32>(esi + 0x29C); x0 = {}; x0.u[0] = bits; }
    goto at99D140;
at99D138:
    { const u32 bits = memory<u32>(esi + 0x298); x0 = {}; x0.u[0] = bits; }
at99D140:
    fpu.push(memory<float>(edi + 0x54));
    word18 = x0.u[0];
    part<float>(word14, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu.push(part<float>(word14, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at99D161;
    { const u32 bits = word14; x0 = {}; x0.u[0] = bits; }
at99D161:
    eax = entry - 0xC;
    word10 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE380C); x0 = {}; x0.u[0] = bits; }
    word2C = eax;
    edx = edi + 0x58;
    ecx = entry - 0x1C;
    wordC = x0.u[0];
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_Math_ClampInPlace, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc + 0xE6);  // Math_ClampInPlace
    fpu.push(part<float>(word1C, 0));
    ecx = memory<u32>(esi + 0x2F4);
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x50));
    part<float>(word30, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x25C));
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x4C));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(0.0);
    part<float>(word3C, 0) = float(fpu.pop());
    enter(c, entry - 0x3C, game::exe::fn::math::rampThroughTwo, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc + 0x119);  // Math_InterpolateClamped
    part<float>(word18, 0) = float(fpu.pop());
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    word2C = 0x10u;
    ecx = ebx;
    enter(c, entry - 0x2C, eax, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc + 0x128);
    if (u8(eax) != 0) goto at99D1DB;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x5C);
    word2C = 0x16u;
    ecx = ebx;
    enter(c, entry - 0x2C, eax, game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc + 0x137);
    if (u8(eax) == 0) goto at99D1F0;
at99D1DB:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (x0.f[0] > part<float>(word18, 0)) goto at99D1F0;
    word18 = x0.u[0];
at99D1F0:
    eax = memory<u32>(esi + 0x2F4);
    fpu.push(part<float>(word1C, 0));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + 0x1A8));
    fpu[0] = fpu.div(fpu[0], part<float>(word18, 0));
    fpu.push(memory<float>(eax + 0x1BC));
    fpu.push(1.0);
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word1C, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word14, 0) = float(fpu.pop());
    esi = memory<u32>(esi + 0x2F4);
    fpu.push(memory<float>(esi + 0x1B0));
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); }
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1C8));
    edi = word28;
    fpu.push(part<float>(word14, 0));
    ebx = word24;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(word18, 0));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(esi + 0x1B8));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    fpu.push(part<float>(word1C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[3] = fpu.mul(fpu[3], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D40));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordC, 0) = float(fpu.pop());
    if (carry) goto at99D2E2;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(wordC, 0);
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    esi = word20;
    c.esp = entry + 8; return;
at99D2E2:
    { const u32 bits = wordC; x0 = {}; x0.u[0] = bits; }
    arg1 = x0.u[0];
    fpu.push(part<float>(arg1, 0));
    esi = word20;
    c.esp = entry + 8; return;
}

// 99EBB0
BotTaskFactory* BotTaskFactory_Register(BotTaskFactory* self, u32) {
    self->field_0 = kTable_BotTaskFactory;
    self->field_4 = 0;
    self->field_8 = 0;
    self->botTaskFactory_C.address = g_F8A314.address;
    g_F8A314.address = addressOf(self);
    return self;
}

// 99EBE0
void BotTaskFactory_Unregister(BotTaskFactory* self) {
    self->field_0 = kTable_BotTaskFactory;
    auto* botTaskFactory = g_F8A314.get();
    s32 value_8{};
    if (botTaskFactory == self) {
        g_F8A314.address = self->botTaskFactory_C.address;
        value_8 = self->field_8;
        if (value_8 == 0) return;
    }
    else if (!botTaskFactory->botTaskFactory_C) {
        value_8 = self->field_8;
        if (value_8 == 0) return;
    }
    else {
        bool leave = false;
        for (;;) {
            auto* botTaskFactory_C = botTaskFactory->botTaskFactory_C.get();
            if (botTaskFactory_C == self) {
                leave = true;
                break;
            }
            if (!botTaskFactory_C->botTaskFactory_C) break;
            botTaskFactory = botTaskFactory_C;
        }
        if (!leave) {
            value_8 = self->field_8;
            if (value_8 == 0) return;
        }
        else {
            botTaskFactory->botTaskFactory_C.address = self->botTaskFactory_C.address;
            value_8 = self->field_8;
            if (value_8 == 0) return;
        }
    }
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(self->field_4 + 1);
    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
    exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_8, sizedStoragePool, 1);
}

// 9A17D0
void PilotBot_UpdateAvoidance(PilotBot* self, float dt) {
    auto* plane_2F4 = self->plane_2F4.get();
    self->field_26C = 0;
    self->field_25C.field_0 = 1.0f;
    at<s32>(&self->items_4[0], 196) = 0;
    at<s32>(&self->items_4[1], 196) = 0;
    at<s32>(&self->items_4[2], 196) = 0;
    if (plane_2F4 && plane_2F4->copiesLeader == 0 && plane_2F4->dead == 0 && (callVirtual<bool>(&plane_2F4->wheels, 14) || self->plane_2F4->field_900 == 6)) {
        auto* object_17 = g_E188A8.get();
        if (object_17->field_5FC) {
            auto* plane_2F42 = self->plane_2F4.get();
            if (object_17->field_5FC->field_908 != plane_2F42->side) {
                if (!callVirtual<bool>(&plane_2F42->wheels, 14)) {
                    self->field_3E8 = -1.0f;
                }
                else {
                    const float x_3EC = self->field_3EC;
                    const float x_3E8 = self->field_3E8;
                    if (x_3E8 >= x_3EC) self->field_3E8 = x_3E8 - dt;
                    if (self->field_2E4 & 4) {
                        auto* child_2FC = self->field_2FC.get();
                        if (!child_2FC || child_2FC->field_3A4 & 4) {
                            const float x_3E82 = self->field_3E8;
                            if (x_3E82 > 0.0f) {
                                exe::PilotBot_AvoidGunfire(self);
                            }
                            else if (x_3EC > x_3E82) exe::PilotBot_AvoidGunfire(self);
                        }
                    }
                    if (!(part<u8>(self->field_26C, 0) & 4)) {
                        const float x_3E83 = self->field_3E8;
                        if (x_3E83 > 0.0f) self->field_3E8 = -0.0f - x_3E83;
                    }
                }
                if (self->field_2E4 & 2) {
                    auto* child_2FC2 = self->field_2FC.get();
                    if (!child_2FC2 || child_2FC2->field_3A4 & 2) exe::PilotBot_AvoidVehicles(self);
                }
                if (self->field_2E4 & 1) {
                    auto* child_2FC3 = self->field_2FC.get();
                    if (!child_2FC3 || child_2FC3->field_3A4 & 1) exe::PilotBot_AvoidTerrain(self);
                }
                self->field_260 = 0;
            }
        }
    }
}

// 9A1A20
float BotTask_CommandedHeading(BotTask* self) {
    if (self->field_2CC == 2) return self->field_2C0;
    auto* child_2F0 = self->field_2F0.get();
    float headingDiffCalc{};
    if (!child_2F0) {
        headingDiffCalc = 0.0f;
    }
    else {
        headingDiffCalc = exe::PilotBot_HeadingDiffCalc(self, child_2F0->field_C68);
    }
    return exe::Math_AddWrappedAngle(callVirtualFloat(self->field_2F0.get(), 20), headingDiffCalc);
}

// 9A1A90
CharacterString* BotTask_DescribeAvoidFlags(BotTask* self, CharacterString* characterString) {
    characterString->field_18 = 15;
    characterString->field_14 = 0;
    characterString->field_4 = 0;
    if ((u8(self->field_26C) >> 2) & 1) exe::CharacterString_AssignCounted(characterString, kText_AV_GUN, 7);
    if ((u8(self->field_26C) >> 1) & 1) exe::CharacterString_AssignCounted(characterString, kText_AV_VEH, 7);
    if (part<u8>(self->field_26C, 0) & 1) exe::CharacterString_AssignCounted(characterString, kText_AV_TERR, 7);
    return characterString;
}

// 9A1BF0
void BotApproachCloseToShip_Destruct(BotApproachCloseToShip* self) {
    self->field_0 = kTable_BotApproachCloseToShip;
    exe::ObservedOwnerBase_Destroy(&self->field_2C);
}

// 9A1C30
Vec3* function_9A1C30(BotTaskCloseToShip* self, s32 extra, Vec3* to) {
    auto* entityPose_40 = self->entityPose_40.get();
    if (!entityPose_40) entityPose_40 = self->entityPose_4.get();
    if (entityPose_40->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_40, extra);
    to->x = entityPose_40->field_FC;
    to->y = entityPose_40->field_100;
    to->z = entityPose_40->field_104;
    return to;
}

// ---- functions whose arguments come in registers
void enter_9A1C30(Cpu& c) { enterPrivate(c, 1, [&] { return function_9A1C30(incoming<BotTaskCloseToShip*>(c.ecx), incoming<s32>(c.eax), incomingArgument<Vec3*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotTask_ConstructBaseFromStream), "auto_ai", "BotTask_ConstructBaseFromStream", GAME_MEMBER(BotTask_ConstructBaseFromStream)},
    {EXE_ROW(fn::planes::BSP_PilotBot_ShapeTerrainBand), "auto_ai", "PilotBot_ShapeTerrainBand", GAME_MEMBER(PilotBot_ShapeTerrainBand)},
    {EXE_ROW(fn::ai::BSP_BotTask_SaveBase), "auto_ai", "BotTask_SaveBase", GAME_MEMBER(BotTask_SaveBase)},
    {s32(game::exe::fn::planes::BSP_PilotBot_HeadingDiffCalc), "auto_ai", "PilotBot_HeadingDiffCalc", enter_99D0A0},
    {EXE_ROW(fn::ai::BSP_BotTaskFactory_Register), "auto_ai", "BotTaskFactory_Register", GAME_MEMBER(BotTaskFactory_Register)},
    {EXE_ROW(fn::ai::BSP_BotTaskFactory_Unregister), "auto_ai", "BotTaskFactory_Unregister", GAME_MEMBER(BotTaskFactory_Unregister)},
    {EXE_ROW(fn::planes::BSP_PilotBot_UpdateAvoidance), "auto_ai", "PilotBot_UpdateAvoidance", GAME_MEMBER(PilotBot_UpdateAvoidance)},
    {EXE_ROW(fn::ai::BSP_BotTask_CommandedHeading), "auto_ai", "BotTask_CommandedHeading", GAME_MEMBER(BotTask_CommandedHeading)},
    {EXE_ROW(fn::ai::BSP_BotTask_DescribeAvoidFlags), "auto_ai", "BotTask_DescribeAvoidFlags", GAME_MEMBER(BotTask_DescribeAvoidFlags)},
    {EXE_ROW(fn::ai::BotApproachCloseToShip_Destruct), "auto_ai", "BotApproachCloseToShip_Destruct", GAME_MEMBER(BotApproachCloseToShip_Destruct)},
    {s32(game::exe::fn::AI::fn_9A1C30), "auto_ai", "function_9A1C30", enter_9A1C30},
};
extern "C" const x32::Fn k3a_0099CAB0 = GAME_MEMBER(PilotBot_ShapeTerrainBand); extern "C" void k3_0099CAB0(x32::Cpu& c) { k3a_0099CAB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099C8B0 = GAME_MEMBER(BotTask_ConstructBaseFromStream); extern "C" void k3_0099C8B0(x32::Cpu& c) { k3a_0099C8B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099D060 = GAME_MEMBER(BotTask_SaveBase); extern "C" void k3_0099D060(x32::Cpu& c) { k3a_0099D060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099EBE0 = GAME_MEMBER(BotTaskFactory_Unregister); extern "C" void k3_0099EBE0(x32::Cpu& c) { k3a_0099EBE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A17D0 = GAME_MEMBER(PilotBot_UpdateAvoidance); extern "C" void k3_009A17D0(x32::Cpu& c) { k3a_009A17D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A1A20 = GAME_MEMBER(BotTask_CommandedHeading); extern "C" void k3_009A1A20(x32::Cpu& c) { k3a_009A1A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009A1A90 = GAME_MEMBER(BotTask_DescribeAvoidFlags); extern "C" void k3_009A1A90(x32::Cpu& c) { k3a_009A1A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0099EBB0 = GAME_MEMBER(BotTaskFactory_Register); extern "C" void k3_0099EBB0(x32::Cpu& c) { k3a_0099EBB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0099D0A0 = &::game::xai99c8b0e::enter_99D0A0; extern "C" void k3_0099D0A0(x32::Cpu& c) { k3a_0099D0A0(c); }   // K3 direct target (batch 6: adapter of this module)
