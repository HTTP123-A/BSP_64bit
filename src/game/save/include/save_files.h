// save_files.h - the game's save files: reading and writing them, without the game. No exe memory, no exe addresses; x86 and x64.
//
// Files (all under <Documents>\Battlestations-Pacific):
//   options.txt              plain text, one "Key value" per line                       -> OptionsTxt
//   save\<slot>\quick        "Options = {...}"        the in-game options and the keys  -> LuaText in an Archive
//   save\<slot>\player       "PlayerProfile = {...}"  unlocks, medals, mission scores   -> LuaText in an Archive
//   save\<slot>\game         "BSP_Chk_Save = {...}"   checkpoints                       -> LuaText in an Archive
//   save\<slot>\valid        empty; its date picks the newest slot
// Files of the trainer sus_prog.exe next to the game (the game itself never opens them): killcount.json, unlocked.json -> FlatJson
//
// Rules for every function here: a broken, cut or huge input gives `false` + a reason, never a crash; nothing throws.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <filesystem>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace save {

// ---- Archive: the container of quick / player / game ------------------------------------------------------------------------------
// The text is cut into 64 KB blocks; each block is zlib compress() level 6, written as [u32 length][zlib bytes], and the first 6 bytes
// of every block are XORed with C7 04 0F 48 FE 4C (exe: write 0xBD4A70, read 0xBD3EC0). A file that starts with Opti / Play / BSP_ /
// Save (any case) is taken as plain text.
constexpr size_t kBlockBytes = 0x10000;
constexpr size_t kMaxTextBytes = 64u << 20;      // the exe has no limit; a bigger text is refused
struct ArchiveInfo { bool plain = false; uint32_t blocks = 0; };
bool DecodeArchive(const void* data, size_t size, std::string& text, std::string& err, ArchiveInfo* info = nullptr);
bool EncodeArchive(std::string_view text, std::vector<uint8_t>& file, std::string& err);   // always the compressed form, as the exe

// ---- LuaText: the tables inside the archives --------------------------------------------------------------------------------------
struct Field;
struct Value {
    enum class Type : uint8_t { Nil, Bool, Int, Float, String, Table };
    Type type = Type::Nil;
    bool flag = false;
    int32_t integer = 0;                          // the exe writes %d of an int32
    double number = 0;                            // the exe writes %f of a float32
    std::string text;
    std::vector<Field> fields;                    // Table, in file order; a key written twice stays twice (the last one counts, as in Lua)
    const Value* Find(std::string_view name) const;
    const Value* Find(int32_t index) const;
    bool operator==(const Value& o) const;
};
struct Field {
    enum class Key : uint8_t { Name, Index, Number };   // ["name"] = , [12] = , [0.500000] =
    Key kind = Key::Name;
    std::string name;
    int32_t index = 0;
    double number = 0;
    Value value;
    bool operator==(const Field& o) const;
};
struct LuaText { std::vector<std::pair<std::string, Value>> globals; const Value* Global(std::string_view name) const; };   // Name = value
bool ParseLua(std::string_view text, LuaText& out, std::string& err);
// Byte for byte the layout of the exe's text writer (0xBD6990, 0xBD7B30, 0xBD7F50, 0xBD6AC0)
std::string WriteLua(const LuaText& doc);

// ---- OptionsTxt: options.txt (exe: write 0x8D6170, read 0x8D8190) ------------------------------------------------------------------
// Start values = the exe's own for a line that is missing (0x8D7710). shaderModel 0: the exe takes the best the graphics card can do.
struct OptionsTxt {
    std::string language = "english";             // a word the game does not know counts as the first language of its table
    int fullscreen = 1, width = 640, height = 480, vsync = 1, shaderModel = 0, antialias = 0, clouds = 1, foliage = 1, shadow = 1, reflection = 1;
    int textureDetail = 2, objectDetail = 2, soundEnabled = 1, firewall = 0, hardwareReported = 0;
    int hiResShadow = 0, noLod = 0;               // the exe reads them when they are there, but never writes them
    bool resolutionRead = false;                  // the file has a Resolution line (without it the exe keeps size and index as they are)
    bool shadowRead = false;                      // the file has a Shadow line (the exe then sets a second shadow switch too)
    std::vector<std::string> unknownWords;        // passed over, as the exe does
    bool operator==(const OptionsTxt& o) const;
};
bool ParseOptionsTxt(std::string_view text, OptionsTxt& out, std::string& err);
std::string WriteOptionsTxt(const OptionsTxt& o); // without unknownWords, hiResShadow, noLod; CRLF line ends, as in the file

