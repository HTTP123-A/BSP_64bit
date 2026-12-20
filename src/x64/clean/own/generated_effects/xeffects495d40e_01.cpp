// xeffects495d40e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects495d40e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects495d40e {
namespace {
// 495D40
void function_495D40(Object_1* self, s32 arg1, s32 arg2, Object_2* object, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22) {
    Object_4& local = argumentObject<Object_4>(2);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_8.address - addressOf(child_4)) / 84;
        value = value2;
    }
    if (value < u32(arg1)) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 84;
            value3 = value4;
        }
        auto* child_8 = self->field_8.get();
        checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
        exe::STL_Vector_InsertN_Record54(self, self, child_8, arg1 - value3, &local);
        return;
    }
    if (child_4) {
        auto* child_82 = self->field_8.get();
        const u32 value5 = s32(addressOf(child_82) - addressOf(child_4)) / 84;
        if (u32(arg1) < value5) {
            checked::checkIteratorRange(addressOf(child_4), addressOf(child_82));
            auto* child_42 = self->field_4.get();
            checked::checkIteratorRange(addressOf(child_42), self->field_8.address);
            const s32 value6 = addressOf(advance(child_42, s32(u32(arg1) * 84)));
            local.field_4.address = addressOf(child_42);
            checked::checkIteratorPoint(self, value6);
            exe::function_48E100(self, &local, self, value6, self, child_82);
        }
    }
}

// 498E60
PlaneDebrisSpawner* PlaneDebrisSpawner_Construct(PlaneDebrisSpawner* self, s32 arg1, Observer* observer) {
    exe::ListChildNode_Construct(self, arg1);
    self->field_0 = kTable_PlaneDebrisSpawner;
    self->field_20.field_4.address = 0;
    self->field_20.field_8.address = 0;
    self->field_20.field_C = 0;
    auto* callbackOwner = &self->field_30;
    callbackOwner->field_4 = 0;
    callbackOwner->field_8 = 0;
    callbackOwner->field_C = 0;
    callbackOwner->observer_14.address = 0;
    callbackOwner->field_10 = 1;
    callbackOwner->field_0 = kTable_PlaneDebrisSpawner_;
    self->field_4 = 1;
    auto* observer_14 = callbackOwner->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, callbackOwner);
        callbackOwner->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, callbackOwner);
    }
    self->field_48 = 1;
    self->field_49 = 0;
    self->field_4C = exe::Random_UniformFloatRange(0, 0, g_E186F4 - g_E186F8);
    return self;
}

// 498F80
PlaneDebrisSpawner* PlaneDebrisSpawner_Create(PlaneDebrisSpawner* self, Observer* observer) {
    auto* allocate2 = as<PlaneDebrisSpawner>(allocate(80u));
    if (!allocate2) return nullptr;
    return exe::PlaneDebrisSpawner_Construct(allocate2, self->field_8, observer);
}

// 49A580
// to be polished: plain form, because: a value that is never set
void enter_49A580(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word7C = memory<u32>(entry - 0x7C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_PlaneDebrisSpawner_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    word24 = edi;
    word10 = ecx;
    memory<u32>(ecx) = game::exe::var::rdata::rdata_CE6830;
    { const u8 left = memory<u8>(ecx + 0x49), right = 0, result = u8(left - right); zero = result == 0; }
    word4 = 2;
    if (zero) goto at49A5BB;
    memory<u32>(game::exe::var::data::data_E186E8) -= 1;
at49A5BB:
    edi = 0;
    esi = ecx + 0x20;
    ebx = 0;
at49A5C2:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49A66E;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi >= eax) goto at49A66E;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49A60C;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at49A611;
at49A60C:
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x91);  // LIBCRT_unmatched_00bf6713
at49A611:
    eax = memory<u32>(esi + 4);
    ebp = memory<u32>(ebx + eax);
    if (ebp == 0) goto at49A633;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x114);
    word28 = 0;
    ecx = ebp;
    enter(c, entry - 0x28, eax, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0xAA);
    word28 = 2;
    ecx = ebp;
    enter(c, entry - 0x28, game::exe::fn::entity::remove, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0xB3);  // MissionEntity_Kill
at49A633:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49A654;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at49A659;
at49A654:
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0xD9);  // LIBCRT_unmatched_00bf6713
at49A659:
    ecx = memory<u32>(esi + 4);
    memory<u32>(ebx + ecx) = 0;
    edi += 1;
    ebx += 0x54u;
    goto at49A5C2;
