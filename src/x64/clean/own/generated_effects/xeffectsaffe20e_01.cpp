// xeffectsaffe20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsaffe20e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsaffe20e {
namespace {
// AFFE20
float ParticlePolynomial_QuadraticRoots(ParticlePolynomial* self, float* to, float x1, float x2, float x3) {
    const float x = x2 * x2 - x1 * 4.0f * x3;
    if (x >= 0.0f) {
        const float x4 = x1 + x1;
        const float x5 = std::sqrt(x);
        self->field_0 = (x5 - x2) / x4;
        *to = (-x2 - x5) / x4;
    }
    return x;
}

// B05210
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B05210(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = ecx;
    word8 = ebx;
    wordC = ebp;
    ebx = ecx;
    ebp = 0;
    { const u32 left = memory<u32>(ebx + 0x1C), right = ebp, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    word10 = esi;
    word14 = edi;
    if (less || zero) goto atB052B4;
atB05222:
    eax = memory<u32>(ebx + 0xC);
    edx = memory<u16>(eax + ebp * 8);
    ecx = memory<u32>(ebx + 0x14);
    eax = eax + ebp * 8;
    eax = memory<u16>(eax);
    eax = u16(eax);
    eax = eax * 0x6Cu;
    fpu.push(memory<float>(eax + ecx + 0x40));
    fpu[0] = fpu.div(fpu[0], memory<float>(eax + ecx + 0x44));
    eax += ecx;
    edx = u16(edx);
    edi = (entry - 0x20);
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A220));
    edx = edx * 0x6Cu;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    part<float>(word18, 0) = float(fpu.pop());
    esi = memory<u32>(edx + ecx + 0x64);
    esi += 8;
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    word4 = (entry - 0x20);
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto atB0529F;
    eax = memory<u32>(esi);
    word24 = 1;
    word28 = eax;
    ecx = edi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::effects::BSP_particle_group_collect_percentages_00b05210 + 0x77);  // NativeString_Resize
    if (memory<u32>(esi) == 0) goto atB0529F;
    ecx = memory<u32>(edi);
    edx = memory<u32>(esi + 4);
    eax = memory<u32>(edi + 4);
    word24 = ecx;
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::effects::BSP_particle_group_collect_percentages_00b05210 + 0x8C);  // _memcpy
atB0529F:
    ecx = arg1;
    enter(c, entry - 0x20, game::exe::fn::other::BSP_NamedPointerListArray_AddUnderName, game::exe::fn::effects::BSP_particle_group_collect_percentages_00b05210 + 0x98);  // NamedPointerListArray_AddUnderName
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(ebx + 0x1C))) goto atB05222;
atB052B4:
    edi = word14;
    esi = word10;
    ebp = wordC;
    ebx = word8;
    ecx = word4;
    c.esp = entry + 8; return;
}

