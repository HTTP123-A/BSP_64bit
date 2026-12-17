// xai9ac7c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9ac7c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9ac7c0e {
namespace {
// 9AC7C0
void BotStateKamikazeGoTowards_DebugDraw(BotApproachKamikaze* self) {
    auto* singleton = exe::DebugFeatureOwner_GetSingleton(self);
    if (singleton->field_2C != 0) {
        auto* profile = self->profile.get();
        if (!(g_F8A408 & 1)) {
            global<u32>(game::exe::var::data::data_F8A408) |= 1;
            g_F8A3F8 = 1.0f;
            g_F8A3FC = 1.0f;
            g_F8A400 = 1.0f;
            g_F8A404 = 1.0f;
        }
        if (!(g_F8A41C & 1)) {
            global<u32>(game::exe::var::data::data_F8A41C) |= 1;
            g_F8A40C = 1.0f;
            g_F8A410 = 1.0f;
            g_F8A414 = 0.0f;
            g_F8A418 = 1.0f;
        }
        u32 local[3]{};
        exe::DebugDraw_WireSphereMarker(callVirtual<DebugDraw*>(profile, 0, {local}), game::exe::var::data::data_F8A40C, 5.0f, game::exe::var::data::data_F8A3F8, 1);
    }
}

// 9AC8D0
bool BotStateKamikazeAim_Enter(BotApproachKamikaze* self) {
    part<u8>(self->field_18, 0) = 0;
    self->field_1C = 0.0f;
    const bool yes = 0.0f > at<float>(self->profile->profile, 3176);
    self->attackRange48 = 0.0f;
    part<u8>(self->field_18, 1) = yes;
    self->climbAlt4c = 1.0f;
    return yes;
}

// 9AC910
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_9AC910(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2], &x3 = c.x[3];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    esp -= 0x24u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 4);
    push(c, edi);
    edi = memory<u32>(eax + 4);
    { const u8 left = memory<u8>(edi + 0x10C), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = 1;
    if (!zero) goto at9AC94A;
    ecx = edi;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x23);  // EntityPose_RefreshWorld
    edx = edi + 0xCC;
    ecx = edi + 0x110;
    memory<u8>(edi + 0x10C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::math::invertAffine, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x3A);  // Matrix_BuildOrthogonalScaledAffineInverse
at9AC94A:
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx);
    push(c, ebp);
    eax = esp + 0x1C;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x49);
    edi += 0x110u;
    push(c, edi);
    eax = esp + 0x2C;
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x5E);  // Vector3f_TransformAffinePoint
    fpu.push(memory<float>(esp + 0x30));
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    { const u32 bits = memory<u32>(esp + 0x30); x0 = {}; x0.u[0] = bits; }
    ebp = 0;
    memory<u32>(ecx + 0x58) = ebp;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    { const u8 left = memory<u8>(edx + 0xC24), right = 0, result = u8(left - right); zero = result == 0; }
    memory<u32>(esp + 0x24) = x0.u[0];
    setLow(edx, (zero) ? 1 : 0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    memory<u8>(esp + 0x13) = u8(u8(edx));
    if (carry || zero) goto at9AC9B4;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE38C8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x24) = x0.u[0];
at9AC9B4:
    fpu.push(memory<float>(esp + 0x28));
    fpu.push(memory<float>(esp + 0x24));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.div(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.div(memory<float>(esp + 0x2C), fpu[0]);
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x38));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esi + 0x20) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACA3B;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF29A8));
    edi = memory<u32>(ecx + 0x14);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    ecx = ebx;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE74F8));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0xF8);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0xA8));
    eax = memory<u32>(esi + 4);
    esp -= 8;
    ecx = ebx;
    memory<float>(esi + 0x20) = float(fpu.pop());
    eax = memory<u32>(eax + 0x14);
    fpu.push(memory<float>(eax + 0xA4));
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA0));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::random::between, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x124);  // Random_UniformFloatRange
    setLow(edx, memory<u8>(esp + 0x13));
    memory<float>(esi + 0x24) = float(fpu.pop());
at9ACA3B:
    { const u8 left = memory<u8>(esi + 0x18), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(memory<float>(esp + 0x1C));
    x3 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    if (zero) goto at9ACB6A;
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D1FBC8));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x2 = {}; x2.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9ACA7E;
    x1 = x2;
    goto at9ACA8C;
