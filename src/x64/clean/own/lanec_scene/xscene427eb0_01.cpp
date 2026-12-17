// xscene427eb0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene427eb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene427eb0 {
namespace {
// 427EB0
void* EntityPose_GetWorldPositionRefreshed(EntityPose* self, s32 extra) {
    if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self, extra);
    return &self->field_FC;
}

// 7F6530
void GunPlatform_ArcRoutedStepDeltas(GunPlatform* self, float x1, float x2, float x3, float x4, float* to, float* to2) {
    *to = exe::Math_SubtractWrappedAngle(x3, x1);
    const float subtractWrappedAngle = exe::Math_SubtractWrappedAngle(x4, x2);
    auto* child_3C = self->field_3C.get();
    *to2 = subtractWrappedAngle;
    Object_7* object{};
    if (child_3C == child_3C + self->field_40) {
        object = child_3C;
    }
    else {
        auto* object2 = child_3C + self->field_40;
        object = child_3C;
        do {
            const float x = !(x1 > 3.1415927f) ? (!(-3.1415927f > x1) ? x1 : -3.1415927f) : 3.1415927f;
            if (x + 0.008726646f >= object->field_4 && object->field_8 >= x - 0.008726646f && object->field_0 & 1) break;
            ++object;
        } while (object != object2);
    }
    if (object == child_3C + self->field_40) return;
    const float to3 = *to;
    s32 value = !(to3 >= 0.0f) ? -1 : 1;
    Object_7* object3{};
    if (value == -1) {
        object3 = object;
        for (;;) {
            const float x5 = !(x3 > 3.1415927f) ? (!(-3.1415927f > x3) ? x3 : -3.1415927f) : 3.1415927f;
            if ((x5 + 0.008726646f >= object3->field_4 && object3->field_8 >= x5 - 0.008726646f) || !(object3->field_0 & 1)) break;
            if (object3 == child_3C) object3 = child_3C + self->field_40;
            --object3;
            if (object == object3) return;
        }
    }
    else {
        object3 = object;
        for (;;) {
            const float x6 = !(x3 > 3.1415927f) ? (!(-3.1415927f > x3) ? x3 : -3.1415927f) : 3.1415927f;
            if ((x6 + 0.008726646f >= object3->field_4 && object3->field_8 >= x6 - 0.008726646f) || !(object3->field_0 & 1)) break;
            auto* object4 = advance(object3, 20);
            object3 = object4 == child_3C + self->field_40 ? child_3C : object4;
            if (object == object3) return;
        }
    }
    if (!(object3->field_0 & 1)) {
        *to = -0.0f - to3;
        value = -value;
    }
    if (object == object3) return;
    const float x7 = *to2 + x2;
    const float x8 = x7 + 0.008726646f;
    while (x8 >= object->field_C && object->field_10 >= x7 - 0.008726646f) {
        if (value == -1) {
            if (object == child_3C) object = child_3C + self->field_40;
            --object;
        }
        else {
            ++object;
            if (object == child_3C + self->field_40) object = child_3C;
        }
        if (object == object3) return;
    }
    const float x_C = object->field_C;
    if (!(x_C > x7)) {
        *to2 = exe::Math_SubtractWrappedAngle(object->field_10, x2);
        return;
    }
    *to2 = exe::Math_SubtractWrappedAngle(x_C, x2);
}

// A6BAD0
bool luaO_rawequalObj(Object_31* self, Object_32* object) {
    const s32 value_8 = self->field_8;
    if (value_8 != object->field_8) return false;
    switch (value_8) {
    case 0:
        break;
    case 3: {
        if (self->field_0 != at<double>(object, 0)) return false;
        break;
    }
    default: {
        return part<s32>(self->field_0, 0) == s32(object->field_0.address);
    }
    }
    return true;
}

// A6ED90
// to polish: 3 places without a name
Object_30* hashnum(Object_28* object, s32 arg1, s32 arg2) {
    Object_33& local = argumentObject<Object_33>(1);
    const s32 value = 1u << s32(object->field_7 & 0x1Fu);
    local.field_0 += 1.0;
    const s32 value_10 = object->field_10;
    Object_30* object2 = pointer<Object_30>(s32(u32(part<s32>(local.field_0, 0) + part<s32>(local.field_0, 4)) % ((value - 1) | 1) * 32) + value_10);
    return object2;
}

