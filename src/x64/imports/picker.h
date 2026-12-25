// picker.h - profiles of the xlive replacement and the profile screen shown at "press Enter" (16.12).
// Store: <user>\xlive_profiles.ini. Profile id n = online XUID n = the game's save folder save\<n hex> (0x67CCF2 formats it with "%llx"); the first
// profile keeps id 0 = save\0, where every save made before profiles existed lies.
// Ui: the game's own look without the game's code - its dialog frame (common/framebox), its fonts (fonts/viper19, arial18) and colours
// (interface/_common.lua GetMenuGoldColor ...), drawn by the renderer as a ui_layer list over the frame. Input: keys, characters and the mouse of the
// game window's message loop (XLivePreTranslateMessage). Nothing here knows the guest: imp_xlive.cpp joins it to xlive, tests/picker drives it alone.
#pragma once
#include "../renderer/src/shared/ui_layer.h"
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#ifndef _WIN32   // the virtual keys of Ui::key, as windows.h has them
enum : int { VK_LBUTTON = 1, VK_RBUTTON = 2, VK_TAB = 9, VK_RETURN = 13, VK_ESCAPE = 27, VK_SPACE = 32, VK_END = 35, VK_HOME, VK_LEFT, VK_UP, VK_RIGHT, VK_DOWN, VK_DELETE = 46, VK_F4 = 115 };
#endif
namespace picker {
// ---------------------------------------------------------------- profiles
struct Profile {
    uint32_t id = 0;            // save folder save\<id hex>, online XUID
    uint64_t lastPlayed = 0;    // seconds since 1970 (UTC), 0 = never
    std::string name;           // 1..15 characters of kNameChars
};
constexpr const char* kDefaultName = "Player";
constexpr const char* kWhy = "It keeps your campaign, options and saves. Enter alone takes the name shown.";
constexpr size_t kNameMax = 15;   // XUSER_NAME_SIZE 16 with the zero
bool nameChar(char c);            // letters, digits, space, - _ . (the font of the menus has them all)
uint64_t offlineXuid(const std::string& name);   // 0xE000... + FNV-1a of the name, the rule of the single profile before (saves keep their owner)

class Store {
public:
    // path = the file; taken = "is there a save folder for this id" (a new profile never gets the folder of a removed one)
    void load(const std::wstring& path, std::function<bool(uint32_t id)> taken);
    bool save() const;                       // whole file, written to <path>.tmp and moved
    const std::vector<Profile>& list() const { return items_; }   // newest played first
    const Profile* find(uint32_t id) const;
    const Profile* byName(const std::string& name) const;         // case does not count
    uint32_t lastId() const { return last_; }
    std::string freeName() const;            // "Player", "Player 2" ..: a profile nobody named; never the name of the system's user
    int add(const std::string& name);        // -> id, -1 = bad or used name
    bool remove(uint32_t id);                // only the entry: the save folder stays where it is
    void touch(uint32_t id, uint64_t now);   // played now: first in the list, remembered as the last one
    void adopt(const std::string& name);     // no file yet but save\0 exists: the profile of that save, id 0
private:
    void sort();
    std::wstring path_; std::vector<Profile> items_; uint32_t last_ = 0, next_ = 0; std::function<bool(uint32_t)> taken_;
};

// ---------------------------------------------------------------- the game's pictures
struct Sprite { int tex = -1; float u0 = 0, v0 = 0, u1 = 0, v1 = 0; int w = 0, h = 0; };   // w, h = pixels of the atlas item
struct Glyph { float u0, v0, u1, v1; int x, w, adv, h; };
struct Font { int tex = -1; int line = 0; int texW = 0, texH = 0; bool upper = false; std::map<uint32_t, Glyph> g; };
// reads a file of the game folder (relative name, forward slashes); true = found
using Reader = std::function<bool(const std::string& rel, std::string& bytes)>;
class Art {
public:
    bool load(const Reader& read);                    // interface/textures/*.ats (the list of atlases is fixed) + fonts/viper19, arial18
    const Sprite* sprite(const std::string& item) const;   // "common/framebox/framebox_06.tga"
    const Font& viper() const { return viper_; }
    const Font& arial() const { return arial_; }
    const std::vector<std::string>& textures() const { return tex_; }   // relative file names, index = Sprite::tex / Font::tex
    std::string error;
private:
    int texture(const std::string& rel);
    bool font(const Reader& read, const char* dat, const char* gfx, bool upper, Font& f);
    std::vector<std::string> tex_; std::map<std::string, Sprite> items_; Font viper_, arial_;
};

// ---------------------------------------------------------------- the screen
struct Draw {   // one frame of the layer, textures as relative names
    std::vector<uilayer::Quad> q; std::vector<std::string> tex; bool linear = true;
};
enum class Page { List, Name, Remove };
class Ui {
public:
    void open(Store& s, bool canCancel);      // canCancel: Esc on the list closes without a choice (someone is signed in already)
    bool isOpen() const { return open_; }
    bool typing() const { return open_ && page_ == Page::Name; }
    // results, read once after the screen closed by itself
    bool chosen(uint32_t& id) { if (!picked_) return false; picked_ = false; id = pickedId_; return true; }
    // input. Virtual keys (VK_*); characters of WM_CHAR; mouse in the 4:3 frame
    void key(int vk);
    void chr(wchar_t c);
    void mouse(float x, float y, int buttonDown, int wheel);   // buttonDown 1 = left pressed now
    void build(const Art& art, Draw& out, double seconds);     // layout; seconds = clock for the caret
    Page page() const { return page_; }
    int focus() const { return focus_; }
    const std::string& typed() const { return name_; }
    std::string message;                                       // last line said to the player (tests)
private:
    struct Hit { float x0, y0, x1, y1; int item; };
    void activate(int item);
    void choose(uint32_t id);
    int rows() const;                                          // list page: profiles + "create"
    Store* store_ = nullptr; bool open_ = false, cancel_ = false, picked_ = false; uint32_t pickedId_ = 0;
    Page page_ = Page::List; int focus_ = 0, top_ = 0; std::string name_, error_; uint32_t removeId_ = 0;
    float mx_ = -1, my_ = -1; std::vector<Hit> hits_;
};
}  // namespace picker