at9ACA7E:
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9ACA8C;
    x1 = x0;
at9ACA8C:
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE4790));
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x284) = x1.u[0];
    memory<u8>(eax + 0x288) = u8(u8(ebx));
    memory<u32>(eax + 0x2D4) = ebp;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACAC8;
    x1 = x2;
    goto at9ACAD6;
at9ACAC8:
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9ACAD6;
    x1 = x0;
at9ACAD6:
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + 0x29C) = x1.u[0];
    memory<u8>(eax + 0x2A0) = u8(u8(ebx));
    memory<u32>(eax + 0x2D0) = ebp;
    if (zero) goto at9ACAFE;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEB4B8); x1 = {}; x1.u[0] = bits; }
    goto at9ACB06;
at9ACAFE:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3850); x1 = {}; x1.u[0] = bits; }
at9ACB06:
    { const u8 left = memory<u8>(esi + 0x19), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x14) = x1.u[0];
    fpu.push(memory<float>(esp + 0x14));
    fpu[0] = fpu.sub(fpu[0], memory<float>(ecx + 0x60));
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (zero) goto at9ACB28;
    memory<u32>(esp + 0x18) = x0.u[0];
    goto at9ACB2E;
at9ACB28:
    memory<u32>(esp + 0x18) = x2.u[0];
at9ACB2E:
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(1.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACB42;
    memory<u32>(esp + 0x14) = x0.u[0];
    goto at9ACB4E;
at9ACB42:
    { const u32 bits = memory<u32>(esp + 0x14); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x14) = x1.u[0];
at9ACB4E:
    fpu.push(memory<float>(esp + 0x14));
    eax = memory<u32>(ecx + 0x18);
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x18));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF0AC0));
    memory<float>(eax + 0x2C4) = float(fpu.pop());
    goto at9ACC0F;
at9ACB6A:
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CE3D88));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x1 = {}; x1.u[0] = bits; }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at9ACB94;
    x2 = x1;
    goto at9ACBA2;
at9ACB94:
    { const u32 bits = memory<u32>(esp + 0x18); x2 = {}; x2.u[0] = bits; }
    if (!(x2.f[0] > x0.f[0])) goto at9ACBA2;
    x2 = x0;
at9ACBA2:
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(esp + 0x20));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF3F20));
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x284) = x2.u[0];
    memory<u8>(eax + 0x288) = u8(u8(ebx));
    memory<u32>(eax + 0x2D4) = ebp;
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x24));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto at9ACBE7;
    { const u32 bits = memory<u32>(esp + 0x18); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at9ACBE7;
    x1 = x0;
at9ACBE7:
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + 0x29C) = x1.u[0];
    memory<u8>(eax + 0x2A0) = u8(u8(ebx));
    memory<u32>(eax + 0x2D0) = ebp;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx + 0x18);
    memory<u32>(eax + 0x2C4) = x3.u[0];
at9ACC0F:
    memory<u32>(eax + 0x2CC) = ebx;
    setLow(eax, memory<u8>(esi + 0x19));
    if (u8(eax) == 0) goto at9ACC3D;
    ecx = memory<u32>(esi + 4);
    ecx = memory<u32>(ecx + 4);
    { const u32 bits = memory<u32>(ecx + 0xC68); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(game::exe::var::rdata::rdata_CE398C))) goto at9ACC39;
    memory<u8>(esi + 0x19) = u8(0);
    goto at9ACC57;
at9ACC39:
    if (u8(eax) != 0) goto at9ACC57;
at9ACC3D:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax + 4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1FBC0); x1 = {}; x1.u[0] = bits; }
    if (!(x1.f[0] > memory<float>(ecx + 0xC68))) goto at9ACC57;
    memory<u8>(esi + 0x19) = u8(u8(ebx));
