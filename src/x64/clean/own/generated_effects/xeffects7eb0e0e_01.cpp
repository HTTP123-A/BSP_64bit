// xeffects7eb0e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xeffects7eb0e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffects7eb0e0e {
namespace {
// 7EB0E0
// to polish: 5 places without a name
s32 PlaneFxComponent_StopAllEffects(PlaneFxComponent* self, s32 extra) {
    if (self->field_FC == 0) return extra;
    for (;;) {
        PointEffect* pointEffect = pointer<PointEffect>(at<s32>(self->field_F8, self->field_FC * 4 + -4));
        exe::PointEffect_StopChildren(pointEffect);
        pointEffect->field_9 = 1;
        s32 value_FC = self->field_FC;
        if (value_FC != 0) {
            auto* child_F8 = self->field_F8.get();
            PointEffect* pointEffect2 = pointer<PointEffect>(at<s32>(child_F8, value_FC * 4 + -4));
            auto* p = as<s32>(advance(child_F8, value_FC * 4 + -4));
            if (pointEffect2) {
                value_FC = call<s32>(imported(kImport_InterlockedDecrement), 0, {&pointEffect2->field_4});
                if (value_FC == 0) value_FC = callVirtual<s32>(pointEffect2, 0);
                *p = 0;
            }
            --self->field_FC;
        }
        if (self->field_FC == 0) return value_FC;
    }
}

// 8003B0
void Rain_SetDropNumPercent(float x1) {
    g_F87470 = x1;
}

// 800B10
void Mit_PoolAllocator_532_2_FreeThunk(PoolAllocator* self) {
    exe::Mit_PoolAllocator_532_2_Free(game::exe::var::data::data_F87478, self);
}

// 800B20
void RainModel_SubmitDrawSections(RainModel* self, Object_7* object, float x2, s32 arg3, s32 arg4) {
    auto* transform_8 = object->transform_8.get();
    if (transform_8->field_198 != 0) return;
    self->field_1F8 = 0.0f;
    self->field_1FC = 0.0f;
    self->field_200 = 0.0f;
    self->field_210 = g_F876A4;
    if (!(transform_8->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_8);
    const float x_1EC = self->field_1EC;
    const float x = transform_8->field_110 * x_1EC;
    const float x3 = transform_8->field_114 * x_1EC;
    const float x4 = x_1EC * transform_8->field_118;
    if (!(transform_8->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_8);
    const float x5 = transform_8->field_124 + x3;
    const float x6 = transform_8->field_128 + x4;
    self->field_204 = x + transform_8->field_120;
    self->field_208 = x5;
    self->field_20C = x6;
    if (!(transform_8->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_8);
    callVirtual(self, 13 /* SetWorldMatrix */, {&transform_8->world});
    exe::NativeGeneratedModel_Render(self, object, x2, arg3, arg4);
}

// 8010F0
// to polish: 5 places without a name
Object_9* LIBINST_fill_five_floats(Object_9* object, Object_9* object2, Object_10* object3) {
    while (object != object2) {
        object += 5;
        at<float>(object, -20) = object3->field_0;
        at<float>(object, -16) = object3->field_4;
        at<float>(object, -12) = object3->field_8;
        at<float>(object, -8) = object3->field_C;
        at<float>(object, -4) = object3->field_10;
    }
    return object;
}

// 801160
s32 function_801160(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 - value * 20;
}

// 8012A0
s32 function_8012A0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_Copy20(arg1, arg2, arg3);
    const s32 value = (arg2 - arg1) / 20;
    return arg3 + value * 20;
}

// 8019A0
// to polish: 11 places without a name
RainModelParams* RainModelParams_Assign(RainModelParams* self, String* in) {
    as<String>(self)->assign(*in);
    self->field_8 = at<float>(in, 8);
    self->field_C = at<float>(in, 12);
    self->field_10 = at<float>(in, 16);
    self->field_14 = at<float>(in, 20);
    self->field_18 = at<float>(in, 24);
    self->field_1C = at<float>(in, 28);
    self->field_20 = at<float>(in, 32);
    self->field_24 = at<float>(in, 36);
    self->field_28 = at<float>(in, 40);
    self->field_2C = at<float>(in, 44);
    self->field_30 = at<s32>(in, 48);
    return self;
}

// 801A50
Object_13* function_801A50(Object_12* self, Object_13* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) self->field_8 = exe::function_8012A0(arg5, self->field_8, arg3);
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 801AA0
s32 function_801AA0(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_UninitializedFillN20(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 20;
}

// 801B70
// to polish: 4 places without a name
void RainModel_Destruct(RainModel* self) {
    self->table = kTable_RainModel;
    auto* pointEffect_1B8 = self->pointEffect_1B8.get();
    if (pointEffect_1B8) {
        exe::PointEffect_StopChildren(pointEffect_1B8);
        pointEffect_1B8->field_9 = 1;
    }
    auto* pointEffect_1C0 = self->pointEffect_1C0.get();
    if (pointEffect_1C0) {
        exe::PointEffect_StopChildren(pointEffect_1C0);
        pointEffect_1C0->field_9 = 1;
    }
    self->field_1C4.destroy();
    auto* pointEffect_1C02 = self->pointEffect_1C0.get();
    const s32 global_CE2220 = g_CE2220;
    if (pointEffect_1C02) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_1C02->field_4}) == 0) callVirtual(pointEffect_1C02, 0);
        self->pointEffect_1C0.address = 0;
    }
    auto* child_1BC = self->field_1BC.get();
    if (child_1BC) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1BC, 4)}) == 0) callVirtual(child_1BC, 0);
        self->field_1BC.address = 0;
    }
    auto* pointEffect_1B82 = self->pointEffect_1B8.get();
    if (pointEffect_1B82) {
        if (call<s32>(u32(global_CE2220), 0, {&pointEffect_1B82->field_4}) == 0) callVirtual(pointEffect_1B82, 0);
        self->pointEffect_1B8.address = 0;
    }
    auto* child_1B4 = self->field_1B4.get();
    if (child_1B4) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1B4, 4)}) == 0) callVirtual(child_1B4, 0);
        self->field_1B4.address = 0;
    }
    auto* child_1B0 = self->field_1B0.get();
    if (child_1B0) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1B0, 4)}) == 0) callVirtual(child_1B0, 0);
        self->field_1B0.address = 0;
    }
    auto* child_1AC = self->field_1AC.get();
    if (child_1AC) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_1AC, 4)}) == 0) callVirtual(child_1AC, 0);
        self->field_1AC.address = 0;
    }
    const s32 value_188 = self->field_188;
    if (value_188 != 0) exe::free(value_188);
    self->field_188 = 0;
    self->field_18C = 0;
    self->field_190 = 0;
    exe::Model_Destroy(self);
}

