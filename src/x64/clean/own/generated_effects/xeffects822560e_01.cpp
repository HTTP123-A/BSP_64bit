// xeffects822560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects822560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects822560e {
namespace {
// 822560
u32 function_822560(Object_1* self, s32 arg1, Object_2* object, s32 arg3) {
    Object_4& local2 = argumentObject<Object_4>(2);
    const s32 value_4 = self->field_4;
    u32 result = value_4 != 0 ? u32(s32(u32(self->field_8) - value_4) >> 3) : 0u;
    Object_3 local{};
    if (result >= u32(arg1)) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            result = s32(u32(value_8) - value_4) >> 3;
            if (u32(arg1) < result) {
                checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                checked::checkIteratorRange(value_42, self->field_8);
                local.field_4 = value_42;
                const s32 value = s32(value_42 + u32(arg1) * 8);
                checked::checkIteratorPoint(self, value);
                result = exe::function_81DBD0(self, &local, self, value, self, value_8);
            }
        }
    }
    else {
        const s32 value2 = value_4 == 0 ? 0 : s32(u32(self->field_8) - value_4) >> 3;
        const s32 value_82 = self->field_8;
        checked::checkIteratorRange(value_4, value_82);
        result = exe::STL_Vector_InsertN(self, self, value_82, arg1 - value2, &local2);
    }
    auto* child_0 = local2.field_0.get();
    if (!child_0) return result;
    const u32 result2 = call<u32>(imported(kImport_InterlockedDecrement), 0, {advance(child_0, 4)});
    if (result2 != 0u) return result2;
    const u32 result3 = callVirtual<u32>(child_0, 0);
    return result3;
}

// 822770
void UnitDamageSmoke_GrowSlots(UnitDamageSmoke* self, float x1) {
    const s32 value = s32(float(self->field_2C + 1) * x1);
    s32 value_2C = self->field_2C;
    if (value < value_2C) value_2C = value;
    const s32 value_4 = self->field_8.field_4;
    auto* object = &self->field_8;
    const u32 value2 = value_4 != 0 ? u32(object->field_8 - value_4 >> 3) : 0u;
    if (u32(value_2C) > value2) exe::function_822560(object, value_2C, 0, 0);
}

// 8227E0
// to be polished: plain form, because: plain form asked for
void enter_8227E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_UnitDamageSmoke_Tick;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word6C = ebx;
    word70 = ebp;
    word74 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 0x28);
    word78 = edi;
    enter(c, entry - 0x78, game::exe::fn::entity::health, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x26);  // UnitInstance_GetHealth
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    word7C = ecx;
    fpu.push(1.0);
    ecx = esi;
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::effects::BSP_UnitDamageSmoke_GrowSlots, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x45);  // UnitDamageSmoke_GrowSlots
    fpu.push(memory<float>(esi + 0x30));
    edi = memory<u32>(esi + 0x28);
    fpu[0] = fpu.add(fpu[0], part<float>(arg1, 0));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    memory<float>(esi + 0x30) = float(fpu[0]);
    eax = memory<u32>(edi + 0x538);
    fpu.push(memory<float>(eax + 0xA4));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DC8));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xA0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0xA8));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE7630));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at82289C;
    if (memory<u8>(edi + 0xC8) != 0) goto at822886;
    ecx = edi;
    enter(c, entry - 0x78, game::exe::fn::entity::refreshWorld, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0xA6);  // EntityPose_RefreshWorld
at822886:
    { const u32 bits = memory<u32>(edi + 0x100); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_CFBC84); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    part<u8>(word68, 3) = u8(1);
    if (!carry && !zero) goto at8228A1;
at82289C:
    part<u8>(word68, 3) = u8(0);
at8228A1:
    ebx = 0;
at8228A3:
    ecx = memory<u32>(esi + 0xC);
    { const u32 result = u32(ecx); zero = result == 0; }
    word64 = ebx;
    if (zero) goto at822B4D;
    eax = memory<u32>(esi + 0x10);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx >= eax) goto at822B4D;
    if (ecx == 0) goto at8228D2;
    eax = memory<u32>(esi + 0x10);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
    if (ebx < eax) goto at8228D7;
