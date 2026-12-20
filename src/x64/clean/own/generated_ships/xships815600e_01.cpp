// xships815600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships815600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xships815600e {
namespace {
// 815600
UnitPoseHistoryRing* UnitPoseHistoryRing_Construct(UnitPoseHistoryRing* self) {
    self->vptr = kTable_UnitPoseHistoryRing;
    auto* object = &self->field_18;
    s32 value = 39;
    for (;;) {
        at<float>(object, -4) = 0.0f;
        object->field_0 = 0.0f;
        object = advance(object, 24);
        const s32 value2 = value - 1;
        if (value - 1 < 0) break;
        value = value2;
    }
    self->criticalSection = exe::CriticalSection_Create();
    exe::UnitPoseHistoryRing_Fill(self, game::exe::var::nowhere, 0);
    self->field_3D0 = g_F87574;
    self->field_3D4 = g_F87578;
    self->field_3D8 = g_F8757C;
    return self;
}

// 816990
void ShipUnit_SendCreateMessageToPeer(SubmarineUnit* self, s32 arg1) {
    struct { SessionMessage part; u8 rest[20]; } sessionMessage_{};
    SessionMessage& sessionMessage = sessionMessage_.part;
    exe::Entity_SendMessageToPeer(self, arg1, exe::SessionMessage_SHIP_CREATE_Construct(&sessionMessage, self->field_538->field_70, self, 138));
    sessionMessage.vtable = kTable_SessionMessage;
    exe::free(sessionMessage.field_110);
    sessionMessage.field_114 = kTable_SessionMessage_;
    exe::NetEntityCreateMessage_Destruct(&sessionMessage);
}

// 818340
void ShipUnit_DescribeState(ShipUnit* self, Object_10* object) {
    exe::VehicleUnit_LoadArchiveCommon(self, object);
    callVirtual(object, 1, {0, kText_ship});
    Object_12 local{};
    local.field_0 = 2;
    TaggedValue taggedValue{};
    taggedValue.tag = 2;
    local.field_4 = 0.0f;
    taggedValue.value = bitsOf(self->field_828);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_sinkTime, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->field_9E4;
    local.field_0 = 3;
    part<u8>(local.field_4, 0) = 0;
    taggedValue.tag = 3;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_steeringJam, taggedValue.tag, taggedValue.value});
    }
    part<u8>(taggedValue.value, 0) = self->field_9E5;
    local.field_0 = 3;
    taggedValue.tag = 3;
    part<u8>(local.field_4, 0) = 0;
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_engineJam, taggedValue.tag, taggedValue.value});
    }
    local.field_4 = 1.0f;
    const float x_9DC = self->field_9DC;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_9DC);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_turnEfficiency, taggedValue.tag, taggedValue.value});
    }
    local.field_4 = 1.0f;
    const float x_9D8 = self->field_9D8;
    local.field_0 = 2;
    taggedValue.tag = 2;
    taggedValue.value = bitsOf(x_9D8);
    if (!exe::TaggedValue_Equals(&taggedValue, &local)) {
        callVirtual(object, 3, {0, kText_thrustMod, taggedValue.tag, taggedValue.value});
    }
    callVirtual(object, 3, {0, kText_camoColor, 1, self->field_115C});
    callVirtual(object, 3, {0, kText_camoColorGun, 8, &self->field_1160});
    callVirtual(object, 3, {0, kText_torpedoStock, 1, self->field_104C});
    callVirtual(object, 3, {0, kText_thrust, 2, self->field_980});
    callVirtual(object, 3, {0, kText_spd, 2, exe::UnitController_GetBodyAxisSpeed(self->unitController_1018)});
    callVirtual(object, 3, {0, kText_toTurn, 2, self->field_984});
    callVirtual(object, 3, {0, kText_maxSpeed, 2, self->field_9C0});
    callVirtual(object, 3, {0, kText_shipYardLaunch, 1, self->field_1130});
    callVirtual(object, 1, {0, kText_repairPreferences});
    auto* object2 = &self->field_1134;
    s32 value = 0;
    do {
        callVirtual(object, 3, {1, value, 1, object2->field_0});
        ++value;
        object2 = advance(object2, 4);
    } while (value < 6);
    callVirtual(object, 2);
    callVirtual(object, 3, {0, kText_repairTimer, 2, self->field_114C});
    callVirtual(object, 1, {0, kText_helmsmanControl});
    callVirtual(object, 3, {0, kText_thrust, 2, self->field_9A0});
    callVirtual(object, 3, {0, kText_toTurn, 2, self->field_9A4});
    callVirtual(object, 2);
    if (exe::UnitInstance_IsOccupantOwner(self)) {
        callVirtual(object, 1, {0, kText_formaciosGenya});
        callVirtual(object, 1, {0, kText_pathstuff});
        auto* object3 = &self->field_BE8;
        s32 value2 = 0;
        do {
            callVirtual(object, 1, {1, value2});
            callVirtual(object, 3, {0, kText_point, 5, advance(object3, -16)});
            callVirtual(object, 3, {0, kText_dist, 2, object3->field_0});
            callVirtual(object, 3, {0, kText_dir, 2, at<s32>(object3, -4)});
            callVirtual(object, 2);
            ++value2;
            object3 = advance(object3, 24);
        } while (value2 < 40);
        callVirtual(object, 2);
        callVirtual(object, 3, {0, kText_actpoint, 1, self->field_F98});
        callVirtual(object, 2);
    }
    auto* weaponDirector_738 = self->weaponDirector_738.get();
    callVirtual(object, 1, {0, kText_gameUnit});
    exe::WeaponDirector_DumpProperties(weaponDirector_738, object);
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_navigatorParams});
    exe::function_9D5E00(object);
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_leakManager});
    exe::LeakManager_WriteZones(&self->field_10D4, object);
    callVirtual(object, 2);
    callVirtual(object, 2);
}

