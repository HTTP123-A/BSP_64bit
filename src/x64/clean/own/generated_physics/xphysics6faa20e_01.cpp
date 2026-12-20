// xphysics6faa20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysics6faa20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysics6faa20e {
namespace {
// 6FAA20
// to be polished: plain form, because: plain form asked for
void enter_6FAA20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool overflow = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20);
    word4 = ecx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    edi = arg1;
    word14 = edi;
    ebp = edx;
    word4 = ecx;
    enter(c, entry - 0x14, game::exe::fn::physics::readNumber, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array + 0x14);  // StructuredNode_ReadU32ToOutParam
    eax = memory<u32>(edi);
    ecx = 0;
    edx = 0xCu;
    { const u64 product = u64(eax) * edx; eax = u32(product); edx = u32(product >> 32); overflow = edx != 0; }
    setLow(ecx, (overflow) ? 1 : 0);
    ecx = 0 - ecx;
    ecx |= eax;
    word14 = ecx;
    enter(c, entry - 0x14, game::exe::fn::memory::takeBytes, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array + 0x2C);  // operator_new
    esi = 0;
    memory<u32>(ebp) = eax;
    if (s32(memory<u32>(edi)) <= s32(esi)) goto at6FAA90;
    word14 = ebx;
    ebx = 0;
    goto at6FAA60;
at6FAA60:
    eax = memory<u32>(ebp);
    eax += ebx;
    ecx = eax + 8;
    word18 = ecx;
    ecx = word4;
    edx = eax + 4;
    word1C = edx;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::physics::readFloat, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array + 0x57);  // StructuredNodeHandle_ReadFloat
    ecx = eax;
    enter(c, entry - 0x1C, game::exe::fn::physics::readFloat, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array + 0x5E);  // StructuredNodeHandle_ReadFloat
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::physics::readFloat, game::exe::fn::other::BSP_ConvexObject_ReadVec3Array + 0x65);  // StructuredNodeHandle_ReadFloat
    esi += 1;
    ebx += 0xCu;
    if (s32(esi) < s32(memory<u32>(edi))) goto at6FAA60;
    ebx = word14;
at6FAA90:
    edi = word10;
    esi = wordC;
    ebp = word8;
    ecx = word4;
    c.esp = entry + 8; return;
}

// 6FAAA0
// to polish: 2 places without a name
ConvexHullArrays* function_6FAAA0(ConvexHullArrays* self, s32 arg1) {
    const u32 value = u8(arg1);
    if (value & 2) {
        auto* convexHullArrays = advance(self, -4);
        exe::destroyArray(self, 32, at<s32>(self, -4), kFunction_ConvexHullArrays_Destruct);
        if (value & 1) exe::free(convexHullArrays);
        return convexHullArrays;
    }
    const s32 value_10 = self->field_10;
    self->field_0 = kTable_ConvexHullArrays;
    if (value_10 != 0) exe::free(value_10);
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    if (value & 1) exe::free_BF65AC(self);
    return self;
}

// 6FAB30
// to polish: 2 places without a name
ConvexHullArrays2* function_6FAB30(ConvexHullArrays2* self, s32 arg1) {
    const u32 value = u8(arg1);
    if (value & 2) {
        auto* convexHullArrays2 = advance(self, -4);
        exe::destroyArray(self, 32, at<s32>(self, -4), kFunction_ConvexHullArrays2_Destruct);
        if (value & 1) exe::free(convexHullArrays2);
        return convexHullArrays2;
    }
    const s32 value_14 = self->field_14;
    self->field_0 = kTable_ConvexHullArrays2;
    if (value_14 != 0) exe::free(value_14);
    const s32 value_18 = self->field_18;
    if (value_18 != 0) exe::free(value_18);
    if (value & 1) exe::free_BF65AC(self);
    return self;
}

// 6FACE0
void ConvexObject_ReadRecord14Array(ConvexObject* self, s32* to, s32* to2) {
    exe::StructuredNode_ReadU32ToOutParam(self, to2);
    const s32 to22 = *to2;
    *to = exe::operator_new((highProductUnsigned(u32(to22), 20u) != 0u ? -1 : 0) | to22 * 20);
    const s32 value = 0;
    for (s32 i = 0; i < *to2; ++i) exe::ConvexObject_ReadRecord14(self, *to + i * 20);
}