at8228D2:
    enter(c, entry - 0x78, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0xF7);  // LIBCRT_unmatched_00bf6713
at8228D7:
    eax = memory<u32>(esi + 0xC);
    ecx = memory<u32>(eax + ebx * 8);
    edi = eax + ebx * 8;
    edx = ecx;
    { const u32 old = edx, result = u32(0 - old); edx = result; carry = old != 0; }
    edx = carry ? 0xFFFFFFFFu : 0;
    if ((edx & 0xE186ECu) == 0) goto at8228FA;
    fpu.push(memory<float>(esi + 4));
    word7C = ecx;
    part<float>(word7C, 0) = float(fpu.pop());
    enter(c, entry - 0x7C, game::exe::fn::other::BSP_EffectGroup_SetScalar, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x11A);  // EffectGroup_SetScalar
at8228FA:
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.sub(fpu[0], part<float>(arg1, 0));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    memory<float>(edi + 4) = float(fpu[0]);
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at822B45;
    ebp = memory<u32>(edi);
    eax = ebp;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    if ((eax & 0xE186ECu) == 0) goto at82295B;
    ecx = ebp;
    enter(c, entry - 0x78, game::exe::fn::pointEffect::stopAllParts, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x14E);  // PointEffect_StopChildren
    memory<u8>(ebp + 9) = u8(1);
    ebp = memory<u32>(edi);
    if (ebp == 0) goto at822955;
    ecx = ebp + 4;
    word7C = ecx;
    enter(c, entry - 0x7C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x162);
    if (eax != 0) goto at82294F;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x78, eax, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x16F);
at82294F:
    memory<u32>(edi) = 0;
at822955:
    memory<u32>(edi) = 0;