// 819CC0
// to be polished: plain form, because: plain form asked for
void enter_819CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::BSP_ShipUnit_SetDamagedGfxLevel);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x10Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x358);
    push(c, edi);
    edi = memory<u32>(esp + 0x12C);
    if (eax == edi) goto at81A4D4;
    push(c, edi);
    enter(c, esp, game::exe::fn::other::BSP_UnitTickableEntity_SetDamagedGfxLevel, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x3C);  // UnitTickableEntity_SetDamagedGfxLevel
    if (s32(edi) <= 0) goto at81A4D4;
    ebp = 0;
    goto at819D10;
at819D10:
    edi = memory<u32>(esi + 0x538);
    ecx = memory<u32>(edi + 0x7A8);
    if (ecx == 0) goto at819DCD;
    eax = memory<u32>(edi + 0x7AC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at819DCD;
    if (ecx == 0) goto at819D4A;
    eax = memory<u32>(edi + 0x7AC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at819D4F;
at819D4A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x8F);  // LIBCRT_unmatched_00bf6713
at819D4F:
    eax = memory<u32>(edi + 0x7A8);
    edi = memory<u32>(esi + 0x48);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = memory<u32>(eax + ebp * 4);
    if (zero) goto at819DC5;
at819D60:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Eu);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xAB);
    if (u8(eax) == 0) goto at819DBE;
    if (memory<u32>(edi + 0x38C) != ebx) goto at819DBE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x70);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xC2);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x20);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xCB);
    if (eax == 0) goto at819DBE;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x20);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xD8);
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(eax + 0x160);
    memory<float>(esp) = float(fpu.pop());
    ecx = memory<u32>(ecx + 0xC);
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xEE);  // SceneNode_SetVisibilityFactor
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x20);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xF7);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_UnitPartInstance_DetachSpatialNode, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0xFE);  // UnitPartInstance_DetachSpatialNode
at819DBE:
    edi = memory<u32>(edi + 0x44);
    if (edi != 0) goto at819D60;