at49A66E:
    ebp = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebp) goto at49A67B;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0xFB);  // LIBCRT_unmatched_00bf6713
at49A67B:
    edi = memory<u32>(esi + 4);
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word14 = edi;
    if (carry || zero) goto at49A68C;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x10C);  // LIBCRT_unmatched_00bf6713
at49A68C:
    if (esi == esi) goto at49A695;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x115);  // LIBCRT_unmatched_00bf6713
at49A695:
    if (edi == ebp) goto at49A6DF;
    ebx = memory<u32>(esi + 8);
    ecx = ebx;
    ecx -= ebp;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edi = eax;
    eax = word14;
    edi = edi * 0x54u;
    edi += eax;
    if (ebp == ebx) goto at49A6DC;
    eax -= ebp;
    word14 = eax;
    goto at49A6CC;
at49A6C8:
    eax = word14;
at49A6CC:
    word28 = ebp;
    ecx = eax + ebp;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_Record54_CopyAssign_0047F930, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x155);  // Record54_CopyAssign_0047F930
    ebp += 0x54u;
    if (ebp != ebx) goto at49A6C8;
at49A6DC:
    memory<u32>(esi + 8) = edi;
at49A6DF:
    word14 = (entry - 0x78);
    ebp = 0;
    word7C = ebp;
    ecx = esi;
    enter(c, entry - 0x7C, game::exe::fn::effects::fn_495D40, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x170);
    ebx = word10;
    edi = ebx + 0x30;
    word14 = edi;
    memory<u32>(edi) = game::exe::var::rdata::rdata_CE6430;
    ecx = memory<u32>(edi + 0x14);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto at49A714;
    edx = edi;
    enter(c, entry - 0x24, game::exe::fn::entity::watchEnds, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x194);  // Observer_UnregisterPair
at49A714:
    ecx = edi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0x24, game::exe::fn::observer::end, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x1A0);  // CallbackOwner_Destroy
    eax = memory<u32>(esi + 4);
    if (eax == ebp) goto at49A730;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x1AD);  // _free
at49A730:
    ecx = ebx;
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi + 8) = ebp;
    memory<u32>(esi + 0xC) = ebp;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_ListNode_Destruct, game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct + 0x1C8);  // ListNode_Destruct
    ecx = wordC;
    edi = word24;
    esi = word20;
    ebp = word1C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word18;
    c.esp = entry + 4; return;
}

// 49A760
// to be polished: plain form, because: a value that is never set
void enter_49A760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C);
    u32 &word70 = memory<u32>(entry - 0x70), &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C);
    u32 &word80 = memory<u32>(entry - 0x80), &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C);
    u32 &word90 = memory<u32>(entry - 0x90), &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C);
    u32 &wordA0 = memory<u32>(entry - 0xA0), &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8), &wordAC = memory<u32>(entry - 0xAC);
    u32 &wordB0 = memory<u32>(entry - 0xB0), &wordB4 = memory<u32>(entry - 0xB4), &wordB8 = memory<u32>(entry - 0xB8), &wordBC = memory<u32>(entry - 0xBC);
    u32 &wordC0 = memory<u32>(entry - 0xC0), &wordC4 = memory<u32>(entry - 0xC4), &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC);
    u32 &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4), &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC);
    u32 &wordE0 = memory<u32>(entry - 0xE0), &wordE4 = memory<u32>(entry - 0xE4), &wordE8 = memory<u32>(entry - 0xE8), &wordEC = memory<u32>(entry - 0xEC);
    u32 &wordF0 = memory<u32>(entry - 0xF0), &wordF4 = memory<u32>(entry - 0xF4), &wordF8 = memory<u32>(entry - 0xF8), &wordFC = memory<u32>(entry - 0xFC);
    u32 &word100 = memory<u32>(entry - 0x100), &word104 = memory<u32>(entry - 0x104), &word108 = memory<u32>(entry - 0x108), &word10C = memory<u32>(entry - 0x10C);
    u32 &word110 = memory<u32>(entry - 0x110), &word114 = memory<u32>(entry - 0x114), &word118 = memory<u32>(entry - 0x118), &word11C = memory<u32>(entry - 0x11C);
    u32 &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    u32 &word130 = memory<u32>(entry - 0x130), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C), &word140 = memory<u32>(entry - 0x140);
    u32 &word144 = memory<u32>(entry - 0x144), &word148 = memory<u32>(entry - 0x148), &word14C = memory<u32>(entry - 0x14C), &word150 = memory<u32>(entry - 0x150);
    u32 &word154 = memory<u32>(entry - 0x154), &word158 = memory<u32>(entry - 0x158), &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160);
    u32 &word164 = memory<u32>(entry - 0x164), &word1B4 = memory<u32>(entry - 0x1B4);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_PlaneDebris_Spawn;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    { const u8 left = memory<u8>(ecx + 0x49), right = 0, result = u8(left - right); zero = result == 0; }
    word150 = ebx;
    word154 = ebp;
    word158 = esi;
    word15C = edi;
    word138 = ecx;
    if (!zero) goto at49B1CC;
    memory<u8>(ecx + 0x49) = u8(1);
    memory<u32>(game::exe::var::data::data_E186E8) += 1;
    esi = memory<u32>(ecx + 0x44);
    ebx = 0;
    if (esi == ebx) goto at49B1CC;
    if (memory<u8>(esi + 0xC8) != u8(ebx)) goto at49A7B4;
    ecx = esi;
    enter(c, entry - 0x15C, game::exe::fn::entity::refreshWorld, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x54);  // EntityPose_RefreshWorld
