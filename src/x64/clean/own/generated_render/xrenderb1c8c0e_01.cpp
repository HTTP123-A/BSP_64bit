// xrenderb1c8c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb1c8c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb1c8c0e {
namespace {
// B1C8C0
void RenderEntries_OrderThreeSamples(RenderEntries* self, RenderEntries* renderEntries, RenderEntries* renderEntries2, s32 arg2) {
    if (callRegisters<bool>(u32(arg2), renderEntries->renderEntries_0[0], self->renderEntries_0[0])) {
        auto* renderEntries_0 = renderEntries->renderEntries_0[0].get();
        renderEntries->renderEntries_0[0].address = self->renderEntries_0[0].address;
        self->renderEntries_0[0].address = addressOf(renderEntries_0);
    }
    if (callRegisters<bool>(u32(arg2), renderEntries2->renderEntries_0[0], renderEntries->renderEntries_0[0])) {
        auto* renderEntries_02 = renderEntries2->renderEntries_0[0].get();
        renderEntries2->renderEntries_0[0].address = renderEntries->renderEntries_0[0].address;
        renderEntries->renderEntries_0[0].address = addressOf(renderEntries_02);
    }
    if (callRegisters<bool>(u32(arg2), renderEntries->renderEntries_0[0], self->renderEntries_0[0])) {
        auto* renderEntries_03 = renderEntries->renderEntries_0[0].get();
        renderEntries->renderEntries_0[0].address = self->renderEntries_0[0].address;
        self->renderEntries_0[0].address = addressOf(renderEntries_03);
    }
}

// B1C910
// to polish: 2 places without a name
void RenderEntries_AdjustHeap(RenderEntries* self, s32 extra, s32 arg1, RenderEntries* renderEntries, s32 arg3) {
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            if (!callRegisters<bool>(u32(arg3), self->renderEntries_0[value], at<s32>(self, value * 4 + -4))) {
                value2 = value;
            }
            else {
                value2 = value - 1;
            }
            self->renderEntries_0[value3].address = self->renderEntries_0[value2].address;
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        self->renderEntries_0[value2].address = at<s32>(self, arg1 * 4 + -4);
        value2 = arg1 - 1;
    }
    exe::RenderEntries_PushHeap(self, value2, extra, renderEntries, arg3);
}

// B1C9D0
RenderBatchLock* RenderBatchLock_Construct(RenderBatchLock* self) {
    self->field_0 = kTable_RenderBatchLock;
    self->field_4.field_0 = exe::CriticalSection_Create();
    return self;
}