at82295B:
    if (part<u8>(word68, 3) == 0) goto at822B45;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    part<float>(word7C, 0) = float(fpu.pop());
    ecx = 1;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D098D0));
    part<float>(word80, 0) = float(fpu.pop());
    enter(c, entry - 0x80, game::exe::fn::random::between, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x1A6);  // Random_UniformFloatRange
    x0 = {};
    memory<float>(edi + 4) = float(fpu.pop());
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    fpu.push(part<float>(word60, 0));
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word60, 0);
    part<float>(word7C, 0) = float(fpu.pop());
    ecx = 1;
    word4C = x1.u[0];
    word38 = x1.u[0];
    word24 = x1.u[0];
    word10 = x1.u[0];
    word80 = x0.u[0];
    enter(c, entry - 0x80, game::exe::fn::random::between, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x23C);  // Random_UniformFloatRange
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(part<float>(word5C, 0));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= part<float>(word5C, 0);
    part<float>(word7C, 0) = float(fpu.pop());
    ecx = 1;
    word80 = x0.u[0];
    enter(c, entry - 0x80, game::exe::fn::random::between, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x268);  // Random_UniformFloatRange
    part<float>(word1C, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    eax = memory<u32>(esi + 0x1C);
    { const u32 result = u32(eax); zero = result == 0; }
    part<float>(word14, 0) = float(fpu.pop());
    { const u32 bits = word50; x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(esi + 0x28);
    word7C = 0;
    word80 = 0;
    word84 = 1;
    ecx = entry - 0x4C;
    word18 = x0.u[0];
    ebx = memory<u32>(edx + 0x4A4);
    word88 = ecx;
    if (!zero) goto at822A7F;
    ebp = 0;
    goto at822A87;
at822A7F:
    ebp = memory<u32>(esi + 0x20);
    ebp -= eax;
    ebp = u32(s32(ebp) >> 2);
at822A87:
    ecx = 0;
    enter(c, entry - 0x88, game::exe::fn::random::bits, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x2AE);  // RandomThreads_NextU32
    edx = 0;
    { const u64 number = wide(eax, edx); const u32 by = ebp; eax = u32(number / by); edx = u32(number % by); }
    ecx = memory<u32>(esi + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = edx;
    if (zero) goto at822AA7;
    eax = memory<u32>(esi + 0x20);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at822AAC;
at822AA7:
    enter(c, entry - 0x88, game::exe::fn::crt::invalidParameter, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x2CC);  // LIBCRT_unmatched_00bf6713
at822AAC:
    eax = memory<u32>(esi + 0x1C);
    word8C = ecx;
    ecx = (entry - 0x8C);
    eax = eax + ebp * 4;
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    { const u32 result = u32(eax); zero = result == 0; }
    word54 = (entry - 0x8C);
    if (zero) goto at822AD1;
    memory<u32>(ecx) = eax;
    eax += 4;
    word90 = eax;
    enter(c, entry - 0x90, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x2F1);
at822AD1:
    edx = ebx;
    ecx = entry - 0x58;
    enter(c, entry - 0x8C, game::exe::fn::effect::startOnNode, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x2FC);  // PointEffect_CreateWithParentMatrix
    eax = memory<u32>(eax);
    ebp = memory<u32>(edi);
    ebx = 0;
    { const u32 left = ebp, right = eax, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at822B15;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(edi) = eax;
    if (zero) goto at822AFA;
    eax += 4;
    word7C = eax;
    enter(c, entry - 0x7C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x31A);
at822AFA:
    if (ebp == ebx) goto at822B15;
    ecx = ebp + 4;
    word7C = ecx;
    enter(c, entry - 0x7C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x328);
    if (eax != 0) goto at822B15;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x78, eax, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x335);
at822B15:
    eax = word58;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at822B41;
    edi = eax;
    eax += 4;
    word7C = eax;
    enter(c, entry - 0x7C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x351);
    if (eax != 0) goto at822B3D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x78, eax, game::exe::fn::effects::BSP_UnitDamageSmoke_Tick + 0x35D);
at822B3D:
    word58 = ebx;
at822B41:
    ebx = word64;
at822B45:
    ebx += 1;
    goto at8228A3;
at822B4D:
    ecx = wordC;
    edi = word78;
    esi = word74;
    ebp = word70;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word6C;
    c.esp = entry + 8; return;
}

// 84BAD0
void Explosion_ApplyRadialDamage(Explosion* self, s32* to, float* to2, s32 arg2, s32 arg3, s32 arg4) {
    exe::Explosion_NotifyBlastSites(self, *to, *to2);
    if (g_E188A8->field_1FE4 != 2) {
        Object_7 local{};
        local.hitRecord_4.address = 0;
        local.hitRecord_8.address = 0;
        local.field_C = 0;
        exe::Explosion_GatherHitRecords(&local, self, *to, arg2, arg4, arg3);
        auto* hitRecord_4 = local.hitRecord_4.get();
        Vec3 place{};
        checked::checkIteratorRange(addressOf(hitRecord_4), local.hitRecord_8.address);
        for (;;) {
            auto* hitRecord_8 = local.hitRecord_8.get();
            checked::checkIteratorRange(local.hitRecord_4.address, addressOf(hitRecord_8));
            checked::checkIteratorOwner(addressOf(&local), addressOf(&local));
            if (hitRecord_4 == hitRecord_8) break;
            checked::checkIterator(addressOf(&local) != 0);
            checked::checkIterator(addressOf(hitRecord_4) < local.hitRecord_8.address);
            hitRecord_4->field_28 = *to2;
            exe::HitRecord_SetShot(hitRecord_4, arg4);
            hitRecord_4->place = self->field_0;
            hitRecord_4->ignoreFalloff = self->field_4;
            hitRecord_4->armourSelector = self->ignoreFalloff;
            hitRecord_4->field_2C = u8(arg2);
            if (hitRecord_4->unit != arg3) {
                place.x = 0.0f;
                place.y = 1.0f;
                place.z = 0.0f;
                exe::DeferredEntityEventQueue_Push(hitRecord_4, &place);
            }
            checked::checkIterator(addressOf(hitRecord_4) < local.hitRecord_8.address);
            hitRecord_4 = advance(hitRecord_4, 84);
        }
        auto* hitRecord_42 = local.hitRecord_4.get();
        if (hitRecord_42) {
            auto* hitRecord_82 = local.hitRecord_8.get();
            for (; hitRecord_42 != hitRecord_82; hitRecord_42 = advance(hitRecord_42, 84)) exe::HitRecord_Destroy(hitRecord_42);
            exe::free(local.hitRecord_4);
        }
    }
}

// 852970
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_852970(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word20 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x10) != 0) goto at8529BC;
    word24 = edi;
    edi = memory<u32>(esi + 4);
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at85298D;
    ecx = edi;
    enter(c, entry - 0x24, game::exe::fn::node::refreshWorld, game::exe::fn::submarinePeriscopeDebris::step + 0x1D);  // Transform_RefreshWorldMatrix