at819DC5:
    ebp += 1;
    goto at819D10;
at819DCD:
    ebx = 0;
at819DD0:
    edi = memory<u32>(esi + 0x538);
    ecx = memory<u32>(edi + 0x7B8);
    if (ecx == 0) goto at819E85;
    eax = memory<u32>(edi + 0x7BC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx >= eax) goto at819E85;
    if (ecx == 0) goto at819E0A;
    eax = memory<u32>(edi + 0x7BC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at819E0F;
at819E0A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x14F);  // LIBCRT_unmatched_00bf6713
at819E0F:
    ecx = memory<u32>(edi + 0x7B8);
    eax = memory<u32>(ecx + ebx * 4);
    if (s32(memory<u32>(esi + 0xA18)) <= s32(eax)) goto at819E7D;
    edx = memory<u32>(esi + 0xA14);
    ebp = eax * 4;
    ecx = memory<u32>(edx + ebp);
    eax = edx + ebp;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) == 0) goto at819E7D;
    edi = memory<u32>(eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x188);  // PointEffect_StopChildren
    memory<u8>(edi + 9) = u8(1);
    edi = memory<u32>(esi + 0xA14);
    edi += ebp;
    ebp = memory<u32>(edi);
    if (ebp == 0) goto at819E77;
    edx = ebp + 4;
    push(c, edx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x1A4);
    if (eax != 0) goto at819E71;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x1B1);
at819E71:
    memory<u32>(edi) = 0;
at819E77:
    memory<u32>(edi) = 0;
at819E7D:
    ebx += 1;
    goto at819DD0;
at819E85:
    ebx = 0;
    ebp = 0;
    esp = esp;
at819E90:
    edi = memory<u32>(esi + 0x538);
    ecx = memory<u32>(edi + 0x7C8);
    if (ecx == ebx) goto at819F25;
    eax = memory<u32>(edi + 0x7CC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp >= eax) goto at819F25;
    if (ecx == ebx) goto at819EC6;
    eax = memory<u32>(edi + 0x7CC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at819ECB;
at819EC6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x20B);  // LIBCRT_unmatched_00bf6713
at819ECB:
    eax = memory<u32>(edi + 0x7C8);
    edi = memory<u32>(eax + ebp * 4);
    eax = memory<u32>(esi + 0x664);
    if (eax == ebx) goto at819EFB;
    ecx = memory<u32>(esi + 0x668);
    ecx -= eax;
    eax = 0x78787879u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at819F00;
at819EFB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x240);  // LIBCRT_unmatched_00bf6713
at819F00:
    edx = memory<u32>(esi + 0x664);
    ecx = edi;
    ecx = ecx << 4;
    ecx += edi;
    edi = edx + ecx * 4;
    ecx = memory<u32>(edi);
    if (ecx == ebx) goto at819F1D;
    enter(c, esp, game::exe::fn::effects::endNode, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x25B);  // Node_UnlinkAndRelease
    memory<u32>(edi) = ebx;
at819F1D:
    ebp += 1;
    goto at819E90;
at819F25:
    eax = edi;
    if (s32(memory<u32>(eax + 0x694)) <= s32(ebx)) goto at81A365;
    ecx = memory<u32>(eax + 0x688);
    edx = memory<u32>(eax + 0x694);
    eax = 0;
    memory<u32>(esp + 0x10) = ecx;
    memory<u32>(esp + 0x68) = edx;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x20) = ebx;
at819F55:
    { const u32 result = u32(eax); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    x0 = {};
    if (zero) goto at819F6E;
    if (s32(eax) >= s32(memory<u32>(esp + 0x10))) goto at81A4D4;
at819F6E:
    edi = memory<u32>(esi + 0x538);
    ebx = memory<u32>(esi + 0x4A4);
    push(c, 0);
    push(c, 0);
    eax = esp + 0x2C;
    push(c, 1);
    memory<u32>(esp + 0x30) = x1.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x40) = x0.u[0];
    memory<u32>(esp + 0x44) = x1.u[0];
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x4C) = x0.u[0];
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x0.u[0];
    memory<u32>(esp + 0x58) = x1.u[0];
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<u32>(esp + 0x68) = x0.u[0];
    memory<u32>(esp + 0x6C) = x1.u[0];
    push(c, eax);
    eax = memory<u32>(edi + 0x7F8);
    if (eax != 0) goto at819FF3;
    ebp = 0;
    goto at819FFE;