// B05550
void ParticleContainer_BuildGeometry(ParticleContainer* self, Object_8* object, float x2) {
    self->field_28 = 0;
    if (self->field_18 != 0) {
        auto* child_C = self->field_8->field_C.get();
        if (child_C->field_2C != 0) {
            if (child_C->field_24 != 0) {
                s32 value = 0;
                while (value < self->field_1C) {
                    auto* object2 = as<Object_13>(advance(self->field_C.get(), value * 8));
                    Vec3* p = pointer<Vec3>(object2->field_0 * 108 + self->field_14);
                    ++value;
                    const float x = p->z * object->field_28;
                    const float x_38 = object->field_38;
                    const float x3 = p->y * object->field_18 + p->x * object->field_8 + x + x_38;
                    object2->field_4 = x3;
                }
                const s32 value_1C = self->field_1C;
                if (self->field_10 > 1 && value_1C >= 2) exe::ParticleRows_SortDescending(0, value_1C - 1, self->field_C);
            }
            if (self->field_1C > 0) {
                s32 value2 = 0;
                s32 value3 = 0;
                Object_9 local{};
                u32 local2[16]{};
                u32 local3[16]{};
                for (;;) {
                    auto* node_4 = self->node_4.get();
                    Object_9* multiply4x4{};
                    if (node_4->field_1B0 == 0 && node_4->field_1B1 == 0) {
                        std::memcpy(local2, &node_4->field_298, 64u);
                        multiply4x4 = exe::Matrix_Multiply4x4(exe::Node_GetLocalMatrix(node_4), local3, local2);
                    }
                    else {
                        local.field_0 = 1.0f;
                        local.field_4 = 0.0f;
                        local.field_8 = 0.0f;
                        local.field_C = 0.0f;
                        local.field_10 = 0.0f;
                        local.field_14 = 1.0f;
                        local.field_18 = 0.0f;
                        local.field_1C = 0.0f;
                        local.field_20 = 0.0f;
                        local.field_24 = 0.0f;
                        local.field_28 = 1.0f;
                        local.field_2C = 0.0f;
                        local.field_30 = 0.0f;
                        local.field_34 = 0.0f;
                        local.field_38 = 0.0f;
                        local.field_3C = 1.0f;
                        multiply4x4 = &local;
                    }
                    Object_16* object3 = pointer<Object_16>(at<u16>(self->field_C, value2 * 8) * 108 + self->field_14);
                    float x4 = object3->field_40 * 1e+02f / object3->field_44;
                    if (x4 > 1e+02f) x4 = 1e+02f;
                    value3 = value3 + callVirtual<s32>(object3->field_64.get(), 10, {object3, x4, 0, multiply4x4, x2});
                    ++value2;
                    if (value2 >= self->field_1C) {
                        self->field_28 = value3;
                        return;
                    }
                }
            }
        }
    }
}

// B0D020
void RenderService_SetLensEffect(RenderService* self, s32 enabled, float a, float b, float c, float d, float e) {
    self->field_258 = a;
    self->field_25C = b;
    self->field_260 = c;
    self->field_264 = d;
    self->field_21A = u8(enabled);
    self->field_268 = e;
}

// B0D080
void RenderService_SetFilmEffect(RenderService* self, s32 value) {
    self->field_220 = value;
}

