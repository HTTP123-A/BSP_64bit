#include "own/scene/world_state.h"
// xweapons6eb600e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons6eb600e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xweapons6eb600e {
namespace {
// 6EB600
void MCatapult_VSlot9C_Thunk(MCatapult* self) {
    exe::GunBase_InitDevice(self);
}

// 6EC770
MCatapult* function_6EC770(MCatapult* self, u32 arg1) {
    auto* mCatapult = advance(self, -16);
    exe::MCatapult_DestructBody(mCatapult);
    if (arg1 & 1) exe::free(mCatapult);
    return mCatapult;
}

// 6EC780
MCatapult* function_6EC780(MCatapult* self, u32 arg1) {
    auto* mCatapult = advance(self, -36);
    exe::MCatapult_DestructBody(mCatapult);
    if (arg1 & 1) exe::free(mCatapult);
    return mCatapult;
}

// 6EC790
MCatapult* function_6EC790(MCatapult* self, u32 arg1) {
    auto* mCatapult = advance(self, -784);
    exe::MCatapult_DestructBody(mCatapult);
    if (arg1 & 1) exe::free(mCatapult);
    return mCatapult;
}

// 6EC7F0
void MCatapult_DestructBody(MCatapult* self) {
    exe::ObserverMember_Cleanup(&self->field_494);
    exe::Gun_Destruct(self);
}

// 6ECBE0
void MCatapult_InitDevice(MCatapult* self) {
    exe::DeviceEntity_InitHealthAndParts(self);
    self->field_448 = 1;
    self->field_44C = 0;
    auto* new_ = exe::operator_new((highProductUnsigned(1u, 4u) != 0u ? -1 : 0) | 4);
    self->field_414.address = addressOf(new_);
    *new_ = -1.0f;
    self->field_450 = 0.0f;
    const float x_E4 = self->field_3F4->field_E4;
    self->field_4CC = x_E4;
    self->field_4D0 = x_E4;
    const s32 value_1FE4 = g_E188A8->field_1FE4;
    if (value_1FE4 == 0 || value_1FE4 == 1) exe::Gun_CreateAiBots(self);
    auto* child_3F0 = self->field_3F0.get();
    if (child_3F0) {
        auto* child_538 = child_3F0->field_538.get();
        const s32 value_38C = self->field_38C;
        auto* refCountedPointerArray = as<RefCountedPointerArray>(advance(child_538, 148));
        if (value_38C >= child_538->field_98) exe::RefCountedPointerArray_Resize(refCountedPointerArray, value_38C + 1);
        Ref<Object_10>* p = pointer<Ref<Object_10>>(refCountedPointerArray->field_0 + value_38C * 4);
        auto* p2 = (*p).get();
        const float x = p2->field_94 == 3.4028235e+38f ? 0.0f : p2->field_94;
        self->field_4AC = x;
        self->field_4BC = x;
        self->field_4B4 = x;
        self->field_4C4 = x;
        auto* p3 = (*p).get();
        const float x2 = p3->field_90 == 3.4028235e+38f ? 0.0f : p3->field_90;
        self->field_4B0 = x2;
        self->field_4C0 = x2;
        self->field_4B8 = x2;
        self->field_4C8 = x2;
    }
    if (::world::stateOf(self->field_30.get()).chainMode != 0) {
        self->node_3BC.address = 0;
        self->node_3C8.address = 0;
        self->node_3C4.address = 0;
        struct { String part; u8 rest[72]; } string_{};
        String& string = string_.part;
        if (self->field_3F4->field_38 == 0) {
            auto* allocateRawSlot = exe::NativeNode_AllocateRawSlot();
            string.length = addressOf(allocateRawSlot);
            Node* construct{};
            u32 value{};
            if (!allocateRawSlot) {
                value = 0u;
                construct = nullptr;
            }
            else {
                exe::NativeString_Assign(advance(&string, 8), self->field_3F4->field_54);
                construct = exe::Node_Construct(allocateRawSlot, advance(&string, 8));
                value = 1u;
            }
            self->node_3BC.address = addressOf(construct);
            if (value & 1) advance(&string, 8)->destroy();
            s32* p4 = pointer<s32>(self->node_3BC->vtable + 56);
            const s32 platformMountFrame = exe::Gun_PlatformMountFrame(self, advance(&string, 16));
            call(u32(*p4), self->node_3BC, {platformMountFrame});
            const s32 result = callVirtual<s32>(self->field_3C.get(), 6);
            exe::Node_SetParent(self->node_3BC, result);
        }
        else {
            auto* child_360 = self->field_360.get();
            auto* model = !child_360 ? nullptr : child_360->model_160.get();
            auto* node_C = model->node_C.get();
            self->node_3BC.address = addressOf(node_C);
            s32* p5 = pointer<s32>(node_C->vtable + 56);
            const s32 platformMountFrame2 = exe::Gun_PlatformMountFrame(self, advance(&string, 16));
            call(u32(*p5), self->node_3BC, {platformMountFrame2});
            const s32 result2 = callVirtual<s32>(self->field_3C.get(), 6);
            exe::Node_SetParent(self->node_3BC, result2);
            auto* child_3602 = self->field_360.get();
            self->node_3C4.address = 0;
            self->node_3C8.address = 0;
            auto* model2 = !child_3602 ? nullptr : child_3602->model_160.get();
            self->node_3C4.address = addressOf(exe::Model_FindNoteNode(model2, kText_base));
            auto* child_3603 = self->field_360.get();
            auto* model3 = !child_3603 ? nullptr : child_3603->model_160.get();
            self->node_3C8.address = addressOf(exe::Model_FindNoteNode(model3, kText_barrel));
        }
        exe::Matrix_Copy4x4X87(&self->field_74, exe::Gun_PlatformMountFrame(self, advance(&string, 16)));
        auto* sceneNode_48 = self->sceneNode_48.get();
        self->field_C8 = 0;
        self->field_10C = 0;
        while (sceneNode_48) {
            exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
            sceneNode_48 = sceneNode_48->sceneNode_44.get();
        }
        callVirtual(self, 111 /* SetAmmo */, {self->field_3F0->field_538->field_C8});
        if (self->field_358 != 0) {
            exe::NativeString_Assign(&string, kText_destroyed);
            callVirtual(self, 101, {&string, 0});
            string.destroy();
        }
    }
    auto* node_3C8 = self->node_3C8.get();
    if (!node_3C8) {
        node_3C8 = self->node_3C4.get();
        if (!node_3C8) node_3C8 = self->node_3BC.get();
    }
    self->node_3CC.address = addressOf(node_3C8);
    for (s32 i = 0; i < self->field_448; ++i) exe::Gun_SetBarrelReloadTimer(self, i, 0, 0);
    exe::Gun_ApplyDescriptorNodeFlag(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::MCatapult_VSlot9C_Thunk), "auto_weapons", "MCatapult_VSlot9C_Thunk", GAME_MEMBER(MCatapult_VSlot9C_Thunk)},
    {EXE_ROW(fn::weapons::function_6EC770), "auto_weapons", "function_6EC770", GAME_MEMBER(function_6EC770)},
    {EXE_ROW(fn::weapons::function_6EC780), "auto_weapons", "function_6EC780", GAME_MEMBER(function_6EC780)},
    {EXE_ROW(fn::weapons::function_6EC790), "auto_weapons", "function_6EC790", GAME_MEMBER(function_6EC790)},
    {EXE_ROW(fn::other::BSP_MCatapult_DestructBody), "auto_weapons", "MCatapult_DestructBody", GAME_MEMBER(MCatapult_DestructBody)},
    {EXE_ROW(fn::weapons::MCatapult_InitDevice), "auto_weapons", "MCatapult_InitDevice", GAME_MEMBER(MCatapult_InitDevice)},
};
extern "C" const x32::Fn k3a_006EC7F0 = GAME_MEMBER(MCatapult_DestructBody); extern "C" void k3_006EC7F0(x32::Cpu& c) { k3a_006EC7F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