// A6EDD0
Object_30* mainposition(Object_32* object, Object_28* object2) {
    const s32 value = object->field_8 - 1;
    switch (value) {
    case 0: {
        const s32 value_10 = object2->field_10;
        Object_30* object3 = pointer<Object_30>(s32((((1u << s32(object2->field_7 & 0x1Fu)) - 1) & object->field_0.address) * 32) + value_10);
        return object3;
    }
    case 2: {
        const double value2 = at<double>(object, 0);
        return exe::hashnum(object2, lowWord(value2), highWord(value2));
    }
    case 3: {
        const s32 value3 = ((1u << s32(object2->field_7 & 0x1Fu)) - 1) & object->field_0->field_8;
        return pointer<Object_30>(value3 * 32 + object2->field_10);
    }
    default: {
        const s32 value4 = object->field_0.address % (((1u << s32(object2->field_7 & 0x1Fu)) - 1) | 1) * 32;
        return pointer<Object_30>(value4 + object2->field_10);
    }
    }
}

// A6F460
Object_30* luaH_getnum(Object_28* self, s32 extra) {
    const u32 value_1C = self->field_1C;
    Object_29 local{};
    local.field_4 = extra;
    if (u32(extra - 1) < value_1C) return pointer<Object_30>(self->field_C + extra * 16 - 16);
    const double value = double(local.field_4);
    const s32 value2 = 1u << s32(self->field_7 & 0x1Fu);
    at<double>(&local, 0) = 1.0 + value;
    const s32 value_10 = self->field_10;
    Object_30* child_1C = pointer<Object_30>(s32(u32(local.field_0 + local.field_4) % ((value2 - 1) | 1) * 32) + value_10);
    for (;;) {
        if (child_1C->field_18 == 3 && child_1C->field_10 == value) return child_1C;
        child_1C = child_1C->field_1C.get();
        if (!child_1C) return pointer<Object_30>(game::exe::var::rdata::rdata_D583A0);
    }
}

// A6F4F0
Object_30* luaH_getstr(Object_28* self, Object_34* object) {
    const s32 value = (((1u << s32(self->field_7 & 0x1Fu)) - 1) & object->field_8) * 32;
    Object_30* child_1C = pointer<Object_30>(value + self->field_10);
    for (;;) {
        if (child_1C->field_18 == 4 && part<s32>(child_1C->field_10, 0) == s32(addressOf(object))) return child_1C;
        child_1C = child_1C->field_1C.get();
        if (!child_1C) return pointer<Object_30>(game::exe::var::rdata::rdata_D583A0);
    }
}

// A6F530
// to polish: 2 places without a name
Object_30* luaH_get(Object_28* self, Object_32* object) {
    const s32 value_8 = object->field_8;
    if (value_8 != 0) {
        const s32 value = value_8 - 3;
        if (value_8 == 3) {
            const s32 value2 = s32(std::rint(at<double>(object, 0)));
            if (double(value2) == at<double>(object, 0)) return exe::luaH_getnum(self, value2);
        }
        else if (value == 1) return exe::luaH_getstr(self, object->field_0);
        auto* mainposition = exe::mainposition(object, self);
        do {
            if (exe::luaO_rawequalObj(&mainposition->field_10, object) != 0) return mainposition;
            mainposition = mainposition->field_1C.get();
        } while (mainposition);
    }
    return pointer<Object_30>(game::exe::var::rdata::rdata_D583A0);
}

