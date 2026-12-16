// xrenderb21b40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb21b40_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb21b40 {
namespace {
// B21B40
void D3D9Renderer_DrawPrimitive(D3D9Renderer* self, s32 arg1, s32 arg2, s32 arg3) {
    if (self->field_1D90 == 0 && self->field_1D8A == 0) {
        exe::Viewport_GetSize(self->viewport_1904);
        if (arg3 != 0) {
            s32 value{};
            if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
            callInterface(self->field_1A10.get(), 81, {arg1, arg2, arg3});
            if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
        }
    }
}

// B23270
void PhysicalVertexBuffer_ReleaseForReset(PhysicalVertexBuffer* self) {
    auto* child_28 = self->field_28.get();
    if (child_28) {
        callInterface(child_28, 1, {});
        callInterface(child_28, 2, {});
    }
    auto* child_282 = self->field_28.get();
    if (child_282) {
        callInterface(child_282, 2, {});
        self->field_28.address = 0;
    }
}

// B23710
BSP* AssignNativeRendererVertexOwner(BSP* self, Ref<Object_6>* to) {
    auto* to2 = (*to).get();
    auto* model = self->model.get();
    if (model != to2) {
        self->model.address = addressOf(to2);
        hold(to2);
        if (model && call<s32>(imported(kImport_InterlockedDecrement), 0, {&model->field_4}) == 0) callVirtual(model, 0);
    }
    return self;
}

// B23F20
void D3D9Renderer_BindVertexLayout(D3D9Renderer* self, Object_7* object) {
    if (self->field_17B4.get() != object) {
        s32 value{};
        if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
        auto* child_17B4 = self->field_17B4.get();
        if (child_17B4 != object) {
            self->field_17B4.address = addressOf(object);
            hold(object);
            if (child_17B4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_17B4->field_4}) == 0) callVirtual(child_17B4, 0);
        }
        if (object) {
            Object_9* table = pointer<Object_9>(self->field_1A10->table);
            const s32 result = callVirtual<s32>(object, 2);
            auto* child_1A10 = self->field_1A10.get();
            call(u32(table->field_15C), child_1A10, {child_1A10, result});
        }
        ++self->field_1BAC;
        if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
    }
}

// B24710
// to polish: 2 places without a name
Ref<Object_2>* D3D9Renderer_BindTexture(D3D9Renderer* self, u32 arg1, Object_2* object) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    const s32 value2 = arg1 * 172;
    auto* p = as<Ref<Object_2>>(advance(self, value2 + 1284));
    if (at<s32>(self, value2 + 1284) == s32(addressOf(object))) {
        if (g_108D6DC == 0) return p;
    }
    else {
        auto* p2 = (*p).get();
        if (p2 != object) {
            (*p).address = addressOf(object);
            hold(object);
            if (p2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&p2->field_4}) == 0) callVirtual(p2, 0);
        }
        const u32 value3 = arg1 + 241;
        if (arg1 >= 16u) arg1 = value3;
        Ref<Object_2>* result{};
        if (!object) {
            result = callInterface<Ref<Object_2>*>(self->field_1A10.get(), 65, {arg1, 0});
        }
        else {
            const s32 result2 = callVirtual<s32>(object, 7);
            auto* child_1A10 = self->field_1A10.get();
            result = callVirtual<Ref<Object_2>*>(child_1A10, 65, {child_1A10, arg1, result2});
        }
        ++self->field_1BC4;
        if (g_108D6DC == 0) return result;
    }
    auto* leaveOptionalGuard = exe::Renderer_LeaveOptionalGuard(self, value);
    return leaveOptionalGuard;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::D3D9Renderer_DrawPrimitive), "lanec_render", "D3D9Renderer_DrawPrimitive", GAME_MEMBER(D3D9Renderer_DrawPrimitive)},
    {EXE_ROW(fn::render::lose), "lanec_render", "PhysicalVertexBuffer_ReleaseForReset", GAME_MEMBER(PhysicalVertexBuffer_ReleaseForReset)},
    {EXE_ROW(fn::render::BSP_AssignNativeRendererVertexOwner), "lanec_render", "AssignNativeRendererVertexOwner", GAME_REGISTERS(AssignNativeRendererVertexOwner)},
    {EXE_ROW(fn::render::D3D9Renderer_BindVertexLayout), "lanec_render", "D3D9Renderer_BindVertexLayout", GAME_MEMBER(D3D9Renderer_BindVertexLayout)},
    {EXE_ROW(fn::render::D3D9Renderer_BindTexture), "lanec_render", "D3D9Renderer_BindTexture", GAME_MEMBER(D3D9Renderer_BindTexture)},
};
extern "C" const x32::Fn k3a_00B23270 = GAME_MEMBER(PhysicalVertexBuffer_ReleaseForReset); extern "C" void k3_00B23270(x32::Cpu& c) { k3a_00B23270(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B23710 = GAME_REGISTERS(AssignNativeRendererVertexOwner); extern "C" void k3_00B23710(x32::Cpu& c) { k3a_00B23710(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