at49A7B4:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    ecx = entry - 0x118;
    word160 = ecx;
    ecx = esi;
    edi = esi + 0xCC;
    enter(c, entry - 0x160, edx, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x68);
    ecx = esi;
    enter(c, entry - 0x15C, game::exe::fn::planes::turnsWell, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x6F);  // Unit_UsesSmallTurnRollLimit
    ecx = memory<u32>(game::exe::var::data::data_E18760);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word148, 3) = u8(u8(eax));
    if (!zero) goto at49A7E5;
    ebp = 0;
    word13C = ebp;
    goto at49A7F5;
at49A7E5:
    eax = memory<u32>(game::exe::var::data::data_E18764);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    word13C = eax;
    ebp = eax;
at49A7F5:
    word130 = ebx;
    word12C = ebx;
    word128 = ebx;
    word160 = ebx;
    word164 = ebp;
    ecx = entry - 0x134;
    word4 = ebx;
    enter(c, entry - 0x164, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0xB3);  // STL_CheckedDwordVector_Resize_00492210
    esi = 0;
    if (s32(ebp) <= s32(ebx)) goto at49A848;
at49A820:
    ecx = word130;
    if (ecx == ebx) goto at49A835;
    eax = word12C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at49A83E;
at49A835:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0xDA);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
at49A83E:
    memory<u32>(ecx + esi * 4) = ebx;
    esi += 1;
    if (s32(esi) < s32(ebp)) goto at49A820;
at49A848:
    if (part<u8>(word148, 3) == 0) goto at49A86E;
    eax = memory<u32>(game::exe::var::data::data_E18754);
    eax += 1;
    x0.f[0] = float(s32(eax));
    word160 = x0.u[0];
    x0.f[0] = float(s32(memory<u32>(game::exe::var::data::data_E18758)));
    goto at49A889;
at49A86E:
    ecx = memory<u32>(game::exe::var::data::data_E1874C);
    ecx += 1;
    x0.f[0] = float(s32(ecx));
    word160 = x0.u[0];
    x0.f[0] = float(s32(memory<u32>(game::exe::var::data::data_E18750)));
