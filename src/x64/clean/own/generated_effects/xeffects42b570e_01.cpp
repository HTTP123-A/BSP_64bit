// xeffects42b570e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects42b570e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects42b570e {
namespace {
// 42B570
// to polish: 3 places without a name
void ContactPointList_Append(ContactPointList* self, Vec3* a, Vec3* b) {
    const u32 value_C0 = self->field_C0;
    if (value_C0 >= 8u) return;
    const s32 value = value_C0 * 3;
    at<float>(self, value * 8) = a->x;
    auto* p = as<Vec3>(advance(self, value * 8));
    p->y = a->y;
    p->z = a->z;
    auto* p2 = as<Vec3>(advance(self, s32(self->field_C0) * 24 + 12));
    p2->x = b->x;
    p2->y = b->y;
    p2->z = b->z;
    ++self->field_C0;
}

// 42D9A0
PointEffect* PointEffect_ConsumeParentReference(PointEffect* self, Object_3* object) {
    auto* child_0 = self->field_0.get();
    if (!child_0) {
        self->field_0.address = addressOf(object);
        return self;
    }
    letGo(child_0);
    self->field_0.address = 0;
    self->field_0.address = addressOf(object);
    return self;
}

// 439950
Vector3f* Vector3f_SetRandomUnitDirection(Vector3f* self) {
    const float uniformFloatRange = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    const float uniformFloatRange2 = exe::Random_UniformFloatRange(1, 0, 0x40c90fdb);
    const float x = std::sqrt(1.0f - uniformFloatRange * uniformFloatRange);
    self->field_8 = uniformFloatRange;
    self->field_0 = float(std::cos(double(uniformFloatRange2))) * x;
    self->field_4 = x * float(std::sin(double(uniformFloatRange2)));
    return self;
}

// 452B80
void LensFlare_SetEnabled(LensFlare* self, s32 on) {
    const s32 value = u8(on);
    self->value04 = u8(value);
    if (u8(value) == 0) {
        exe::RenderService_SetLensEffect(g_F8D39C, 0, 0, 0, 0, 0, 1.0f);
        self->value08 = 0.0001f;
    }
}

// 464D80
u8 MovieAction_WingTipEffect_Run(MovieAction* self, Object_7* object) {
    s32 value_30 = self->field_30;
    if (value_30 != 0) {
        value_30 = exe::stricmp(value_30, kText_On) == 0;
        if (u8(value_30) != 0) {
            object->field_96A = 1;
            return u8(addressOf(object));
        }
    }
    object->field_96A = 0;
    return u8(value_30);
}

// 4656D0
// to be polished: plain form, because: plain form asked for
void enter_4656D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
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
    word4C = ebp;
    ebp = arg1;
    word50 = esi;
    esi = 0;
    { const u32 result = u32(ebp); zero = result == 0; }
    word54 = edi;
    edi = ecx;
    if (zero) goto at4656EE;
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x18);
    ecx = ebp;
    enter(c, entry - 0x54, edx, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0x1C);
    esi = eax;
at4656EE:
    if (memory<u8>(ebp + 0xC8) != 0) goto at4656FE;
    ecx = ebp;
    enter(c, entry - 0x54, game::exe::fn::entity::refreshWorld, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0x2E);  // EntityPose_RefreshWorld
