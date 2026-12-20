// xscenebe40b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe40b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe40b0e {
namespace {
// BE40B0
s32 Stream_WriteDwordSlot50(MemoryStream* self, s32 value, s32 arg) {
    Object_2& local = argumentObject<Object_2>(1);
    local.field_0 = local.field_0;
    return callVirtual<s32>(self, 10, {&local, 4, local.field_4});
}

// BE40F0
s32 Stream_WriteFloat(MemoryStream* self, s32 arg1, s32 arg2) {
    Object_3& local = argumentObject<Object_3>(1);
    local.field_0 = local.field_0;
    return callVirtual<s32>(self, 10, {&local, 4, local.field_4});
}

// BE41A0
s32 Stream_GetSizeLowAndOptionalHigh(MemoryStream* self, s32* to) {
    const u64 result = (callVirtual(self, 12 /* GetSize */), bothWords());
    if (to) *to = u32(result >> 32);
    return u32(result);
}

// BE4320
s32 Stream_ReadWord40(MemoryStream* self, s32 arg1) {
    Object_4 local{};
    local.field_0 = arg1;
    const u32 result = callVirtual<u32>(self, 9 /* Read */, {&local, 2, local.field_0});
    return (result & 0xFFFF0000u) | part<u16>(local.field_0, 0);
}

// BE4380
VFS* VFS_OpenStreamInto(VFS* self, s32 arg1, s32 arg2) {
    self->field_0.address = addressOf(callVirtual<Object_6*>(g_109CEEC.get(), 1, {arg1, arg2}));
    return self;
}

// BE4430
s32 NativeStream_WriteString(MemoryStream* self, Object_7* object, s32 arg2) {
    const s32 value_0 = object->field_0;
    s32 value_4 = object->field_4;
    if (value_4 == 0) value_4 = game::exe::var::data::data_109DB64;
    return callVirtual<s32>(self, 10, {value_4, value_0, arg2});
}

// BE44A0
s32 VFS_ReleaseStream(VFS* self, s32 extra) {
    auto* child_0 = self->field_0.get();
    if (!child_0) return extra;
    const s32 result = call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_0, 4)});
    if (result != 0) return result;
    return callVirtual<s32>(child_0, 0);
}

// BE4770
String* Stream_ReadToEndAsString(MemoryStream* self, String* string) {
    Object_9 local{};
    local.field_4 = 0;
    string->length = 0;
    string->characters.address = 0;
    local.field_4 = 1;
    do {
        local.field_0 = 0;
        callVirtual(self, 9 /* Read */, {&local.field_8, 1, &local});
        if (local.field_0 == 0) break;
        exe::NativeString_AppendByte(string, local.field_8);
    } while (local.field_0 != 0);
    return string;
}

// BE5320
FileStoreFactory* FileStoreFactory_Construct(FileStoreFactory* self) {
    self->field_4 = kTable_FileStoreFactory;
    self->field_0 = kTable_FileStoreFactory_;
    self->field_4 = kTable_FileStoreFactory__;
    self->field_8 = 0;
    return self;
}

// BE5630
// to polish: block left with break
Object_13* UpperBoundNativeFileStorePendingName(BSP* self, Object_12* key) {
    auto* order = self->order.get();
    auto* child_4 = order->field_4.get();
    s32 stricmp{};
    Object_13* child_0{};
    while (child_4->field_19 == 0) {
        do {
            if (key->field_0 == 0) {
                stricmp = child_4->field_C != 0 ? -1 : 0;
            }
            else {
                if (child_4->field_C == 0) {
                    child_4 = child_4->field_8.get();
                    break;
                }
                stricmp = exe::stricmp(key->field_4, child_4->field_10);
            }
            if (stricmp >= 0) {
                child_4 = child_4->field_8.get();
            }
            else {
                child_0 = child_4->field_0.get();
                order = child_4;
                child_4 = child_0;
            }
        } while (false);
    }
    return order;
}

// BE5750
void DistanceNativeFileStorePendingIterators(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32* to) {
    FileStorePendingIterator& fileStorePendingIterator = argumentObject<FileStorePendingIterator>(1);
    const s32 value_C = fileStorePendingIterator.field_C;
    auto* child_10 = fileStorePendingIterator.field_10.get();
    for (;;) {
        if (u32(fileStorePendingIterator.field_0) == 0 || u32(fileStorePendingIterator.field_0) != u32(arg3)) call(::game::exe::fn::crt::invalidParameter, 0);
        if (fileStorePendingIterator.field_4 == value_C) return;
        ++*child_10;
        exe::FileStorePendingIterator_Advance(&fileStorePendingIterator);
    }
}

