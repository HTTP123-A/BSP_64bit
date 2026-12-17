// xrenderb49d00y_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb49d00y_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb49d00y {
namespace {
// B49D00
void LogicalVertexBuffer_SaveForDeviceReset(LogicalVertexBuffer* self) {
    if ((self->field_60 & 0xF000u) != 4096u) {
        auto* physicalVertexBuffer_58 = self->physicalVertexBuffer_58.get();
        if (physicalVertexBuffer_58 && callVirtual<s32>(physicalVertexBuffer_58, 7) != 0) {
            auto* result = callVirtual<Object_3*>(self->physicalVertexBuffer_58.get(), 7);
            if (result) {
                callInterface(result, 1, {});
                callInterface(result, 2, {});
            }
            const s32 new_ = exe::operator_new(callVirtual<s32>(self->physicalVertexBuffer_58.get(), 6));
            auto* physicalVertexBuffer_582 = self->physicalVertexBuffer_58.get();
            self->field_6C = new_;
            s32 local{};
            local = 0;
            Object_4* table = pointer<Object_4>(physicalVertexBuffer_582->table);
            const s32 result2 = callVirtual<s32>(physicalVertexBuffer_582, 6);
            const s32 result3 = call<s32>(u32(table->field_8), self->physicalVertexBuffer_58, {result2, 0, 1, &local, 1});
            const s32 result4 = callVirtual<s32>(self->physicalVertexBuffer_58.get(), 6);
            std::memcpy(pointer<void>(self->field_6C), pointer<void>(result3), u32(result4));
            callVirtual(self->physicalVertexBuffer_58.get(), 3);
            exe::PhysicalVertexBuffer_ReleaseForReset(self->physicalVertexBuffer_58);
        }
    }
}

// B49DC0
void LogicalVertexBuffer_RestoreAfterDeviceReset(LogicalVertexBuffer* self) {
    if ((self->field_60 & 0xF000u) != 4096u) {
        auto* physicalVertexBuffer_58 = self->physicalVertexBuffer_58.get();
        if (physicalVertexBuffer_58 && callVirtual<s32>(physicalVertexBuffer_58, 7) == 0) {
            u32 value_60 = self->field_60;
            const s32 value = value_60 & 0xFu;
            Object_5 local{};
            s32 value_4{};
            switch (value) {
            case 0: {
                value_60 |= 0x10000u;
                value_4 = 0;
                break;
            }
            case 1: {
                value_4 = 1;
                break;
            }
            case 2: {
                value_4 = 2;
                break;
            }
            case 3: {
                value_4 = 3;
                break;
            }
            default: {
                value_4 = local.field_4;
                break;
            }
            }
            u32 value2 = (value_60 & 0x10u) != 0;
            const u32 value3 = value_60 & 0xF00u;
            if (value3 > 768u) {
                if (value3 == 1024u) {
                    value2 |= 0x100u;
                }
                else if (value3 == 1280u) value2 |= 0x80u;
            }
            else if (value3 == 768u) {
                value2 |= 0x40u;
            }
            else if (value3 == 256u) {
                value2 |= 2;
            }
            else if (value3 == 512u) value2 |= 0x4000u;
            if ((value_60 & 0xF000u) == 4096u) value2 |= 0x200u;
            if ((value_60 & 0xF0000u) == 65536u) value2 |= 8;
            local.field_0.address = 0;
            auto* device = exe::D3D9Renderer_GetDevice(g_F8D394);
            const s32 value4 = self->field_68->field_CC * self->field_64;
            callInterface(device, 26, {value4, value2, 0, value_4, &local, 0});
            auto* physicalVertexBuffer_582 = self->physicalVertexBuffer_58.get();
            const u32 value_602 = self->field_60;
            callVirtual(physicalVertexBuffer_582, 5, {local.field_0, value_602, self->field_68->field_CC * self->field_64});
            callInterface(local.field_0.get(), 2, {});
            auto* physicalVertexBuffer_583 = self->physicalVertexBuffer_58.get();
            local.field_4 = 0;
            Object_4* table = pointer<Object_4>(physicalVertexBuffer_583->table);
            const s32 result = callVirtual<s32>(physicalVertexBuffer_583, 6);
            const s32 result2 = call<s32>(u32(table->field_8), self->physicalVertexBuffer_58, {result, 0, 1, &local.field_4, 1});
            const s32 result3 = callVirtual<s32>(self->physicalVertexBuffer_58.get(), 6);
            std::memcpy(pointer<void>(result2), pointer<void>(self->field_6C), u32(result3));
            callVirtual(self->physicalVertexBuffer_58.get(), 3);
            exe::free(self->field_6C);
            self->field_6C = 0;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_LogicalVertexBuffer_SaveForDeviceReset), "auto_render", "LogicalVertexBuffer_SaveForDeviceReset", GAME_MEMBER(LogicalVertexBuffer_SaveForDeviceReset)},
    {EXE_ROW(fn::render::BSP_LogicalVertexBuffer_RestoreAfterDeviceReset), "auto_render", "LogicalVertexBuffer_RestoreAfterDeviceReset", GAME_MEMBER(LogicalVertexBuffer_RestoreAfterDeviceReset)},
};
extern "C" const x32::Fn k3a_00B49D00 = GAME_MEMBER(LogicalVertexBuffer_SaveForDeviceReset); extern "C" void k3_00B49D00(x32::Cpu& c) { k3a_00B49D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B49DC0 = GAME_MEMBER(LogicalVertexBuffer_RestoreAfterDeviceReset); extern "C" void k3_00B49DC0(x32::Cpu& c) { k3a_00B49DC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
