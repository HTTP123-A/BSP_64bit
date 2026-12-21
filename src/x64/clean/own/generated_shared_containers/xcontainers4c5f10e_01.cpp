// xcontainers4c5f10e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers4c5f10e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4c5f10e {
namespace {
// 4C6090
Object_3* Pod56List_AllocateNode(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_3>(allocate(64u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    void* p2 = &allocate2->field_8;
    if (p2) std::memcpy(p2, pointer<void>(arg3), 56u);
    return allocate2;
}

// 4CC7A0
s32 LocalisedEntryRange_Copy(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 96;
    const s32 value2 = value * 96 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 96) exe::LocalisedEntry_Assign(i + value3, i);
    return value2;
}

// 4CE210
void LocalisedEntryRange_Fill(LocalisedEntry* localisedEntry, LocalisedEntry* localisedEntry2, s32 arg3) {
    for (; localisedEntry != localisedEntry2; ++localisedEntry) exe::LocalisedEntry_Assign(localisedEntry, arg3);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_4C6090), "auto_shared_containers", "Pod56List_AllocateNode", GAME_STDCALL(Pod56List_AllocateNode)},
    {EXE_ROW(fn::network::fn_4CC7A0), "auto_shared_containers", "LocalisedEntryRange_Copy", GAME_CDECL(LocalisedEntryRange_Copy)},
    {EXE_ROW(fn::network::fn_4CE210), "auto_shared_containers", "LocalisedEntryRange_Fill", GAME_CDECL(LocalisedEntryRange_Fill)},
};
extern "C" const x32::Fn k3a_004C6090 = GAME_STDCALL(Pod56List_AllocateNode); extern "C" void k3_004C6090(x32::Cpu& c) { k3a_004C6090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CC7A0 = GAME_CDECL(LocalisedEntryRange_Copy); extern "C" void k3_004CC7A0(x32::Cpu& c) { k3a_004CC7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CE210 = GAME_CDECL(LocalisedEntryRange_Fill); extern "C" void k3_004CE210(x32::Cpu& c) { k3a_004CE210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