// BE5C80
Object_16* FileStore_GetFileDateSentinel(FileStore* self, Object_16* object, s32 arg2) {
    const s32 value_18 = self->field_18;
    auto* fileStore = advance(self, 20);
    object->field_10 = 0;
    object->field_C = 0;
    object->field_8 = 0;
    object->field_4 = 0;
    object->field_0 = 0;
    u32 local[2]{};
    auto* nativeName = exe::FileStore_FindNativeName(fileStore, local, arg2);
    if (at<u32>(nativeName, 0) == 0 || at<u32>(nativeName, 0) != addressOf(fileStore)) call(::game::exe::fn::crt::invalidParameter, 0);
    if (nativeName->field_4 == value_18) return object;
    object->field_10 = -1;
    object->field_C = -1;
    object->field_8 = -1;
    object->field_4 = -1;
    object->field_0 = -1;
    return object;
}

// ---- functions whose arguments come in registers
void enter_BE44A0(Cpu& c) { enterPrivate(c, 0, [&] { return VFS_ReleaseStream(incoming<VFS*>(c.ecx), incoming<s32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::Stream_WriteDwordSlot50), "auto_scene", "Stream_WriteDwordSlot50", GAME_MEMBER(Stream_WriteDwordSlot50)},
    {EXE_ROW(fn::scene::Stream_WriteFloat), "auto_scene", "Stream_WriteFloat", GAME_MEMBER(Stream_WriteFloat)},
    {EXE_ROW(fn::scene::Stream_GetSizeLowAndOptionalHigh), "auto_scene", "Stream_GetSizeLowAndOptionalHigh", GAME_MEMBER(Stream_GetSizeLowAndOptionalHigh)},
    {EXE_ROW(fn::scene::Stream_ReadWord40), "auto_scene", "Stream_ReadWord40", GAME_MEMBER(Stream_ReadWord40)},
    {EXE_ROW(fn::files::BSP_VFS_OpenStreamInto), "auto_scene", "VFS_OpenStreamInto", GAME_MEMBER(VFS_OpenStreamInto)},
    {EXE_ROW(fn::scene::NativeStream_WriteString), "auto_scene", "NativeStream_WriteString", GAME_MEMBER(NativeStream_WriteString)},
    {s32(game::exe::fn::files::BSP_VFS_ReleaseStream), "auto_scene", "VFS_ReleaseStream", enter_BE44A0},
    {EXE_ROW(fn::scene::Stream_ReadToEndAsString), "auto_scene", "Stream_ReadToEndAsString", GAME_MEMBER(Stream_ReadToEndAsString)},
    {EXE_ROW(fn::files::BSP_FileStoreFactory_Construct), "auto_scene", "FileStoreFactory_Construct", GAME_MEMBER(FileStoreFactory_Construct)},
    {EXE_ROW(fn::files::BSP_UpperBoundNativeFileStorePendingName), "auto_scene", "UpperBoundNativeFileStorePendingName", GAME_MEMBER(UpperBoundNativeFileStorePendingName)},
    {EXE_ROW(fn::files::BSP_DistanceNativeFileStorePendingIterators), "auto_scene", "DistanceNativeFileStorePendingIterators", GAME_CDECL(DistanceNativeFileStorePendingIterators)},
    {EXE_ROW(fn::scene::FileStore_GetFileDateSentinel), "auto_scene", "FileStore_GetFileDateSentinel", GAME_MEMBER(FileStore_GetFileDateSentinel)},
};
extern "C" const x32::Fn k3a_00BE5630 = GAME_MEMBER(UpperBoundNativeFileStorePendingName); extern "C" void k3_00BE5630(x32::Cpu& c) { k3a_00BE5630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5750 = GAME_CDECL(DistanceNativeFileStorePendingIterators); extern "C" void k3_00BE5750(x32::Cpu& c) { k3a_00BE5750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE5320 = GAME_MEMBER(FileStoreFactory_Construct); extern "C" void k3_00BE5320(x32::Cpu& c) { k3a_00BE5320(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