// 716220
ConvexObjectResourceParser* ConvexObjectResourceParser_SecondaryScalarDelete(GeomMeshResourceParser* self, u32 arg1) {
    return exe::ConvexObjectResourceParser_ScalarDelete(advance(self, -4), arg1);
}

// 7163C0
ConvexObjectResourceParser* ConvexObjectResourceParser_ScalarDelete(ConvexObjectResourceParser* self, u32 arg1) {
    auto* p = !self ? nullptr : &self->field_4;
    g_E19A90 = 0;
    *p = kText_A;
    self->field_0 = kTable_CG;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// A91020
bool InputDeviceTable_AnyDynamicDeviceButtonDown(InputDeviceTable* self) {
    auto* object = pointer<decltype(self->field_70)>(addressOf(self) + 0x70);
    s32 value = 0;
    Object_8* child_02{};
    Object_9* child_4{};
    for (;;) {
        const u32 owner = addressOf(object) - 4;
        auto* child_0 = object->field_0.get();
        if (addressOf(child_0) > object->field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
        for (;;) {
            child_4 = object->field_4.get();
            if (object->field_0.address > addressOf(child_4)) call(::game::exe::fn::crt::invalidParameter, 0);
            if (owner != addressOf(object) - 4) call(::game::exe::fn::crt::invalidParameter, 0); // cmp ebp, ebp
            if (child_0 == child_4) break;
            if (addressOf(child_0) >= object->field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
            child_02 = child_0->field_0.get();
            if (child_02 && callVirtual<bool>(child_02, 11)) return true;
            if (addressOf(child_0) >= object->field_4.address) call(::game::exe::fn::crt::invalidParameter, 0);
            child_0 = advance(child_0, 4);
        }
        ++value;
        object = advance(object, 36);
        if (value >= 3) return false;
    }
}

// B1FD90
void D3D9Renderer_RestoreDynamicBuffers(D3D9Renderer* self) {
    if (self->field_1D8C == 0 && self->field_1D8A == 0) {
        self->field_1D8C = 1;
        callVirtual(self->field_1974.get(), 8, {self->field_1A10});
        callVirtual(self->field_1978.get(), 8, {self->field_1A10});
    }
}

// B237D0
void D3D9Renderer_ReleaseDynamicBuffersForReset(D3D9Renderer* self) {
    s32 value{};
    if (g_108D6DC != 0) value = exe::Renderer_EnterOptionalGuard(self);
    if (self->field_1D8C != 0) {
        auto* child_1974 = self->field_1974.get();
        self->field_1D8C = 0;
        auto* child_28 = child_1974->field_28.get();
        if (child_28) {
            callInterface(child_28, 1, {});
            callInterface(child_28, 2, {});
        }
        auto* child_282 = child_1974->field_28.get();
        if (child_282) {
            callInterface(child_282, 2, {});
            child_1974->field_28.address = 0;
        }
        auto* child_1978 = self->field_1978.get();
        auto* child_283 = child_1978->field_28.get();
        if (child_283) {
            callInterface(child_283, 1, {});
            callInterface(child_283, 2, {});
        }
        auto* child_284 = child_1978->field_28.get();
        if (child_284) {
            callInterface(child_284, 2, {});
            child_1978->field_28.address = 0;
        }
    }
    if (g_108D6DC != 0) exe::Renderer_LeaveOptionalGuard(self, value);
}

// C31C30
void Dyn_LCPSolver_SizeConstraintRowBlock(Object_15* object, s32 extra) {
    if (object->field_EA78 < extra) {
        const s32 value_EA74 = object->field_EA74;
        const s32 value = extra * 124;
        object->field_EA78 = extra;
        if (value_EA74 != 0) exe::free_BF65AC(value_EA74);
        object->field_EA74 = exe::operator_new(value);
    }
    const s32 value_EA742 = object->field_EA74;
    const s32 value2 = extra * 48;
    object->field_EA7C = value_EA742;
    const s32 value3 = value_EA742 + value2;
    const s32 value4 = value2 + value3;
    object->field_EA84 = value4;
    const s32 value5 = value4 + extra * 4;
    object->field_EA88 = value5;
    const s32 value6 = value5 + extra * 4;
    object->field_EA90 = value6;
    const s32 value7 = value6 + extra * 4;
    object->field_EA8C = value7;
    const s32 value8 = value7 + extra * 4;
    object->field_EA94 = value8;
    const s32 value9 = value8 + extra * 4;
    object->field_EA9C = value9;
    object->field_EA80 = value3;
    object->field_EA98 = value9 + extra * 4;
}

// C32430
s32 function_C32430(s32 value) {
    return value + 52;
}

// ---- functions whose arguments come in registers
void enter_C31C30(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver_SizeConstraintRowBlock(incoming<Object_15*>(c.esi), incoming<s32>(c.edi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_ConvexObject_ReadVec3Array), "auto_physics", "ConvexObject_ReadVec3Array", enter_6FAA20},
    {EXE_ROW(fn::physics::function_6FAAA0), "auto_physics", "function_6FAAA0", GAME_MEMBER(function_6FAAA0)},
    {EXE_ROW(fn::physics::function_6FAB30), "auto_physics", "function_6FAB30", GAME_MEMBER(function_6FAB30)},
    {EXE_ROW(fn::other::BSP_ConvexObject_ReadRecord14Array), "auto_physics", "ConvexObject_ReadRecord14Array", GAME_REGISTERS(ConvexObject_ReadRecord14Array)},
    {EXE_ROW(fn::physics::ConvexObjectResourceParser_SecondaryScalarDelete), "auto_physics", "ConvexObjectResourceParser_SecondaryScalarDelete", GAME_MEMBER(ConvexObjectResourceParser_SecondaryScalarDelete)},
    {EXE_ROW(fn::files::BSP_ConvexObjectResourceParser_ScalarDelete), "auto_physics", "ConvexObjectResourceParser_ScalarDelete", GAME_MEMBER(ConvexObjectResourceParser_ScalarDelete)},
    {EXE_ROW(fn::inputDeviceTable::anyDynamicDeviceButtonDown), "auto_physics", "InputDeviceTable_AnyDynamicDeviceButtonDown", GAME_MEMBER(InputDeviceTable_AnyDynamicDeviceButtonDown)},
    {EXE_ROW(fn::render::BSP_D3D9Renderer_RestoreDynamicBuffers), "auto_physics", "D3D9Renderer_RestoreDynamicBuffers", GAME_MEMBER(D3D9Renderer_RestoreDynamicBuffers)},
    {EXE_ROW(fn::render::BSP_D3D9Renderer_ReleaseDynamicBuffersForReset), "auto_physics", "D3D9Renderer_ReleaseDynamicBuffersForReset", GAME_MEMBER(D3D9Renderer_ReleaseDynamicBuffersForReset)},
    {s32(game::exe::fn::other::Dyn_LCPSolver_SizeConstraintRowBlock), "auto_physics", "Dyn_LCPSolver_SizeConstraintRowBlock", enter_C31C30},
    {EXE_ROW(fn::joint::frameA), "auto_physics", "function_C32430", GAME_MEMBER(function_C32430)},
};
extern "C" const x32::Fn k3a_006FACE0 = GAME_REGISTERS(ConvexObject_ReadRecord14Array); extern "C" void k3_006FACE0(x32::Cpu& c) { k3a_006FACE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007163C0 = GAME_MEMBER(ConvexObjectResourceParser_ScalarDelete); extern "C" void k3_007163C0(x32::Cpu& c) { k3a_007163C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1FD90 = GAME_MEMBER(D3D9Renderer_RestoreDynamicBuffers); extern "C" void k3_00B1FD90(x32::Cpu& c) { k3a_00B1FD90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A91020 = GAME_MEMBER(InputDeviceTable_AnyDynamicDeviceButtonDown); extern "C" void k3_00A91020(x32::Cpu& c) { k3a_00A91020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B237D0 = GAME_MEMBER(D3D9Renderer_ReleaseDynamicBuffersForReset); extern "C" void k3_00B237D0(x32::Cpu& c) { k3a_00B237D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
