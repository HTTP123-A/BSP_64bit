// xsounda82c60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsounda82c60e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsounda82c60e {
namespace {
// A82C60
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_A82C60(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::SoundSample_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = esi;
    esi = ecx;
    word20 = edi;
    word10 = esi;
    memory<u32>(esi) = game::exe::var::rdata::rdata_D5B074;
    { const u32 left = memory<u32>(esi + 0x68), right = 0, result = u32(left - right); zero = result == 0; }
    word4 = 5;
    if (zero) goto atA82D29;
    word24 = 0;
    eax = entry - 0x14;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::fn_C2DDEE, game::exe::fn::sound::SoundSample_Destruct + 0x44);
    eax = memory<u32>(esi + 0x68);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    word24 = 1;
    word28 = 0;
    word2C = eax;
    enter(c, entry - 0x2C, edx, game::exe::fn::sound::SoundSample_Destruct + 0x53);
    if (eax != 0x2Bu) goto atA82CC8;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    word24 = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, entry - 0x24, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::sound::SoundSample_Destruct + 0x68);  // SoundSystem_SampleFmodMemoryStats
atA82CC8:
    eax = memory<u32>(esi + 0x68);
    ecx = memory<u32>(eax);
    edx = memory<u32>(ecx + 8);
    word24 = 1;
    word28 = 0;
    word2C = eax;
    enter(c, entry - 0x2C, edx, game::exe::fn::sound::SoundSample_Destruct + 0x77);
    if (eax != 0x2Bu) goto atA82CEC;
    ecx = memory<u32>(game::exe::var::mission::sounds);
    word24 = game::exe::var::text::Out_of_sounjd_memory;  // "Out of sounjd memory:"
    enter(c, entry - 0x24, game::exe::fn::sound::BSP_SoundSystem_SampleFmodMemoryStats, game::exe::fn::sound::SoundSample_Destruct + 0x8C);  // SoundSystem_SampleFmodMemoryStats
atA82CEC:
    word24 = 0;
    eax = entry - 0x18;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::fn_C2DDEE, game::exe::fn::sound::SoundSample_Destruct + 0x98);
    eax = word18;
    eax -= word14;
    ecx = memory<u32>(esi + 0x78);
    memory<u32>(ecx + 0x28) += eax;
    eax = memory<u32>(esi + 0x54);
    if (eax != 0) goto atA82D12;
    eax = game::exe::var::data::data_F8BBEC;
atA82D12:
    ecx = word18;
    ecx -= word14;
    word24 = ecx;
    word28 = eax;
    word2C = game::exe::var::text::SOUND_s_mem_d;  // "- SOUND <%s> mem %d "
    enter(c, entry - 0x2C, game::exe::fn::planes::complain, game::exe::fn::sound::SoundSample_Destruct + 0xC6);
atA82D29:
    ecx = memory<u32>(game::exe::var::data::soundSamples);
    word24 = esi;
    enter(c, entry - 0x24, game::exe::fn::sound::BSP_SoundSampleCache_RemoveByPointer, game::exe::fn::sound::SoundSample_Destruct + 0xD5);  // SoundSampleCache_RemoveByPointer
    edi = memory<u32>(esi + 0x78);
    if (edi == 0) goto atA82D59;
    edx = edi + 4;
    word24 = edx;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::sound::SoundSample_Destruct + 0xE6);
    if (eax != 0) goto atA82D52;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x20, edx, game::exe::fn::sound::SoundSample_Destruct + 0xF2);
atA82D52:
    memory<u32>(esi + 0x78) = 0;
atA82D59:
    edi = esi + 0x6C;
    word24 = 0;
    ecx = edi;
    part<u8>(word4, 0) = u8(4);
    enter(c, entry - 0x24, game::exe::fn::sound::BSP_SoundSamplePointers_Resize, game::exe::fn::sound::SoundSample_Destruct + 0x10A);  // SoundSamplePointers_Resize
    edi = memory<u32>(edi);
    word24 = edi;
    enter(c, entry - 0x24, game::exe::fn::crt::free, game::exe::fn::sound::SoundSample_Destruct + 0x112);  // _free_00bf6989
    eax = memory<u32>(esi + 0x64);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    if (zero) goto atA82D97;
    ecx = memory<u32>(esi + 0x60);
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::sound::SoundSample_Destruct + 0x130);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::sound::SoundSample_Destruct + 0x137);  // SizedStoragePool_ReturnBlock
atA82D97:
    eax = memory<u32>(esi + 0x5C);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto atA82DB9;
    ecx = memory<u32>(esi + 0x58);
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::sound::SoundSample_Destruct + 0x152);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::sound::SoundSample_Destruct + 0x159);  // SizedStoragePool_ReturnBlock
atA82DB9:
    eax = memory<u32>(esi + 0x54);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto atA82DDB;
    ecx = memory<u32>(esi + 0x50);
    word24 = 1;
    ecx += 1;
    word28 = ecx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::sound::SoundSample_Destruct + 0x174);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::sound::SoundSample_Destruct + 0x17B);  // SizedStoragePool_ReturnBlock
atA82DDB:
    edi = esi + 0x44;
    word24 = 0;
    ecx = edi;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x24, game::exe::fn::sound::BSP_SoundSampleParameters_Resize, game::exe::fn::sound::SoundSample_Destruct + 0x18C);  // SoundSampleParameters_Resize
    edi = memory<u32>(edi);
    word24 = edi;
    enter(c, entry - 0x24, game::exe::fn::crt::free, game::exe::fn::sound::SoundSample_Destruct + 0x194);  // _free_00bf6989
    ecx = esi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x20, game::exe::fn::counted::end, game::exe::fn::sound::SoundSample_Destruct + 0x1A6);  // RefCounted_DestroyBase_00bd30f0
    ecx = wordC;
    edi = word20;
    esi = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// A83E80
s32 SoundSampleCache_EraseIterator(SoundAuxiliaryTree* self, Object_8* object) {
    u32 local[2]{};
    return exe::STL_SoundSampleTree_EraseIterator(&self->field_4, local, object->field_0, object->field_4);
}

// A842E0
s32 SoundResourceCacheRecord_DestroyStorage_Provisional(SoundResourceCacheRecord* self) {
    auto* pooledStringList = &self->field_8;
    exe::PooledStringList_ClearStorage(pooledStringList);
    exe::free_BF65AC(pooledStringList->field_4);
    pooledStringList->field_4 = 0;
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_0 + 1;
    auto* singleton = exe::SizedStoragePool_GetSingleton(0);
    const s32 returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, value, 1);
    return returnBlock;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::sound::SoundSample_Destruct), "auto_sound", "SoundSample_Destruct", enter_A82C60},
    {EXE_ROW(fn::sound::SoundSampleCache_EraseIterator), "auto_sound", "SoundSampleCache_EraseIterator", GAME_MEMBER(SoundSampleCache_EraseIterator)},
    {EXE_ROW(fn::files::BSP_SoundResourceCacheRecord_DestroyStorage_Prov), "auto_sound", "SoundResourceCacheRecord_DestroyStorage_Provisional", GAME_MEMBER(SoundResourceCacheRecord_DestroyStorage_Provisional)},
};
extern "C" const x32::Fn k3a_00A842E0 = GAME_MEMBER(SoundResourceCacheRecord_DestroyStorage_Provisional); extern "C" void k3_00A842E0(x32::Cpu& c) { k3a_00A842E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
