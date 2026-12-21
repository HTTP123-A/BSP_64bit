#include "own/scene/world_state.h"
// xscene8f9c20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene8f9c20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene8f9c20e {
namespace {
// 8F9C20
Object_2* function_8F9C20(Object_1* self, Object_1* object, Object_2* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
        }
        object2 = advance(object2, 4);
        self = advance(self, 4);
    }
}

// 8F9C90
Object_4* function_8F9C90(Object_3* self, Object_3* object, Object_4* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
        }
        object2 = advance(object2, 4);
        self = advance(self, 4);
    }
}

// 8F9DA0
void function_8F9DA0(Object_5* self, s32 extra, s32* to, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 to2 = *to;
            if (to2 != 0) {
                self->field_0 = to2;
                call(u32(global_CE221C), 0, {to2 + 4});
            }
        }
        --extra;
        self = advance(self, 4);
    }
}

// 8FA640
void function_8FA640(Object_6* self, u32 count, Object_7* holder) {
    Ref<Object_7> local2{};
    local2.address = addressOf(holder);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 2) : 0u;
    if (value >= count) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (count < u32(value_8 - value_4 >> 2)) {
                ::game::checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                ::game::checked::checkIteratorRange(value_42, self->field_8);
                Object_8 local{};
                local.field_4 = value_42;
                const s32 value2 = s32(u32(value_42) + count * 4);
                ::game::checked::checkIteratorPoint(self, value2);
                exe::function_8F9FD0(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 2;
        const s32 value_82 = self->field_8;
        ::game::checked::checkIteratorRange(value_4, value_82);
        exe::STL_RefPtrVector_InsertN(self, self, value_82, s32(count) - value3, &local2);
    }
    auto* local22 = local2.get();
    if (local22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local22, 4)}) == 0) callVirtual(local22, 0);
}

// 8FAD80
void function_8FAD80(Object_9* self, u32 count, Object_10* holder) {
    Ref<Object_10> local2{};
    local2.address = addressOf(holder);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 2) : 0u;
    if (value >= count) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (count < u32(value_8 - value_4 >> 2)) {
                ::game::checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                ::game::checked::checkIteratorRange(value_42, self->field_8);
                Object_11 local{};
                local.field_4 = value_42;
                const s32 value2 = s32(u32(value_42) + count * 4);
                ::game::checked::checkIteratorPoint(self, value2);
                exe::function_8FA1A0(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 2;
        const s32 value_82 = self->field_8;
        ::game::checked::checkIteratorRange(value_4, value_82);
        exe::STL_RefPtrVector_InsertN_8FA740(self, self, value_82, s32(count) - value3, &local2);
    }
    auto* local22 = local2.get();
    if (local22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local22, 4)}) == 0) callVirtual(local22, 0);
}

// 8FAE80
void function_8FAE80(Object_12* self, u32 count, Object_13* holder) {
    Ref<Object_13> local2{};
    local2.address = addressOf(holder);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 2) : 0u;
    if (value >= count) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            if (count < u32(value_8 - value_4 >> 2)) {
                ::game::checked::checkIteratorRange(value_4, value_8);
                const s32 value_42 = self->field_4;
                ::game::checked::checkIteratorRange(value_42, self->field_8);
                Object_14 local{};
                local.field_4 = value_42;
                const s32 value2 = s32(u32(value_42) + count * 4);
                ::game::checked::checkIteratorPoint(self, value2);
                exe::function_8FA220(self, &local, self, value2, self, value_8);
            }
        }
    }
    else {
        const s32 value3 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 2;
        const s32 value_82 = self->field_8;
        ::game::checked::checkIteratorRange(value_4, value_82);
        exe::STL_RefPtrVector_InsertN_8FAA00(self, self, value_82, s32(count) - value3, &local2);
    }
    auto* local22 = local2.get();
    if (local22 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local22, 4)}) == 0) callVirtual(local22, 0);
}

// 8FB890
bool Entity_IsLiveOtherParty(Entity* self, Object_16* object) {
    if (!object) return false;
    s32 value{};
    if (object->field_5D == 0 && self) {
        auto* parent = self->parent.get();
        if (parent && parent->field_5D == 0 && exe::Party_RelativeTo(self->side, object->field_54) != 0) {
            value = 0;
            return u8(value) == 0;
        }
    }
    value = 1;
    return u8(value) == 0;
}

// 9035E0
void SceneNode_DestroySubtree(SceneNode* self) {
    while (self->sizeLimit != 0) exe::SceneNode_DestroySubtree(self->mask);
    callVirtual(self, 0, {1});
}

// 9037F0
void World_AllocateEntityChains(World* self, s32 arg1, u32) {
    auto& state = ::world::stateOf(self);
    state.retained = 0;
    state.chainMode = u8(arg1);
    auto* allocate2 = as<Object_20>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_4 = 0;
        allocate2->field_0 = 0;
        allocate2->field_8 = 0;
    }
    self->gravity.address = addressOf(allocate2);
    auto* allocate3 = as<Object_21>(allocate(12u));
    if (!allocate3) {
        self->field_8.address = 0;
        return;
    }
    allocate3->field_4 = 0;
    allocate3->field_0 = 0;
    allocate3->field_8 = 0;
    self->field_8.address = addressOf(allocate3);
}