at49A889:
    ecx = 0;
    word164 = x0.u[0];
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x135);  // Random_UniformFloatRange
    eax = truncated(fpu.pop());  // to a whole number
    ebp = word138;
    ebp += 0x20u;
    ebx = eax;
    eax = memory<u32>(ebp + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word80 = ebp;
    if (!zero) goto at49A8B5;
    esi = 0;
    goto at49A8CB;
at49A8B5:
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    esi = edx;
    esi = esi >> 31;
    esi += edx;
at49A8CB:
    word10C = (entry - 0x1B0);
    ebx += esi;
    word1B4 = ebx;
    ecx = ebp;
    word10C = ebx;
    enter(c, entry - 0x1B4, game::exe::fn::effects::fn_495D40, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x186);
    { const u32 left = esi, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word11C = esi;
    if (!less) goto at49B1BB;
    ebx = word138;
    ebx += 0xDu;
    esi = esi * 0x54u;
    wordCC = ebx;
    word138 = esi;
    goto at49A91E;
at49A910:
    ebp = word80;
    ebx = wordCC;
at49A91E:
    eax = memory<u32>(ebp + 4);
    if (eax == 0) goto at49A941;
    ecx = memory<u32>(ebp + 8);
    ecx -= eax;
    eax = 0x30C30C31u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 4);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (word11C < eax) goto at49A946;
at49A941:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x1E6);  // LIBCRT_unmatched_00bf6713
at49A946:
    esi = memory<u32>(ebp + 4);
    esi += word138;
    { const u8 left = part<u8>(word148, 3), right = 0, result = u8(left - right); zero = result == 0; }
    ecx = ebx;
    if (zero) goto at49AA13;
    edx = game::exe::var::data::data_E1876C;
    enter(c, entry - 0x15C, game::exe::fn::other::BSP_WeightedIndex_PickBySeed, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x204);  // WeightedIndex_PickBySeed
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esi + 0x50) = eax;
    if (!less) goto at49A96F;
    eax = 0;
    goto at49A97C;
at49A96F:
    ecx = word13C;
    ecx += 0xFFFFFFFFu;
    if (s32(eax) <= s32(ecx)) goto at49A97C;
    eax = ecx;
at49A97C:
    memory<u32>(esi + 0x50) = eax;
at49A980:
    ecx = word130;
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = memory<u32>(esi + 0x50);
    if (zero) goto at49A998;
    eax = word12C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at49A9A1;
at49A998:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x23D);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
at49A9A1:
    edx = memory<u32>(game::exe::var::data::data_E18790);
    { const u32 result = u32(edx); zero = result == 0; }
    ebx = ecx + ebp * 4;
    ebp = memory<u32>(esi + 0x50);
    if (zero) goto at49A9BF;
    eax = memory<u32>(game::exe::var::data::data_E18794);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at49A9CE;
at49A9BF:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x264);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
    edx = memory<u32>(game::exe::var::data::data_E18790);
at49A9CE:
    eax = memory<u32>(ebx);
    if (s32(eax) < s32(memory<u32>(edx + ebp * 4))) goto at49A9EB;
    ecx = word13C;
    memory<u32>(esi + 0x50) += 1;
    if (s32(memory<u32>(esi + 0x50)) < s32(ecx)) goto at49A980;
    memory<u32>(esi + 0x50) = 0;
    goto at49A980;
at49A9EB:
    ebx = memory<u32>(esi + 0x50);
    ebp = 0;
    if (ecx == ebp) goto at49AA01;
    eax = word12C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at49AA0A;
at49AA01:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x2A6);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
at49AA0A:
    memory<u32>(ecx + ebx * 4) += 1;
    goto at49AACE;
at49AA13:
    edx = game::exe::var::data::data_E1879C;
    enter(c, entry - 0x15C, game::exe::fn::other::BSP_WeightedIndex_PickBySeed, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x2BD);  // WeightedIndex_PickBySeed
    { const u32 result = u32(eax); less = s32(result) < 0; }
    memory<u32>(esi + 0x50) = eax;
    if (!less) goto at49AA28;
    eax = 0;
    goto at49AA35;
at49AA28:
    ecx = word13C;
    ecx += 0xFFFFFFFFu;
    if (s32(eax) <= s32(ecx)) goto at49AA35;
    eax = ecx;
at49AA35:
    memory<u32>(esi + 0x50) = eax;
    goto at49AA40;
at49AA40:
    ecx = word130;
    { const u32 result = u32(ecx); zero = result == 0; }
    ebp = memory<u32>(esi + 0x50);
    if (zero) goto at49AA58;
    eax = word12C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at49AA61;
at49AA58:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x2FD);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
at49AA61:
    edx = memory<u32>(game::exe::var::data::data_E187B0);
    { const u32 result = u32(edx); zero = result == 0; }
    ebx = ecx + ebp * 4;
    ebp = memory<u32>(esi + 0x50);
    if (zero) goto at49AA7F;
    eax = memory<u32>(game::exe::var::data::data_E187B4);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    if (ebp < eax) goto at49AA8E;
at49AA7F:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x324);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
    edx = memory<u32>(game::exe::var::data::data_E187B0);