at819FF3:
    ebp = memory<u32>(edi + 0x7FC);
    ebp -= eax;
    ebp = u32(s32(ebp) >> 2);
at819FFE:
    ecx = 0;
    enter(c, esp, game::exe::fn::random::bits, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x345);  // RandomThreads_NextU32
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ebp; eax = u32(number / by); edx = u32(number % by); }
    ecx = memory<u32>(edi + 0x7F8);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = edx;
    if (zero) goto at81A024;
    eax = memory<u32>(edi + 0x7FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at81A029;
at81A024:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x369);  // LIBCRT_unmatched_00bf6713
at81A029:
    ecx = memory<u32>(edi + 0x7F8);
    eax = ecx + ebp * 4;
    push(c, ecx);
    ecx = esp;
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x78) = esp;
    if (zero) goto at81A051;
    memory<u32>(ecx) = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x391);
at81A051:
    edx = ebx;
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::effect::startOnNode, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x39C);  // PointEffect_CreateWithParentMatrix
    ecx = memory<u32>(esp + 0x18);
    ebx = 0;
    edx = ecx;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    { const u32 result = u32(edx & 0xE186ECu); zero = result == 0; }
    memory<u32>(esp + 0x124) = ebx;
    if (zero) goto at81A0A1;
    eax = memory<u32>(esp + 0x14);
    { const u32 left = eax, right = memory<u32>(esp + 0x10), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    edi = ecx;
    if (!less) goto at81A099;
    eax = memory<u32>(esi + 0x538);
    edx = memory<u32>(eax + 0x684);
    edx += memory<u32>(esp + 0x20);
    push(c, edx);
    enter(c, esp, game::exe::fn::landFort::setEffectAnchor, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x3D9);  // LandFort_SetEffectAnchor
at81A099:
    memory<u8>(edi + 9) = u8(1);
    ecx = memory<u32>(esp + 0x18);
at81A0A1:
    eax = memory<u32>(game::exe::var::theGame);
    if (eax == ebx) goto at81A312;
    if (memory<u32>(eax + 0x21D0) == ebx) goto at81A312;
    eax = memory<u32>(esi + 0x538);
    edx = memory<u32>(esp + 0x14);
    { const u32 left = edx, right = memory<u32>(esp + 0x10), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(eax + 0x690);
    ecx = memory<u32>(esp + 0x1C);
    edi = memory<u32>(eax + ecx * 4);
    if (!less) goto at81A1E3;
    if (memory<u8>(esi + 0xC8) == u8(ebx)) goto at81A0EE;
    ecx = esi + 0xCC;
    goto at81A18D;
at81A0EE:
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == ebx) goto at81A0FA;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x43A);  // EntityPose_RefreshWorld
at81A0FA:
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at81A119;
    eax += 0xCCu;
    push(c, eax);
    eax = esp + 0xA0;
    push(c, eax);
    ecx = esi + 0x74;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x457);  // Matrix_Multiply4x4
    goto at81A11C;
at81A119:
    eax = esi + 0x74;