// B0F5E0
// to polish: 2 places without a name
void RenderEffectBase_Destroy_D5E140(RenderEffectBase* self) {
    self->field_0 = kTable_RenderEffectBase;
    auto* child_8 = self->field_8.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    auto* child_C = self->field_C.get();
    if (child_C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
        self->field_C.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B172B0
void MaterialPass_SetEffectOwner(MaterialPass* self, s32 arg1) {
    self->field_14 = arg1;
}

// B17300
s32 Effect_GetBatchIndex(Effect* self) {
    return self->field_AC;
}

// B17370
s32 function_B17370(Object_23* self) {
    return self->field_C;
}

// B17D90
// to polish: 2 places without a name
Object_25* MaterialEffect_SelectTextureOrRetainFallback(MaterialEffect* self, s32 arg1) {
    if (arg1 < s16(self->field_38)) {
        Object_25* object = pointer<Object_25>(at<s32>(self, arg1 * 4 + 12));
        if (object) return object;
    }
    hold(self->field_98.get());
    auto* child_98 = self->field_98.get();
    return child_98;
}

// B17DD0
void MaterialEffect_RetainFinalizedPass(MaterialEffect* self, Object_26* object) {
    callVirtual(object, 3);
    object->materialEffect_14.address = addressOf(self);
    at<s32>(self, self->field_A8 * 4 + 156) = addressOf(object);
    ++self->field_A8;
    hold(object);
}

// B187A0
// to polish: 3 places without a name
void MaterialEffectBase_ReleaseOwners(MaterialEffectBase* self) {
    auto* object = as<Object_28>(self->items_C);
    if (object != advance(object, s16(part<u16>(self->items_C, 44)) * 4)) {
        auto* object2 = object;
        do {
            auto* child_0 = object2->field_0.get();
            if (child_0) {
                letGo(child_0);
                object2->field_0.address = 0;
            }
            object2 = advance(object2, 4);
        } while (object2 != advance(object, s16(object->field_2C) * 4));
    }
    auto* object3 = &self->field_9C;
    part<u16>(self->items_C, 44) = 0;
    for (auto* object4 = object3; object4 != advance(object3, object3->field_C * 4); object4 = advance(object4, 4)) {
        auto* child_02 = object4->field_0.get();
        if (child_02) {
            letGo(child_02);
            object4->field_0.address = 0;
        }
    }
    self->field_9C.field_C = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ParticlePolynomial_QuadraticRoots), "auto_effects", "ParticlePolynomial_QuadraticRoots", GAME_REGISTERS(ParticlePolynomial_QuadraticRoots)},
    {EXE_ROW(fn::effects::BSP_particle_group_collect_percentages_00b05210), "auto_effects", "particle_group_collect_percentages", enter_B05210},
    {EXE_ROW(fn::effects::ParticleContainer_BuildGeometry), "auto_effects", "ParticleContainer_BuildGeometry", GAME_MEMBER(ParticleContainer_BuildGeometry)},
    {EXE_ROW(fn::render::BSP_RenderService_SetLensEffect), "auto_effects", "RenderService_SetLensEffect", GAME_MEMBER(RenderService_SetLensEffect)},
    {EXE_ROW(fn::render::BSP_RenderService_SetFilmEffect), "auto_effects", "RenderService_SetFilmEffect", GAME_MEMBER(RenderService_SetFilmEffect)},
    {EXE_ROW(fn::render::BSP_RenderEffectBase_Destroy_D5E140), "auto_effects", "RenderEffectBase_Destroy_D5E140", GAME_MEMBER(RenderEffectBase_Destroy_D5E140)},
    {EXE_ROW(fn::render::BSP_MaterialPass_SetEffectOwner), "auto_effects", "MaterialPass_SetEffectOwner", GAME_MEMBER(MaterialPass_SetEffectOwner)},
    {EXE_ROW(fn::effects::Effect_GetBatchIndex), "auto_effects", "Effect_GetBatchIndex", GAME_MEMBER(Effect_GetBatchIndex)},
    {EXE_ROW(fn::effects::fn_B17370), "auto_effects", "function_B17370", GAME_MEMBER(function_B17370)},
    {EXE_ROW(fn::effects::MaterialEffect_SelectTextureOrRetainFallback), "auto_effects", "MaterialEffect_SelectTextureOrRetainFallback", GAME_MEMBER(MaterialEffect_SelectTextureOrRetainFallback)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_RetainFinalizedPass), "auto_effects", "MaterialEffect_RetainFinalizedPass", GAME_MEMBER(MaterialEffect_RetainFinalizedPass)},
    {EXE_ROW(fn::render::BSP_MaterialEffectBase_ReleaseOwners), "auto_effects", "MaterialEffectBase_ReleaseOwners", GAME_MEMBER(MaterialEffectBase_ReleaseOwners)},
};
extern "C" const x32::Fn k3a_00B05210 = enter_B05210; extern "C" void k3_00B05210(x32::Cpu& c) { k3a_00B05210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0F5E0 = GAME_MEMBER(RenderEffectBase_Destroy_D5E140); extern "C" void k3_00B0F5E0(x32::Cpu& c) { k3a_00B0F5E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B17DD0 = GAME_MEMBER(MaterialEffect_RetainFinalizedPass); extern "C" void k3_00B17DD0(x32::Cpu& c) { k3a_00B17DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B187A0 = GAME_MEMBER(MaterialEffectBase_ReleaseOwners); extern "C" void k3_00B187A0(x32::Cpu& c) { k3a_00B187A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D020 = GAME_MEMBER(RenderService_SetLensEffect); extern "C" void k3_00B0D020(x32::Cpu& c) { k3a_00B0D020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B0D080 = GAME_MEMBER(RenderService_SetFilmEffect); extern "C" void k3_00B0D080(x32::Cpu& c) { k3a_00B0D080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B172B0 = GAME_MEMBER(MaterialPass_SetEffectOwner); extern "C" void k3_00B172B0(x32::Cpu& c) { k3a_00B172B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
