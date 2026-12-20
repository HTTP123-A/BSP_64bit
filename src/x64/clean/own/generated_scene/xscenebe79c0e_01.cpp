// xscenebe79c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebe79c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebe79c0e {
namespace {
// BE79C0
void EraseNativeFileStorePendingName(BSP* self, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    const s32 local22 = local2;
    auto* result = exe::UpperBoundNativeFileStorePendingName(self, local22);
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 result2 = exe::LowerBoundNativeFileStorePendingName(self, local22);
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    local2 = 0;
    exe::DistanceNativeFileStorePendingIterators(self, result2, self, result, &local2);
    u32 local[2]{};
    exe::FileStorePendingTree_EraseRange(self, local, self, result2, self, result);
}

// BE7AB0
void FileStore_CacheFromVFS(FileStore* self, s32 arg1, s32 arg2) {
    auto* result = callVirtual<Stream*>(g_109CEEC.get(), 1, {arg1, arg2});
    auto* convertToMemory = exe::Stream_ConvertToMemory(result);
    exe::FileStore_AddFile(self, arg1, convertToMemory);
    const s32 global_CE2220 = g_CE2220;
    if (convertToMemory && call<s32>(u32(global_CE2220), 0, {advance(convertToMemory, 4)}) == 0) callVirtual(convertToMemory, 0);
    if (result && call<s32>(u32(global_CE2220), 0, {&result->actual}) == 0) callVirtual(result, 0);
}

// BE7B20
void FileStore_CompletePendingRequestAdapter(FileStore* self, s32 arg1, s32 arg2, s32 arg3) {
    auto* singleton = exe::FileStoreFactory_GetSingleton(self);
    exe::FileStore_CompletePendingRequest(singleton->fileStore_8, arg2, arg3, arg1);
}

// BE7BF0
void FileStore_Destroy(FileStore* self) {
    self->field_0 = kTable_FileStore;
    exe::FileStore_ClearStore(self);
    auto* child_4 = self->field_20.field_4.get();
    auto* fileStorePendingTree = &self->field_20;
    u32 local[2]{};
    exe::FileStorePendingTree_EraseRange(fileStorePendingTree, local, fileStorePendingTree, *child_4, fileStorePendingTree, child_4);
    exe::free(fileStorePendingTree->field_4);
    fileStorePendingTree->field_4.address = 0;
    fileStorePendingTree->field_8 = 0;
    auto* child_42 = self->field_14.field_4.get();
    auto* fileStoreResidentTree = &self->field_14;
    exe::FileStoreResidentTree_EraseRange(fileStoreResidentTree, local, fileStoreResidentTree, *child_42, fileStoreResidentTree, child_42);
    exe::free(fileStoreResidentTree->field_4);
    fileStoreResidentTree->field_4.address = 0;
    fileStoreResidentTree->field_8 = 0;
    exe::FileProviderBase_Destroy(self);
}

// BE80B0
s32 FileStoreFactory_GetOrCreate(FileStoreFactory* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) return value_8;
    auto* allocate2 = as<FileStore>(allocate(44u));
    if (!allocate2) {
        self->field_8 = 0;
        return 0;
    }
    const s32 construct = exe::FileStore_Construct(allocate2);
    self->field_8 = construct;
    return construct;
}

// BE8120
s32 FileStoreFactory_Create(FileStoreFactory* self, String* string, u32) {
    if (string->length != 0 && exe::NativeString_EqualsCStringInsensitive(string, kText_filestore)) {
        return exe::FileStoreFactory_GetOrCreate(self);
    }
    return 0;
}

// BE99D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BE99D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    eax = memory<u32>(ecx);
    ecx = eax + 0x20;
    word4 = ecx;
    ecx = memory<u32>(eax + 8);
    enter(c, entry - 4, game::exe::fn::files::BSP_StreamWrapper_ReadFloatAndAccount, game::exe::fn::scene::fileReadFloat + 0xE);  // StreamWrapper_ReadFloatAndAccount
    c.esp = entry + 4; return;
}

// BE9A20
void StructuredNode_ReadRawBytes(StructuredNode* self, s32 arg1, s32 arg2) {
    auto* streams = self->streams.get();
    exe::StructuredReader_ReadRawBytesDebitActual(streams->streamWrapper_8, arg1, arg2, &streams->field_20);
}

// BE9A40
void StructuredNode_ReadControlWord(StructuredNode* self) {
    auto* streams = self->streams.get();
    auto* streamWrapper_8 = streams->streamWrapper_8.get();
    streamWrapper_8->field_64 = exe::StreamReader_ReadDwordAndDebit(streamWrapper_8, &streams->field_20);
}