at9ACC57:
    { const u8 result = u8(u8(edx)); zero = result == 0; }
    eax = memory<u32>(esi + 4);
    eax = memory<u32>(eax + 0x18);
    memory<u32>(eax + 0x278) = x0.u[0];
    memory<u8>(eax + 0x27C) = u8(u8(ebx));
    memory<u32>(eax + 0x2A8) = x3.u[0];
    memory<u8>(eax + 0x2AC) = u8(u8(ebx));
    memory<u32>(eax + 0x2D8) = ebp;
    ebp = pop(c);
    if (zero) goto at9ACC8E;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1FBBC); x0 = {}; x0.u[0] = bits; }
    goto at9ACC96;
at9ACC8E:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D1F3C8); x0 = {}; x0.u[0] = bits; }
at9ACC96:
    ecx = memory<u32>(esi + 4);
    memory<u32>(esp + 0x10) = x0.u[0];
    enter(c, esp, game::exe::fn::other::BSP_BotApproachKamikaze_DistanceToAimPoint, game::exe::fn::ai::BotStateKamikazeAim_Tick + 0x394);  // BotApproachKamikaze_DistanceToAimPoint
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE47A0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9ACCF6;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE4D70));
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9ACCDC;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE386C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9ACCF8;
at9ACCDC:
    { const u32 bits = memory<u32>(esp + 0x14); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x14));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    memory<float>(esp + 0x10) = float(fpu.pop());
    goto at9ACCF8;
at9ACCF6:
     fpu.drop();
at9ACCF8:
    ecx = memory<u32>(esi + 4);
    fpu.push(memory<float>(ecx + 0x3C));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACD7B;
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x10));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (carry || zero) goto at9ACD73;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = -fpu[0];
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9ACD73;
    fpu.push(memory<float>(esp + 0x1C));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto at9ACD77;
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACD7B;
    if (memory<u8>(esi + 0x18) != 0) goto at9ACD61;
    fpu.push(memory<float>(esi + 0x1C));
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x34));
    memory<float>(esp + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    memory<float>(esi + 0x1C) = float(fpu[0]);
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3854));
    std::swap(fpu[0], fpu[1]);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at9ACD5B;
    memory<u8>(esi + 0x18) = u8(u8(ebx));
at9ACD5B:
    if (memory<u8>(esi + 0x18) == 0) goto at9ACD83;
at9ACD61:
    ecx = memory<u32>(ecx + 0x18);
    edi = pop(c);
    esi = pop(c);
    memory<u8>(ecx + 0x2E4) = u8(u8(ebx));
    ebx = pop(c);
    esp += 0x24u;
    c.esp = esp + 8; return;
at9ACD73:
     fpu.drop();
    goto at9ACD79;
at9ACD77:
    fpu[1] = fpu[0]; fpu.drop();
at9ACD79:
     fpu.drop();
at9ACD7B:
    x0 = {};
    memory<u32>(esi + 0x1C) = x0.u[0];
at9ACD83:
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp += 0x24u;
    c.esp = esp + 8; return;
}


// 9ACE50
void BotTaskKamikaze_DestructApproachBlock(BotTaskKamikaze* self, s32 extra) {
    exe::LandSharedState_Destroy(&self->field_280, extra);
    exe::LandSharedState_Destroy(&self->field_25C, extra);
    auto* landSharedState = &self->field_1C4;
    exe::FollowObserverMember_Destroy(&landSharedState->field_18);
    exe::LandSharedState_Destroy(landSharedState, extra);
    auto* landSharedState2 = &self->field_12C;
    exe::FollowObserverMember_Destroy(&landSharedState2->field_18);
    exe::LandSharedState_Destroy(landSharedState2, extra);
    exe::LandMoveToState_Destroy(&self->field_F0);
    auto* botStateRegistry = !self ? nullptr : &self->field_DC;
    exe::BotStateRegistry_Destroy(botStateRegistry);
    exe::CallbackOwner_Destroy(&self->field_68);
}

// 9ACFB0
void BotStateDropKamikazeAttackRun_Enter(BotApproachDropKamikaze* self) {
    self->field_18 = 0.0f;
}

// 9AD180
void BotStateDropKamikazeFollow_Enter(BotApproachDropKamikaze* self) {
    self->field_A0 = 0;
    self->field_98.field_0 = -1.0f;
    exe::BotStateFollow_Enter_Provisional(self);
    auto* planeSquadron_C = self->roundsPending2c.field_0->planeSquadron_C.get();
    planeSquadron_C->field_3E4 = 3;
    exe::PlaneSquadron_AssignFormationIndices(planeSquadron_C);
    self->field_8C = 1.0f;
    self->field_9C = exe::PlaneClass_LevelFlightSpeed(self->roundsPending2c.field_0->planeClass_8);
}

