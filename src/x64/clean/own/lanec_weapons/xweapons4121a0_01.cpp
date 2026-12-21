// xweapons4121a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/camera_input/lens.h"
#include "own/ships/lever_rates.h"
#include "../auto/checked_iterators.h"
#include "xweapons4121a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons4121a0 {
namespace {
// 4121A0
void TRIV_body(u32) {

}

// 48F2E0
Object_9* STL_CheckedBitIterator_CopyAdvance(Object_8* self, Object_9* object, s32 arg2) {
    const s32 value_8 = self->field_8;
    Object_10 local{};
    local.field_4 = self->field_4;
    local.field_8 = value_8;
    checked::checkIterator(self->field_0 != 0);
    local.field_0 = self->field_0;
    exe::STL_BitIterator_Advance(&local, arg2);
    const s32 value_0 = local.field_0;
    const s32 value_4 = local.field_4;
    const s32 value_82 = local.field_8;
    object->field_0 = 0;
    object->field_4 = value_4;
    object->field_8 = value_82;
    checked::checkIterator(value_0 != 0);
    object->field_0 = value_0;
    return object;
}

// 5A16F0
Object_65* function_5A16F0(Object_64* self, Object_65* outIterator, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_66 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_66 local2{};
    Object_66* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    outIterator->field_0.address = object->field_0.address;
    outIterator->field_4.address = addressOf(child_44);
    return outIterator;
}

// 810E90
// to polish: 2 places without a name
s32 Ship_CountLoadedTorpedoTubes(Ship* self) {
    auto* child_3EC = self->field_3EC.get();
    if (!child_3EC) return 0;
    s32 value = 0;
    s32 value2{};
    s32 value3{};
    for (;;) {
        auto* child_8 = child_3EC->field_8.get();
        const s32 value_448 = child_8->field_448;
        s32 value4{};
        if (value_448 < 4) {
            value4 = 0;
        }
        else {
            Object_14* object = pointer<Object_14>(child_8->field_414 + 8);
            s32 value5 = (u32(value_448 - 4) >> 2) + 1;
            value4 = value5 * 4;
            for (;;) {
                if (3.4028235e+38f > at<float>(object, -8)) ++value;
                if (3.4028235e+38f > at<float>(object, -4)) ++value;
                if (3.4028235e+38f > object->field_0) ++value;
                if (3.4028235e+38f > object->field_4) ++value;
                object = advance(object, 16);
                value2 = value5 - 1;
                if (value5 == 1) break;
                value5 = value2;
            }
        }
        if (value4 < value_448) {
            Object_15* object2 = pointer<Object_15>(child_8->field_414 + value4 * 4);
            s32 value6 = value_448 - value4;
            for (;;) {
                if (3.4028235e+38f > object2->field_0) ++value;
                object2 = advance(object2, 4);
                value3 = value6 - 1;
                if (value6 == 1) break;
                value6 = value3;
            }
        }
        child_3EC = child_3EC->field_4.get();
        if (!child_3EC) return value;
    }
}

// 82E960
float ShipClass_TurnCircleRadiusAtThrottle(ShipClass* self, float x1) {
    const float rudderCurveDenominator = exe::ShipClass_ComputeRudderCurveDenominator(x1);
    return rudderCurveDenominator * self->field_520;
}

// 85D020
bool Geometry_SegmentIntersectTriangle(Geometry* self, Vec3* p1, Vec3* a, Vec3* b, Vec3* c, Vec3* out) {
    const float x_0 = self->field_0;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float x = a->x;
    const float x2 = b->x - x;
    const float y = a->y;
    const float x3 = b->y - y;
    const float z = a->z;
    const float x4 = b->z - z;
    const float x5 = c->x - x;
    const float x6 = c->y - y;
    const float x7 = c->z - z;
    const float x8 = p1->y - x_4;
    const float x9 = p1->z - x_8;
    const float x10 = x7 * x8 - x6 * x9;
    const float x11 = p1->x - x_0;
    const float x12 = x6 * x11 - x8 * x5;
    const float x13 = x5 * x9 - x7 * x11;
    const float x14 = x13 * x3 + x10 * x2 + x12 * x4;
    if (!(x14 > -0.0001f) || !(0.0001f > x14)) {
        const float x15 = 1.0f / x14;
        const float x16 = x_8 - a->z;
        const float x17 = x_4 - a->y;
        const float x18 = x_0 - x;
        const float x19 = (x13 * x17 + x18 * x10 + x16 * x12) * x15;
        if (!(0.0f > x19) && !(x19 > 1.0f)) {
            const float x20 = x17 * x4 - x16 * x3;
            const float x21 = x18 * x3 - x17 * x2;
            const float x22 = x16 * x2 - x4 * x18;
            const float x23 = (x22 * x8 + x20 * x11 + x21 * x9) * x15;
            if (!(0.0f > x23) && !(x23 + x19 > 1.0f)) {
                const float x24 = x15 * (x22 * x6 + x20 * x5 + x21 * x7);
                if (!(0.0f > x24) && !(x24 > 1.0f)) {
                    out->x = x_0 + x11 * x24;
                    out->y = x_4 + x8 * x24;
                    out->z = x_8 + x9 * x24;
                    return true;
                }
            }
        }
    }
    return false;
}

// 8DD310
Object_70* function_8DD310(Object_69* self, Object_70* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_71 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_71 local2{};
    Object_71* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 8FE140
Entity* Entity_AsShipOrNull(Entity* self) {
    if (self && callVirtual<bool>(self, 23 /* IsKindOf */, {6})) return self;
    return nullptr;
}

// 951FC0
void Unit_FlipTorpedoSpreadOffset(Unit* self) {
    const float torpedoAhead = self->torpedoAhead;
    if (torpedoAhead >= 0.0f) {
        self->torpedoAhead = -torpedoAhead - 35.0f;
    }
    else {
        self->torpedoAhead = -0.0f - torpedoAhead;
    }
    const bool yes = self->torpedoAhead > 8e+01f;
    if (std::fabs(float(yes)) != 0.0f) self->torpedoAhead = 0.0f;
}

// 9F3DD0
bool ShipAi_SyncStateToCurrentCommand(ShipAi* self) {
    s32 currentCommand = exe::WeaponDirector_CurrentCommand(callVirtual<WeaponDirector*>(self->field_B00.get(), 69));
    if (self->field_B00->field_184 == 0) {
        if (currentCommand == 0) return false;
    }
    else {
        currentCommand = game::exe::var::script::setTurnsValue2;
    }
    if (callVirtual<s32>(self->field_2264.get(), 9) == currentCommand) return false;
    exe::Bot_SubControllerForCommand(self, currentCommand);
    return true;
}


// AF0460
float FoliageGroupManager_GetShaderTime(FoliageGroupManager* self) {
    return self->field_2C;
}

// B46A70
// to polish: long
void ShaderConstants_GatherAndUploadSystemPrefix(ShaderConstants* self, Transform* transform) {
    ShaderConstants shaderConstants{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants, exe::RenderService_GetSystemMatrix1D8(g_F8D39C));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const float x_124 = transform->field_124;
    const float x_128 = transform->field_128;
    shaderConstants.field_60 = transform->field_120;
    shaderConstants.field_64 = x_124;
    shaderConstants.field_68 = x_128;
    ShaderConstants shaderConstants2{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants2, exe::Camera_GetViewMatrix(transform));
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    ShaderConstants shaderConstants3{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants3, &transform->world);
    ShaderConstants shaderConstants4{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants4, exe::Camera_GetViewProjectionMatrix(transform));
    ShaderConstants shaderConstants6{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants6, exe::Camera_GetProjectionMatrix(transform));
    ShaderConstants shaderConstants5{};
    exe::ShaderConstants_WriteTransposedMatrix(&shaderConstants5, exe::Camera_GetInverseViewProjection(transform));
    shaderConstants6.field_40 = g_108FC30;
    shaderConstants6.field_44 = g_108FC34;
    shaderConstants6.field_48 = g_108FC38;
    shaderConstants6.field_4C = g_108FC3C;
    shaderConstants6.field_50 = g_108FC40;
    shaderConstants6.field_54 = g_108FC44;
    shaderConstants6.field_58 = g_108FC48;
    shaderConstants6.field_5C = g_108FC4C;
    shaderConstants6.field_60 = g_108FC50;
    shaderConstants6.field_64 = g_108FC54;
    shaderConstants6.field_68 = g_108FC58;
    shaderConstants6.field_6C = g_108FC5C;
    shaderConstants6.field_70 = g_108FC60;
    shaderConstants6.field_74 = g_108FC64;
    shaderConstants6.field_78 = g_108FC68;
    shaderConstants6.field_7C = g_108FC6C;
    auto* projectedXAxis = exe::Camera_GetProjectedXAxis(transform);
    shaderConstants6.field_80 = projectedXAxis->x;
    shaderConstants6.field_84 = projectedXAxis->y;
    shaderConstants6.field_88 = projectedXAxis->z;
    auto* projectedYAxis = exe::Camera_GetProjectedYAxis(transform);
    auto* particleClock = g_1090AB0.get();
    shaderConstants6.field_90 = projectedYAxis->x;
    shaderConstants6.field_94 = projectedYAxis->y;
    shaderConstants6.field_98 = projectedYAxis->z;
    shaderConstants6.field_A0 = particleClock->lifetimeVtable;
    auto* singleton = exe::ParticleClock_GetSingleton(particleClock);
    shaderConstants6.field_A4 = singleton->field_18;
    shaderConstants6.field_A8 = exe::FoliageGroupManager_GetShaderTime(g_F8C274);
    shaderConstants6.field_AC = exe::Foliage_GetScalar08(g_F8C210);
    auto* result = callVirtual<Object_45*>(g_1090AB0.get(), 7);
    shaderConstants6.field_B0 = float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8)));
    auto* region84 = exe::RenderService_GetRegion84(g_F8D39C);
    shaderConstants6.field_B4 = float(region84->field_24);
    auto* region842 = exe::RenderService_GetRegion84(g_F8D39C);
    const float x = 1.0f / optics::camera(transform).angle;
    const s32 value_174 = transform->field_174;
    shaderConstants6.field_B8 = region842->field_28;
    Object_42 local2{};
    local2.field_1D0 = float(value_174);
    shaderConstants6.field_BC = x;
    const s32 byte11 = exe::Foliage_GetByte11(g_F8C210);
    auto* fogOwner_184 = static_cast<FogOwner*>(optics::camera(transform).fog);
    local2.field_1D4 = float(u8(byte11));
    Object_41 local{};
    if (fogOwner_184) {
        local2.field_1A0 = exe::FogOwner_LoadScalar80_X87(fogOwner_184);
        local2.field_1A4 = exe::FogOwner_LoadScalar84_X87(fogOwner_184);
        local2.field_1B0 = exe::FogOwner_LoadScalar88_X87(fogOwner_184);
        local2.field_1B4 = exe::FogOwner_LoadScalar8C_X87(fogOwner_184);
        local2.field_1B8 = exe::FogOwner_LoadScalar90_X87(fogOwner_184);
        shaderConstants6.field_C0 = exe::FogOwner_LoadScalar6C_X87(fogOwner_184);
        shaderConstants6.field_C4 = exe::FogOwner_LoadScalar70_X87(fogOwner_184);
        shaderConstants6.field_C8 = exe::FogOwner_LoadScalar68_X87(fogOwner_184);
        shaderConstants6.field_D0 = exe::FogOwner_LoadScalar74_X87(fogOwner_184);
        shaderConstants6.field_D4 = exe::FogOwner_LoadScalar78_X87(fogOwner_184);
        shaderConstants6.field_D8 = exe::FogOwner_LoadScalar7C_X87(fogOwner_184);
        u32 value = 0u;
        auto* object = &local;
        do {
            auto* directionalColor = exe::FogOwner_GetDirectionalColor(fogOwner_184, value);
            object->field_0 = directionalColor->field_0;
            object->field_4 = directionalColor->field_4;
            object->field_8 = directionalColor->field_8;
            object->field_C = directionalColor->field_C;
            ++value;
            object = advance(object, 16);
        } while (value < 4u);
        auto* color = exe::AmbientLight_GetColor(optics::fogAddress(transform));
        shaderConstants6.field_E0 = color->field_0;
        shaderConstants6.field_E4 = color->field_4;
        shaderConstants6.field_E8 = color->field_8;
        auto* fogOwner_1842 = static_cast<FogOwner*>(optics::camera(transform).fog);
        shaderConstants6.field_EC = color->field_C;
        auto* underwaterColor = exe::FogOwner_GetUnderwaterColor(fogOwner_1842);
        local2.field_1C0 = underwaterColor->field_0;
        local2.field_1C4 = underwaterColor->field_4;
        local2.field_1C8 = underwaterColor->field_8;
        local2.field_1CC = underwaterColor->field_C;
    }
    if (self) {
        auto* lightingOwner = exe::Scene_GetLightingOwner(self);
        if (lightingOwner) {
            auto* child_1C = lightingOwner->field_1C.get();
            auto* child_1C2 = (*child_1C).get();
            checked::checkIterator(addressOf(child_1C2) != addressOf(child_1C));
            auto* lightEnvironment_10 = lightingOwner->lightEnvironment_10.get();
            auto* light_8 = child_1C2->light_8.get();
            s32 value_1C0{};
            if (transform->field_198 == 3) {
                auto* mode3AmbientColor = exe::LightEnvironment_GetMode3AmbientColor(lightEnvironment_10);
                local.field_50 = mode3AmbientColor->field_0;
                local.field_54 = mode3AmbientColor->field_4;
                local.field_58 = mode3AmbientColor->field_8;
                local.field_5C = mode3AmbientColor->field_C;
                local.field_60 = light_8->field_1B4;
                local.field_64 = light_8->field_1B8;
                local.field_68 = light_8->field_1BC;
                value_1C0 = light_8->field_1C0;
            }
            else {
                auto* ambientColor = exe::LightEnvironment_GetAmbientColor(lightEnvironment_10);
                local.field_50 = ambientColor->field_0;
                local.field_54 = ambientColor->field_4;
                local.field_58 = ambientColor->field_8;
                local.field_5C = ambientColor->field_C;
                local.field_60 = light_8->field_184;
                local.field_64 = light_8->field_188;
                local.field_68 = light_8->field_18C;
                value_1C0 = light_8->field_190;
            }
            local.field_6C = value_1C0;
            local.field_70 = light_8->field_194;
            local.field_74 = light_8->field_198;
            local.field_78 = light_8->field_19C;
            local.field_7C = light_8->field_1A0;
            local2.field_60 = light_8->field_1E0;
            local2.field_64 = light_8->field_1E4;
            local2.field_68 = light_8->field_1E8;
            local.field_40 = 128.0f;
            u32 value2 = 0u;
            auto* object2 = &local2;
            do {
                auto* ambientCubeFace = exe::LightEnvironment_GetAmbientCubeFace(lightEnvironment_10, value2);
                object2->field_0 = ambientCubeFace->field_0;
                object2->field_4 = ambientCubeFace->field_4;
                object2->field_8 = ambientCubeFace->field_8;
                object2->field_C = ambientCubeFace->field_C;
                ++value2;
                object2 = advance(object2, 16);
            } while (value2 < 6u);
            auto* shadowMapOwner = exe::Light_GetShadowMapOwner(light_8);
            if (shadowMapOwner) {
                local2.field_70 = shadowMapOwner->field_144;
                local2.field_74 = shadowMapOwner->field_154;
                local2.field_78 = shadowMapOwner->field_164;
                local2.field_7C = shadowMapOwner->field_174;
                local2.field_80 = shadowMapOwner->field_148;
                local2.field_84 = shadowMapOwner->field_158;
                local2.field_88 = shadowMapOwner->field_168;
                local2.field_8C = shadowMapOwner->field_178;
                local2.field_90 = shadowMapOwner->field_14C;
                local2.field_94 = shadowMapOwner->field_15C;
                local2.field_98 = shadowMapOwner->field_16C;
                local2.field_9C = shadowMapOwner->field_17C;
                local2.field_A0 = shadowMapOwner->field_150;
                local2.field_A4 = shadowMapOwner->field_160;
                local2.field_A8 = shadowMapOwner->field_170;
                local2.field_AC = shadowMapOwner->field_180;
                local2.field_B0 = shadowMapOwner->field_184;
                local2.field_B4 = shadowMapOwner->field_194;
                local2.field_B8 = shadowMapOwner->field_1A4;
                local2.field_BC = shadowMapOwner->field_1B4;
                local2.field_C0 = shadowMapOwner->field_188;
                local2.field_C4 = shadowMapOwner->field_198;
                local2.field_C8 = shadowMapOwner->field_1A8;
                local2.field_CC = shadowMapOwner->field_1B8;
                local2.field_D0 = shadowMapOwner->field_18C;
                local2.field_D4 = shadowMapOwner->field_19C;
                local2.field_D8 = shadowMapOwner->field_1AC;
                local2.field_DC = shadowMapOwner->field_1BC;
                local2.field_E0 = shadowMapOwner->field_190;
                local2.field_E4 = shadowMapOwner->field_1A0;
                local2.field_E8 = shadowMapOwner->field_1B0;
                local2.field_EC = shadowMapOwner->field_1C0;
                local2.field_F0 = shadowMapOwner->field_1C4;
                local2.field_F4 = shadowMapOwner->field_1D4;
                local2.field_F8 = shadowMapOwner->field_1E4;
                local2.field_FC = shadowMapOwner->field_1F4;
                local2.field_100 = shadowMapOwner->field_1C8;
                local2.field_104 = shadowMapOwner->field_1D8;
                local2.field_108 = shadowMapOwner->field_1E8;
                local2.field_10C = shadowMapOwner->field_1F8;
                local2.field_110 = shadowMapOwner->field_1CC;
                local2.field_114 = shadowMapOwner->field_1DC;
                local2.field_118 = shadowMapOwner->field_1EC;
                local2.field_11C = shadowMapOwner->field_1FC;
                local2.field_120 = shadowMapOwner->field_1D0;
                local2.field_124 = shadowMapOwner->field_1E0;
                local2.field_128 = shadowMapOwner->field_1F0;
                local2.field_12C = shadowMapOwner->field_200;
                local2.field_130 = shadowMapOwner->field_204;
                local2.field_134 = shadowMapOwner->field_214;
                local2.field_138 = shadowMapOwner->field_224;
                local2.field_13C = shadowMapOwner->field_234;
                local2.field_140 = shadowMapOwner->field_208;
                local2.field_144 = shadowMapOwner->field_218;
                local2.field_148 = shadowMapOwner->field_228;
                local2.field_14C = shadowMapOwner->field_238;
                local2.field_150 = shadowMapOwner->field_20C;
                local2.field_154 = shadowMapOwner->field_21C;
                local2.field_158 = shadowMapOwner->field_22C;
                local2.field_15C = shadowMapOwner->field_23C;
                local2.field_160 = shadowMapOwner->field_210;
                local2.field_164 = shadowMapOwner->field_220;
                local2.field_168 = shadowMapOwner->field_230;
                local2.field_16C = shadowMapOwner->field_240;
                const float x_3C = shadowMapOwner->field_3C;
                const float x_40 = shadowMapOwner->field_40;
                local2.field_170 = shadowMapOwner->field_38;
                local2.field_174 = x_3C;
                local2.field_178 = x_40;
                const float x_394 = shadowMapOwner->field_394;
                const float x_398 = shadowMapOwner->field_398;
                const float x_39C = shadowMapOwner->field_39C;
                local2.field_180 = shadowMapOwner->field_390;
                local2.field_184 = x_394;
                local2.field_188 = x_398;
                local2.field_18C = x_39C;
                const s32 result2 = callVirtual<s32>(callVirtual<Object_59*>(shadowMapOwner, 2), 15);
                float x2 = float(result2);
                if (result2 < 0) x2 += 4.2949673e+09f;
                local2.field_1E0 = x2;
                const s32 result3 = callVirtual<s32>(callVirtual<Object_60*>(shadowMapOwner, 2), 16);
                float x3 = float(result3);
                if (result3 < 0) x3 += 4.2949673e+09f;
                local2.field_1E4 = x3;
                local2.field_1E8 = 1.0f / local2.field_1E0;
                local2.field_1EC = 1.0f / local2.field_1E4;
            }
        }
    }
    if (exe::Camera_GetContextDepthScale43C(transform)) {
        auto* contextDepthScale43C = exe::Camera_GetContextDepthScale43C(transform);
        local2.field_190 = contextDepthScale43C->field_0;
        local2.field_194 = contextDepthScale43C->field_4;
        local2.field_198 = contextDepthScale43C->field_8;
        local2.field_19C = contextDepthScale43C->field_C;
    }
    exe::D3D9Renderer_SetVertexShaderConstantsF(g_F8D394, 0, &shaderConstants, g_E13078);
    exe::D3D9Renderer_SetPixelShaderConstantsF(g_F8D394, 0, &shaderConstants, g_E13078);
}

