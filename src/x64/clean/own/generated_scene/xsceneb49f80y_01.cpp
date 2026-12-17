// xsceneb49f80y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb49f80y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsceneb49f80y {
namespace {
// B49F80
void LogicalIndexBuffer_SaveForDeviceReset(LogicalIndexBuffer* self) {
    if ((self->field_10 & 0xF000u) != 4096u) {
        auto* physicalIndexBuffer_8 = self->physicalIndexBuffer_8.get();
        if (physicalIndexBuffer_8 && callVirtual<s32>(physicalIndexBuffer_8, 7) != 0) {
            auto* result = callVirtual<Object_3*>(self->physicalIndexBuffer_8.get(), 7);
            if (result) {
                callInterface(result, 1, {});
                callInterface(result, 2, {});
            }
            const s32 new_ = exe::operator_new(callVirtual<s32>(self->physicalIndexBuffer_8.get(), 6));
            auto* physicalIndexBuffer_82 = self->physicalIndexBuffer_8.get();
            self->field_1C = new_;
            s32 local{};
            local = 0;
            Object_4* table = pointer<Object_4>(physicalIndexBuffer_82->table);
            const s32 result2 = callVirtual<s32>(physicalIndexBuffer_82, 6);
            const s32 result3 = call<s32>(u32(table->field_8), self->physicalIndexBuffer_8, {result2, 0, 1, &local, 1});
            const s32 result4 = callVirtual<s32>(self->physicalIndexBuffer_8.get(), 6);
            std::memcpy(pointer<void>(self->field_1C), pointer<void>(result3), u32(result4));
            callVirtual(self->physicalIndexBuffer_8.get(), 3);
            exe::PhysicalIndexBuffer_ReleaseForReset(self->physicalIndexBuffer_8);
        }
    }
}

// B4A040
void LogicalIndexBuffer_RestoreAfterDeviceReset(LogicalIndexBuffer* self) {
    if ((self->field_10 & 0xF000u) != 4096u) {
        auto* physicalIndexBuffer_8 = self->physicalIndexBuffer_8.get();
        if (physicalIndexBuffer_8 && callVirtual<s32>(physicalIndexBuffer_8, 7) == 0) {
            Object_5 local{};
            exe::D3D9_TranslateResourceFlags(&local.field_8, &local.field_4, self->field_10, 7);
            local.field_0.address = 0;
            auto* device = exe::D3D9Renderer_GetDevice(g_F8D394);
            const s32 value_18 = self->field_18;
            const s32 value = value_18 - 101;
            const s32 value2 = value_18 == 101 ? 2 : (value == 1 ? 4 : 0);
            callInterface(device, 27, {self->field_14 * value2, local.field_8.field_0, value_18, local.field_4, &local, 0});
            const s32 value_182 = self->field_18;
            const s32 value3 = value_182 - 101;
            const s32 value4 = value_182 == 101 ? 2 : (value3 == 1 ? 4 : 0);
            callVirtual(self->physicalIndexBuffer_8.get(), 5, {local.field_0, self->field_10, self->field_14 * value4});
            callInterface(local.field_0.get(), 2, {});
            auto* physicalIndexBuffer_82 = self->physicalIndexBuffer_8.get();
            local.field_C = 0;
            Object_4* table = pointer<Object_4>(physicalIndexBuffer_82->table);
            const s32 result = callVirtual<s32>(physicalIndexBuffer_82, 6);
            const s32 result2 = call<s32>(u32(table->field_8), self->physicalIndexBuffer_8, {result, 0, 1, &local.field_C, 1});
            const s32 result3 = callVirtual<s32>(self->physicalIndexBuffer_8.get(), 6);
            std::memcpy(pointer<void>(result2), pointer<void>(self->field_1C), u32(result3));
            callVirtual(self->physicalIndexBuffer_8.get(), 3);
            exe::free(self->field_1C);
            self->field_1C = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LogicalIndexBuffer_SaveForDeviceReset), "auto_scene", "LogicalIndexBuffer_SaveForDeviceReset", GAME_MEMBER(LogicalIndexBuffer_SaveForDeviceReset)},
    {EXE_ROW(fn::other::BSP_LogicalIndexBuffer_RestoreAfterDeviceReset), "auto_scene", "LogicalIndexBuffer_RestoreAfterDeviceReset", GAME_MEMBER(LogicalIndexBuffer_RestoreAfterDeviceReset)},
};
extern "C" const x32::Fn k3a_00B49F80 = GAME_MEMBER(LogicalIndexBuffer_SaveForDeviceReset); extern "C" void k3_00B49F80(x32::Cpu& c) { k3a_00B49F80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4A040 = GAME_MEMBER(LogicalIndexBuffer_RestoreAfterDeviceReset); extern "C" void k3_00B4A040(x32::Cpu& c) { k3a_00B4A040(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
