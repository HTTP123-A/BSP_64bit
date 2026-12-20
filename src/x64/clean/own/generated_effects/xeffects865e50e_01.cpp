// xeffects865e50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects865e50e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects865e50e {
namespace {
// 865E50
bool LIBINST_iterator_compare_low_byte(LIBINST* self, s32* to) {
    return self->field_0 == *to;
}

// 866030
s32 LIBINST_word_array_at(LIBINST* self, s32 arg1) {
    return self->field_0 + arg1 * 4;
}

// 8671A0
void EffectManager_FlushPendingDeletes(EffectManager* self) {
    while (self->field_C != 0) {
        auto* child_8 = self->field_8.get();
        auto* child_0 = child_8->field_0.get();
        checked::checkIterator(child_0 != child_8);
        auto* child_82 = child_0->field_8.get();
        if (child_82) {
            callVirtual(child_82, 1, {1});
            child_0->field_8.address = 0;
        }
        auto* child_83 = self->field_8.get();
        auto* child_02 = child_83->field_0.get();
        checked::checkIterator(child_02 != child_83);
        if (child_02 != self->field_8.get()) {
            (*child_02->field_4.get()).address = child_02->field_0.address;
            child_02->field_0->field_4.address = child_02->field_4.address;
            exe::free(child_02);
            --self->field_C;
        }
    }
}

// 86CE10
// to polish: 5 places without a name
void EffectNamedRecord14Array_Reserve(EffectNamedRecord14Array* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        auto* effectNamedRecord14 = as<EffectNamedRecord14>(advance(new_, value));
        if (effectNamedRecord14) exe::EffectNamedRecord14_CopyConstruct(effectNamedRecord14, advance(self->field_0.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) {
        auto* child_0 = self->field_0.get();
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(child_0, j * 20 + 12));
        auto* p = as<s32>(advance(child_0, j * 20 + 8));
        if (sizedStoragePool) {
            const s32 value3 = *p + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool, value3, 1);
        }
    }
    exe::free_BF6989(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 86EDD0
void EffectComponentReferenceArray_Resize(EffectComponentReferenceArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::EffectComponentReferenceArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        auto* p = as<s32>(self->field_0.get() + i);
        if (p) *p = 0;
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        const s32 value_4 = self->field_4;
        auto* child_0 = self->field_0.get();
        auto* child_02 = child_0[value_4].get();
        auto* p2 = as<s32>(child_0 + value_4);
        if (child_02) {
            letGo(child_02);
            *p2 = 0;
        }
    }
    self->field_4 = arg1;
}

// 871BD0
Object_13* ParticleResourceCache_GetSingleton() {
    auto* object_13 = g_F87668.get();
    if (object_13) return object_13;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (!g_F87668) {
        auto* allocate2 = as<Object_13>(allocate(24u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_ParticleResourceCache;
            allocate2->field_8 = 0;
            allocate2->field_C = 0;
            allocate2->field_10 = 0;
            allocate2->field_14 = 0;
            allocate2->field_4 = kTable_ParticleResourceCache_;
        }
        g_F87668.address = addressOf(allocate2);
        auto* manager2 = exe::SingletonLifetime_GetManager();
        exe::SingletonLifetime_Register(manager2, g_F87668);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    auto* object_132 = g_F87668.get();
    return object_132;
}

// 873C80
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_873C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C);
    u32 &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C);
    u32 &word50 = memory<u32>(entry - 0x50), &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C);
    u32 &word60 = memory<u32>(entry - 0x60), &word64 = memory<u32>(entry - 0x64);
    word50 = esi;
    esi = ecx;
    if (memory<u32>(esi + 0x1C) == 0) goto at873CAB;
    ecx = memory<u32>(esi + 0x1C);
    fpu.push(part<float>(arg1, 0));
    edx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x19FC);
    eax = memory<u32>(eax + 0x5C);
    word54 = ecx;
    part<float>(word54, 0) = float(fpu.pop());
    word58 = edx;
    enter(c, entry - 0x58, eax, game::exe::fn::effects::EffectThunderStormInstance_Update + 0x2B);
