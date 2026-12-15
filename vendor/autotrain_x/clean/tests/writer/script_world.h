// script_world.h - a state of the game's own Lua library (the one in the exe) for tests.
#pragma once
#include "mission_world.h"
#include "../../own/mission/game_calls.h"
#include <filesystem>
#include <fstream>
#include <iterator>

namespace test {
namespace {
u32 fileText(std::string_view text) { return addressOf(std::strcpy(fresh<char>(static_cast<s32>(text.size()) + 1), std::string(text).c_str())); }
namespace lua {                                                           // functions of the library in the exe
enum { kNewState = 0xA6A260, kLoadText = 0xA6A190, kCall = 0xA680E0, kToText = 0xA67810, kPushUserdata = 0xA67BE0, kSetField = 0xA67E40, kTop = 0xA673D0, kSetTop = 0xA673E0 };
constexpr u32 kLibraries[] = {0xA67210, 0xA61C50, 0xA63910, 0xA66010, 0xA64190};
constexpr u32 kGlobals = static_cast<u32>(-10002);
}
u32 state;
bool isOwnRun;
std::string run(std::string_view script) {                                     // answers what the script returns, or its error
    u32 failed = callRegisters(lua::kLoadText, state, fileText(script));
    if (!failed) failed = callRegisters(lua::kCall, state, 0, {1, 0});
    const u32 text = callRegisters(lua::kToText, state, static_cast<u32>(-1), {0});
    std::string answer = (failed ? std::string(isOwnRun ? "ERROR in our run " : "ERROR in the run of the exe ") : std::string()) + (text ? x32::gp<char>(text) : "(nil)");
    callRegisters(lua::kSetTop, state, static_cast<u32>(-2));
    return answer;
}
void newState(World& world) {
    state = callRegisters(lua::kNewState, 0, 0);
    for (u32 library : lua::kLibraries) { const u32 top = callRegisters(lua::kTop, state, 0); callRegisters(library, state, 0); callRegisters(lua::kSetTop, state, top); }
    call(0xB66C00, reinterpret_cast<u8*>(world.game) + 0x1A0C, {state});
}
// a copy of a real save file as text; nothing when there is none: the folder is in the variable SAVES
std::string realSave(const char* name) {
    const char* folder = std::getenv("SAVES");
    if (!folder) return "";
    std::ifstream file(std::string(folder) + "/" + name, std::ios::binary);
    return {std::istreambuf_iterator<char>(file), {}};
}
// names of all copies in the folder all\ that begin with START and end with END
std::vector<std::string> realSaves(std::string_view start, std::string_view end) {
    std::vector<std::string> names;
    const char* folder = std::getenv("SAVES");
    if (!folder) return names;
    std::error_code none;
    for (const auto& entry : std::filesystem::directory_iterator(std::string(folder) + "/all", none)) {
        const std::string name = entry.path().filename().string();
        const bool isText = name.ends_with(".lua");
        if (name.starts_with(start) && (end.empty() ? !isText : name.ends_with(end))) names.push_back("all/" + name);
    }
    return names;
}
// the game's reader of such a file, behind the global names of the state
void* newReader(World& world) {
    u8* reader = fresh<u8>(0x20);
    call(0x4425C0, reader, {reinterpret_cast<u8*>(world.game) + 0x1A0C, 1, lua::kGlobals, 0, 0});
    return reader;
}
// what the game's writer sends to the storage
std::string& fileWritten() { static std::string text; return text; }
void appendToFile(Cpu& c) { fileWritten() += textArgument(c, 0).view(); leave(c, 1); }
}  // namespace
}  // namespace test
