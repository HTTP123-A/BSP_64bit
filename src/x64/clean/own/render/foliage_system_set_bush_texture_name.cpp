// foliage_system_set_bush_texture_name.cpp - the foliage system takes a new bush texture name (a .dds file) and works out the names of the
// files that belong to it: the normal map, the atlas and the normal atlas.
#include "own/shared/game.h"
#include "own/shared/strings.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <optional>

namespace render_foliage_system_set_bush_texture_name {
namespace {
using namespace ::game;

namespace exe = ::game::exe;

struct FoliageSystem {
    u8 unknown00[4];
    u8 reload;                                                            // 1 = load the textures again
    u8 unknown05[0x77];
    String bushTexture;                                                   // 7C
    String bushNormalTexture;                                             // 84
    String bushAtlas;                                                     // 8C
    String bushNormalAtlas;                                               // 94
};
static_assert(offsetof(FoliageSystem, reload) == 4 && offsetof(FoliageSystem, bushTexture) == 0x7C);
static_assert(offsetof(FoliageSystem, bushNormalTexture) == 0x84 && offsetof(FoliageSystem, bushAtlas) == 0x8C);
static_assert(offsetof(FoliageSystem, bushNormalAtlas) == 0x94);

// the exe's frame: three words of the exception record, four strings of 8 bytes and the three saved registers; one more
// register (ebp) is pushed while the names are made
constexpr u32 kFrameBytes = 56, kSavedBytes = 4;
constexpr s32 kNameSlot = 4;                                              // the name comes in the two argument slots: length, letters
constexpr s32 kSlotA = -44, kSlotB = -36, kSlotC = -28, kSlotD = -20;
constexpr s32 kExtensionLength = 4;                                       // ".dds"

// a block of a String is given back to the pool as the game does it: the pool, then the block with its size and 1
u32 giveBack(u32 block, u32 bytes) {
    const u32 pool = call(exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {block, bytes, 1});
    return call(exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {block, bytes, 1});
}

// a string of the exe's frame: made by the game's own calls, its block goes back to the pool at the end of the scope
class FrameText {
public:
    FrameText(u32 entry, s32 slot) : address(entry + static_cast<u32>(slot)), text(frameWord<String>(entry, slot)) {}
    ~FrameText() { if (text.characters) giveBack(text.characters.address, static_cast<u32>(text.length) + 1); }
    FrameText(const FrameText&) = delete;
    FrameText& operator=(const FrameText&) = delete;
    // the text of the game's read-only data
    void set(u32 letters) { call(exe::fn::other::BSP_NativeString_Assign, address, {letters}); }
    const u32 address;
    String& text;
};

// a string assigned as the game does it: new length (text kept), then the letters
void assignText(String& to, const String& from) {
    if (&to == &from) return;
    call(exe::fn::other::BSP_NativeString_Resize, &to, {from.length, 1});
    if (from.length != 0) call(exe::fn::other::memcpy, 0, {to.characters.address, from.characters.address, to.length});
}

u32 baseName(u32 name, u32 result, s32 length) {                          // the name without its extension
    return call(exe::fn::other::BSP_NativeString_Substring, name, {result, 0, length - kExtensionLength});
}

u32 joined(u32 first, u32 result, u32 second) {                           // first and second one after the other
    return call(exe::fn::other::BSP_NativeString_Concat, first, {result, second});
}

u32 withFolder(u32 result, u32 name) {                                    // "Effects\Foliage\" in front of a name
    return callRegisters(exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, result, exe::var::text::Effects_Foliage, {name});
}

void assignJoined(String& to, u32 joinedAddress) { assignText(to, *x32::gp<String>(joinedAddress)); }

// AD7FE0
// a new name for the bush texture. An empty name, the game's empty text or the name it already has changes nothing. Else the
// four names are set: "<name>" and the files made from it ("<name>normal.dds", "Effects\Foliage\<name>.ats" and
// "Effects\Foliage\<name>normal.ats"). The name was passed by value: its block goes back to the pool at the end.
// The answer is the eax the exe has at its end.
u32 setBushTextureName(FoliageSystem* self, s32 nameLength, u32 nameLetters) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    const u32 name = entry + kNameSlot;
    const u32 chain = x32::m32(x32::g_fs);
    u32 answer = chain;
    if (nameLetters != 0 && call<s32>(exe::fn::other::stricmp, 0, {nameLetters, exe::var::strings::empty}) != 0 &&
        !(call(exe::fn::menu::equalNames, name, {&self->bushTexture}) & 0xFF)) {
        std::optional<ExeFrame> savedEbp;
        savedEbp.emplace(kSavedBytes);
        self->reload = 1;
        assignText(self->bushTexture, frameWord<String>(entry, kNameSlot));
        {   // "<name>normal.dds"
            FrameText suffix(entry, kSlotA), base(entry, kSlotC), both(entry, kSlotB);
            suffix.set(exe::var::text::normal_dds);
            const u32 stem = baseName(name, base.address, nameLength);
            assignJoined(self->bushNormalTexture, joined(stem, both.address, suffix.address));
        }
        {   // "Effects\Foliage\<name>.ats"
            FrameText suffix(entry, kSlotA), base(entry, kSlotD), folder(entry, kSlotB), both(entry, kSlotC);
            suffix.set(exe::var::text::ats);
            const u32 stem = baseName(name, base.address, nameLength);
            const u32 inFolder = withFolder(folder.address, stem);
            assignJoined(self->bushAtlas, joined(inFolder, both.address, suffix.address));
        }
        {   // "Effects\Foliage\<name>normal.ats"
            FrameText suffix(entry, kSlotA), base(entry, kSlotB), folder(entry, kSlotC), both(entry, kSlotD);
            suffix.set(exe::var::text::normal_ats);
            const u32 stem = baseName(name, base.address, nameLength);
            const u32 inFolder = withFolder(folder.address, stem);
            const u32 together = joined(inFolder, both.address, suffix.address);
            savedEbp.reset();
            assignJoined(self->bushNormalAtlas, together);
        }
    }
    if (nameLetters != 0) answer = giveBack(nameLetters, static_cast<u32>(nameLength) + 1);
    return answer;
}

x32::Rep rows[] = {
    {0xAD7FE0, "render_foliage_system_set_bush_texture_name", "setBushTextureName", GAME_MEMBER(setBushTextureName)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00AD7FE0 = GAME_MEMBER(setBushTextureName); extern "C" void k3_00AD7FE0(x32::Cpu& c) { k3a_00AD7FE0(c); }   // K3 direct target
}  // namespace
}  // namespace render_foliage_system_set_bush_texture_name