at49AA8E:
    eax = memory<u32>(ebx);
    if (s32(eax) < s32(memory<u32>(edx + ebp * 4))) goto at49AAAB;
    ecx = word13C;
    memory<u32>(esi + 0x50) += 1;
    if (s32(memory<u32>(esi + 0x50)) < s32(ecx)) goto at49AA40;
    memory<u32>(esi + 0x50) = 0;
    goto at49AA40;
at49AAAB:
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = memory<u32>(esi + 0x50);
    if (zero) goto at49AABF;
    eax = word12C;
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at49AAC8;
at49AABF:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x364);  // LIBCRT_unmatched_00bf6713
    ecx = word130;
at49AAC8:
    memory<u32>(ecx + ebx * 4) += 1;
    ebp = 0;
at49AACE:
    ecx = memory<u32>(game::exe::var::data::data_E18760);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esi + 0x50);
    if (zero) goto at49AAE9;
    eax = memory<u32>(game::exe::var::data::data_E18764);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (ebx < eax) goto at49AAF4;
at49AAE9:
    enter(c, entry - 0x15C, game::exe::fn::crt::invalidParameter, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x38E);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(game::exe::var::data::data_E18760);
at49AAF4:
    { const u8 left = part<u8>(word148, 3), right = 0, result = u8(left - right); zero = result == 0; }
    edx = memory<u32>(ecx + ebx * 4);
    memory<u32>(esi + 4) = edx;
    memory<u32>(esi) = ebp;
    memory<u8>(esi + 0x4C) = u8(1);
    if (zero) goto at49AB11;
    { const u32 bits = memory<u32>(game::exe::var::data::data_E18748); x0 = {}; x0.u[0] = bits; }
    goto at49AB19;
at49AB11:
    { const u32 bits = memory<u32>(game::exe::var::data::data_E18744); x0 = {}; x0.u[0] = bits; }