at4656FE:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    word58 = 0;
    word5C = 0;
    word60 = 1;
    eax = entry - 0x40;
    word64 = eax;
    word68 = ecx;
    ecx = (entry - 0x68);
    arg1 = (entry - 0x68);
    word6C = 1;
    edx = edi + 0x2C;
    word40 = x1.u[0];
    word3C = x0.u[0];
    word38 = x0.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x1.u[0];
    word28 = x0.u[0];
    word24 = x0.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x1.u[0];
    word14 = x0.u[0];
    word10 = x0.u[0];
    wordC = x0.u[0];
    word8 = x0.u[0];
    word4 = x1.u[0];
    enter(c, entry - 0x6C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0xB5);  // EffectHandle_AcquireByName
    edx = esi;
    ecx = entry - 0x48;
    enter(c, entry - 0x68, game::exe::fn::effect::startOnNode, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0xC0);  // PointEffect_CreateWithParentMatrix
    esi = memory<u32>(eax);
    eax = word48;
    if (eax == 0) goto at4657BB;
    ebp = eax;
    eax += 4;
    word58 = eax;
    enter(c, entry - 0x58, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0xD6);
    if (eax != 0) goto at4657B3;
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx);
    ecx = ebp;
    enter(c, entry - 0x54, eax, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0xE3);
at4657B3:
    word48 = 0;
at4657BB:
    memory<u8>(esi + 9) = u8(0);
    { const u32 bits = memory<u32>(edi + 0x20); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); }
    arg1 = x0.u[0];
    if (carry || zero) goto at465837;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    fpu.push(part<float>(arg1, 0));
    goto at4657E5;
at4657DF:
    { const u32 bits = arg1; x0 = {}; x0.u[0] = bits; }