at85298D:
    edi += 0xF0u;
    word28 = edi;
    ecx = esi + 0x2C;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::submarinePeriscopeDebris::step + 0x2C);  // Matrix_Copy4x4X87
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = entry - 0xC;
    word28 = edx;
    enter(c, entry - 0x28, eax, game::exe::fn::submarinePeriscopeDebris::step + 0x3A);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x14) = float(fpu.pop());
    edi = word24;
    fpu.push(memory<float>(eax + 4));
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x1C) = float(fpu.pop());
at8529BC:
    if (memory<u32>(esi + 0x10) != 1) goto at852B43;
    fpu.push(memory<float>(esi + 0x14));
    ecx = entry - 0x18;
    fpu.push(part<float>(arg1, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1C));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x5C));
    fpu[0] = fpu.add(fpu[0], part<float>(word18, 0));
    memory<float>(esi + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x60));
    fpu[0] = fpu.add(fpu[0], part<float>(word14, 0));
    memory<float>(esi + 0x60) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x64));
    memory<float>(esi + 0x64) = float(fpu.pop());
    { const u32 bits = memory<u32>(esi + 0x20); x0 = {}; x0.u[0] = bits; }
    word18 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x24); x0 = {}; x0.u[0] = bits; }
    word14 = x0.u[0];
    { const u32 bits = memory<u32>(esi + 0x28); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    enter(c, entry - 0x20, game::exe::fn::math::length, game::exe::fn::submarinePeriscopeDebris::step + 0xBF);  // Vector3_LengthFloatThreshold
    fpu[0] = fpu.mul(fpu[0], part<float>(arg1, 0));
    ecx = entry - 0x18;
    part<float>(word1C, 0) = float(fpu.pop());
    enter(c, entry - 0x20, game::exe::fn::math::normalize, game::exe::fn::submarinePeriscopeDebris::step + 0xD0);  // Geometry_NormalizeVectorWithFloor
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A23C));
    fpu.push(part<float>(word1C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (carry || zero) goto at852A65;
    ecx = esi + 0x2C;
    word24 = ecx;
    edx = entry - 0x18;
    part<float>(word24, 0) = float(fpu.pop());
    word28 = edx;
    edx = ecx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_Matrix_RotateBasisAboutAxis, game::exe::fn::submarinePeriscopeDebris::step + 0xF3);  // Matrix_RotateBasisAboutAxis
    goto at852A67;
at852A65:
     fpu.drop();
at852A67:
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    edx = esi + 0x2C;
    word24 = edx;
    enter(c, entry - 0x24, eax, game::exe::fn::submarinePeriscopeDebris::step + 0x105);
    fpu.push(memory<float>(esi + 0x18));
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3DE0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x14));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CF1748));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x18));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1C));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word18, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(part<float>(word14, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x14));
    fpu[0] = fpu.sub(fpu[0], part<float>(wordC, 0));
    memory<float>(esi + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x18));
    fpu[0] = fpu.sub(fpu[0], part<float>(word8, 0));
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x1C));
    fpu[0] = fpu.sub(fpu[0], part<float>(word4, 0));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D0BEB0));
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x28));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word18, 0) = float(fpu.pop());
    fpu.push(part<float>(word8, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word14, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x20));
    fpu[0] = fpu.sub(fpu[0], part<float>(word18, 0));
    memory<float>(esi + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x24));
    fpu[0] = fpu.sub(fpu[0], part<float>(word14, 0));
    memory<float>(esi + 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x28));
    fpu[0] = fpu.sub(fpu[0], part<float>(word10, 0));
    memory<float>(esi + 0x28) = float(fpu.pop());
at852B43:
    esi = word20;
    c.esp = entry + 8; return;
}