// 801D40
void function_801D40() {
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

// ---- functions whose arguments come in registers
void enter_7EB0E0(Cpu& c) { enterPrivate(c, 0, [&] { return PlaneFxComponent_StopAllEffects(incoming<PlaneFxComponent*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::planes::BSP_PlaneFxComponent_StopAllEffects), "auto_effects", "PlaneFxComponent_StopAllEffects", enter_7EB0E0},
    {EXE_ROW(fn::rain::setDropNumPercent), "auto_effects", "Rain_SetDropNumPercent", GAME_STDCALL(Rain_SetDropNumPercent)},
    {EXE_ROW(fn::effects::Mit_PoolAllocator_532_2_FreeThunk), "auto_effects", "Mit_PoolAllocator_532_2_FreeThunk", GAME_MEMBER(Mit_PoolAllocator_532_2_FreeThunk)},
    {EXE_ROW(fn::effects::RainModel_SubmitDrawSections), "auto_effects", "RainModel_SubmitDrawSections", GAME_MEMBER(RainModel_SubmitDrawSections)},
    {EXE_ROW(fn::effects::LIBINST_fill_five_floats), "auto_effects", "LIBINST_fill_five_floats", GAME_CDECL(LIBINST_fill_five_floats)},
    {EXE_ROW(fn::effects::function_801160), "auto_effects", "function_801160", GAME_CDECL(function_801160)},
    {EXE_ROW(fn::effects::fn_8012A0), "auto_effects", "function_8012A0", GAME_CDECL(function_8012A0)},
    {EXE_ROW(fn::models::BSP_RainModelParams_Assign), "auto_effects", "RainModelParams_Assign", GAME_MEMBER(RainModelParams_Assign)},
    {EXE_ROW(fn::effects::fn_801A50), "auto_effects", "function_801A50", GAME_MEMBER(function_801A50)},
    {EXE_ROW(fn::effects::fn_801AA0), "auto_effects", "function_801AA0", GAME_MEMBER(function_801AA0)},
    {EXE_ROW(fn::models::BSP_RainModel_Destruct), "auto_effects", "RainModel_Destruct", GAME_MEMBER(RainModel_Destruct)},
    {EXE_ROW(fn::effects::fn_801D40), "auto_effects", "function_801D40", GAME_STDCALL(function_801D40)},
};
extern "C" const x32::Fn k3a_008012A0 = GAME_CDECL(function_8012A0); extern "C" void k3_008012A0(x32::Cpu& c) { k3a_008012A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008019A0 = GAME_MEMBER(RainModelParams_Assign); extern "C" void k3_008019A0(x32::Cpu& c) { k3a_008019A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00801A50 = GAME_MEMBER(function_801A50); extern "C" void k3_00801A50(x32::Cpu& c) { k3a_00801A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00801AA0 = GAME_MEMBER(function_801AA0); extern "C" void k3_00801AA0(x32::Cpu& c) { k3a_00801AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00801B70 = GAME_MEMBER(RainModel_Destruct); extern "C" void k3_00801B70(x32::Cpu& c) { k3a_00801B70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00801D40 = GAME_STDCALL(function_801D40); extern "C" void k3_00801D40(x32::Cpu& c) { k3a_00801D40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007EB0E0 = &::game::xeffects7eb0e0e::enter_7EB0E0; extern "C" void k3_007EB0E0(x32::Cpu& c) { k3a_007EB0E0(c); }   // K3 direct target (batch 6: adapter of this module)