at873CAB:
    ecx = memory<u32>(esi + 0x20);
    if (ecx == 0) goto at873DD2;
    eax = memory<u32>(game::exe::var::theGame);
    fpu.push(part<float>(arg1, 0));
    edx = entry - 0x4C;
    word54 = edx;
    edx = memory<u32>(eax + 0x19FC);
    word58 = ecx;
    part<float>(word58, 0) = float(fpu.pop());
    word5C = edx;
    enter(c, entry - 0x5C, game::exe::fn::render::BSP_LightningStorm_Update, game::exe::fn::effects::EffectThunderStormInstance_Update + 0x54);  // LightningStorm_Update
    if (u8(eax) == 0) goto at873DD2;
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    word3C = x0.u[0];
    word38 = x0.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word28 = x0.u[0];
    word24 = x0.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word14 = x0.u[0];
    { const u32 bits = word4C; x0 = {}; x0.u[0] = bits; }
    word54 = 0;
    word10 = x0.u[0];
    { const u32 bits = word48; x0 = {}; x0.u[0] = bits; }
    word58 = 0;
    eax = entry - 0x40;
    word5C = eax;
    eax = memory<u32>(game::exe::var::theGame);
    wordC = x0.u[0];
    { const u32 bits = word44; x0 = {}; x0.u[0] = bits; }
    word40 = x1.u[0];
    word2C = x1.u[0];
    word18 = x1.u[0];
    word4 = x1.u[0];
    word8 = x0.u[0];
    esi = memory<u32>(eax + 0x19EC);
    word60 = ecx;
    eax += 0x19E0u;
    arg1 = (entry - 0x60);
    ecx = (entry - 0x60);
    memory<u32>(ecx) = 0;
    eax = memory<u32>(eax);
    if (eax == 0) goto at873D91;
    memory<u32>(ecx) = eax;
    eax += 4;
    word64 = eax;
    enter(c, entry - 0x64, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::effects::EffectThunderStormInstance_Update + 0x111);
at873D91:
    edx = esi;
    ecx = entry + 4;
    enter(c, entry - 0x60, game::exe::fn::effect::startAtMatrix, game::exe::fn::effects::EffectThunderStormInstance_Update + 0x11C);  // PointEffect_CreateFromMatrix
    eax = arg1;
    ecx = eax;
    { const u32 old = ecx, result = u32(0 - old); ecx = result; carry = old != 0; }
    ecx = carry ? 0xFFFFFFFFu : 0;
    if ((ecx & ::game::exe::var::data::data_E186EC) == 0) goto at873DB6;
    memory<u8>(eax + 9) = u8(1);
    eax = arg1;
at873DB6:
    if (eax == 0) goto at873DD2;
    esi = eax;
    eax += 4;
    word54 = eax;
    enter(c, entry - 0x54, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::EffectThunderStormInstance_Update + 0x146);
    if (eax != 0) goto at873DD2;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx);
    ecx = esi;
    enter(c, entry - 0x50, eax, game::exe::fn::effects::EffectThunderStormInstance_Update + 0x152);
at873DD2:
    esi = word50;
    c.esp = entry + 0xC; return;
}


// 876DA0
Object_23* DamageableClass_FindFirstEffectRow(DamageableClass* self, s32 arg1, s32 arg2) {
    u32 value = 0u;
    u32 value2 = 0;
    for (;;) {
        const s32 pointsCapacitySign = self->pointsCapacitySign;
        if (pointsCapacitySign == 0) break;
        const u32 value3 = (s32(u32(self->pointsBuf) - pointsCapacitySign)) / 48;
        if (value >= value3) break;
        checked::checkIndex<48>(advance(self, 0x18), value);
        Object_23* object = pointer<Object_23>(self->pointsCapacitySign + value2);
        if (object->field_4 == arg1 && object->field_8 == arg2) return object;
        ++value;
        value2 += 48;
    }
    return nullptr;
}

// 878820
Object_25* copy_native_damageable_fake_effect_rows(Object_24* first, Object_24* end, Object_25* destination) {
    for (; first != end; ++first) {
        destination->field_0 = first->field_0;
        destination->field_4 = first->field_4;
        destination->field_8 = first->field_8;
        auto* child_C = first->field_C.get();
        auto* child_C2 = destination->field_C.get();
        if (child_C2 != child_C) {
            destination->field_C.address = addressOf(child_C);
            hold(child_C);
            if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) callVirtual(child_C2, 0);
        }
        destination = advance(destination, 16);
    }
    return destination;
}