at81A11C:
    fpu.push(memory<float>(eax));
    ecx = esi + 0xCC;
    memory<float>(ecx) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(ecx + 4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(ecx + 8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(ecx + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(ecx + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(ecx + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(ecx + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(ecx + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(ecx + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(ecx + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(ecx + 0x28) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(ecx + 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(ecx + 0x30) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(ecx + 0x34) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(ecx + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(ecx + 0x3C) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(u8(ebx));
at81A18D:
    eax = memory<u32>(esi + 0x538);
    eax = memory<u32>(eax + 0x684);
    eax += memory<u32>(esp + 0x20);
    push(c, ecx);
    ecx = esp + 0x88;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, game::exe::fn::ship::showImpact, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x4ED);  // Vector3f_TransformAffinePoint
    { const u32 bits = memory<u32>(esp + 0x84); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x6C) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x88); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    { const u32 bits = memory<u32>(esp + 0x8C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x74) = x0.u[0];
    eax = esp + 0x6C;
    goto at81A2BF;
at81A1E3:
    if (memory<u8>(esi + 0xC8) != u8(ebx)) goto at81A2B9;
    ecx = memory<u32>(esi + 0x3C);
    if (ecx == ebx) goto at81A1FB;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x53B);  // EntityPose_RefreshWorld
at81A1FB:
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at81A21A;
    eax += 0xCCu;
    push(c, eax);
    edx = esp + 0xE0;
    push(c, edx);
    ecx = esi + 0x74;
    enter(c, esp, game::exe::fn::ship::multiplied, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x558);  // Matrix_Multiply4x4
    goto at81A21D;
at81A21A:
    eax = esi + 0x74;
at81A21D:
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0xCC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0xD0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0xD4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    memory<float>(esi + 0xD8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x10));
    memory<float>(esi + 0xDC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x14));
    memory<float>(esi + 0xE0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    memory<float>(esi + 0xE4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x1C));
    memory<float>(esi + 0xE8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    memory<float>(esi + 0xEC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x24));
    memory<float>(esi + 0xF0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    memory<float>(esi + 0xF4) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x2C));
    memory<float>(esi + 0xF8) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x30));
    memory<float>(esi + 0xFC) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    memory<float>(esi + 0x100) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x38));
    memory<float>(esi + 0x104) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    memory<float>(esi + 0x108) = float(fpu.pop());
    memory<u8>(esi + 0xC8) = u8(1);
    memory<u8>(esi + 0x10C) = u8(u8(ebx));
at81A2B9:
    eax = esi + 0xFC;
at81A2BF:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x78) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x7C) = x0.u[0];
    { const u32 bits = memory<u32>(eax + 8); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    ecx = esp + 0x94;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x88) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x634);
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x21D0);
    push(c, eax);
    eax = esp + 0x80;
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_PointAnnouncement_Create_Provisional, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x64E);  // PointAnnouncement_Create_Provisional
    ecx = memory<u32>(esp + 0x18);
at81A312:
    eax = memory<u32>(esp + 0x1C);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(esp + 0x68), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (less) goto at81A327;
    memory<u32>(esp + 0x1C) = ebx;
at81A327:
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x124) = 0xFFFFFFFFu;
    if (zero) goto at81A352;
    edi = ecx;
    ecx += 4;
    push(c, ecx);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x682);
    if (eax != 0) goto at81A34E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x68E);
at81A34E:
    memory<u32>(esp + 0x18) = ebx;
at81A352:
    memory<u32>(esp + 0x14) += 1;
    memory<u32>(esp + 0x20) += 0xCu;
    eax = memory<u32>(esp + 0x14);
    goto at819F55;
at81A365:
    ecx = memory<u32>(eax + 0x7F8);
    if (ecx != ebx) goto at81A373;
    edi = 0;
    goto at81A37E;
at81A373:
    edi = memory<u32>(eax + 0x7FC);
    edi -= ecx;
    edi = u32(s32(edi) >> 2);