// BE9A60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_BE9A60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    eax = memory<u32>(esi);
    ecx = eax + 0x20;
    word8 = ecx;
    ecx = memory<u32>(eax + 8);
    enter(c, entry - 8, game::exe::fn::files::BSP_StreamWrapper_ReadFloatAndAccount, game::exe::fn::physics::readFloat + 0x11);  // StreamWrapper_ReadFloatAndAccount
    edx = arg1;
    eax = esi;
    memory<float>(edx) = float(fpu.pop());
    esi = word4;
    c.esp = entry + 8; return;
}

// BE9B20
s32 StructuredNode_GetControlWord(StructuredNode* self) {
    return self->streams->streamWrapper_8->field_64;
}

// BE9C40
void StructuredNode_SkipAndDetach(StructuredNode* self) {
    auto* streams = self->streams.get();
    auto* child_C = streams->field_C.get();
    if (child_C) child_C->field_20 -= streams->field_1C;
    const s32 value_20 = streams->field_20;
    if (value_20 != 0) {
        auto* streamWrapper_8 = streams->streamWrapper_8.get();
        s32 local{};
        local = 0;
        exe::StreamReader_SkipRelative(streamWrapper_8, value_20, &local);
        streams->field_20 = 0;
    }
    auto* streamWrapper_82 = streams->streamWrapper_8.get();
    --streamWrapper_82->field_60;
    streams->streamWrapper_8.address = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::EraseNativeFileStorePendingName), "auto_scene", "EraseNativeFileStorePendingName", GAME_MEMBER(EraseNativeFileStorePendingName)},
    {EXE_ROW(fn::files::BSP_FileStore_CacheFromVFS), "auto_scene", "FileStore_CacheFromVFS", GAME_MEMBER(FileStore_CacheFromVFS)},
    {EXE_ROW(fn::scene::FileStore_CompletePendingRequestAdapter), "auto_scene", "FileStore_CompletePendingRequestAdapter", GAME_MEMBER(FileStore_CompletePendingRequestAdapter)},
    {EXE_ROW(fn::scene::FileStore_Destroy), "auto_scene", "FileStore_Destroy", GAME_MEMBER(FileStore_Destroy)},
    {EXE_ROW(fn::menu::fileStore), "auto_scene", "FileStoreFactory_GetOrCreate", GAME_MEMBER(FileStoreFactory_GetOrCreate)},
    {EXE_ROW(fn::scene::FileStoreFactory_Create), "auto_scene", "FileStoreFactory_Create", GAME_MEMBER(FileStoreFactory_Create)},
    {EXE_ROW(fn::scene::fileReadFloat), "auto_scene", "StructuredNode_ReadFloat", enter_BE99D0},
    {EXE_ROW(fn::scene::readBytes), "auto_scene", "StructuredNode_ReadRawBytes", GAME_MEMBER(StructuredNode_ReadRawBytes)},
    {EXE_ROW(fn::other::BSP_StructuredNode_ReadControlWord), "auto_scene", "StructuredNode_ReadControlWord", GAME_MEMBER(StructuredNode_ReadControlWord)},
    {EXE_ROW(fn::physics::readFloat), "auto_scene", "StructuredNodeHandle_ReadFloat", enter_BE9A60},
    {EXE_ROW(fn::other::BSP_StructuredNode_GetControlWord), "auto_scene", "StructuredNode_GetControlWord", GAME_MEMBER(StructuredNode_GetControlWord)},
    {EXE_ROW(fn::scene::fileSkip), "auto_scene", "StructuredNode_SkipAndDetach", GAME_MEMBER(StructuredNode_SkipAndDetach)},
};
extern "C" const x32::Fn k3a_00BE7AB0 = GAME_MEMBER(FileStore_CacheFromVFS); extern "C" void k3_00BE7AB0(x32::Cpu& c) { k3a_00BE7AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE80B0 = GAME_MEMBER(FileStoreFactory_GetOrCreate); extern "C" void k3_00BE80B0(x32::Cpu& c) { k3a_00BE80B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE99D0 = enter_BE99D0; extern "C" void k3_00BE99D0(x32::Cpu& c) { k3a_00BE99D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A40 = GAME_MEMBER(StructuredNode_ReadControlWord); extern "C" void k3_00BE9A40(x32::Cpu& c) { k3a_00BE9A40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9A60 = enter_BE9A60; extern "C" void k3_00BE9A60(x32::Cpu& c) { k3a_00BE9A60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9C40 = GAME_MEMBER(StructuredNode_SkipAndDetach); extern "C" void k3_00BE9C40(x32::Cpu& c) { k3a_00BE9C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BE9B20 = GAME_MEMBER(StructuredNode_GetControlWord); extern "C" void k3_00BE9B20(x32::Cpu& c) { k3a_00BE9B20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