// 8533E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_8533E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_SubmarinePeriscopeDebris_Init);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x18u;
    eax = memory<u32>(esp + 0x28);
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    memory<u32>(esi + 4) = eax;
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x14) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x18) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x1C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x20) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x24) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    push(c, edi);
    memory<u32>(esi + 0x28) = x0.u[0];
    ecx = memory<u32>(esi);
    edi = 0;
    memory<u32>(esi + 0x10) = edi;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x10);
    enter(c, esp, eax, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x80);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x8A);  // NativeString_Assign
    push(c, 1);
    push(c, 0x19u);
    ecx = esp + 0x14;
    memory<u32>(esp + 0x34) = edi;
    memory<u32>(esp + 0x14) = edi;
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0xA3);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x10);
    if (ebx == edi) goto at8534A1;
    ecx = memory<u32>(esp + 0xC);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::PeriszkopSullyesztoDolog);  // "PeriszkopSullyesztoDolog:"
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0xBE);  // _memcpy
    esp += 0xCu;
at8534A1:
    push(c, ebp);
    edx = esp + 0x18;
    push(c, edx);
    eax = esp + 0x24;
    push(c, eax);
    ecx = esp + 0x18;
    memory<u8>(esp + 0x38) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0xDA);  // NativeString_Concat
    edi = eax;
    ebp = esi + 8;
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x30) = u8(2);
    if (zero) goto at8534ED;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0xF4);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at8534ED;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(ebp + 4);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x10A);  // _memcpy
    esp += 0xCu;
at8534ED:
    ecx = memory<u32>(esp + 0x24);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x30) = u8(1);
    ebp = pop(c);
    if (zero) goto at853512;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x12B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x132);  // SizedStoragePool_ReturnBlock
at853512:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x2C) = u8(0);
    if (zero) goto at853532;
    eax = memory<u32>(esp + 0xC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x14B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x152);  // SizedStoragePool_ReturnBlock
at853532:
    eax = memory<u32>(esp + 0x18);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    if (zero) goto at853559;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x172);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x179);  // SizedStoragePool_ReturnBlock
at853559:
    edi = memory<u32>(esi + 4);
    if ((memory<u8>(edi + 0x5C) & 2) != 0) goto at853569;
    ecx = edi;
    enter(c, esp, game::exe::fn::node::refreshWorld, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x189);  // Transform_RefreshWorldMatrix
at853569:
    edi += 0xF0u;
    push(c, edi);
    ecx = esi + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_Matrix_Copy4x4X87, game::exe::fn::ships::BSP_SubmarinePeriscopeDebris_Init + 0x198);  // Matrix_Copy4x4X87
    ecx = memory<u32>(esp + 0x24);
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x24u;
    c.esp = esp + 8; return;
}

// 853590
s32 SubmarineUnit_OnKilledReleasePeriscopeEffects(SubmarineUnit* self) {
    auto* pointEffect_1228 = self->pointEffect_1228.get();
    if (pointEffect_1228) {
        exe::PointEffect_StopChildren(pointEffect_1228);
        pointEffect_1228->field_9 = 1;
        auto* pointEffect_12282 = self->pointEffect_1228.get();
        if (pointEffect_12282) {
            letGo(pointEffect_12282);
            self->pointEffect_1228.address = 0;
        }
        self->pointEffect_1228.address = 0;
    }
    const s32 value_1224 = self->field_1224;
    if (value_1224 != 0) {
        as<String>(pointer<void>(value_1224 + 8))->destroy();
        exe::free(value_1224);
        self->field_1224 = 0;
    }
    exe::UnitController_ClearHullShapeFields(self->unitController_1018);
    exe::ShipUnit_StopWreckEffects(self);
    return exe::Unit_ReleaseEffects(self);
}

// 858260
Node* NativeTraceline_Construct(Node* self, s32 arg1) {
    exe::GeneratedModel_Construct(self, arg1);
    auto* firstChild = self->firstChild.get();
    self->vtable = kTable_Node;
    self->field_188 = 0;
    self->field_194 = 0;
    self->field_195 = 0;
    self->field_198 = 0.0f;
    self->field_1A4 = 0.0f;
    self->field_1A8 = 0;
    self->field_19C = 1.0f;
    self->field_1A0 = 0.0f;
    self->field_1AC = 0.0f;
    self->field_1B4 = 0;
    self->field_1B0 = 0;
    self->views = 1;
    while (firstChild) {
        exe::NativeNode_SetHierarchyMask(firstChild, 1);
        firstChild = firstChild->field_3C.get();
    }
    return self;
}

