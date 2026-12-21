// xai9fa350e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xai9fa350e_calls.h"
#include "own/ai/bot_aim.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xai9fa350e {
namespace {
const bool aimTwins = native64::registerTwin<ai::BotAimShell, ai::BotAim, native64::BotAimMarshal, ai::AimRecords::owners>();

// 9FA350
void BotApproachTargetRef_ResetAimOffset(BotApproachTargetRef* self) {
    auto& aim = ai::aimOf(self);
    aim.offsetX = g_F87574;
    aim.offsetY = g_F87578;
    aim.offsetZ = g_F8757C;
    aim.write(self);
    self->field_41 = 1;
}

// 9FA380
void BotApproachTargetRef_SetAimError(BotApproachTargetRef* self, Vec3* error) {
    auto& aim = ai::aimOf(self);
    aim.errorX = error->x;
    aim.errorY = error->y;
    aim.errorZ = error->z;
    aim.write(self);
    self->field_41 = 1;
}

// 9FA620
void BotTaskGun_ReseedAimWander(BotTaskGun* self) {
    Vector2f vector2f{};
    vector2f.field_0 = exe::Random_UniformFloatRange(1, s32(floatBits(0.1f)), 1.0f);
    vector2f.field_4 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
    const float x = reciprocalLength * vector2f.field_4;
    self->field_C.field_0 = reciprocalLength * vector2f.field_0;
    self->field_C.field_4 = x;
    vector2f.field_0 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    vector2f.field_4 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
    const float reciprocalLength2 = exe::Vector2f_ReciprocalLength(&vector2f);
    vector2f.field_8 = reciprocalLength2 * vector2f.field_0;
    vector2f.field_C = reciprocalLength2 * vector2f.field_4;
    const float owner00 = self->owner00;
    vector2f.field_0 = vector2f.field_8 * owner00;
    vector2f.field_4 = owner00 * vector2f.field_C;
    self->field_C.field_8 = vector2f.field_0;
    self->field_C.field_C = vector2f.field_4;
}

// 9FA7E0
// to polish: block left with break
void BotTaskGun_AimWanderStep(BotTaskGun* self, float x1) {
    Vector2f vector2f{};
    Vector2f* vector2f2{};
    do {
        const float x = x1 * 0.5f;
        vector2f.field_0 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
        vector2f.field_4 = exe::Random_UniformFloatRange(1, -1.0f, 1.0f);
        const float reciprocalLength = exe::Vector2f_ReciprocalLength(&vector2f);
        vector2f2 = &self->field_C;
        vector2f.field_8 = reciprocalLength * vector2f.field_0;
        vector2f.field_C = reciprocalLength * vector2f.field_4;
        const float owner00 = self->owner00;
        vector2f.field_0 = vector2f.field_8 * owner00;
        vector2f.field_4 = owner00 * vector2f.field_C;
        self->field_C.field_8 += vector2f.field_0;
        self->field_C.field_C += vector2f.field_4;
        vector2f.field_8 = self->field_C.field_8 * x;
        vector2f.field_C = self->field_C.field_C * x;
        vector2f2->field_0 += vector2f.field_8;
        vector2f2->field_4 += vector2f.field_C;
        const float x_4 = vector2f2->field_4;
        const float x_0 = vector2f2->field_0;
        const float x2 = x_4 * x_4 + x_0 * x_0;
        float x3{};
        if (x2 > 1e-10) {
            x3 = std::sqrt(x2);
            if (x3 > 1.0f) {
                const float x4 = -0.0f - vector2f2->field_4;
                self->field_C.field_8 = -0.0f - vector2f2->field_0;
                self->field_C.field_C = x4;
                break;
            }
        }
        else {
            x3 = 0.0f;
        }
        if (self->field_8 > x3) {
            vector2f.field_8 = self->field_C.field_8 * x;
            vector2f.field_C = x * self->field_C.field_C;
            vector2f.field_0 = vector2f.field_8 * 3.0f;
            vector2f.field_4 = 3.0f * vector2f.field_C;
            vector2f2->field_0 += vector2f.field_0;
            vector2f2->field_4 = vector2f.field_4 + vector2f2->field_4;
            const float lengthWithCutoff = exe::Vector2f_LengthWithCutoff(vector2f2);
            if (lengthWithCutoff > 1.0f) {
                vector2f2->field_0 /= lengthWithCutoff;
                vector2f2->field_4 /= lengthWithCutoff;
            }
        }
    } while (false);
    const float x_42 = self->field_4;
    vector2f.field_8 = vector2f2->field_0 * x_42;
    vector2f.field_C = x_42 * vector2f2->field_4;
    self->field_1C = vector2f.field_8;
    self->field_20 = vector2f.field_C;
    self->field_1C *= 0.8f;
}

// 9FA9F0
BotPathLegLock* BotPathLegLock_Construct(BotPathLegLock* self) {
    self->vtable00 = kTable_BotPathLegLock;
    self->field_4.field_0 = exe::CriticalSection_Create();
    return self;
}

// 9FAA40
BotPathLegManager* BotPathLegManager_Construct(BotPathLegManager* self) {
    self->vtable00 = kTable_BotPathLegManager;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    return self;
}

// 9FAA90
BotPathLegManager* BotPathLegManager_ScalarDelete(BotPathLegManager* self, u32 arg1) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) exe::free(value_4);
    g_F8A720 = 0;
    self->vtable00 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 9FAB60