at49AB19:
    word100 = x0.u[0];
    fpu.push(part<float>(word100, 0));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(0.0);
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x3D6);  // Random_UniformFloatRange
    part<float>(word14C, 0) = float(fpu.pop());
    ecx = entry - 0x18;
    enter(c, entry - 0x15C, game::exe::fn::planes::randomDirection, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x3E6);  // Vector3f_SetRandomUnitDirection
    fpu.push(part<float>(word14C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax));
    part<float>(wordFC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordF8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 8));
    part<float>(wordF4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordFC, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    fpu.push(part<float>(wordF8, 0));
    memory<float>(esi + 0xC) = float(fpu.pop());
    fpu.push(part<float>(wordF4, 0));
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xC));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A3A0));
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    memory<float>(esi + 0xC) = float(fpu[0]);
    fpu.push(memory<float>(esi + 8));
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi));
    fpu.push(part<float>(word14C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word70, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word6C, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(word68, 0) = float(fpu.pop());
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x10));
    fpu.push(part<float>(word14C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word54, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x10));
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x20));
    part<float>(wordC8, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordC4, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x28));
    part<float>(wordC0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word58, 0));
    part<float>(wordB0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word54, 0));
    part<float>(wordAC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word50, 0));
    part<float>(wordA8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB0, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word70, 0));
    part<float>(word98, 0) = float(fpu.pop());
    fpu.push(part<float>(wordAC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word6C, 0));
    part<float>(word94, 0) = float(fpu.pop());
    fpu.push(part<float>(wordA8, 0));
    ecx = 0;
    fpu[0] = fpu.add(fpu[0], part<float>(word68, 0));
    part<float>(word90, 0) = float(fpu.pop());
    fpu.push(part<float>(word98, 0));
    memory<float>(esi + 8) = float(fpu.pop());
    fpu.push(part<float>(word94, 0));
    memory<float>(esi + 0xC) = float(fpu.pop());
    fpu.push(part<float>(word90, 0));
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x30));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 8));
    memory<float>(esi + 8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0xC));
    memory<float>(esi + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x38));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x10));
    memory<float>(esi + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE684C));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x58A);  // Random_UniformFloatRange
    part<float>(word40, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE684C));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x5AE);  // Random_UniformFloatRange
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE684C));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x5D2);  // Random_UniformFloatRange
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word40, 0));
    ecx = 0;
    memory<float>(esi + 0x20) = float(fpu.pop());
    fpu.push(part<float>(word3C, 0));
    memory<float>(esi + 0x24) = float(fpu.pop());
    fpu.push(part<float>(word38, 0));
    memory<float>(esi + 0x28) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x2C));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x28));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x611);  // Random_UniformFloatRange
    memory<float>(esi + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6848));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x631);  // Random_UniformFloatRange
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6848));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x652);  // Random_UniformFloatRange
    part<float>(word144, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE38B8));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE6848));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x673);  // Random_UniformFloatRange
    x0 = {};
    part<float>(word140, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    fpu.push(0.0);
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at49ADF0;
    word14C = 0xFFFFFFFFu;
    goto at49AE07;
at49ADF0:
    { const u32 bits = word14C; x1 = {}; x1.u[0] = bits; }
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word14C = 1;
    if (!carry && !zero) goto at49AE07;
    word14C = ebp;
at49AE07:
    { const u32 bits = word144; x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at49AE1C;
    word144 = 0xFFFFFFFFu;
    goto at49AE2D;
at49AE1C:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word144 = 1;
    if (!carry && !zero) goto at49AE2D;
    word144 = ebp;
at49AE2D:
    { const u32 bits = word140; x1 = {}; x1.u[0] = bits; }
    if (!(x0.f[0] > x1.f[0])) goto at49AE42;
    word140 = 0xFFFFFFFFu;
    goto at49AE53;
at49AE42:
    { const double left = x1.f[0], right = x0.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    word140 = 1;
    if (!carry && !zero) goto at49AE53;
    word140 = ebp;
at49AE53:
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x4C));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x48));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x70D);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], part<s32>(word140, 0));
    eax = memory<u32>(esi + 4);
    ecx = 0;
    part<float>(wordE4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x4C));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x48));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x732);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], part<s32>(word144, 0));
    eax = memory<u32>(esi + 4);
    ecx = 0;
    part<float>(wordE0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x4C));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x48));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x757);  // Random_UniformFloatRange
    fpu[0] = fpu.mul(fpu[0], part<s32>(word14C, 0));
    { const u32 bits = wordE4; x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x2C) = x0.u[0];
    ecx = 0;
    part<float>(wordDC, 0) = float(fpu.pop());
    fpu.push(part<float>(wordE0, 0));
    memory<float>(esi + 0x30) = float(fpu.pop());
    fpu.push(part<float>(wordDC, 0));
    memory<float>(esi + 0x34) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x54));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x50));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x79B);  // Random_UniformFloatRange
    eax = memory<u32>(esi + 4);
    part<float>(wordF0, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x54));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x50));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x7B9);  // Random_UniformFloatRange
    eax = memory<u32>(esi + 4);
    part<float>(wordEC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x54));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x50));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x7D7);  // Random_UniformFloatRange
    part<float>(wordE8, 0) = float(fpu.pop());
    fpu.push(part<float>(wordF0, 0));
    ecx = 0;
    memory<float>(esi + 0x38) = float(fpu.pop());
    fpu.push(part<float>(wordEC, 0));
    memory<float>(esi + 0x3C) = float(fpu.pop());
    fpu.push(part<float>(wordE8, 0));
    memory<float>(esi + 0x40) = float(fpu.pop());
    eax = memory<u32>(esi + 4);
    fpu.push(memory<float>(eax + 0x44));
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x40));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x80A);  // Random_UniformFloatRange
    eax = memory<u32>(esi + 4);
    memory<float>(esi + 0x48) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x34));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x30));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x827);  // Random_UniformFloatRange
    eax = memory<u32>(esi + 4);
    part<float>(word140, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x3C));
    part<float>(word160, 0) = float(fpu.pop());
    ecx = 0;
    fpu.push(memory<float>(eax + 0x38));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x845);  // Random_UniformFloatRange
    part<float>(word144, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A264));
    ecx = 0;
    part<float>(word160, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE684C));
    part<float>(word164, 0) = float(fpu.pop());
    enter(c, entry - 0x164, game::exe::fn::random::between, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0x866);  // Random_UniformFloatRange
    part<float>(word14C, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word120, 0) = float(fpu.pop());
    fpu.push(part<float>(word120, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x10));
    part<float>(wordA4, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x14));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordA0, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x18));
    part<float>(word9C, 0) = float(fpu.pop());
    fpu.push(part<float>(word14C, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word104, 0) = float(fpu.pop());
    fpu.push(part<float>(word104, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi));
    part<float>(wordBC, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 4));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(wordB8, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 8));
    part<float>(wordB4, 0) = float(fpu.pop());
    fpu.push(part<float>(wordBC, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA4, 0));
    part<float>(word8C, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB8, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(wordA0, 0));
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(wordB4, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word9C, 0));
    part<float>(word84, 0) = float(fpu.pop());
    fpu.push(part<float>(word144, 0));
    x32::x87_cos(&fpu[0]);
    part<float>(word124, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x20));
    fpu.push(part<float>(word124, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word64, 0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x24));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word60, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(edi + 0x28));
    part<float>(word5C, 0) = float(fpu.pop());
    fpu.push(part<float>(word144, 0));
    x32::x87_sin(&fpu[0]);
    part<float>(word108, 0) = float(fpu.pop());
    fpu.push(part<float>(word108, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], part<float>(word8C, 0));
    part<float>(word7C, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word78, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word84, 0));
    part<float>(word74, 0) = float(fpu.pop());
    fpu.push(part<float>(word7C, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word64, 0));
    part<float>(word4C, 0) = float(fpu.pop());
    fpu.push(part<float>(word78, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word60, 0));
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word74, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word5C, 0));
    eax = word11C;
    word138 += 0x54u;
    eax += 1;
    { const u32 left = eax, right = word10C, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word4C, 0));
    word11C = eax;
    fpu.push(part<float>(word140, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word34, 0) = float(fpu.pop());
    fpu.push(part<float>(word48, 0));
    fpu[0] = fpu.mul(fpu[0], fpu[1]);
    part<float>(word30, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word44, 0));
    part<float>(word2C, 0) = float(fpu.pop());
    fpu.push(part<float>(word118, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word34, 0));
    part<float>(wordD8, 0) = float(fpu.pop());
    fpu.push(part<float>(word114, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(wordD4, 0) = float(fpu.pop());
    fpu.push(part<float>(word110, 0));
    fpu[0] = fpu.add(fpu[0], part<float>(word2C, 0));
    part<float>(wordD0, 0) = float(fpu.pop());
    fpu.push(part<float>(wordD8, 0));
    memory<float>(esi + 0x14) = float(fpu.pop());
    fpu.push(part<float>(wordD4, 0));
    memory<float>(esi + 0x18) = float(fpu.pop());
    fpu.push(part<float>(wordD0, 0));
    memory<float>(esi + 0x1C) = float(fpu.pop());
    if (less) goto at49A910;
at49B1BB:
    eax = word130;
    if (eax == 0) goto at49B1CC;
    word160 = eax;
    enter(c, entry - 0x160, game::exe::fn::ship::deleteSlot, game::exe::fn::planes::BSP_PlaneDebris_Spawn + 0xA69);  // _free
at49B1CC:
    ecx = wordC;
    edi = word15C;
    esi = word158;
    ebp = word154;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word150;
    c.esp = entry + 4; return;
}

// 4AD670
void function_4AD670() {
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

// 4AD6E0
void function_4AD6E0() {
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

// 4AF290
void ShipExplosion_LoadGlobals() {
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    g_E187D4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject3), &luaObject2, kText_DeviceExplosionChanceDistRange), &luaObject, 1));
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, 0)));
    g_E187D0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject), &luaObject2, kText_DeviceExplosionChanceDistRange), &luaObject3, 2));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0)));
    g_E187CC = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject), &luaObject2, kText_DeviceExplosionChanceDistMul), &luaObject3, 1));
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, 0)));
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject6_{};
    LuaObject& luaObject6 = luaObject6_.part;
    g_E187C8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject6), &luaObject5, kText_DeviceExplosionChanceDistMul), &luaObject4, 2));
    exe::LuaObject_Destruct(&luaObject6, exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Destruct(&luaObject4, 0)));
    ShipExplosion* shipExplosion = nullptr;
    for (;;) {
        const s32 partsTable = exe::ShipExplosion_ReadPartsTable(shipExplosion, 0);
        shipExplosion = advance(shipExplosion, 1);
        if (partsTable == 0) return;
    }
}