// 865B80
RainDescriptor* RainDescriptor_Construct(RainDescriptor* self) {
    auto* string = &self->minLength18;
    self->dropCount0c = kTable_RainDescriptor;
    string->length = 0;
    string->characters.address = 0;
    at<s32>(string, 48) = -0x7F2F2F01;
    self->emitter = 0;
    exe::NativeString_Resize(string, 12, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(kText_raindrop_tga), u32(string->length));
    self->field_30 = 15.0f;
    self->field_2C = 2e+01f;
    self->colour34 = 0.95f;
    self->emitter38 = 0.9f;
    self->field_10 = 0.1f;
    self->field_14 = 0.02f;
    self->speed20 = 1.4e+03f;
    self->field_20 = 3.0f;
    self->field_24 = -12.0f;
    self->field_28 = 3.0f;
    self->field_34 = -0x7F2F2F01;
    return self;
}

// 865CB0
RainDescriptor* function_865CB0(RainDescriptor* self, u32 arg1) {
    self->dropCount0c = kTable_RainDescriptor;
    self->minLength18.destroy();
    if (arg1 & 1) exe::free(self);
    return self;
}

// 865E00
s32 LIBINST_word_array_begin(LIBINST* self) {
    return self->field_0;
}

// 865E10
s32 LIBINST_word_array_end(LIBINST* self) {
    return self->field_0 + self->field_4 * 4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_822560), "auto_effects", "function_822560", GAME_MEMBER(function_822560)},
    {EXE_ROW(fn::effects::BSP_UnitDamageSmoke_GrowSlots), "auto_effects", "UnitDamageSmoke_GrowSlots", GAME_MEMBER(UnitDamageSmoke_GrowSlots)},
    {s32(game::exe::fn::effects::BSP_UnitDamageSmoke_Tick), "auto_effects", "UnitDamageSmoke_Tick", enter_8227E0},
    {EXE_ROW(fn::shot::burstDamage), "auto_effects", "Explosion_ApplyRadialDamage", GAME_REGISTERS(Explosion_ApplyRadialDamage)},
    {EXE_ROW(fn::submarinePeriscopeDebris::step), "auto_effects", "SubmarinePeriscopeDebris_Step", enter_852970},
    {EXE_ROW(fn::ships::BSP_SubmarinePeriscopeDebris_Init), "auto_effects", "SubmarinePeriscopeDebris_Init", enter_8533E0},
    {EXE_ROW(fn::effects::SubmarineUnit_OnKilledReleasePeriscopeEffects), "auto_effects", "SubmarineUnit_OnKilledReleasePeriscopeEffects", GAME_MEMBER(SubmarineUnit_OnKilledReleasePeriscopeEffects)},
    {EXE_ROW(fn::effects::traceConstruct), "auto_effects", "NativeTraceline_Construct", GAME_MEMBER(NativeTraceline_Construct)},
    {EXE_ROW(fn::effects::RainDescriptor_Construct), "auto_effects", "RainDescriptor_Construct", GAME_MEMBER(RainDescriptor_Construct)},
    {EXE_ROW(fn::effects::function_865CB0), "auto_effects", "function_865CB0", GAME_MEMBER(function_865CB0)},
    {EXE_ROW(fn::effects::LIBINST_word_array_begin), "auto_effects", "LIBINST_word_array_begin", GAME_MEMBER(LIBINST_word_array_begin)},
    {EXE_ROW(fn::effects::LIBINST_word_array_end), "auto_effects", "LIBINST_word_array_end", GAME_MEMBER(LIBINST_word_array_end)},
};
extern "C" const x32::Fn k3a_00822560 = GAME_MEMBER(function_822560); extern "C" void k3_00822560(x32::Cpu& c) { k3a_00822560(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0084BAD0 = GAME_REGISTERS(Explosion_ApplyRadialDamage); extern "C" void k3_0084BAD0(x32::Cpu& c) { k3a_0084BAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