at4657E5:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at4657F3;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE54A0); x0 = {}; x0.u[0] = bits; }
at4657F3:
    ecx = memory<u32>(game::exe::var::theGame);
    edx = memory<u32>(ecx + 0x19FC);
    word44 = x0.u[0];
    fpu.push(part<float>(word44, 0));
    word58 = edx;
    word5C = ecx;
    ecx = esi;
    part<float>(word5C, 0) = float(fpu.pop());
    enter(c, entry - 0x5C, game::exe::fn::other::BSP_Effect_UpdateChildren, game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run + 0x145);  // Effect_UpdateChildren
    fpu.push(part<float>(arg1, 0));
    fpu.push(memory<double>(game::exe::var::rdata::rdata_CE3D10));
    fpu[1] = fpu.sub(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    part<float>(arg1, 0) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(part<float>(arg1, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    fpu[1] = fpu[0]; fpu.drop();
    if (!carry && !zero) goto at4657DF;
     fpu.drop();
     fpu.drop();
at465837:
    memory<u32>(edi + 0x44) = esi;
    edi = word54;
    esi = word50;
    ebp = word4C;
    c.esp = entry + 8; return;
}

// 466170
MovieAction* MovieAction_ParticleEffect_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction;
    self->type = 20;
    self->wreckEffectItem_44.address = 0;
    return self;
}

// 4661A0
void MovieAction_ParticleEffect_Stop(MovieAction* self) {
    auto* wreckEffectItem_44 = self->wreckEffectItem_44.get();
    if (wreckEffectItem_44) exe::WreckEffectItem_ClearOwnedReferences(wreckEffectItem_44);
    self->wreckEffectItem_44.address = 0;
}

// 4662B0
MovieAction* MovieAction_WingTipEffect_Construct(MovieAction* self, float x1) {
    exe::MovieAction_ConstructBase(self, x1);
    self->vtable = kTable_MovieAction_;
    self->type = 27;
    return self;
}

// 475990
void CloudEntity_Destruct(CloudEntity* self, s32 extra, s32 extra2) {
    self->field_0 = kText_cG;
    self->field_10 = kText_G;
    self->field_24 = kTable_CloudEntity;
    const s32 value_1A4 = self->field_1A4;
    if (value_1A4 != 0) {
        auto* object_10 = g_E188A8.get();
        if (object_10->atmosphere_19E8) {
            exe::CloudManager_ReleaseInstance(exe::Atmosphere_GetCloudManager(object_10->atmosphere_19E8), extra2, value_1A4);
        }
    }
    exe::ClassEntity37_DestructBase(self, extra);
}

// 476310
s32 Cloud_IsKindOf(CloudEntity* self, s32 arg1) {
    if (arg1 != 61 && arg1 != 55 && arg1 != 0 && arg1 != self->field_C4) return 0;
    return 1;
}

// 476360
ClassEntity37* CloudClass_CreateEntity(CloudClass* self) {
    auto* new_ = exe::operator_new(428);
    std::memset(new_, 0, 428u);
    if (!new_) {
        new_ = nullptr;
    }
    else {
        exe::ClassEntity37_ConstructBase(new_);
        new_->field_0 = kText_cG;
        new_->field_10 = kText_G;
        new_->field_24 = kTable_CloudEntity;
        new_->field_1A8 = 0;
        new_->field_1A4 = 0;
        new_->field_C4 = 61;
    }
    exe::ClassEntity_SetClass(new_, self);
    new_->cloudClass_188.address = addressOf(self);
    exe::SEntity_PushPending(new_);
    return new_;
}

// ---- functions whose arguments come in registers
void enter_475990(Cpu& c) { enterPrivate(c, 0, [&] { return CloudEntity_Destruct(incoming<CloudEntity*>(c.ecx), incoming<s32>(c.ebx), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_ContactPointList_Append), "auto_effects", "ContactPointList_Append", GAME_MEMBER(ContactPointList_Append)},
    {EXE_ROW(fn::effects::PointEffect_ConsumeParentReference), "auto_effects", "PointEffect_ConsumeParentReference", GAME_MEMBER(PointEffect_ConsumeParentReference)},
    {EXE_ROW(fn::planes::randomDirection), "auto_effects", "Vector3f_SetRandomUnitDirection", GAME_MEMBER(Vector3f_SetRandomUnitDirection)},
    {EXE_ROW(fn::sky::sunFlares), "auto_effects", "LensFlare_SetEnabled", GAME_MEMBER(LensFlare_SetEnabled)},
    {EXE_ROW(fn::effects::MovieAction_WingTipEffect_Run), "auto_effects", "MovieAction_WingTipEffect_Run", GAME_MEMBER(MovieAction_WingTipEffect_Run)},
    {s32(game::exe::fn::effects::BSP_MovieAction_ParticleEffect_Run), "auto_effects", "MovieAction_ParticleEffect_Run", enter_4656D0},
    {EXE_ROW(fn::effects::MovieAction_ParticleEffect_Construct), "auto_effects", "MovieAction_ParticleEffect_Construct", GAME_MEMBER(MovieAction_ParticleEffect_Construct)},
    {EXE_ROW(fn::effects::MovieAction_ParticleEffect_Stop), "auto_effects", "MovieAction_ParticleEffect_Stop", GAME_MEMBER(MovieAction_ParticleEffect_Stop)},
    {EXE_ROW(fn::effects::MovieAction_WingTipEffect_Construct), "auto_effects", "MovieAction_WingTipEffect_Construct", GAME_MEMBER(MovieAction_WingTipEffect_Construct)},
    {s32(game::exe::fn::ocean::BSP_CloudEntity_Destruct), "auto_effects", "CloudEntity_Destruct", enter_475990},
    {EXE_ROW(fn::effects::Cloud_IsKindOf), "auto_effects", "Cloud_IsKindOf", GAME_MEMBER(Cloud_IsKindOf)},
    {EXE_ROW(fn::effects::CloudClass_CreateEntity), "auto_effects", "CloudClass_CreateEntity", GAME_MEMBER(CloudClass_CreateEntity)},
};
extern "C" const x32::Fn k3a_00439950 = GAME_MEMBER(Vector3f_SetRandomUnitDirection); extern "C" void k3_00439950(x32::Cpu& c) { k3a_00439950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00452B80 = GAME_MEMBER(LensFlare_SetEnabled); extern "C" void k3_00452B80(x32::Cpu& c) { k3a_00452B80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00475990 = &::game::xeffects42b570e::enter_475990; extern "C" void k3_00475990(x32::Cpu& c) { k3a_00475990(c); }   // K3 direct target (batch 6: adapter of this module)