// 4B18B0
void Wreck_TickPhases(Wreck* self, float x1) {
    const float x = self->field_198 - x1;
    self->field_198 = x;
    if (!(0.0f > x)) return;
    --self->field_194;
    const s32 value_194 = self->field_194;
    if (value_194 == 1) {
        exe::PointEffect_StopChildren(self->pointEffect_18C);
        const float x_48 = self->field_188->field_48;
        self->field_198 = exe::Random_UniformFloatRange(0, x_48, x_48);
        return;
    }
    if (value_194 != 0) {
        exe::MissionEntity_Kill(self, 2);
        return;
    }
    exe::PointEffect_StopChildren(self->pointEffect_190);
    const float x_50 = self->field_188->field_50;
    self->field_198 = exe::Random_UniformFloatRange(0, x_50, x_50);
}

// 4B1F20
Wreck* function_4B1F20(Wreck* self, u32 arg1) {
    auto* wreck = advance(self, -36);
    exe::Wreck_Destruct(wreck);
    if (arg1 & 1) exe::free(wreck);
    return wreck;
}

// 4B1F30
Wreck* function_4B1F30(Wreck* self, u32 arg1) {
    auto* wreck = advance(self, -16);
    exe::Wreck_Destruct(wreck);
    if (arg1 & 1) exe::free(wreck);
    return wreck;
}