// B1CA90
RenderLabelLock* RenderLabelLock_Construct(RenderLabelLock* self) {
    self->field_0 = kTable_RenderLabelLock;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// B1CF80
// to polish: 3 places without a name
void RenderEntries_ChooseMedianPivot(RenderEntries* self, RenderEntries* renderEntries, RenderEntries* renderEntries2, s32 arg2) {
    const s32 value = s32(addressOf(renderEntries2) - addressOf(self)) >> 2;
    if (value <= 40) {
        exe::RenderEntries_OrderThreeSamples(self, renderEntries, renderEntries2, arg2);
        return;
    }
    const s32 value2 = value + 1;
    const s32 value3 = value2 + s32((value2 >> 31) & 7) >> 3;
    const s32 value4 = value3 * 8;
    const s32 value5 = value3 * 4;
    auto* renderEntries3 = advance(self, value5);
    exe::RenderEntries_OrderThreeSamples(self, renderEntries3, advance(self, value4), arg2);
    exe::RenderEntries_OrderThreeSamples(s32(addressOf(renderEntries)) - value5, renderEntries, advance(renderEntries, value5), arg2);
    RenderEntries* renderEntries4 = pointer<RenderEntries>(s32(addressOf(renderEntries2)) - value5);
    exe::RenderEntries_OrderThreeSamples(s32(addressOf(renderEntries2)) - value4, renderEntries4, renderEntries2, arg2);
    exe::RenderEntries_OrderThreeSamples(renderEntries3, renderEntries, renderEntries4, arg2);
}

// B1D020
void RenderEntries_MakeHeap(RenderEntries* self, s32 extra, s32 arg1, u32, u32) {
    const s32 value = extra - s32(addressOf(self)) >> 2;
    s32 value2 = value - (value >> 31) >> 1;
    if (value2 > 0) {
        for (;;) {
            const s32 value3 = value2 - 1;
            exe::RenderEntries_AdjustHeap(self, value3, value, at<s32>(self, value2 * 4 + -4), arg1);
            if (value3 <= 0) break;
            value2 = value3;
        }
    }
}

// B1D120
// to polish: 3 places without a name
void RenderCommandContext_Destroy(RenderCommandContext* self) {
    self->storage = kTable_RenderCommandContext;
    auto* child_8 = self->field_8.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_8) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_8, 4)}) == 0) callVirtual(child_8, 0);
        self->field_8.address = 0;
    }
    auto* scene = self->scene.get();
    if (scene) {
        if (call<s32>(u32(global_CE2220), 0, {advance(scene, 4)}) == 0) callVirtual(scene, 0);
        self->scene.address = 0;
    }
    auto* target = self->target.get();
    if (target) {
        if (call<s32>(u32(global_CE2220), 0, {advance(target, 4)}) == 0) callVirtual(target, 0);
        self->target.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B1D280
// to polish: 13 places without a name
void RenderEntries_PartitionEqualPivot(RenderEntries* self, RenderEntries* renderEntries, RenderEntries* renderEntries2, s32 arg2) {
    const s32 value = s32(addressOf(renderEntries2) - addressOf(renderEntries)) >> 2;
    auto* renderEntries3 = as<RenderEntries>(&renderEntries->renderEntries_0[value - (value >> 31) >> 1]);
    exe::RenderEntries_ChooseMedianPivot(renderEntries, renderEntries3, advance(renderEntries2, -4), arg2);
    auto* renderEntries4 = advance(renderEntries3, 4);
    if (renderEntries < renderEntries3) {
        while (!callRegisters<bool>(u32(arg2), at<s32>(renderEntries3, -4), renderEntries3->renderEntries_0[0]) && !callRegisters<bool>(u32(arg2), renderEntries3->renderEntries_0[0], at<s32>(renderEntries3, -4))) {
            renderEntries3 = advance(renderEntries3, -4);
            if (renderEntries >= renderEntries3) break;
        }
    }
    if (renderEntries4 < renderEntries2) {
        while (!callRegisters<bool>(u32(arg2), renderEntries4->renderEntries_0[0], renderEntries3->renderEntries_0[0]) && !callRegisters<bool>(u32(arg2), renderEntries3->renderEntries_0[0], renderEntries4->renderEntries_0[0])) {
            renderEntries4 = advance(renderEntries4, 4);
            if (renderEntries4 >= renderEntries2) break;
        }
    }
    auto* renderEntries5 = renderEntries4;
    auto* renderEntries6 = renderEntries3;
    RenderEntries* renderEntries_0{};
    RenderEntries* renderEntries7{};
    for (;;) {
        for (; renderEntries4 < renderEntries2; renderEntries4 = advance(renderEntries4, 4)) {
            if (!callRegisters<bool>(u32(arg2), renderEntries3->renderEntries_0[0], renderEntries4->renderEntries_0[0])) {
                if (callRegisters<bool>(u32(arg2), renderEntries4->renderEntries_0[0], renderEntries3->renderEntries_0[0])) break;
                renderEntries_0 = renderEntries5->renderEntries_0[0].get();
                renderEntries5->renderEntries_0[0].address = renderEntries4->renderEntries_0[0].address;
                renderEntries5 = advance(renderEntries5, 4);
                renderEntries4->renderEntries_0[0].address = addressOf(renderEntries_0);
            }
        }
        bool yes = renderEntries6 != renderEntries;
        if (renderEntries6 > renderEntries) {
            do {
                if (!callRegisters<bool>(u32(arg2), at<s32>(renderEntries6, -4), renderEntries3->renderEntries_0[0])) {
                    if (callRegisters<bool>(u32(arg2), renderEntries3->renderEntries_0[0], at<s32>(renderEntries6, -4))) break;
                    renderEntries7 = pointer<RenderEntries>(at<s32>(renderEntries3, -4));
                    renderEntries3 = advance(renderEntries3, -4);
                    renderEntries3->renderEntries_0[0].address = at<s32>(renderEntries6, -4);
                    at<s32>(renderEntries6, -4) = addressOf(renderEntries7);
                }
                renderEntries6 = advance(renderEntries6, -4);
            } while (renderEntries < renderEntries6);
            yes = renderEntries6 != renderEntries;
        }
        if (yes) {
            renderEntries6 = advance(renderEntries6, -4);
            if (renderEntries4 == renderEntries2) {
                renderEntries3 = advance(renderEntries3, -4);
                if (renderEntries6 != renderEntries3) {
                    auto* renderEntries_02 = renderEntries6->renderEntries_0[0].get();
                    renderEntries6->renderEntries_0[0].address = renderEntries3->renderEntries_0[0].address;
                    renderEntries3->renderEntries_0[0].address = addressOf(renderEntries_02);
                }
                auto* renderEntries_03 = renderEntries3->renderEntries_0[0].get();
                auto* renderEntries8 = advance(renderEntries5, -4);
                renderEntries3->renderEntries_0[0].address = at<s32>(renderEntries5, -4);
                renderEntries8->renderEntries_0[0].address = addressOf(renderEntries_03);
                renderEntries5 = renderEntries8;
            }
            else {
                auto* renderEntries_04 = renderEntries4->renderEntries_0[0].get();
                renderEntries4->renderEntries_0[0].address = renderEntries6->renderEntries_0[0].address;
                renderEntries6->renderEntries_0[0].address = addressOf(renderEntries_04);
                renderEntries4 = advance(renderEntries4, 4);
            }
        }
        else {
            if (renderEntries4 == renderEntries2) {
                self->renderEntries_0[0].address = addressOf(renderEntries3);
                self->renderEntries_0[1].address = addressOf(renderEntries5);
                return;
            }
            if (renderEntries5 != renderEntries4) {
                auto* renderEntries_05 = renderEntries3->renderEntries_0[0].get();
                renderEntries3->renderEntries_0[0].address = renderEntries5->renderEntries_0[0].address;
                renderEntries5->renderEntries_0[0].address = addressOf(renderEntries_05);
            }
            auto* renderEntries_06 = renderEntries3->renderEntries_0[0].get();
            renderEntries3->renderEntries_0[0].address = renderEntries4->renderEntries_0[0].address;
            renderEntries5 = advance(renderEntries5, 4);
            renderEntries3 = advance(renderEntries3, 4);
            auto* renderEntries9 = advance(renderEntries4, 4);
            renderEntries4->renderEntries_0[0].address = addressOf(renderEntries_06);
            renderEntries4 = renderEntries9;
        }
    }
}

// B1D420
// to polish: 6 places without a name
void RenderEntries_InsertionSort(RenderEntries* self, RenderEntries* renderEntries, s32 arg1) {
    if (self != renderEntries) {
        auto* renderEntries2 = advance(self, 4);
        auto* renderEntries3 = advance(renderEntries2, 4);
        RenderEntries* renderEntries4{};
        for (; renderEntries2 != renderEntries; renderEntries2 = advance(renderEntries2, 4)) {
            if (!callRegisters<bool>(u32(arg1), renderEntries2->renderEntries_0[0], self->renderEntries_0[0])) {
                auto* renderEntries5 = advance(renderEntries3, -8);
                if (callRegisters<bool>(u32(arg1), renderEntries2->renderEntries_0[0], at<s32>(renderEntries3, -8))) {
                    for (;;) {
                        renderEntries4 = advance(renderEntries5, -4);
                        if (!callRegisters<bool>(u32(arg1), renderEntries2->renderEntries_0[0], at<s32>(renderEntries5, -4))) break;
                        renderEntries5 = renderEntries4;
                    }
                    if (renderEntries5 != renderEntries2 && renderEntries2 != renderEntries3) {
                        exe::RenderEntries_RotatePointers(renderEntries5, renderEntries2, renderEntries3, 0, 0);
                    }
                }
            }
            else if (self != renderEntries2 && renderEntries2 != renderEntries3) {
                exe::RenderEntries_RotatePointers(self, renderEntries2, renderEntries3, 0, 0);
            }
            renderEntries3 = advance(renderEntries3, 4);
        }
    }
}

// B1D530
RenderBatchLock* RenderBatchLock_DeletingDestructor(RenderBatchLock* self, u32 arg1) {
    self->field_0 = kTable_RenderBatchLock;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    g_109DBBC = 0;
    self->field_0 = kText_A;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B1D5B0
RenderBatch* RenderBatchPool_Acquire(RenderBatchPool* self) {
    auto* singleton = exe::RenderBatchLock_GetSingleton(self);
    auto* child_4 = singleton->field_4.get();
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    const s32 value_4 = self->field_4;
    RenderBatch* allocate2{};
    if (value_4 == 0) {
        allocate2 = as<RenderBatch>(allocate(24u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            exe::RenderBatch_Construct(allocate2);
            allocate2->begin = kTable_PooledRenderBatch;
        }
    }
    else {
        allocate2 = pointer<RenderBatch>(at<s32>(self->field_0, value_4 * 4 + -4));
        self->field_4 = value_4 - 1;
        if (allocate2) {
            exe::RenderBatch_Construct(allocate2);
            allocate2->begin = kTable_PooledRenderBatch;
        }
    }
    if (child_4) {
        --child_4->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_4});
    }
    return allocate2;
}

// B1D6A0
// to polish: 3 places without a name
void RenderEntries_SortHeap(RenderEntries* self, s32 extra, s32 arg1) {
    for (s32 i = extra - s32(addressOf(self)); i >> 2 > 1; i -= 4) {
        RenderEntries* renderEntries = pointer<RenderEntries>(at<s32>(self, i + -4));
        at<s32>(self, i + -4) = self->renderEntries_0[0].address;
        exe::RenderEntries_AdjustHeap(self, 0, i - 4 >> 2, renderEntries, arg1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_RenderEntries_OrderThreeSamples), "auto_render", "RenderEntries_OrderThreeSamples", GAME_REGISTERS(RenderEntries_OrderThreeSamples)},
    {EXE_ROW(fn::render::BSP_RenderEntries_AdjustHeap), "auto_render", "RenderEntries_AdjustHeap", GAME_REGISTERS(RenderEntries_AdjustHeap)},
    {EXE_ROW(fn::render::RenderBatchLock_Construct), "auto_render", "RenderBatchLock_Construct", GAME_MEMBER(RenderBatchLock_Construct)},
    {EXE_ROW(fn::render::RenderLabelLock_Construct), "auto_render", "RenderLabelLock_Construct", GAME_MEMBER(RenderLabelLock_Construct)},
    {EXE_ROW(fn::render::BSP_RenderEntries_ChooseMedianPivot), "auto_render", "RenderEntries_ChooseMedianPivot", GAME_REGISTERS(RenderEntries_ChooseMedianPivot)},
    {EXE_ROW(fn::render::RenderEntries_MakeHeap), "auto_render", "RenderEntries_MakeHeap", GAME_REGISTERS(RenderEntries_MakeHeap)},
    {EXE_ROW(fn::render::RenderCommandContext_Destroy), "auto_render", "RenderCommandContext_Destroy", GAME_MEMBER(RenderCommandContext_Destroy)},
    {EXE_ROW(fn::render::RenderEntries_PartitionEqualPivot), "auto_render", "RenderEntries_PartitionEqualPivot", GAME_REGISTERS(RenderEntries_PartitionEqualPivot)},
    {EXE_ROW(fn::render::RenderEntries_InsertionSort), "auto_render", "RenderEntries_InsertionSort", GAME_REGISTERS(RenderEntries_InsertionSort)},
    {EXE_ROW(fn::render::RenderBatchLock_DeletingDestructor), "auto_render", "RenderBatchLock_DeletingDestructor", GAME_MEMBER(RenderBatchLock_DeletingDestructor)},
    {EXE_ROW(fn::render::BSP_RenderBatchPool_Acquire), "auto_render", "RenderBatchPool_Acquire", GAME_MEMBER(RenderBatchPool_Acquire)},
    {EXE_ROW(fn::render::RenderEntries_SortHeap), "auto_render", "RenderEntries_SortHeap", GAME_REGISTERS(RenderEntries_SortHeap)},
};
extern "C" const x32::Fn k3a_00B1C8C0 = GAME_REGISTERS(RenderEntries_OrderThreeSamples); extern "C" void k3_00B1C8C0(x32::Cpu& c) { k3a_00B1C8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1CF80 = GAME_REGISTERS(RenderEntries_ChooseMedianPivot); extern "C" void k3_00B1CF80(x32::Cpu& c) { k3a_00B1CF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1D5B0 = GAME_MEMBER(RenderBatchPool_Acquire); extern "C" void k3_00B1D5B0(x32::Cpu& c) { k3a_00B1D5B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1C910 = GAME_REGISTERS(RenderEntries_AdjustHeap); extern "C" void k3_00B1C910(x32::Cpu& c) { k3a_00B1C910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
