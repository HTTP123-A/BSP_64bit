// xscenebef590e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebef590e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebef590e {
namespace {
// BEF590
u32* MemoryStream_Read(MemoryStream* self, Object_2* object, u32 arg2, u32* to) {
    auto* child_10 = self->field_10.get();
    const u32 value = self->field_C - s32(addressOf(child_10));
    const u32 value2 = arg2 >= value ? value : arg2;
    if (value2 == 4u) {
        object->field_0 = child_10->field_0;
    }
    else if (value2 == 2u) {
        part<u16>(object->field_0, 0) = part<u16>(child_10->field_0, 0);
    }
    else {
        std::memcpy(object, child_10, value2);
    }
    self->field_10.address = addressOf(advance(self->field_10.get(), s32(value2)));
    if (to) *to = value2;
    return to;
}

// BEF600
u64 MemoryStream_GetSize(MemoryStream* self) {
    const s32 value = self->field_C - self->imports->field_8;
    return u64(value);
}

// BEF610
s32 MemoryStream_GetData(MemoryStream* self) {
    return self->imports->field_8;
}

// BEF6D0
Object_5* MemoryStream_CreateFromBacking(MemoryStream* self) {
    auto* allocate2 = as<Object_5>(allocate(20u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0 = kTable_LogicalTextureBase;
        allocate2->field_4 = 1;
        allocate2->field_0 = kTable_MemoryStream;
        allocate2->memoryStream_8.address = 0;
        allocate2->field_C.address = 0;
        allocate2->field_10.address = 0;
    }
    auto* memoryStream_8 = allocate2->memoryStream_8.get();
    if (memoryStream_8) {
        letGo(memoryStream_8);
        allocate2->memoryStream_8.address = 0;
    }
    allocate2->memoryStream_8.address = addressOf(self);
    hold(self);
    auto* imports = self->imports.get();
    allocate2->field_10.address = addressOf(imports);
    allocate2->field_C.address = addressOf(advance(imports, self->field_C));
    return allocate2;
}

// BEF750
Object_5* Stream_ConvertToMemory(Stream* self) {
    if (!self) return nullptr;
    if (callVirtual<bool>(self, 3, {g_109DBA0})) return exe::MemoryStream_CreateFromBacking(self->offset);
    callVirtual(self, 7, {0, 0, 0});
    const s32 result = callVirtual<s32>(self, 12);
    auto* allocate2 = as<MemoryBacking>(allocate(16u));
    MemoryStream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MemoryBacking_Construct(allocate2, result);
    }
    callVirtual(self, 9, {construct->imports, result, 0});
    auto* fromBacking = exe::MemoryStream_CreateFromBacking(construct);
    letGo(construct);
    return fromBacking;
}

// BEF840
Object_5* Stream_CopyRangeToMemory(Stream* self, s32 arg1, s32 arg2, s32 arg3, u32) {
    callVirtual(self, 7, {arg1, arg2, 0});
    auto* allocate2 = as<MemoryBacking>(allocate(16u));
    MemoryStream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MemoryBacking_Construct(allocate2, arg3);
    }
    callVirtual(self, 9, {construct->imports, arg3, 0});
    auto* fromBacking = exe::MemoryStream_CreateFromBacking(construct);
    letGo(construct);
    return fromBacking;
}

// BEF9C0
void MemoryStream_Destroy(MemoryStream* self) {
    self->table = kTable_MemoryStream;
    auto* imports = self->imports.get();
    if (imports) {
        letGo(imports);
        self->imports.address = 0;
    }
    self->table = kTable_PhysicalStream;
    exe::RefCounted_DestroyBase(self);
}

// BEFA40
Object_5* MemoryStream_CreateFromCopy(MemoryStream* self, s32 arg1, u32) {
    if (!self) return nullptr;
    auto* allocate2 = as<MemoryBacking>(allocate(16u));
    MemoryStream* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MemoryBacking_Construct(allocate2, arg1);
    }
    std::memcpy(construct->imports.get(), self, u32(arg1));
    auto* fromBacking = exe::MemoryStream_CreateFromBacking(construct);
    letGo(construct);
    return fromBacking;
}

// BF02C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BF02C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    u32& esp = c.esp;
    const Fpu fpu{c};
    esp -= 8;
    ecx = memory<u32>(ecx);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x44);
    edx = esp;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::files::BSP_StreamWrapper_ReadFloatAndAccount + 0x10);
    memory<float>(esp + 4) = float(fpu.pop());
    eax = memory<u32>(esp + 0xC);
    fpu.push(memory<float>(esp + 4));
    ecx = memory<u32>(esp);
    memory<u32>(eax) -= ecx;
    esp += 8;
    c.esp = esp + 8; return;
}