// What the graphics card and the installation offer, and the settings the game starts with (exe: 0x8D8190 behind the reading, up to 0x8D8876)
struct CardLimits {
    std::vector<std::pair<int, int>> resolutions;
    std::vector<int> antialias;                   // sample counts; the first one is 0 = off
    std::vector<std::string> languages;
    int shaderCeiling = 0;
    uint32_t maxTexture = 0;
};
struct GameSettings {
    int language = 0, width = 0, height = 0;      // language = place in CardLimits::languages
    int resolutionIndex = -1;                     // place in CardLimits::resolutions, -1 = the game keeps its old index
    int shaderModel = 0, antialias = 0, antialiasIndex = 0, textureDetail = 0, objectDetail = 0;
    bool fullscreen = false, vsync = false, clouds = false, foliage = false, shadow = false, shadowSecond = false, reflection = false, firewall = false;
    bool hiResShadow = false, noLod = false;
    bool weakCard = false;                        // textures below 512: no shadows, and the old film effect goes off
};
bool FitOptions(const OptionsTxt& o, const CardLimits& card, GameSettings& out);   // false = the card offers no antialias list at all

// ---- FlatJson: killcount.json {"name":number,...} and unlocked.json {"name":[number,...]} -----------------------------------------
struct FlatJson {
    struct Item { std::string name; bool list = false; std::vector<int64_t> numbers; };   // list = false: exactly one number
    std::vector<Item> items;
};
bool ParseFlatJson(std::string_view text, FlatJson& out, std::string& err);
std::string WriteFlatJson(const FlatJson& j);     // no spaces, no line end, as the files are

// ---- one whole file ---------------------------------------------------------------------------------------------------------------
enum class FileKind : uint32_t { Quick = 0, Player = 1, Game = 2, Options = 3 };   // 0..2 = the exe's own numbers (leaf table 0xE15324)
const wchar_t* FileName(FileKind k);              // "quick", "player", "game", "options.txt"
// Reads the content of a file completely and writes it again in memory. `same` = byte for byte the input again.
// false + err = the content is broken.
struct Rebuilt { std::string text; std::vector<uint8_t> file; bool same = false; uint32_t blocks = 0; };
bool Rebuild(FileKind k, const void* data, size_t size, Rebuilt& out, std::string& err);

// ---- disk -------------------------------------------------------------------------------------------------------------------------
enum class ReadResult { Ok, Missing, Failed };
constexpr size_t kMaxFileBytes = 64u << 20;
ReadResult ReadWholeFile(const std::filesystem::path& p, std::vector<uint8_t>& out, std::string& err);   // only ever opens for reading
// Safe write: <file>.new beside it, flushed to disk; the file as it was is copied to `previous` (empty path = not kept; its folder is made
// when missing; a previous file is only replaced when the current one is whole, see keepIf); then one rename over the old file. A power
// cut at any point leaves the old or the new file, never a half one. false = the old file is still there untouched.
using WholeCheck = bool (*)(const void* data, size_t size);
bool WriteFileSafe(const std::filesystem::path& p, const void* data, size_t size, const std::filesystem::path& previous, WholeCheck keepIf,
                   std::string& err);


// ---- save slots: save\<slot>\ with an empty file `valid`; the slot with the newest `valid` is the player's ---------------------------
// A file another program holds open still counts as there (the exe takes it for missing and then starts a new profile).
constexpr const wchar_t* kMarkerName = L"valid";
bool FileThere(const std::filesystem::path& p);
bool StampMarker(const std::filesystem::path& marker, std::string& err);    // makes it when missing, sets its time to now
bool ClearMarker(const std::filesystem::path& marker, std::string& err);    // a missing one is fine
bool NewestSlot(const std::filesystem::path& saveFolder, std::wstring& name);   // false = no slot

}  // namespace save
