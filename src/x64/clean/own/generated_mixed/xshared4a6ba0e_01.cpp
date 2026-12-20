// xshared4a6ba0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xshared4a6ba0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared4a6ba0e {
namespace {
// 4A6BA0
s32 function_4A6BA0(Object_1* self, s32 arg1) {
    self->field_174 = arg1;
    return arg1;
}

// 4A7140
void GameClassRegistry_ClearPublicationBase(GameClassRegistry* self) {
    g_E187BC = 0;
    self->field_0 = kText_A;
}

// 4A7BA0
PlanePart* function_4A7BA0(PlanePart* self, u32 arg1) {
    auto* planePart = advance(self, -16);
    exe::PlanePart_Destruct(planePart);
    if (arg1 & 1) exe::free(planePart);
    return planePart;
}

// 4A7BB0
PlanePart* function_4A7BB0(PlanePart* self, u32 arg1) {
    auto* planePart = advance(self, -36);
    exe::PlanePart_Destruct(planePart);
    if (arg1 & 1) exe::free(planePart);
    return planePart;
}

// 4AAFE0
ShipExplosion* function_4AAFE0(ShipExplosion* self, u32 arg1) {
    self->field_0 = kTable_ShipExplosion;
    self->field_4 = 0;
    self->field_8 = 0;
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 4AC8C0
ShipPart* function_4AC8C0(ShipPart* self, u32 arg1) {
    auto* shipPart = advance(self, -36);
    exe::ShipPart_Destruct(shipPart);
    if (arg1 & 1) exe::free(shipPart);
    return shipPart;
}

// 4AC8D0
ShipPart* function_4AC8D0(ShipPart* self, u32 arg1) {
    auto* shipPart = advance(self, -16);
    exe::ShipPart_Destruct(shipPart);
    if (arg1 & 1) exe::free(shipPart);
    return shipPart;
}

// 4AD380
void PtrVectorOwner00CE6F68_Destruct(PtrVectorOwner00CE6F68* self) {
    self->field_0 = kTable_PtrVectorOwner00CE6F68;
    u32 value = 0u;
    for (;;) {
        auto* child_18 = self->field_18.get();
        if (!child_18 || value >= u32(s32(self->field_1C.address - addressOf(child_18)) >> 2)) break;
        checked::checkIndex<4>(advance(self, 0x14), value);
        auto* child_0 = advance(self->field_18, s32(value * 4))->items_0[0].get();
        if (child_0) callVirtual(child_0, 0, {1});
        checked::checkIndex<4>(advance(self, 0x14), value);
        at<u32>(self->field_18, s32(value * 4)) = 0;
        ++value;
    }
    auto* child_1C = self->field_1C.get();
    checked::checkIteratorRange(self->field_18.address, addressOf(child_1C));
    auto* child_182 = self->field_18.get();
    checked::checkIteratorRange(addressOf(child_182), self->field_1C.address);
    if (child_182 != child_1C) {
        const s32 value2 = s32(self->field_1C.address - addressOf(child_1C)) >> 2;
        const s32 value3 = value2 * 4;
        auto* object = advance(child_182, value3);
        if (value2 > 0) exe::memmove_s(child_182, value3, child_1C, value3);
        self->field_1C.address = addressOf(object);
    }
    auto* child_183 = self->field_18.get();
    if (child_183) exe::free_BF65AC(child_183);
    self->field_18.address = 0;
    self->field_1C.address = 0;
    self->field_20 = 0;
}

// 4AF950
void SoldierRegistry_UnpublishAndBaseTail(SoldierRegistry* self) {
    g_E187F0 = 0;
    self->field_0 = kText_A;
}

// 4B46E0
void function_4B46E0(s32 value, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    exe::InputConfiguration_SetDeviceFlags(value + 60, arg1, arg2, arg3, arg4);
}

// 4B4A40
void function_4B4A40(u32, u32) {

}

// 4B4E20
void Singleton00F8A71C_DestructBase(Singleton00F8A71C* self) {
    g_F8A71C = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_4A6BA0), "auto_mixed", "function_4A6BA0", GAME_MEMBER(function_4A6BA0)},
    {EXE_ROW(fn::mixed::GameClassRegistry_ClearPublicationBase), "auto_mixed", "GameClassRegistry_ClearPublicationBase", GAME_MEMBER(GameClassRegistry_ClearPublicationBase)},
    {EXE_ROW(fn::mixed::function_4A7BA0), "auto_mixed", "function_4A7BA0", GAME_MEMBER(function_4A7BA0)},
    {EXE_ROW(fn::mixed::function_4A7BB0), "auto_mixed", "function_4A7BB0", GAME_MEMBER(function_4A7BB0)},
    {EXE_ROW(fn::mixed::function_4AAFE0), "auto_mixed", "function_4AAFE0", GAME_MEMBER(function_4AAFE0)},
    {EXE_ROW(fn::mixed::function_4AC8C0), "auto_mixed", "function_4AC8C0", GAME_MEMBER(function_4AC8C0)},
    {EXE_ROW(fn::mixed::function_4AC8D0), "auto_mixed", "function_4AC8D0", GAME_MEMBER(function_4AC8D0)},
    {EXE_ROW(fn::mixed::PtrVectorOwner00CE6F68_Destruct), "auto_mixed", "PtrVectorOwner00CE6F68_Destruct", GAME_MEMBER(PtrVectorOwner00CE6F68_Destruct)},
    {EXE_ROW(fn::mixed::SoldierRegistry_UnpublishAndBaseTail), "auto_mixed", "SoldierRegistry_UnpublishAndBaseTail", GAME_MEMBER(SoldierRegistry_UnpublishAndBaseTail)},
    {EXE_ROW(fn::shared::fn_4B46E0), "auto_mixed", "function_4B46E0", GAME_MEMBER(function_4B46E0)},
    {EXE_ROW(fn::mixed::function_4B4A40), "auto_mixed", "function_4B4A40", GAME_STDCALL(function_4B4A40)},
    {EXE_ROW(fn::mixed::Singleton00F8A71C_DestructBase), "auto_mixed", "Singleton00F8A71C_DestructBase", GAME_MEMBER(Singleton00F8A71C_DestructBase)},
};
extern "C" const x32::Fn k3a_004B46E0 = GAME_MEMBER(function_4B46E0); extern "C" void k3_004B46E0(x32::Cpu& c) { k3a_004B46E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