// 8788D0
// to polish: 3 places without a name
Object_28* copy_backward_native_damageable_fake_effect_rows(Object_27* first, Object_27* end, Object_28* destinationEnd) {
    if (first != end) {
        const s32 global_CE221C = g_CE221C;
        for (;;) {
            auto* object = advance(end, -16);
            --destinationEnd;
            destinationEnd->field_0 = at<float>(end, -16);
            destinationEnd->field_4 = object->field_4;
            destinationEnd->field_8 = object->field_8;
            auto* child_C = object->field_C.get();
            auto* child_C2 = destinationEnd->field_C.get();
            if (child_C2 != child_C) {
                destinationEnd->field_C.address = addressOf(child_C);
                if (child_C) call(u32(global_CE221C), 0, {advance(child_C, 4)});
                if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_C2, 4)}) == 0) callVirtual(child_C2, 0);
            }
            if (object == first) break;
            end = object;
        }
    }
    return destinationEnd;
}

// 878C40
void fill_native_damageable_fake_effect_rows(Object_30* first, Object_30* end, Object_31* row) {
    for (; first != end; ++first) {
        first->field_0 = row->field_0;
        first->field_4 = row->field_4;
        first->field_8 = row->field_8;
        auto* child_C = row->field_C.get();
        auto* child_C2 = first->field_C.get();
        if (child_C2 != child_C) {
            first->field_C.address = addressOf(child_C);
            hold(child_C);
            if (child_C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_C2->field_4}) == 0) callVirtual(child_C2, 0);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::LIBINST_iterator_compare_low_byte), "auto_effects", "LIBINST_iterator_compare_low_byte", GAME_MEMBER(LIBINST_iterator_compare_low_byte)},
    {EXE_ROW(fn::effects::LIBINST_word_array_at), "auto_effects", "LIBINST_word_array_at", GAME_MEMBER(LIBINST_word_array_at)},
    {EXE_ROW(fn::effects::EffectManager_FlushPendingDeletes), "auto_effects", "EffectManager_FlushPendingDeletes", GAME_MEMBER(EffectManager_FlushPendingDeletes)},
    {EXE_ROW(fn::effects::EffectNamedRecord14Array_Reserve), "auto_effects", "EffectNamedRecord14Array_Reserve", GAME_MEMBER(EffectNamedRecord14Array_Reserve)},
    {EXE_ROW(fn::effects::EffectComponentReferenceArray_Resize), "auto_effects", "EffectComponentReferenceArray_Resize", GAME_MEMBER(EffectComponentReferenceArray_Resize)},
    {EXE_ROW(fn::effects::particleFiles), "auto_effects", "ParticleResourceCache_GetSingleton", GAME_STDCALL(ParticleResourceCache_GetSingleton)},
    {EXE_ROW(fn::effects::EffectThunderStormInstance_Update), "auto_effects", "EffectThunderStormInstance_Update", enter_873C80},
    {EXE_ROW(fn::other::BSP_DamageableClass_FindFirstEffectRow), "auto_effects", "DamageableClass_FindFirstEffectRow", GAME_MEMBER(DamageableClass_FindFirstEffectRow)},
    {EXE_ROW(fn::other::copy_native_damageable_fake_effect_rows_00878820), "auto_effects", "copy_native_damageable_fake_effect_rows", GAME_CDECL(copy_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::other::copy_backward_native_damageable_fake_effect_rows), "auto_effects", "copy_backward_native_damageable_fake_effect_rows", GAME_CDECL(copy_backward_native_damageable_fake_effect_rows)},
    {EXE_ROW(fn::other::fill_native_damageable_fake_effect_rows_00878c40), "auto_effects", "fill_native_damageable_fake_effect_rows", GAME_CDECL(fill_native_damageable_fake_effect_rows)},
};
extern "C" const x32::Fn k3a_00876DA0 = GAME_MEMBER(DamageableClass_FindFirstEffectRow); extern "C" void k3_00876DA0(x32::Cpu& c) { k3a_00876DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00871BD0 = GAME_STDCALL(ParticleResourceCache_GetSingleton); extern "C" void k3_00871BD0(x32::Cpu& c) { k3a_00871BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878820 = GAME_CDECL(copy_native_damageable_fake_effect_rows); extern "C" void k3_00878820(x32::Cpu& c) { k3a_00878820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008788D0 = GAME_CDECL(copy_backward_native_damageable_fake_effect_rows); extern "C" void k3_008788D0(x32::Cpu& c) { k3a_008788D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878C40 = GAME_CDECL(fill_native_damageable_fake_effect_rows); extern "C" void k3_00878C40(x32::Cpu& c) { k3a_00878C40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