// A6FC70
Object_13* newlstr(u32 extra, u32 extra2, Object_11* object, Object_17* object2) {
    if (extra2 + 1 > u32(-19)) exe::luaM_toobig(object);
    auto* result = as<Object_13>(exe::luaM_realloc(object, 0, extra2 + 17));
    result->field_C = extra2;
    result->field_8 = extra;
    result->field_5 = u8(object->field_10->field_14 & 3);
    result->field_4 = 4;
    result->field_6 = 0;
    std::memcpy(&result->field_10, object2, extra2);
    at<u8>(&result->field_10, s32(extra2)) = 0;
    auto* child_10 = object->field_10.get();
    const s32 value = extra & (child_10->field_8 - 1);
    result->field_0.address = child_10->field_0.get()[value].address;
    child_10->field_0.get()[value].address = addressOf(result);
    ++child_10->field_4;
    const s32 value_8 = child_10->field_8;
    if (child_10->field_4 > u32(value_8) && value_8 <= 0x3ffffffe) exe::function_A6FBB0(object, value_8 * 2);
    return result;
}

// A6FD10
// to polish: 9 places without a name, block left with break
Object_13* function_A6FD10(Object_11* self, Object_17* object, u32 arg1) {
    const u32 value = (arg1 >> 5) + 1;
    u32 value2{};
    if (arg1 < value) {
        value2 = arg1;
    }
    else {
        u32 value3 = arg1;
        value2 = arg1;
        for (;;) {
            const u32 value4 = value3 - value;
            value2 = value2 ^ (at<u8>(object, s32(value3) + -1) + s32(value2 * 32) + s32(value2 >> 2));
            if (value4 < value) break;
            value3 = value4;
        }
    }
    auto* child_10 = self->field_10.get();
    auto* child_0 = child_10->field_0.get()[s32((child_10->field_8 - 1) & value2)].get();
    if (!child_0) return exe::newlstr(value2, arg1, self, object);
    s32 value5{};
    Object_17* object2{};
    s32 value6{};
    bool leave{};
    s32 value_0{};
    bool leave2{};
    Object_14* object3{};
    s32 value_02{};
    u32 value7{};
    bool leave3{};
    for (;;) {
        if (child_0->field_C == arg1) {
            do {
                object3 = &child_0->field_10;
                leave = false;
                leave3 = false;
                if (arg1 < 4u) {
                    value7 = arg1;
                    object2 = object;
                    if (value7 == 0u) {
                        value6 = 0;
                        leave = true;
                        leave3 = true;
                        break;
                    }
                }
                else {
                    object2 = object;
                    value7 = arg1;
                    leave2 = false;
                    do {
                        if (at<s32>(object2, 0) != at<s32>(object3, 0)) {
                            leave2 = true;
                            break;
                        }
                        value7 -= 4;
                        object3 = advance(object3, 4);
                        object2 = advance(object2, 4);
                    } while (value7 >= 4u);
                    if (leave2) {
                        value_0 = object2->field_0;
                        value_02 = object3->field_0;
                        value5 = value_0 - value_02;
                        if (value_0 == value_02) break;
                        leave3 = true;
                        break;
                    }
                    if (value7 == 0u) {
                        value6 = 0;
                        leave = true;
                        leave3 = true;
                        break;
                    }
                }
                value_0 = object2->field_0;
                value_02 = object3->field_0;
                value5 = value_0 - value_02;
                if (value_0 != value_02) leave3 = true;
            } while (false);
            if (!leave3) {
                const s32 value8 = value7 - 1;
                auto* object4 = as<Object_15>(object3->items_1);
                auto* object5 = as<Object_18>(object2->items_1);
                if (value8 == 0) {
                    value6 = 0;
                    leave = true;
                }
                else {
                    const s32 value_03 = object5->field_0;
                    const s32 value_04 = object4->field_0;
                    value5 = value_03 - value_04;
                    if (value_03 == value_04) {
                        const s32 value9 = value8 - 1;
                        auto* object6 = &object4->field_1;
                        auto* object7 = &object5->field_1;
                        if (value9 == 0) {
                            value6 = 0;
                            leave = true;
                        }
                        else {
                            const s32 value_05 = object7->field_0;
                            const s32 value_06 = object6->field_0;
                            value5 = value_05 - value_06;
                            if (value_05 == value_06) {
                                auto* p = &object6->field_1;
                                auto* p2 = &object7->field_1;
                                if (value9 == 1) {
                                    value6 = 0;
                                    leave = true;
                                }
                                else {
                                    const s32 p22 = *p2;
                                    const s32 p3 = *p;
                                    value5 = p22 - p3;
                                    if (p22 == p3) {
                                        value6 = 0;
                                        leave = true;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            if (!leave) value6 = value5 > 0 ? 1 : -1;
            if (value6 == 0) break;
        }
        child_0 = child_0->field_0.get();
        if (!child_0) return exe::newlstr(value2, arg1, self, object);
    }
    const u32 value_5 = child_0->field_5;
    const s32 value10 = (value_5 & 3) & u8(~self->field_10->field_14);
    if (value10 != 0) child_0->field_5 = u8(u8(value_5) ^ 3);
    return child_0;
}

// AFD9F0
void ParticleTemporary_Destroy() {

}

// B1BFA0
s32 RenderCommandQueue_GetCurrentContext(RenderCommandQueue* self) {
    return self->field_30;
}

// B21820
void D3D9Renderer_SetVertexShaderConstantsF(D3D9Renderer* self, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 != 0) {
        s32 value{};
        if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
        callInterface(self->field_1A10.get(), 94, {arg1, arg2, arg3});
        ++self->field_1BD8;
        self->field_1BE0 += arg3 * 16;
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
    }
}

// B218C0
void D3D9Renderer_SetPixelShaderConstantsF(D3D9Renderer* self, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 != 0) {
        s32 value{};
        if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
        callInterface(self->field_1A10.get(), 109, {arg1, arg2, arg3});
        ++self->field_1BDC;
        self->field_1BE4 += arg3 * 16;
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
    }
}

// B24460
// to polish: 4 places without a name
void D3D9Renderer_SetRenderStateCached(D3D9Renderer* self, s32 arg1, s32 arg2) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    if (at<u8>(self, arg1 + 64) == 0 || at<s32>(self, arg1 * 4 + 276) != arg2) {
        at<u8>(self, arg1 + 64) = 1;
        at<s32>(self, arg1 * 4 + 276) = arg2;
        auto* child_1A10 = self->field_1A10.get();
        callVirtual(child_1A10, 57, {child_1A10, arg1, arg2});
        ++self->field_1BA0;
    }
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

// B48DE0
s32 LogicalIndexStream_GetBaseIndex(LogicalIndexStream* self) {
    return self->baseIndex;
}

// B65BA0
Object_21* Plane_Transform(Plane* self, Object_21* object, s32 arg2) {
    Vector4f vector4f{};
    vector4f.field_0 = self->vtable;
    vector4f.field_4 = self->field_4;
    vector4f.field_8 = self->unit;
    vector4f.field_C = self->distance;
    u32 local[4]{};
    auto* transform = exe::Vector4f_Transform(&vector4f, local, arg2);
    const float x_0 = transform->field_0;
    vector4f.field_0 = x_0;
    const float x_4 = transform->field_4;
    vector4f.field_4 = x_4;
    const float x_8 = transform->field_8;
    vector4f.field_8 = x_8;
    const float x_C = transform->field_C;
    object->field_0 = x_0;
    object->field_4 = x_4;
    object->field_8 = x_8;
    object->field_C = x_C;
    return object;
}

// B6DA30
void Transform_InvalidateValidDescendants(Transform* self) {
    auto* firstChild = self->firstChild.get();
    while (firstChild) {
        const u32 flags = firstChild->flags;
        if (flags & 2) {
            firstChild->derivedFlags &= 0xFFFFFFCFu;
            firstChild->flags = flags & 0xFFFFFFF5u;
            if (firstChild->firstChild) exe::Transform_InvalidateValidDescendants(firstChild);
        }
        firstChild = firstChild->nextSibling.get();
    }
}

// B6FCB0
Matrix* Camera_GetViewMatrix(Camera* self) {
    const u32 value = u8(self->flags);
    if (!(value & 8)) {
        if (!(value & 2)) exe::Transform_RefreshWorldMatrix(self);
        struct { Matrix part; u8 rest[60]; } matrix_{};
        Matrix& matrix = matrix_.part;
        exe::Matrix_Copy4x4X87(&self->inverseWorld, exe::Matrix_InvertOrthogonalScaledAffine(&matrix, &self->world));
        self->flags |= 8;
    }
    return &self->inverseWorld;
}

// B855A0
s32 DrawSection_GetInstanceCount(DrawSection* self) {
    return self->field_1C;
}

// BA2C20
// to polish: 2 places without a name
s32 RandomState_NextU32(RandomState* self) {
    if (self->guardEnabled != 0 && self->guardAllowed == 0) g_0 = 3;
    if (self->index >= 624u) exe::RandomState_Refill(self);
    const u32 index = self->index;
    const u32 value = at<s32>(self, s32(index) * 4 + 4);
    self->index = index + 1;
    const u32 value2 = value ^ (value >> 11);
    const u32 value3 = value2 ^ (value2 & 0xFF3A58ADu) * 128;
    const u32 value4 = value3 ^ (value3 & 0xFFFFDF8Cu) * 32768;
    return (value4 >> 18) ^ value4;
}

// BD2E60
float RandomState_UniformFloatRange(RandomState* self, float low, float high) {
    const s32 guardEnabled = self->guardEnabled;
    if (u8(guardEnabled) != 0) {
        if (self->guardAllowed == 0) g_0 = 3;
        if (u8(guardEnabled) != 0 && self->guardAllowed == 0) g_0 = 3;
    }
    const s32 nextU32 = exe::RandomState_NextU32(self);
    float x = float(nextU32);
    if (nextU32 < 0) x += 4.2949673e+09f;
    return low + (high - low) * x * 2.3283064e-10f;
}

// BD2ED0
// to polish: 4 places without a name
RandomState* RandomThreads_GetState(RandomThreads* self) {
    const s32 result = call<s32>(imported(kImport_GetCurrentThreadId), 0);
    const s32 global_1090AEC = g_1090AEC;
    for (s32 i = 0; i < global_1090AEC; ++i) {
        if (result == table_1090AC4[i]) return pointer<RandomState>(s32(addressOf(advance(self, i * 2))) * 2504 + game::exe::var::data::data_1090AF0);
    }
    return pointer<RandomState>(game::exe::var::data::data_E14748);
}

// BD2F10
float Random_UniformFloatRange(Random* self, float x1, float x2) {
    return exe::RandomState_UniformFloatRange(exe::RandomThreads_GetState(self), x1, x2);
}

// ---- functions whose arguments come in registers
void enter_427EB0(Cpu& c) { enterPrivate(c, 0, [&] { return EntityPose_GetWorldPositionRefreshed(incoming<EntityPose*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_A6ED90(Cpu& c) { enterPrivate(c, 2, [&] { return hashnum(incoming<Object_28*>(c.esi), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A6EDD0(Cpu& c) { enterPrivate(c, 0, [&] { return mainposition(incoming<Object_32*>(c.edx), incoming<Object_28*>(c.eax)); }); }
void enter_A6FC70(Cpu& c) { enterPrivate(c, 2, [&] { return newlstr(incoming<u32>(c.eax), incoming<u32>(c.edi), incomingArgument<Object_11*>(c, 0), incomingArgument<Object_17*>(c, 1)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::entity::worldPosition), "lanec_scene", "EntityPose_GetWorldPositionRefreshed", enter_427EB0},
    {EXE_ROW(fn::scene::GunPlatform_ArcRoutedStepDeltas), "lanec_scene", "GunPlatform_ArcRoutedStepDeltas", GAME_MEMBER(GunPlatform_ArcRoutedStepDeltas)},
    {EXE_ROW(fn::script::luaO_rawequalObj), "lanec_scene", "luaO_rawequalObj", GAME_REGISTERS(luaO_rawequalObj)},
    {s32(game::exe::fn::other::hashnum), "lanec_scene", "hashnum", enter_A6ED90},
    {s32(game::exe::fn::other::mainposition), "lanec_scene", "mainposition", enter_A6EDD0},
    {EXE_ROW(fn::script::luaH_getnum), "lanec_scene", "luaH_getnum", GAME_REGISTERS(luaH_getnum)},
    {EXE_ROW(fn::script::luaH_getstr), "lanec_scene", "luaH_getstr", GAME_REGISTERS(luaH_getstr)},
    {EXE_ROW(fn::script::luaH_get), "lanec_scene", "luaH_get", GAME_REGISTERS(luaH_get)},
    {s32(game::exe::fn::other::newlstr), "lanec_scene", "newlstr", enter_A6FC70},
    {EXE_ROW(fn::script::fn_A6FD10), "lanec_scene", "function_A6FD10", GAME_REGISTERS(function_A6FD10)},
    {EXE_ROW(fn::scene::ParticleTemporary_Destroy), "lanec_scene", "ParticleTemporary_Destroy", GAME_STDCALL(ParticleTemporary_Destroy)},
    {EXE_ROW(fn::scene::RenderCommandQueue_GetCurrentContext), "lanec_scene", "RenderCommandQueue_GetCurrentContext", GAME_MEMBER(RenderCommandQueue_GetCurrentContext)},
    {EXE_ROW(fn::render::BSP_D3D9Renderer_SetVertexShaderConstantsF), "lanec_scene", "D3D9Renderer_SetVertexShaderConstantsF", GAME_MEMBER(D3D9Renderer_SetVertexShaderConstantsF)},
    {EXE_ROW(fn::render::BSP_D3D9Renderer_SetPixelShaderConstantsF), "lanec_scene", "D3D9Renderer_SetPixelShaderConstantsF", GAME_MEMBER(D3D9Renderer_SetPixelShaderConstantsF)},
    {EXE_ROW(fn::d3D9Renderer::setRenderStateCached), "lanec_scene", "D3D9Renderer_SetRenderStateCached", GAME_MEMBER(D3D9Renderer_SetRenderStateCached)},
    {EXE_ROW(fn::scene::LogicalIndexStream_GetBaseIndex), "lanec_scene", "LogicalIndexStream_GetBaseIndex", GAME_MEMBER(LogicalIndexStream_GetBaseIndex)},
    {EXE_ROW(fn::planes::BSP_Plane_Transform), "lanec_scene", "Plane_Transform", GAME_MEMBER(Plane_Transform)},
    {EXE_ROW(fn::scene::forgetWorldPlace), "lanec_scene", "Transform_InvalidateValidDescendants", GAME_MEMBER(Transform_InvalidateValidDescendants)},
    {EXE_ROW(fn::cameraInput::viewOfCamera), "lanec_scene", "Camera_GetViewMatrix", GAME_MEMBER(Camera_GetViewMatrix)},
    {EXE_ROW(fn::scene::DrawSection_GetInstanceCount), "lanec_scene", "DrawSection_GetInstanceCount", GAME_MEMBER(DrawSection_GetInstanceCount)},
    {EXE_ROW(fn::ocean::random), "lanec_scene", "RandomState_NextU32", GAME_MEMBER(RandomState_NextU32)},
    {EXE_ROW(fn::other::BSP_RandomState_UniformFloatRange), "lanec_scene", "RandomState_UniformFloatRange", GAME_MEMBER(RandomState_UniformFloatRange)},
    {EXE_ROW(fn::other::BSP_RandomThreads_GetState), "lanec_scene", "RandomThreads_GetState", GAME_MEMBER(RandomThreads_GetState)},
    {EXE_ROW(fn::random::between), "lanec_scene", "Random_UniformFloatRange", GAME_MEMBER(Random_UniformFloatRange)},
};
extern "C" const x32::Fn k3a_00A6F460 = GAME_REGISTERS(luaH_getnum); extern "C" void k3_00A6F460(x32::Cpu& c) { k3a_00A6F460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6FCB0 = GAME_MEMBER(Camera_GetViewMatrix); extern "C" void k3_00B6FCB0(x32::Cpu& c) { k3a_00B6FCB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6BAD0 = GAME_REGISTERS(luaO_rawequalObj); extern "C" void k3_00A6BAD0(x32::Cpu& c) { k3a_00A6BAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6F4F0 = GAME_REGISTERS(luaH_getstr); extern "C" void k3_00A6F4F0(x32::Cpu& c) { k3a_00A6F4F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6F530 = GAME_REGISTERS(luaH_get); extern "C" void k3_00A6F530(x32::Cpu& c) { k3a_00A6F530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6FD10 = GAME_REGISTERS(function_A6FD10); extern "C" void k3_00A6FD10(x32::Cpu& c) { k3a_00A6FD10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