void BotTaskGun_InitAimParameters(BotTaskGun* self, float a, float b, float c, float d) {
    auto* botTaskGun = as<BotTaskGun>(&self->field_4);
    botTaskGun->owner00 = a;
    if (1e-05f > b) b = 1e-05f;
    botTaskGun->field_4 = b;
    float x = c / b;
    if (x > 0.9f) x = 0.9f;
    botTaskGun->field_8 = x;
    exe::BotTaskGun_ReseedAimWander(botTaskGun);
    self->f3c = d;
}

// 9FABE0
void Bot_SetDirectionFromHeadingPitch(Bot* self, float heading, float pitch) {
    float x = 1.5707964f - heading;
    if (0.0f > x) x += 6.2831855f;
    auto* vector3f = &self->field_68;
    vector3f->field_0 = float(std::cos(double(x)));
    self->field_68.field_8 = float(std::sin(double(x)));
    self->field_68.field_4 = exe::Math_TangentX87Float(pitch);
    const float length2 = exe::Vector3f_Length(vector3f);
    const float x2 = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    vector3f->field_0 *= x2;
    vector3f->field_4 *= x2;
    vector3f->field_8 = x2 * vector3f->field_8;
}

// 9FACC0
void BotApproachTargetRef_Save(BotApproachTargetRef* self, s32 arg1, s32 arg2, Object_9* object) {
    ai::aimOf(self).write(self);
    ArchiveWriterRef& archiveWriterRef = argumentObject<ArchiveWriterRef>(1);
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_precision, 5, &self->field_48});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_bullpos, 5, &self->field_54});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_error, 5, &self->field_34});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_projtime, 2, self->field_44});
    callVirtual(archiveWriterRef.field_8.get(), 3, {0, kText_vehicle, 4, self->field_14});
    exe::ArchiveWriterRef_Destroy(&archiveWriterRef);
}

// 9FADA0
void BotApproachTargetRef_Update(BotApproachTargetRef* self, Object_11* child_14, float x1) {
    auto& aim = ai::aimOf(self);
    auto* observer_18 = self->observer_18.get();
    Vec3 place{};
    if (observer_18) {
        child_14 = self->field_14.get();
        if (child_14 && child_14->field_5D != 0) {
            auto* unregisterPair = exe::Observer_UnregisterPair(observer_18, self);
            auto* observer_182 = self->observer_18.get();
            if (observer_182->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_182, unregisterPair);
            aim.write(self);
            child_14 = exe::Vector3f_TransformAffinePoint(&self->field_28, &place, &observer_182->field_CC);
            self->field_1C = place.x;
            self->field_20 = place.y;
            self->field_24 = place.z;
            self->field_14.address = 0;
            self->observer_18.address = 0;
            self->field_41 = 0;
        }
    }
    u32 local[3]{};
    if (self->observer_18) {
        const float x = aim.elapsed + x1;
        aim.elapsed = x;
        if (x > 2.0f) {
            aim.elapsed = exe::Random_UniformFloatRange(1, -0.5f, 0.5f);
            const float x2 = aim.offsetY - aim.errorY;
            const float x3 = aim.offsetZ - aim.errorZ;
            child_14 = callVirtual<Object_11*>(self->observer_18.get(), 65, {aim.offsetX - aim.errorX, x2, x3});
            if (u8(addressOf(child_14)) == 0) child_14 = exe::BotApproachTargetRef_PickBodyFrameAimOffset(self);
        }
        if (self->field_41 != 0) child_14 = exe::BotApproachTargetRef_PickBodyFrameAimOffset(self);
        auto* observer_183 = self->observer_18.get();
        if (observer_183->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_183, child_14);
        aim.write(self);
        auto* transformAffinePoint = exe::Vector3f_TransformAffinePoint(&self->field_28, &place, &observer_183->field_CC);
        self->field_1C = place.x;
        self->field_20 = place.y;
        self->field_24 = place.z;
        if (floatOf(self->field_44) > 0.0f) {
            auto* observer_184 = self->observer_18.get();
            if (observer_184->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_184, transformAffinePoint);
            auto* result = callVirtual<Vec3*>(self->observer_18.get(), 18, {local, self->field_44});
            place.x = result->x - observer_184->field_FC;
            place.y = result->y - observer_184->field_100;
            place.z = result->z - observer_184->field_104;
            self->field_1C += place.x;
            self->field_20 += place.y;
            self->field_24 += place.z;
        }
    }
}