// 9AD1E0
s32 thunk_BSP_BotStateFollow_Exit(BotApproachDropKamikaze* self) {
    return exe::BotStateFollow_Exit(self);
}

// 9AD1F0
// to polish: block left with break
void BotStateDropKamikazeFollow_Tick(BotApproachDropKamikaze* self, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    if (self->field_A0 != 0) return;
    auto* child_0 = self->roundsPending2c.field_0.get();
    auto* math = &self->field_98;
    if (!(self->field_98.field_0 > 0.0f)) {
        if (child_0->planeSquadron_C->carrier != 0) child_0->field_BC = 3;
        const s32 local2 = bitsOf(local);
        self->field_8C = 1.0f;
        exe::BotStateFollow_Tick(self, local2);
        self->roundsPending2c.field_0->field_1C->field_40 = 0.0f;
        return;
    }
    bool leave{};
    do {
        child_0->field_BC = 1;
        local = math->field_0 - local;
        const float local3 = local;
        math->field_0 = local3;
        leave = false;
        if (!(0.0f >= local3)) {
            auto* child_18 = self->roundsPending2c.field_0->field_18.get();
            child_18->field_2C4 = 0.0f;
            child_18->field_2CC = 1;
            auto* child_182 = self->roundsPending2c.field_0->field_18.get();
            child_182->field_2BC = 0.08726647f;
            child_182->field_2D0 = 2;
            auto* unit_4 = self->roundsPending2c.field_0->unit_4.get();
            float x_C68 = unit_4->field_C68;
            if (!(x_C68 > 0.0f)) x_C68 = -0.0f - x_C68;
            if (0.2617994f > x_C68) {
                float x_C64 = unit_4->field_C64;
                if (!(x_C64 > 0.0f)) x_C64 = -0.0f - x_C64;
                if (0.2617994f > x_C64) break;
            }
            local = 1.0f;
            math->field_0 = exe::Math_MaxFloatByRef(math, &local);
            leave = true;
        }
    } while (false);
    if (!leave) {
        self->field_A0 = 1;
        exe::Unit_RequestOrdnanceRelease(self->roundsPending2c.field_0->unit_4);
        auto* child_02 = self->roundsPending2c.field_0.get();
        --child_02->field_2C;
    }
    auto* child_183 = self->roundsPending2c.field_0->field_18.get();
    child_183->field_2B4 = self->field_9C;
    child_183->field_2D8 = 1;
    child_183->field_2B0 = 0;
    auto* child_184 = self->roundsPending2c.field_0->field_18.get();
    child_184->field_2BC = 0.08726647f;
    child_184->field_2D0 = 2;
}

// 9AD390
void BotStateFollow_DestructBody2(BotStateFollow* self, s32 extra) {
    exe::FollowObserverMember_Destroy(&self->field_18);
    exe::LandSharedState_Destroy(self, extra);
}

// 9AD430
s32 BotStateDropKamikazeGoAway_Enter(BotApproachDropKamikaze* self) {
    s32 value = g_F876B0 & 0x80000001u;
    bool yes = value == 0;
    if (value < 0) {
        value = ((value - 1) | 0xFFFFFFFEu) + 1;
        yes = value == 0;
    }
    if (yes) {
        self->field_1C = -1.0f;
        return value;
    }
    self->field_1C = 1.0f;
    return value;
}

// 9AD460
Object_18* BotStateDropKamikazeGoAway_Exit(BotApproachDropKamikaze* self) {
    auto* child_0 = self->roundsPending2c.field_0.get();
    child_0->field_18->field_2E8 = 1.0f;
    return child_0;
}