at81A37E:
    ecx = 0;
    enter(c, esp, game::exe::fn::random::bits, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x6C5);  // RandomThreads_NextU32
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = edi; eax = u32(number / by); edx = u32(number % by); }
    edi = memory<u32>(esi + 0x538);
    ecx = memory<u32>(edi + 0x7F8);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = edx;
    if (zero) goto at81A3AA;
    eax = memory<u32>(edi + 0x7FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at81A3AF;
at81A3AA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x6EF);  // LIBCRT_unmatched_00bf6713
at81A3AF:
    ecx = memory<u32>(edi + 0x7F8);
    ebx = ebp * 4;
    edx = memory<u32>(ebx + ecx);
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE17BF8u) == 0) goto at81A4D4;
    x0 = {};
    edi = memory<u32>(esi + 0x4A4);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    esi = memory<u32>(esi + 0x538);
    push(c, 0);
    esi += 0x7F4u;
    push(c, 0);
    memory<u32>(esp + 0x2C) = x1.u[0];
    memory<u32>(esp + 0x30) = x0.u[0];
    memory<u32>(esp + 0x34) = x0.u[0];
    memory<u32>(esp + 0x38) = x0.u[0];
    memory<u32>(esp + 0x3C) = x0.u[0];
    memory<u32>(esp + 0x40) = x1.u[0];
    memory<u32>(esp + 0x44) = x0.u[0];
    memory<u32>(esp + 0x48) = x0.u[0];
    memory<u32>(esp + 0x4C) = x0.u[0];
    memory<u32>(esp + 0x50) = x0.u[0];
    memory<u32>(esp + 0x54) = x1.u[0];
    memory<u32>(esp + 0x58) = x0.u[0];
    memory<u32>(esp + 0x5C) = x0.u[0];
    memory<u32>(esp + 0x60) = x0.u[0];
    memory<u32>(esp + 0x64) = x0.u[0];
    memory<u32>(esp + 0x68) = x1.u[0];
    ecx = memory<u32>(esi + 4);
    { const u32 result = u32(ecx); zero = result == 0; }
    push(c, 1);
    eax = esp + 0x30;
    push(c, eax);
    if (zero) goto at81A46A;
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at81A46F;
at81A46A:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x7AF);  // LIBCRT_unmatched_00bf6713
at81A46F:
    esi = memory<u32>(esi + 4);
    push(c, ecx);
    esi += ebx;
    eax = esp;
    memory<u32>(eax) = 0;
    esi = memory<u32>(esi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x78) = esp;
    if (zero) goto at81A493;
    memory<u32>(eax) = esi;
    esi += 4;
    push(c, esi);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x7D3);
at81A493:
    edx = edi;
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::effect::startOnNode, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x7DE);  // PointEffect_CreateWithParentMatrix
    eax = memory<u32>(esp + 0x10);
    ecx = eax;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & 0xE186ECu) == 0) goto at81A4B8;
    memory<u8>(eax + 9) = u8(1);
    eax = memory<u32>(esp + 0x10);
at81A4B8:
    if (eax == 0) goto at81A4D4;
    esi = eax;
    eax += 4;
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x808);
    if (eax != 0) goto at81A4D4;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel + 0x814);
at81A4D4:
    ecx = memory<u32>(esp + 0x11C);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0x118u;
    c.esp = esp + 8; return;
}