// BF0340
void StreamWriter_WriteDwordAndDebit(StreamWriter* self, s32 value, s32* remaining) {
    Object_11& local = argumentObject<Object_11>(1);
    callVirtual(self->field_0.get(), 21, {local.field_0, &local});
    auto* child_4 = local.field_4.get();
    *child_4 -= local.field_0;
}

// BF0360
void StreamWriter_WriteFloatAndDebit(StreamWriter* self, s32 arg1, s32* to) {
    Object_12& local = argumentObject<Object_12>(1);
    callVirtual(self->field_0.get(), 22, {local.field_0, &local});
    auto* child_4 = local.field_4.get();
    *child_4 -= local.field_0;
}

// BF03B0
void StreamWriter_WriteBytesAndDebit(StreamWriter* self, s32 arg1, s32 arg2, s32* to) {
    Object_13& local = argumentObject<Object_13>(2);
    callVirtual(self->field_0.get(), 10, {arg1, local.field_0, &local});
    auto* child_4 = local.field_4.get();
    *child_4 -= local.field_0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::MemoryStream_Read), "auto_scene", "MemoryStream_Read", GAME_MEMBER(MemoryStream_Read)},
    {EXE_ROW(fn::scene::MemoryStream_GetSize), "auto_scene", "MemoryStream_GetSize", GAME_MEMBER(MemoryStream_GetSize)},
    {EXE_ROW(fn::scene::content), "auto_scene", "MemoryStream_GetData", GAME_MEMBER(MemoryStream_GetData)},
    {EXE_ROW(fn::files::BSP_MemoryStream_CreateFromBacking), "auto_scene", "MemoryStream_CreateFromBacking", GAME_MEMBER(MemoryStream_CreateFromBacking)},
    {EXE_ROW(fn::scene::toMemory), "auto_scene", "Stream_ConvertToMemory", GAME_MEMBER(Stream_ConvertToMemory)},
    {EXE_ROW(fn::files::BSP_Stream_CopyRangeToMemory), "auto_scene", "Stream_CopyRangeToMemory", GAME_MEMBER(Stream_CopyRangeToMemory)},
    {EXE_ROW(fn::scene::MemoryStream_Destroy), "auto_scene", "MemoryStream_Destroy", GAME_MEMBER(MemoryStream_Destroy)},
    {EXE_ROW(fn::scene::MemoryStream_CreateFromCopy), "auto_scene", "MemoryStream_CreateFromCopy", GAME_MEMBER(MemoryStream_CreateFromCopy)},
    {EXE_ROW(fn::files::BSP_StreamWrapper_ReadFloatAndAccount), "auto_scene", "StreamWrapper_ReadFloatAndAccount", enter_BF02C0},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteDwordAndDebit), "auto_scene", "StreamWriter_WriteDwordAndDebit", GAME_MEMBER(StreamWriter_WriteDwordAndDebit)},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteFloatAndDebit), "auto_scene", "StreamWriter_WriteFloatAndDebit", GAME_MEMBER(StreamWriter_WriteFloatAndDebit)},
    {EXE_ROW(fn::files::BSP_StreamWriter_WriteBytesAndDebit), "auto_scene", "StreamWriter_WriteBytesAndDebit", GAME_MEMBER(StreamWriter_WriteBytesAndDebit)},
};
extern "C" const x32::Fn k3a_00BEF6D0 = GAME_MEMBER(MemoryStream_CreateFromBacking); extern "C" void k3_00BEF6D0(x32::Cpu& c) { k3a_00BEF6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF750 = GAME_MEMBER(Stream_ConvertToMemory); extern "C" void k3_00BEF750(x32::Cpu& c) { k3a_00BEF750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF840 = GAME_MEMBER(Stream_CopyRangeToMemory); extern "C" void k3_00BEF840(x32::Cpu& c) { k3a_00BEF840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF02C0 = enter_BF02C0; extern "C" void k3_00BF02C0(x32::Cpu& c) { k3a_00BF02C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0340 = GAME_MEMBER(StreamWriter_WriteDwordAndDebit); extern "C" void k3_00BF0340(x32::Cpu& c) { k3a_00BF0340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF0360 = GAME_MEMBER(StreamWriter_WriteFloatAndDebit); extern "C" void k3_00BF0360(x32::Cpu& c) { k3a_00BF0360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BF03B0 = GAME_MEMBER(StreamWriter_WriteBytesAndDebit); extern "C" void k3_00BF03B0(x32::Cpu& c) { k3a_00BF03B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEF610 = GAME_MEMBER(MemoryStream_GetData); extern "C" void k3_00BEF610(x32::Cpu& c) { k3a_00BEF610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
