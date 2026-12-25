// checksum.cpp - CRC-32 (the one of zip files) of the packed archives of the game.
#include "own/files/files.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace files {
namespace {
constexpr char kModule[] = "files_checksum";
constexpr u32 kPolynomialBits = 0xEDB88320;                               // of the checksum of zip files, from the lowest bit up
constexpr s32 kValuesOfByte = 256, kBitsOfByte = 8;

u32* buildTable(u32* table) {
    for (s32 i = 0; i < kValuesOfByte; ++i) {
        u32 rest = static_cast<u32>(i);
        for (s32 bit = 0; bit < kBitsOfByte; ++bit) rest = rest & 1 ? rest >> 1 ^ kPolynomialBits : rest >> 1;
        table[i] = rest;
    }
    return table;
}
void addBytes(u32* sum, const u8* bytes, u32 count) {                     // the caller turns the bits of the sum around before and after, as zip does
    const u32* const table = x32::gp<u32>(exe::var::data::data_1090500);
    for (u32 i = 0; i < count; ++i) *sum = *sum >> 8 ^ table[(*sum ^ bytes[i]) & 0xFF];
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Crc32_BuildTable), kModule, "buildTable", GAME_MEMBER(buildTable)},
    {EXE_ROW(fn::scene::Crc32_Update), kModule, "addBytes", GAME_MEMBER(addBytes)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace files
extern "C" const x32::Fn k3a_00BB9F40 = GAME_MEMBER(::files::buildTable); extern "C" void k3_00BB9F40(x32::Cpu& c) { k3a_00BB9F40(c); }   // K3 direct target