// 81B7C0
void UnitInstance_ApplyCamo(UnitInstance* self, u32 arg1) {
    auto* child_538 = self->field_538.get();
    auto* child_710 = child_538->field_710.get();
    if (child_710 && child_538->field_714 - s32(addressOf(child_710)) >> 2 != 0 && u32(child_538->field_714 - s32(addressOf(child_710)) >> 2) > arg1) {
        checked::checkIndex<4>(advance(child_538, 0x70C), arg1);
        auto* object = advance(child_710, s32(arg1 << 2))->get();
        if (object) {
            s32 value_4 = object->field_8.field_4;
            auto* object2 = &object->field_8;
            checked::checkIteratorRange(value_4, object2->field_8);
            for (;;) {
                const s32 value_8 = object2->field_8;
                checked::checkIteratorRange(object2->field_4, value_8);
                checked::checkIterator(addressOf(object2) == addressOf(object2));
                if (value_4 == value_8) break;
                const s32 value_42 = object2->field_4;
                if (value_42 != 0 && object2->field_8 - value_42 >> 4 != 0) {
                    auto* object_19 = g_F8D394.get();
                    checked::checkIterator(u32(value_4) < u32(object2->field_8));
                    auto* result = callVirtual<Object_20*>(object_19, 25, {value_4, 0});
                    auto* object_192 = g_F8D394.get();
                    checked::checkIterator(u32(value_4) < u32(object2->field_8));
                    auto* result2 = callVirtual<Object_21*>(object_192, 25, {value_4 + 8, 0});
                    auto* visualClassField160 = exe::Entity_GetVisualClassField160(self);
                    exe::Model_SetTextureSlotAll_Provisional(visualClassField160->model_C, result, result2);
                    if (result2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result2, 4)}) == 0) callVirtual(result2, 0);
                    if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
                }
                checked::checkIterator(u32(value_4) < u32(object2->field_8));
                value_4 = s32(u32(value_4) + 16);
            }
            if (object->field_18 != 0) {
                auto* allocate2 = as<Object_23>(allocate(24u));
                if (!allocate2) {
                    allocate2 = nullptr;
                }
                else {
                    allocate2->table = kTable_LogicalTextureBase;
                    allocate2->field_4 = 1;
                    allocate2->table = kTable_UnitInstance;
                    allocate2->field_8 = object->field_1C;
                    allocate2->field_C = object->field_20;
                    allocate2->field_10 = object->field_24;
                    allocate2->field_14 = object->field_28;
                }
                auto* child_48 = self->field_48.get();
                String string{};
                while (child_48) {
                    if (callVirtual<bool>(child_48, 23, {4})) {
                        auto* child_360 = child_48->field_360.get();
                        if (child_360) {
                            auto* child_160 = child_360->field_160.get();
                            if (child_160) {
                                exe::NativeString_Assign(&string, kText_gun);
                                exe::Model_GetDiffuseColorByEffect_Provisional(child_160->model_C, &string, &object->field_1C);
                                string.destroy();
                            }
                        }
                    }
                    child_48 = child_48->field_44.get();
                }
                if (allocate2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&allocate2->field_4}) == 0) callVirtual(allocate2, 0);
            }
        }
    }
}

// 81C460
Object_28* function_81C460(Object_27* self, Object_27* object, Object_28* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
        }
        object2 = advance(object2, 4);
        self = advance(self, 4);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::UnitPoseHistoryRing_Construct), "auto_ships", "UnitPoseHistoryRing_Construct", GAME_MEMBER(UnitPoseHistoryRing_Construct)},
    {EXE_ROW(fn::ships::ShipUnit_SendCreateMessageToPeer), "auto_ships", "ShipUnit_SendCreateMessageToPeer", GAME_MEMBER(ShipUnit_SendCreateMessageToPeer)},
    {EXE_ROW(fn::sceneFile::writeShip), "auto_ships", "ShipUnit_DescribeState", GAME_MEMBER(ShipUnit_DescribeState)},
    {s32(game::exe::fn::ships::BSP_ShipUnit_SetDamagedGfxLevel), "auto_ships", "ShipUnit_SetDamagedGfxLevel", enter_819CC0},
    {EXE_ROW(fn::other::BSP_UnitInstance_ApplyCamo), "auto_ships", "UnitInstance_ApplyCamo", GAME_MEMBER(UnitInstance_ApplyCamo)},
    {EXE_ROW(fn::ships::fn_81C460), "auto_ships", "function_81C460", GAME_REGISTERS(function_81C460)},
};
extern "C" const x32::Fn k3a_00818340 = GAME_MEMBER(ShipUnit_DescribeState); extern "C" void k3_00818340(x32::Cpu& c) { k3a_00818340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081B7C0 = GAME_MEMBER(UnitInstance_ApplyCamo); extern "C" void k3_0081B7C0(x32::Cpu& c) { k3a_0081B7C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C460 = GAME_REGISTERS(function_81C460); extern "C" void k3_0081C460(x32::Cpu& c) { k3a_0081C460(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
