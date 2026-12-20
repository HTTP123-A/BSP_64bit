// xsharedb0d1e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsharedb0d1e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsharedb0d1e0e {
namespace {
// B0D1E0
void function_B0D1E0(Object_1* self) {
    if (self->field_1C4 != 0) {
        const s32 value_20 = self->field_20;
        if (value_20 != 0) exe::function_B50010(value_20);
        if (self->field_1C4 != 0) {
            auto* child_30 = self->field_30.get();
            if (child_30) {
                auto* child_3C = child_30->field_3C.get();
                child_30->field_250 = 1;
                if (child_3C->node_C) {
                    do {
                        child_3C = exe::Node_PropagateRootRegistration(child_30->field_3C->node_C, child_3C, 0);
                    } while (child_30->field_3C->node_C);
                }
                child_30->field_251 = 1;
            }
        }
    }
}

// B194F0
s32 function_B194F0() {
    return g_F8D428;
}

// B19500
s32 function_B19500() {
    return g_F8D430;
}

// B3C520
RenderSingleton0108FED8* function_B3C520(RenderSingleton0108FED8* self, u32 arg1) {
    self->field_0 = kTable_RenderSingleton0108FED8;
    exe::function_B61C90(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B3C5C0
void CockpitHelper_Destroy(CockpitHelper* self) {
    self->field_0 = kTable_CockpitHelper;
    auto* node_C = self->node_C.get();
    if (node_C) {
        exe::Node_UnlinkAndRelease(node_C);
        self->node_C.address = 0;
    }
    auto* node_8 = self->node_8.get();
    if (node_8) {
        exe::Node_UnlinkAndRelease(node_8);
        self->node_8.address = 0;
    }
    auto* child_18 = self->field_18.get();
    if (child_18) {
        letGo(child_18);
        self->field_18.address = 0;
    }
    exe::RefCounted_DestroyBase(self);
}

// B40900
s32 TMPL_InlineArray_At8_Unreferenced(s32 value, s32 arg1) {
    return value + arg1 * 8;
}

// B49940
void NativePhysicalIndexPool_ReturnSlot(s32 value) {
    exe::NativePhysicalBufferPool_ReturnSlot(game::exe::var::render::indexBuffers, value);
}

// B4A570
// to polish: 7 places without a name
s32 LogicalIndexBufferPool_TrimEmptySlabs(LogicalIndexBufferPool* self) {
    u32 value = 0u;
    s32 value2{};
    while (value < self->field_2C) {
        Object_10* object = pointer<Object_10>(at<s32>(self->field_28, s32(value) * 4));
        if (object->field_540 == 32) {
            exe::free(object);
            auto* child_28 = self->field_28.get();
            at<s32>(child_28, s32(value) * 4) = at<s32>(child_28, s32(self->field_2C) * 4 + -4);
            --self->field_2C;
            if (value < self->field_2C) {
                Object_11* object2 = pointer<Object_11>(at<s32>(self->field_28, s32(value) * 4) + 36);
                s32 value3 = 32;
                for (;;) {
                    object2->field_0 = value;
                    object2 = advance(object2, 40);
                    value2 = value3 - 1;
                    if (value3 == 1) break;
                    value3 = value2;
                }
            }
            --value;
        }
        ++value;
    }
    self->field_34 = -1;
    if (self->field_2C == 0u) return 0;
    auto* child_282 = self->field_28.get();
    s32 value4 = 0;
    for (;;) {
        if (child_282->items_0[0]->field_540 != 0) {
            self->field_34 = value4;
            return value4;
        }
        ++value4;
        child_282 = advance(child_282, 4);
        if (u32(value4) >= self->field_2C) return value4;
    }
}

// B5DF00
void NativeSystemConstants_Destroy_Provisional(SystemConstants* self) {
    self->vtable00 = kTable_SystemConstants;
    auto* p = &self->field_4;
    exe::NativeSystemConstants_ResizeRecords_Provisional(p, 0);
    exe::free_BF6989(*p);
    exe::NativeSystemConstants_DestroyBase_Provisional(self);
}

// B61CA0
SingletonLifetimeClient* function_B61CA0(SingletonLifetimeClient* self, u32 arg1) {
    self->field_0 = kTable_SingletonLifetimeClient;
    exe::SingletonLifetimeClient_Destruct(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// B6DC90
float function_B6DC90(Object_14* self, s32 arg1) {
    return exe::AnimatorRegistry_GetFloat(self->animatorRegistry_130, arg1);
}

// B78670
s32 function_B78670(s32 value, s32 arg1) {
    Object_16* object = pointer<Object_16>(value + 8);
    Object_15 local{};
    exe::STL_AnimationNameTree_Find(object, &local, arg1);
    const u32 owner = at<u32>(&local, 0);
    auto* child_4 = object->field_4.get();
    checked::checkIteratorOwner(owner, addressOf(object));
    auto* child_42 = local.field_4.get();
    if (child_42 != child_4) {
        checked::checkIteratorNode(owner, addressOf(child_42));
        return child_42->field_14;
    }
    return -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_B0D1E0), "auto_mixed", "function_B0D1E0", GAME_MEMBER(function_B0D1E0)},
    {EXE_ROW(fn::mixed::function_B194F0), "auto_mixed", "function_B194F0", GAME_STDCALL(function_B194F0)},
    {EXE_ROW(fn::mixed::function_B19500), "auto_mixed", "function_B19500", GAME_STDCALL(function_B19500)},
    {EXE_ROW(fn::mixed::function_B3C520), "auto_mixed", "function_B3C520", GAME_MEMBER(function_B3C520)},
    {EXE_ROW(fn::mixed::CockpitHelper_Destroy), "auto_mixed", "CockpitHelper_Destroy", GAME_MEMBER(CockpitHelper_Destroy)},
    {EXE_ROW(fn::mixed::TMPL_InlineArray_At8_Unreferenced), "auto_mixed", "TMPL_InlineArray_At8_Unreferenced", GAME_MEMBER(TMPL_InlineArray_At8_Unreferenced)},
    {EXE_ROW(fn::mixed::NativePhysicalIndexPool_ReturnSlot), "auto_mixed", "NativePhysicalIndexPool_ReturnSlot", GAME_MEMBER(NativePhysicalIndexPool_ReturnSlot)},
    {EXE_ROW(fn::mixed::LogicalIndexBufferPool_TrimEmptySlabs), "auto_mixed", "LogicalIndexBufferPool_TrimEmptySlabs", GAME_MEMBER(LogicalIndexBufferPool_TrimEmptySlabs)},
    {EXE_ROW(fn::mixed::NativeSystemConstants_Destroy_Provisional), "auto_mixed", "NativeSystemConstants_Destroy_Provisional", GAME_MEMBER(NativeSystemConstants_Destroy_Provisional)},
    {EXE_ROW(fn::mixed::function_B61CA0), "auto_mixed", "function_B61CA0", GAME_MEMBER(function_B61CA0)},
    {EXE_ROW(fn::shared::fn_B6DC90), "auto_mixed", "function_B6DC90", GAME_MEMBER(function_B6DC90)},
    {EXE_ROW(fn::scene::movementNumber), "auto_mixed", "function_B78670", GAME_MEMBER(function_B78670)},
};
extern "C" const x32::Fn k3a_00B0D1E0 = GAME_MEMBER(function_B0D1E0); extern "C" void k3_00B0D1E0(x32::Cpu& c) { k3a_00B0D1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B6DC90 = GAME_MEMBER(function_B6DC90); extern "C" void k3_00B6DC90(x32::Cpu& c) { k3a_00B6DC90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B78670 = GAME_MEMBER(function_B78670); extern "C" void k3_00B78670(x32::Cpu& c) { k3a_00B78670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