// 9AD480
Object_21* BotStateDropKamikazeGoAway_Tick(BotApproachDropKamikaze* self, u32) {
    auto* child_0 = self->roundsPending2c.field_0.get();
    auto* pilotBot = &self->roundsPending2c;
    s32 value{};
    if (child_0->planeSquadron_C->field_369 != 0 && g_E17BF2 != 0 && child_0->field_C1 != 0) {
        value = 1;
    }
    else {
        value = 0;
    }
    part<u8>(self->field_18, 0) = u8(value);
    auto* child_18 = child_0->field_18.get();
    child_18->field_278 = 1.0f;
    child_18->field_27C = 1;
    child_18->field_2A8 = 0.0f;
    child_18->field_2AC = 1;
    child_18->field_2D8 = 0;
    exe::PilotBot_CommandPitchFromAltitude(pilotBot, pilotBot->field_0->field_A8, 1.0f);
    auto* child_02 = pilotBot->field_0.get();
    auto* unit_4 = child_02->unit_4.get();
    const s32 value_B4 = child_02->field_B4;
    const s32 value_AC = child_02->field_AC;
    u32 local[3]{};
    const float flyToPointHeading = exe::Bot_FlyToPointHeading(self, callVirtual<s32>(child_02, 0, {local}), unit_4, value_AC, &self->field_1C, value_B4, 1.0f);
    auto* child_182 = pilotBot->field_0->field_18.get();
    child_182->field_2C0 = flyToPointHeading;
    child_182->field_2CC = 2;
    auto* child_183 = pilotBot->field_0->field_18.get();
    child_183->field_2E8 = 0.5f;
    pilotBot->field_0->field_1C->field_40 = 0.0f;
    return child_183;
}

// ---- functions whose arguments come in registers
void enter_9ACE50(Cpu& c) { enterPrivate(c, 0, [&] { return BotTaskKamikaze_DestructApproachBlock(incoming<BotTaskKamikaze*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_9AD390(Cpu& c) { enterPrivate(c, 0, [&] { return BotStateFollow_DestructBody2(incoming<BotStateFollow*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BotStateKamikazeGoTowards_DebugDraw), "auto_ai", "BotStateKamikazeGoTowards_DebugDraw", GAME_MEMBER(BotStateKamikazeGoTowards_DebugDraw)},
    {EXE_ROW(fn::ai::BotStateKamikazeAim_Enter), "auto_ai", "BotStateKamikazeAim_Enter", GAME_MEMBER(BotStateKamikazeAim_Enter)},
    {EXE_ROW(fn::ai::BotStateKamikazeAim_Tick), "auto_ai", "BotStateKamikazeAim_Tick", enter_9AC910},
    {s32(game::exe::fn::ai::BSP_BotTaskKamikaze_DestructApproachBlock), "auto_ai", "BotTaskKamikaze_DestructApproachBlock", enter_9ACE50},
    {EXE_ROW(fn::ai::BotStateDropKamikazeAttackRun_Enter), "auto_ai", "BotStateDropKamikazeAttackRun_Enter", GAME_MEMBER(BotStateDropKamikazeAttackRun_Enter)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeFollow_Enter), "auto_ai", "BotStateDropKamikazeFollow_Enter", GAME_MEMBER(BotStateDropKamikazeFollow_Enter)},
    {EXE_ROW(fn::ai::thunk_BSP_BotStateFollow_Exit), "auto_ai", "thunk_BSP_BotStateFollow_Exit", GAME_MEMBER(thunk_BSP_BotStateFollow_Exit)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeFollow_Tick), "auto_ai", "BotStateDropKamikazeFollow_Tick", GAME_MEMBER(BotStateDropKamikazeFollow_Tick)},
    {s32(game::exe::fn::other::BSP_BotStateFollow_DestructBody2), "auto_ai", "BotStateFollow_DestructBody2", enter_9AD390},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Enter), "auto_ai", "BotStateDropKamikazeGoAway_Enter", GAME_MEMBER(BotStateDropKamikazeGoAway_Enter)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Exit), "auto_ai", "BotStateDropKamikazeGoAway_Exit", GAME_MEMBER(BotStateDropKamikazeGoAway_Exit)},
    {EXE_ROW(fn::ai::BotStateDropKamikazeGoAway_Tick), "auto_ai", "BotStateDropKamikazeGoAway_Tick", GAME_MEMBER(BotStateDropKamikazeGoAway_Tick)},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009ACE50 = &::game::xai9ac7c0e::enter_9ACE50; extern "C" void k3_009ACE50(x32::Cpu& c) { k3a_009ACE50(c); }   // K3 direct target (batch 6: adapter of this module)
