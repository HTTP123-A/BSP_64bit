// xrenderb24840_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb24840_calls.h"

namespace game::xrenderb24840 {
namespace {
// B24840
BSP* D3D9Renderer_BindVertexStream(D3D9Renderer* self, s32 arg1, Object_4* object) {
    Ref<Object_4> local{};
    local.address = addressOf(object);
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    auto* local2 = local.get();
    auto* object2 = as<Object_2>(advance(self, arg1 * 16));
    auto* model = object2->field_1774.model.get();
    auto* bsp = &object2->field_1774;
    if (model == local2) {
        if (g_108D6DC == 0) return bsp;
        return exe::Renderer_LeaveOptionalGuard(self, value);
    }
    BSP* leaveOptionalGuard{};
    if (model && local2) {
        const s32 result = callVirtual<s32>(model, 11);
        const s32 result2 = callVirtual<s32>(local2, 11);
        const s32 value_1778 = object2->field_1778;
        auto* result3 = callVirtual<Object_5*>(local2, 9);
        const s32 value_CC = result3->field_CC;
        const s32 value_177C = object2->field_177C;
        const s32 result4 = callVirtual<s32>(local2, 10);
        if (result == result2 && value_1778 == value_CC && value_177C == result4) {
            auto* result5 = exe::AssignNativeRendererVertexOwner(bsp, &local);
            if (g_108D6DC == 0) return result5;
            leaveOptionalGuard = exe::Renderer_LeaveOptionalGuard(self, value);
            return leaveOptionalGuard;
        }
    }
    auto* model2 = bsp->model.get();
    if (model2 != local2) {
        bsp->model.address = addressOf(local2);
        hold(local2);
        if (model2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&model2->field_4}) == 0) callVirtual(model2, 0);
    }
    s32 value_CC2{};
    s32 result7{};
    Object_4* local3{};
    if (!local2) {
        value_CC2 = 0;
        result7 = 0;
        local3 = nullptr;
    }
    else {
        local.address = addressOf(callVirtual<Object_4*>(local2, 11));
        auto* result6 = callVirtual<Object_6*>(local2, 9);
        value_CC2 = result6->field_CC;
        result7 = callVirtual<s32>(local2, 10);
        local3 = local.get();
    }
    object2->field_177C = result7;
    object2->field_1778 = value_CC2;
    auto* child_1A10 = self->field_1A10.get();
    auto* result8 = callVirtual<BSP*>(child_1A10, 100, {child_1A10, arg1, local3, result7, value_CC2});
    ++self->field_1BB4;
    if (g_108D6DC == 0) return result8;
    leaveOptionalGuard = exe::Renderer_LeaveOptionalGuard(self, value);
    return leaveOptionalGuard;
}

// B24B00
BSP* D3D9Renderer_BindIndexStream(D3D9Renderer* self, Object_8* object, BSP* result) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    self->bsp_17BC.address = addressOf(result);
    if (self->field_17B8.get() != object) {
        auto* child_17B8 = self->field_17B8.get();
        if (child_17B8 != object) {
            self->field_17B8.address = addressOf(object);
            hold(object);
            if (child_17B8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_17B8->field_4}) == 0) callVirtual(child_17B8, 0);
        }
        s32 result2{};
        if (!object) {
            result2 = 0;
        }
        else {
            result2 = callVirtual<s32>(object, 10);
        }
        auto* child_1A10 = self->field_1A10.get();
        result = callVirtual<BSP*>(child_1A10, 104, {child_1A10, result2});
        ++self->field_1BB8;
    }
    if (g_108D6DC == 0) return result;
    auto* leaveOptionalGuard = exe::Renderer_LeaveOptionalGuard(self, value);
    return leaveOptionalGuard;
}

// B25290
// to polish: 3 places without a name
bool QueryPointerArray_RemoveFirst(QueryPointerArray* self, s32* to) {
    auto* child_0 = self->field_0.get();
    const s32 value_4 = self->field_4;
    const u32 value = addressOf(advance(child_0, value_4 * 4));
    s32 value2{};
    if (addressOf(child_0) >= value) {
        value2 = -1;
    }
    else {
        const s32 to2 = *to;
        auto* object = child_0;
        while (object->items_0[0] != to2) {
            object = advance(object, 4);
            if (addressOf(object) >= value) return false;
        }
        value2 = s32(addressOf(object) - addressOf(child_0)) >> 2;
        if (value2 != -1) {
            if (value2 != value_4 - 1) at<s32>(child_0, value2 * 4) = at<s32>(child_0, value_4 * 4 + -4);
            --self->field_4;
        }
    }
    return value2 != -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Renderer_BindVertexStream), "lanec_render", "D3D9Renderer_BindVertexStream", GAME_MEMBER(D3D9Renderer_BindVertexStream)},
    {EXE_ROW(fn::render::D3D9Renderer_BindIndexStream), "lanec_render", "D3D9Renderer_BindIndexStream", GAME_MEMBER(D3D9Renderer_BindIndexStream)},
    {EXE_ROW(fn::render::QueryPointerArray_RemoveFirst), "lanec_render", "QueryPointerArray_RemoveFirst", GAME_MEMBER(QueryPointerArray_RemoveFirst)},
};
const bool installed = install(rows);
}  // namespace
}