// 9039D0
// to be polished: plain form, because: plain form asked for
void enter_9039D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ecx);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A240); x0 = {}; x0.u[0] = bits; }
    push(c, ebp);
    push(c, esi);
    esi = memory<u32>(ecx + 0x34C);
    ebp = 0;
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 8) = x0.u[0];
    if (zero) goto at903A3B;
    push(c, ebx);
    ebx = memory<u32>(esp + 0x14);
    push(c, edi);
at9039F3:
    edi = memory<u32>(esi + 8);
    fpu.push(memory<float>(ebx + 8));
    ecx = memory<u32>(edi + 0x3D0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x28);
    esp -= 8;
    memory<float>(esp + 4) = float(fpu.pop());
    fpu.push(memory<float>(ebx));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::ocean::BSP_World_LandscapeAt + 0x42);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    fpu.push(memory<float>(esp + 0x18));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at903A32;
    { const u32 bits = memory<u32>(esp + 0x18); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x10) = x0.u[0];
    ebp = edi;
at903A32:
    esi = memory<u32>(esi + 4);
    if (esi != 0) goto at9039F3;
    edi = pop(c);
    ebx = pop(c);
at903A3B:
    esi = pop(c);
    eax = ebp;
    ebp = pop(c);
    ecx = pop(c);
    c.esp = esp + 8; return;
}

// 903BC0
bool World_SegmentBlockedByGround(World* self, s32 arg1, s32 arg2) {
    Object_22& local2 = argumentObject<Object_22>(1);
    const s32 value_0 = bitsOf(local2.field_0);
    local2.field_0 = pointer<Object_23>(value_0)->field_4;
    exe::World_GroundHeightAt(self, value_0, &local2);
    if (local2.field_0 > pointer<Object_23>(value_0)->field_4) return true;
    const s32 value_4 = local2.field_4;
    local2.field_0 = pointer<Object_23>(value_4)->field_4;
    exe::World_GroundHeightAt(self, value_4, &local2);
    if (local2.field_0 > pointer<Object_23>(value_4)->field_4) return true;
    auto* child_34C = self->field_34C.get();
    u32 local[3]{};
    while (child_34C) {
        if (callVirtual<bool>(child_34C->field_8->field_3D0.get(), 15, {value_0, value_4, local})) return true;
        child_34C = child_34C->field_4.get();
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_8F9C20), "auto_scene", "function_8F9C20", GAME_REGISTERS(function_8F9C20)},
    {EXE_ROW(fn::scene::fn_8F9C90), "auto_scene", "function_8F9C90", GAME_REGISTERS(function_8F9C90)},
    {EXE_ROW(fn::scene::function_8F9DA0), "auto_scene", "function_8F9DA0", GAME_REGISTERS(function_8F9DA0)},
    {EXE_ROW(fn::scene::function_8FA640), "auto_scene", "function_8FA640", GAME_MEMBER(function_8FA640)},
    {EXE_ROW(fn::scene::function_8FAD80), "auto_scene", "function_8FAD80", GAME_MEMBER(function_8FAD80)},
    {EXE_ROW(fn::scene::function_8FAE80), "auto_scene", "function_8FAE80", GAME_MEMBER(function_8FAE80)},
    {EXE_ROW(fn::other::BSP_Entity_IsLiveOtherParty), "auto_scene", "Entity_IsLiveOtherParty", GAME_REGISTERS(Entity_IsLiveOtherParty)},
    {EXE_ROW(fn::other::BSP_SceneNode_DestroySubtree), "auto_scene", "SceneNode_DestroySubtree", GAME_MEMBER(SceneNode_DestroySubtree)},
    {EXE_ROW(fn::scene::World_AllocateEntityChains), "auto_scene", "World_AllocateEntityChains", GAME_MEMBER(World_AllocateEntityChains)},
    {s32(game::exe::fn::ocean::BSP_World_LandscapeAt), "auto_scene", "World_LandscapeAt", enter_9039D0},
    {EXE_ROW(fn::planes::groundBetween), "auto_scene", "World_SegmentBlockedByGround", GAME_MEMBER(World_SegmentBlockedByGround)},
};
extern "C" const x32::Fn k3a_008F9C20 = GAME_REGISTERS(function_8F9C20); extern "C" void k3_008F9C20(x32::Cpu& c) { k3a_008F9C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9C90 = GAME_REGISTERS(function_8F9C90); extern "C" void k3_008F9C90(x32::Cpu& c) { k3a_008F9C90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FB890 = GAME_REGISTERS(Entity_IsLiveOtherParty); extern "C" void k3_008FB890(x32::Cpu& c) { k3a_008FB890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009035E0 = GAME_MEMBER(SceneNode_DestroySubtree); extern "C" void k3_009035E0(x32::Cpu& c) { k3a_009035E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00903BC0 = GAME_MEMBER(World_SegmentBlockedByGround); extern "C" void k3_00903BC0(x32::Cpu& c) { k3a_00903BC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009039D0 = &::game::xscene8f9c20e::enter_9039D0; extern "C" void k3_009039D0(x32::Cpu& c) { k3a_009039D0(c); }   // K3 direct target (batch 6: adapter of this module)