// 4B1F40
s32 Wreck_IsKindOf(Wreck* self, s32 arg1) {
    if (arg1 != 59 && arg1 != 55 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::fn_495D40), "auto_effects", "function_495D40", GAME_MEMBER(function_495D40)},
    {EXE_ROW(fn::planes::BSP_PlaneDebrisSpawner_Construct), "auto_effects", "PlaneDebrisSpawner_Construct", GAME_MEMBER(PlaneDebrisSpawner_Construct)},
    {EXE_ROW(fn::planes::BSP_PlaneDebrisSpawner_Create), "auto_effects", "PlaneDebrisSpawner_Create", GAME_MEMBER(PlaneDebrisSpawner_Create)},
    {s32(game::exe::fn::planes::BSP_PlaneDebrisSpawner_Destruct), "auto_effects", "PlaneDebrisSpawner_Destruct", enter_49A580},
    {s32(game::exe::fn::planes::BSP_PlaneDebris_Spawn), "auto_effects", "PlaneDebris_Spawn", enter_49A760},
    {EXE_ROW(fn::effects::function_4AD670), "auto_effects", "function_4AD670", GAME_STDCALL(function_4AD670)},
    {EXE_ROW(fn::effects::function_4AD6E0), "auto_effects", "function_4AD6E0", GAME_STDCALL(function_4AD6E0)},
    {EXE_ROW(fn::ships::BSP_ShipExplosion_LoadGlobals), "auto_effects", "ShipExplosion_LoadGlobals", GAME_STDCALL(ShipExplosion_LoadGlobals)},
    {EXE_ROW(fn::effects::Wreck_TickPhases), "auto_effects", "Wreck_TickPhases", GAME_MEMBER(Wreck_TickPhases)},
    {EXE_ROW(fn::effects::function_4B1F20), "auto_effects", "function_4B1F20", GAME_MEMBER(function_4B1F20)},
    {EXE_ROW(fn::effects::function_4B1F30), "auto_effects", "function_4B1F30", GAME_MEMBER(function_4B1F30)},
    {EXE_ROW(fn::effects::Wreck_IsKindOf), "auto_effects", "Wreck_IsKindOf", GAME_MEMBER(Wreck_IsKindOf)},
};
extern "C" const x32::Fn k3a_00495D40 = GAME_MEMBER(function_495D40); extern "C" void k3_00495D40(x32::Cpu& c) { k3a_00495D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00498E60 = GAME_MEMBER(PlaneDebrisSpawner_Construct); extern "C" void k3_00498E60(x32::Cpu& c) { k3a_00498E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00498F80 = GAME_MEMBER(PlaneDebrisSpawner_Create); extern "C" void k3_00498F80(x32::Cpu& c) { k3a_00498F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004AF290 = GAME_STDCALL(ShipExplosion_LoadGlobals); extern "C" void k3_004AF290(x32::Cpu& c) { k3a_004AF290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0049A760 = &::game::xeffects495d40e::enter_49A760; extern "C" void k3_0049A760(x32::Cpu& c) { k3a_0049A760(c); }   // K3 direct target (batch 6: adapter of this module)