// 9FB150
BotPathLegLock* function_9FB150(BotPathLegLock* self, u32 arg1) {
    self->vtable00 = kTable_BotPathLegLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_F8A724 = 0;
    self->vtable00 = kText_A;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// ---- functions whose arguments come in registers
void enter_9FADA0(Cpu& c) { enterPrivate(c, 1, [&] { return BotApproachTargetRef_Update(incoming<BotApproachTargetRef*>(c.ecx), incoming<Object_11*>(c.eax), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_ResetAimOffset), "auto_ai", "BotApproachTargetRef_ResetAimOffset", GAME_MEMBER(BotApproachTargetRef_ResetAimOffset)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_SetAimError), "auto_ai", "BotApproachTargetRef_SetAimError", GAME_MEMBER(BotApproachTargetRef_SetAimError)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_ReseedAimWander), "auto_ai", "BotTaskGun_ReseedAimWander", GAME_MEMBER(BotTaskGun_ReseedAimWander)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_AimWanderStep), "auto_ai", "BotTaskGun_AimWanderStep", GAME_MEMBER(BotTaskGun_AimWanderStep)},
    {EXE_ROW(fn::ai::BotPathLegLock_Construct), "auto_ai", "BotPathLegLock_Construct", GAME_MEMBER(BotPathLegLock_Construct)},
    {EXE_ROW(fn::ai::BotPathLegManager_Construct), "auto_ai", "BotPathLegManager_Construct", GAME_MEMBER(BotPathLegManager_Construct)},
    {EXE_ROW(fn::ai::BotPathLegManager_ScalarDelete), "auto_ai", "BotPathLegManager_ScalarDelete", GAME_MEMBER(BotPathLegManager_ScalarDelete)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_InitAimParameters), "auto_ai", "BotTaskGun_InitAimParameters", GAME_MEMBER(BotTaskGun_InitAimParameters)},
    {EXE_ROW(fn::ai::BSP_Bot_SetDirectionFromHeadingPitch), "auto_ai", "Bot_SetDirectionFromHeadingPitch", GAME_MEMBER(Bot_SetDirectionFromHeadingPitch)},
    {EXE_ROW(fn::ai::BSP_BotApproachTargetRef_Save), "auto_ai", "BotApproachTargetRef_Save", GAME_MEMBER(BotApproachTargetRef_Save)},
    {s32(game::exe::fn::ai::BSP_BotApproachTargetRef_Update), "auto_ai", "BotApproachTargetRef_Update", enter_9FADA0},
    {EXE_ROW(fn::ai::function_9FB150), "auto_ai", "function_9FB150", GAME_MEMBER(function_9FB150)},
};
extern "C" const x32::Fn k3a_009FA620 = GAME_MEMBER(BotTaskGun_ReseedAimWander); extern "C" void k3_009FA620(x32::Cpu& c) { k3a_009FA620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FA7E0 = GAME_MEMBER(BotTaskGun_AimWanderStep); extern "C" void k3_009FA7E0(x32::Cpu& c) { k3a_009FA7E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FAB60 = GAME_MEMBER(BotTaskGun_InitAimParameters); extern "C" void k3_009FAB60(x32::Cpu& c) { k3a_009FAB60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FABE0 = GAME_MEMBER(Bot_SetDirectionFromHeadingPitch); extern "C" void k3_009FABE0(x32::Cpu& c) { k3a_009FABE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FACC0 = GAME_MEMBER(BotApproachTargetRef_Save); extern "C" void k3_009FACC0(x32::Cpu& c) { k3a_009FACC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FA350 = GAME_MEMBER(BotApproachTargetRef_ResetAimOffset); extern "C" void k3_009FA350(x32::Cpu& c) { k3a_009FA350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FA380 = GAME_MEMBER(BotApproachTargetRef_SetAimError); extern "C" void k3_009FA380(x32::Cpu& c) { k3a_009FA380(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009FADA0 = &::game::xai9fa350e::enter_9FADA0; extern "C" void k3_009FADA0(x32::Cpu& c) { k3a_009FADA0(c); }   // K3 direct target (batch 6: adapter of this module)
