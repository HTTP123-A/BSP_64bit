// xeffects822560e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects822560e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects822560e {
namespace {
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
extern "C" const x32::Fn k3a_0084BAD0 = GAME_REGISTERS(Explosion_ApplyRadialDamage); extern "C" void k3_0084BAD0(x32::Cpu& c) { k3a_0084BAD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