// B650B0
Plane* Plane_Normalize(Plane* self) {
    const float length2 = exe::Vector3f_Length(self);
    const float x = !(length2 > 0.0f) ? 0.0f : 1.0f / length2;
    self->vtable *= x;
    self->field_4 *= x;
    self->unit = x * self->unit;
    self->distance = x * self->distance;
    return self;
}

// B6E870
void Transform_SetWorldMatrix(Node* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(&self->world, arg1);
    auto* sizeFromParent = self->sizeFromParent.get();
    if (sizeFromParent) callVirtual(sizeFromParent, 15);
    exe::Transform_DeriveLocalFromWorld(self);
    exe::Transform_InvalidateValidDescendants(self);
    callVirtual(self, 16 /* NotifyWorldChanged */);
    self->flags = 2;
}

// B7AA30
Object_54* LightEnvironment_GetMode3AmbientColor(LightEnvironment* self) {
    return &self->field_28;
}

// B84C90
Object_48* FogOwner_GetUnderwaterColor(FogOwner* self) {
    return &self->field_18;
}

// B84DB0
float FogOwner_LoadScalar84_X87(FogOwner* self) {
    return optics::fog(self).falloff;
}

// B85590
void DrawSection_SetInstanceCount(DrawSection* self, s32 arg1) {
    self->field_1C = arg1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TRIV_body_004121a0), "lanec_weapons", "TRIV_body", GAME_STDCALL(TRIV_body)},
    {EXE_ROW(fn::other::STL_CheckedBitIterator_CopyAdvance_0048F2E0), "lanec_weapons", "STL_CheckedBitIterator_CopyAdvance", GAME_MEMBER(STL_CheckedBitIterator_CopyAdvance)},
    {EXE_ROW(fn::script::removeFromArrowsCall), "lanec_weapons", "function_5A16F0", GAME_MEMBER(function_5A16F0)},
    {EXE_ROW(fn::unit::loadedTubes), "lanec_weapons", "Ship_CountLoadedTorpedoTubes", GAME_MEMBER(Ship_CountLoadedTorpedoTubes)},
    {EXE_ROW(fn::planes::BSP_ShipClass_TurnCircleRadiusAtThrottle), "lanec_weapons", "ShipClass_TurnCircleRadiusAtThrottle", GAME_MEMBER(ShipClass_TurnCircleRadiusAtThrottle)},
    {EXE_ROW(fn::weapons::Geometry_SegmentIntersectTriangle), "lanec_weapons", "Geometry_SegmentIntersectTriangle", GAME_REGISTERS(Geometry_SegmentIntersectTriangle)},
    {EXE_ROW(fn::weapons::function_8DD310), "lanec_weapons", "function_8DD310", GAME_MEMBER(function_8DD310)},
    {EXE_ROW(fn::weapons::Entity_AsShipOrNull), "lanec_weapons", "Entity_AsShipOrNull", GAME_MEMBER(Entity_AsShipOrNull)},
    {EXE_ROW(fn::crew::nextTorpedoSpread), "lanec_weapons", "Unit_FlipTorpedoSpreadOffset", GAME_MEMBER(Unit_FlipTorpedoSpreadOffset)},
    {EXE_ROW(fn::ships::BSP_ShipAi_SyncStateToCurrentCommand), "lanec_weapons", "ShipAi_SyncStateToCurrentCommand", GAME_MEMBER(ShipAi_SyncStateToCurrentCommand)},
    {EXE_ROW(fn::render::BSP_FoliageGroupManager_GetShaderTime), "lanec_weapons", "FoliageGroupManager_GetShaderTime", GAME_MEMBER(FoliageGroupManager_GetShaderTime)},
    {EXE_ROW(fn::shaderConstants::gatherAndUploadSystemPrefix), "lanec_weapons", "ShaderConstants_GatherAndUploadSystemPrefix", GAME_REGISTERS(ShaderConstants_GatherAndUploadSystemPrefix)},
    {EXE_ROW(fn::weapons::Plane_Normalize), "lanec_weapons", "Plane_Normalize", GAME_MEMBER(Plane_Normalize)},
    {EXE_ROW(fn::scene::setNodeWorldPlace), "lanec_weapons", "Transform_SetWorldMatrix", GAME_MEMBER(Transform_SetWorldMatrix)},
    {EXE_ROW(fn::render::BSP_LightEnvironment_GetMode3AmbientColor), "lanec_weapons", "LightEnvironment_GetMode3AmbientColor", GAME_MEMBER(LightEnvironment_GetMode3AmbientColor)},
    {EXE_ROW(fn::render::BSP_FogOwner_GetUnderwaterColor), "lanec_weapons", "FogOwner_GetUnderwaterColor", GAME_MEMBER(FogOwner_GetUnderwaterColor)},
    {EXE_ROW(fn::render::BSP_FogOwner_LoadScalar84_X87), "lanec_weapons", "FogOwner_LoadScalar84_X87", GAME_MEMBER(FogOwner_LoadScalar84_X87)},
    {EXE_ROW(fn::render::BSP_DrawSection_SetInstanceCount), "lanec_weapons", "DrawSection_SetInstanceCount", GAME_MEMBER(DrawSection_SetInstanceCount)},
};
extern "C" const x32::Fn k3a_00AF0460 = GAME_MEMBER(FoliageGroupManager_GetShaderTime); extern "C" void k3_00AF0460(x32::Cpu& c) { k3a_00AF0460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004121A0 = GAME_STDCALL(TRIV_body); extern "C" void k3_004121A0(x32::Cpu& c) { k3a_004121A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048F2E0 = GAME_MEMBER(STL_CheckedBitIterator_CopyAdvance); extern "C" void k3_0048F2E0(x32::Cpu& c) { k3a_0048F2E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005A16F0 = GAME_MEMBER(function_5A16F0); extern "C" void k3_005A16F0(x32::Cpu& c) { k3a_005A16F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B7AA30 = GAME_MEMBER(LightEnvironment_GetMode3AmbientColor); extern "C" void k3_00B7AA30(x32::Cpu& c) { k3a_00B7AA30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84C90 = GAME_MEMBER(FogOwner_GetUnderwaterColor); extern "C" void k3_00B84C90(x32::Cpu& c) { k3a_00B84C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B84DB0 = GAME_MEMBER(FogOwner_LoadScalar84_X87); extern "C" void k3_00B84DB0(x32::Cpu& c) { k3a_00B84DB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B85590 = GAME_MEMBER(DrawSection_SetInstanceCount); extern "C" void k3_00B85590(x32::Cpu& c) { k3a_00B85590(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
