// picker.cpp - see picker.h. No guest, no system calls except the file of the store.
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "picker.h"
#else
#include "picker.h"
#include "linux/file_posix.h"
#include <unistd.h>
#endif
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <ctime>

namespace picker {
// ================================================================ profiles
bool nameChar(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == ' ' || c == '-' || c == '_' || c == '.'; }
uint64_t offlineXuid(const std::string& name) {
    uint32_t h = 2166136261u; for (unsigned char c : name) { h ^= c; h *= 16777619u; }
    return 0xE000000000000000ULL | h;
}
static std::string trim(std::string s) { while (!s.empty() && s.back() == ' ') s.pop_back(); size_t k = 0; while (k < s.size() && s[k] == ' ') ++k; return s.substr(k); }
static bool goodName(const std::string& n) { if (n.empty() || n.size() > kNameMax || n.front() == ' ' || n.back() == ' ') return false; for (char c : n) if (!nameChar(c)) return false; return true; }
static bool same(const std::string& a, const std::string& b) { return a.size() == b.size() && std::equal(a.begin(), a.end(), b.begin(), [](char x, char y) { return toupper((unsigned char)x) == toupper((unsigned char)y); }); }

#ifdef _WIN32
static bool localDay(tm* out, const time_t* at) { return localtime_s(out, at) == 0; }
// whole small files through Win32 (no iostreams: they pull about 180 KB of CRT locale code into boot.exe)
static bool readAll(const std::wstring& path, std::string& out) {
    out.clear(); HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE) return false;
    LARGE_INTEGER n{}; bool ok = GetFileSizeEx(h, &n) && n.QuadPart >= 0 && n.QuadPart < (64 << 20);   // the list is a few hundred bytes; anything huge is not ours
    if (ok) { out.resize((size_t)n.QuadPart); DWORD got = 0; ok = out.empty() || (ReadFile(h, out.data(), (DWORD)out.size(), &got, nullptr) && got == out.size()); }
    CloseHandle(h); if (!ok) out.clear(); return ok;
}
// a folder that offers no flush (network) is no failure: as is_write_error of imp_kernel32_file.cpp
static bool isWriteError(DWORD e) { return e == ERROR_DISK_FULL || e == ERROR_HANDLE_DISK_FULL || e == ERROR_DISK_QUOTA_EXCEEDED || e == ERROR_IO_DEVICE || e == ERROR_WRITE_FAULT || e == ERROR_CRC; }
static bool writeAll(const std::wstring& path, const std::string& data) {
    HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr); if (h == INVALID_HANDLE_VALUE) return false;
    DWORD put = 0; bool ok = data.empty() || (WriteFile(h, data.data(), (DWORD)data.size(), &put, nullptr) && put == data.size()); ok = ok && (FlushFileBuffers(h) || !isWriteError(GetLastError())); CloseHandle(h); return ok;
}
static bool replace(const std::wstring& from, const std::wstring& to) { return MoveFileExW(from.c_str(), to.c_str(), MOVEFILE_REPLACE_EXISTING) != 0; }
#else
static bool localDay(tm* out, const time_t* at) { return localtime_r(at, out) != nullptr; }
static bool readAll(const std::wstring& path, std::string& out) {
    out.clear(); uint32_t got = 0, e = 0; const fposix::Open f = fposix::openFile(fposix::utf8(path), 0x80000000u, 3, 0); if (f.fd < 0) return false;
    const fposix::Stat s = fposix::statFd(f.fd); bool ok = s.ok && s.size < (64 << 20); if (ok) { out.resize(s.size); ok = fposix::readAll(f.fd, out.data(), static_cast<uint32_t>(s.size), &got, &e) && got == s.size; }
    ::close(f.fd); if (!ok) out.clear(); return ok;
}
static bool writeAll(const std::wstring& path, const std::string& data) {
    uint32_t put = 0, e = 0; const fposix::Open f = fposix::openFile(fposix::utf8(path), 0x40000000u, 2, 0); if (f.fd < 0) return false;
    bool ok = fposix::writeAll(f.fd, data.data(), static_cast<uint32_t>(data.size()), &put, &e) && put == data.size(); ok = ok && fposix::flushSave(f.fd, &e); return (::close(f.fd) == 0 || !fposix::isWriteError(errno)) && ok;
}
static bool replace(const std::wstring& from, const std::wstring& to) { uint32_t e = 0; return fposix::moveFile(fposix::utf8(from), fposix::utf8(to), true, &e); }
#endif
// file: "; comment", "last=<id>", "next=<id>", "profile=<id>,<last played>,<name>" (decimal)
void Store::load(const std::wstring& path, std::function<bool(uint32_t)> taken) {
    path_ = path; taken_ = std::move(taken); items_.clear(); last_ = 0; next_ = 0;
    std::string all; readAll(path, all);
    for (size_t at = 0; at < all.size();) {
        size_t e0 = all.find('\n', at); if (e0 == all.npos) e0 = all.size(); std::string l = all.substr(at, e0 - at); at = e0 + 1;
        while (!l.empty() && (l.back() == '\r' || l.back() == '\n')) l.pop_back();
        if (l.empty() || l[0] == ';') continue;
        const size_t e = l.find('='); if (e == l.npos) continue; const std::string k = l.substr(0, e), v = l.substr(e + 1);
        if (k == "last") last_ = (uint32_t)strtoul(v.c_str(), nullptr, 10);
        else if (k == "next") next_ = (uint32_t)strtoul(v.c_str(), nullptr, 10);
        else if (k == "profile") {
            const size_t a = v.find(','), b = a == v.npos ? v.npos : v.find(',', a + 1); if (b == v.npos) continue;
            Profile p; p.id = (uint32_t)strtoul(v.substr(0, a).c_str(), nullptr, 10); p.lastPlayed = _strtoui64(v.substr(a + 1, b - a - 1).c_str(), nullptr, 10); p.name = v.substr(b + 1);
            if (goodName(p.name) && !find(p.id) && !byName(p.name)) items_.push_back(p);
        }
    }
    for (const Profile& p : items_) next_ = std::max(next_, p.id + 1);
    sort();
}
bool Store::save() const {
    if (path_.empty()) return false;
    const std::wstring tmp = path_ + L".tmp";
    std::string f = "; Battlestations Pacific x64: profiles of the profile screen (xlive). id = save folder save\\<id in hex> below Battlestations-Pacific\r\n";
    f += "last=" + std::to_string(last_) + "\r\nnext=" + std::to_string(next_) + "\r\n";
    for (const Profile& p : items_) f += "profile=" + std::to_string(p.id) + ',' + std::to_string(p.lastPlayed) + ',' + p.name + "\r\n";
    if (!writeAll(tmp, f)) return false;
    return replace(tmp, path_);
}
const Profile* Store::find(uint32_t id) const { for (const Profile& p : items_) if (p.id == id) return &p; return nullptr; }
const Profile* Store::byName(const std::string& n) const { for (const Profile& p : items_) if (same(p.name, n)) return &p; return nullptr; }
std::string Store::freeName() const {
    std::string n = kDefaultName; for (int i = 2; byName(n); ++i) n = std::string(kDefaultName) + ' ' + std::to_string(i); return n;
}
int Store::add(const std::string& raw) {
    const std::string n = trim(raw); if (!goodName(n) || byName(n)) return -1;
    uint32_t id = next_; while (find(id) || (taken_ && taken_(id))) ++id;   // a removed profile's saves stay with nobody
    Profile p; p.id = id; p.name = n; items_.push_back(p); next_ = id + 1; sort(); return (int)id;
}
bool Store::remove(uint32_t id) {
    const auto it = std::find_if(items_.begin(), items_.end(), [&](const Profile& p) { return p.id == id; }); if (it == items_.end()) return false;
    items_.erase(it); return true;
}
void Store::touch(uint32_t id, uint64_t now) { for (Profile& p : items_) if (p.id == id) p.lastPlayed = now; last_ = id; sort(); }
void Store::adopt(const std::string& raw) {
    std::string n; for (char c : raw) if (nameChar(c) && n.size() < kNameMax) n += c; n = trim(n); if (n.empty()) n = "Player";
    if (find(0)) return; Profile p; p.id = 0; p.name = n; items_.push_back(p); next_ = std::max(next_, 1u); sort();
}
void Store::sort() { const uint32_t L = last_; std::stable_sort(items_.begin(), items_.end(), [L](const Profile& a, const Profile& b) { return a.lastPlayed != b.lastPlayed ? a.lastPlayed > b.lastPlayed : (a.id == L) != (b.id == L) ? a.id == L : a.id < b.id; }); }

// ================================================================ the game's pictures
static const char* const kAtlases[] = {"common_dxt5_1", "common_dxt5_2", "common_dxt5_3", "common_dxt1", "menu_dxt5", "menu_dxt1_1", "menu_dxt1_2", "allbutingame_dxt5", "allbutingame_dxt1"};
static std::string low(std::string s) { for (char& c : s) { c = (char)tolower((unsigned char)c); if (c == '\\') c = '/'; } return s; }
// .ats words: split at white space, '{' and '}' are words of their own
static std::vector<std::string> words(const std::string& t) {
    std::vector<std::string> w; std::string cur;
    for (char c : t) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '{' || c == '}') { if (!cur.empty()) { w.push_back(cur); cur.clear(); } if (c == '{' || c == '}') w.emplace_back(1, c); }
        else cur += c;
    }
    if (!cur.empty()) w.push_back(cur); return w;
}
static bool number(const std::string& s, float& v) {   // the regex took [-\d.e]+ only
    if (s.empty()) return false; for (char c : s) if (!((c >= '0' && c <= '9') || c == '-' || c == '.' || c == 'e' || c == 'E' || c == '+')) return false;
    char* end = nullptr; v = strtof(s.c_str(), &end); return end && *end == 0;
}
int Art::texture(const std::string& rel) { for (size_t i = 0; i < tex_.size(); ++i) if (tex_[i] == rel) return (int)i; tex_.push_back(rel); return (int)tex_.size() - 1; }
bool Art::load(const Reader& read) {
    tex_.clear(); items_.clear(); error.clear();
    for (const char* a : kAtlases) {
        std::string t; if (!read(std::string("interface/textures/") + a + ".ats", t)) { error += std::string(a) + ".ats missing; "; continue; }
        const std::vector<std::string> w = words(t); std::string dds;
        for (size_t i = 0; i + 1 < w.size(); ++i) if (w[i] == "TextureAtlas") { dds = low(w[i + 1]); break; }
        if (dds.empty()) continue; const int ti = texture("interface/textures/" + dds);
        std::string hdr; int W = 1024, H = 1024;
        if (read("interface/textures/" + dds, hdr) && hdr.size() >= 20) { memcpy(&H, hdr.data() + 12, 4); memcpy(&W, hdr.data() + 16, 4); }
        for (size_t i = 0; i + 14 < w.size(); ++i) {   // TextureItem <name> { Param U1 <u0> Param V1 <v0> Param U2 <u1> Param V2 <v1>
            if (w[i] != "TextureItem" || w[i + 2] != "{") continue;
            static const char* const key[4] = {"U1", "V1", "U2", "V2"}; float v[4]; bool ok = true;
            for (int k = 0; k < 4 && ok; ++k) ok = w[i + 3 + 3 * k] == "Param" && w[i + 4 + 3 * k] == key[k] && number(w[i + 5 + 3 * k], v[k]);
            if (!ok) continue;
            Sprite s; s.tex = ti; s.u0 = v[0]; s.v0 = v[1]; s.u1 = v[2]; s.v1 = v[3];
            s.w = (int)std::lround((s.u1 - s.u0) * W); s.h = (int)std::lround((s.v1 - s.v0) * H);
            std::string k = low(w[i + 1]); const std::string pre = "interface/textures/"; if (!k.compare(0, pre.size(), pre)) k = k.substr(pre.size());
            items_.emplace(k, s);
        }
    }
    const bool f1 = font(read, "fonts/viper19.dat", "fonts/viper19.tga", true, viper_), f2 = font(read, "fonts/arial18.dat", "fonts/arial18.tga", false, arial_);
    if (!f1 || !f2) error += "fonts missing; ";
    return f1 && f2 && sprite("common/framebox/framebox_06.tga") && sprite("common/whitegui.tga");
}
const Sprite* Art::sprite(const std::string& n) const { const auto i = items_.find(low(n)); return i == items_.end() ? nullptr : &i->second; }
// .dat: u32 glyphs, u16 line height, then 24 bytes a glyph: u16 char, f32 v0, u0, v1, u1, s16 x, u16 width, u16 advance (texture 512 x 256 of the .tga)
bool Art::font(const Reader& read, const char* dat, const char* gfx, bool upper, Font& f) {
    std::string d, t; if (!read(dat, d) || !read(gfx, t) || d.size() < 6 || t.size() < 18) return false;
    uint32_t n; uint16_t line; memcpy(&n, d.data(), 4); memcpy(&line, d.data() + 4, 2);
    f = Font{}; f.tex = texture(gfx); f.line = line; f.upper = upper; uint16_t tw, th; memcpy(&tw, t.data() + 12, 2); memcpy(&th, t.data() + 14, 2); f.texW = tw; f.texH = th;
    for (uint32_t i = 0; i < n && 6 + (size_t)(i + 1) * 24 <= d.size(); ++i) {
        const char* r = d.data() + 6 + (size_t)i * 24; uint16_t ch, w, adv; int16_t x; float v0, u0, v1, u1;
        memcpy(&ch, r, 2); memcpy(&v0, r + 2, 4); memcpy(&u0, r + 6, 4); memcpy(&v1, r + 10, 4); memcpy(&u1, r + 14, 4); memcpy(&x, r + 18, 2); memcpy(&w, r + 20, 2); memcpy(&adv, r + 22, 2);
        f.g[ch] = Glyph{u0, v0, u1, v1, x, w, adv, (int)std::lround((v1 - v0) * th)};
    }
    return !f.g.empty();
}

// ================================================================ layout helpers (the 4:3 frame: 1024 x 768 virtual pixels)
namespace {
constexpr float PX = 1.f / 1024, PY = 1.f / 768;
struct Col { float r, g, b, a; uint32_t u() const { return uilayer::rgba(r, g, b, a); } };
const Col kGold{205 / 255.f, 149 / 255.f, 84 / 255.f, 1}, kWhite{229 / 255.f, 229 / 255.f, 229 / 255.f, 1}, kGray{120 / 255.f, 120 / 255.f, 120 / 255.f, 1},
          kTitle{0.878431f, 0.690196f, 0.411765f, 1}, kInfo{0.63f, 0.63f, 0.63f, 1}, kKey{0.909804f, 0.807843f, 0.509804f, 1}, kRed{0.85f, 0.32f, 0.25f, 1}, kBlack{0, 0, 0, 1};
enum Align { Left, Center, Right };
struct Pen {
    const Art& art; Draw& d;
    int tex(int i) { if (i < 0) return -1; const std::string& n = art.textures()[i]; for (size_t k = 0; k < d.tex.size(); ++k) if (d.tex[k] == n) return (int)k; d.tex.push_back(n); return (int)d.tex.size() - 1; }
    void quad(float x0, float y0, float x1, float y1, float u0, float v0, float u1, float v1, uint32_t c, int t) { d.q.push_back({x0, y0, x1, y1, u0, v0, u1, v1, c, t < 0 ? uilayer::kNoTex : (uint32_t)t}); }
    void fill(float x0, float y0, float x1, float y1, Col c) {
        if (const Sprite* s = art.sprite("common/whitegui.tga")) { const float cu = (s->u0 + s->u1) / 2, cv = (s->v0 + s->v1) / 2; quad(x0, y0, x1, y1, cu, cv, cu, cv, c.u(), tex(s->tex)); }
        else quad(x0, y0, x1, y1, 0, 0, 0, 0, c.u(), -1);
    }
    void icon(const char* name, float x0, float y0, float x1, float y1, Col c = {1, 1, 1, 1}) { if (const Sprite* s = art.sprite(name)) quad(x0, y0, x1, y1, s->u0, s->v0, s->u1, s->v1, c.u(), tex(s->tex)); }
    // the game's FrameBox: corners of the texture keep their size (FrameSizesX/Y of the layouts, 0.0208 x 0.0278 = 16 px of the 114 px item)
    void frame(const char* name, float x0, float y0, float x1, float y1, float fx = 0.0208f, float fy = 0.0278f, Col c = {1, 1, 1, 1}) {
        const Sprite* s = art.sprite(name); if (!s) return; const int t = tex(s->tex);
        const float cu = (s->u1 - s->u0) * 16.f / std::max(1, s->w), cv = (s->v1 - s->v0) * 16.f / std::max(1, s->h);
        const float xs[4] = {x0, x0 + fx, x1 - fx, x1}, ys[4] = {y0, y0 + fy, y1 - fy, y1}, us[4] = {s->u0, s->u0 + cu, s->u1 - cu, s->u1}, vs[4] = {s->v0, s->v0 + cv, s->v1 - cv, s->v1};
        for (int j = 0; j < 3; ++j) for (int i = 0; i < 3; ++i) quad(xs[i], ys[j], xs[i + 1], ys[j + 1], us[i], vs[j], us[i + 1], vs[j + 1], c.u(), t);
    }
    float width(const Font& f, const std::string& s, float scale) const { float w = 0; for (unsigned char c : s) { const auto g = f.g.find(f.upper ? toupper(c) : c); w += g == f.g.end() ? f.line * 0.3f : g->second.adv; } return w * scale * PX; }
    // text with its top at y; scale 1 = the font's pixels at 768 lines
    float text(const Font& f, const std::string& s, float x, float y, float scale, Align a, Col c, float maxW = 0) {
        std::string t = s; float w = width(f, t, scale);
        if (maxW > 0) while (w > maxW && t.size() > 1) { t.pop_back(); w = width(f, t + "...", scale); if (w <= maxW) { t += "..."; break; } }
        float px = a == Left ? x : a == Center ? x - w / 2 : x - w; const int ti = tex(f.tex);
        for (unsigned char ch : t) {
            const auto it = f.g.find(f.upper ? toupper(ch) : ch); if (it == f.g.end()) { px += f.line * 0.3f * scale * PX; continue; }
            const Glyph& g = it->second; const float gx = px + g.x * scale * PX;
            if (g.w > 0) quad(gx, y, gx + g.w * scale * PX, y + g.h * scale * PY, g.u0, g.v0, g.u1, g.v1, c.u(), ti);
            px += g.adv * scale * PX;
        }
        return w;
    }
};
// one key cap of the game's button help (_buttonhelp.lua): the PC button box with the key in it, the action beside it
float keycap(Pen& p, float x, float y, const char* key, const char* action, bool hot) {
    const Font& v = p.art.viper(); const float kw = std::max(0.07f, p.width(v, key, 0.8f) + 0.03f), h = 0.042f;
    p.frame("common/framebox/framebox_text_select.tga", x, y, x + kw, y + h, 0.01f, 0.012f);
    p.text(v, key, x + kw / 2, y + h / 2 - v.line * 0.8f * PY / 2, 0.8f, Center, hot ? kWhite : kKey);
    const float aw = p.text(v, action, x + kw + 0.012f, y + h / 2 - v.line * 0.85f * PY / 2, 0.85f, Left, kKey);
    return kw + 0.012f + aw + 0.035f;
}
std::string when(uint64_t t) {
    if (!t) return "never played"; const time_t tt = (time_t)t; tm l{}; localDay(&l, &tt);
    char b[64]; strftime(b, sizeof b, "last played %d.%m.%Y %H:%M", &l); return b;
}
// list page geometry
constexpr float kPanelX0 = 0.2146f, kPanelX1 = 0.7875f, kPanelY0 = 0.285f, kPanelY1 = 0.86f, kRowY0 = 0.39f, kRowH = 0.054f; constexpr int kRows = 7;
}  // namespace

// ================================================================ the screen
void Ui::open(Store& s, bool canCancel) {
    store_ = &s; open_ = true; cancel_ = canCancel; picked_ = false; error_.clear(); name_.clear(); top_ = 0; focus_ = 0; message.clear();
    page_ = s.list().empty() ? Page::Name : Page::List;   // nobody yet: straight to the name
    for (size_t i = 0; i < s.list().size(); ++i) if (s.list()[i].id == s.lastId()) focus_ = (int)i;
}
int Ui::rows() const { return (int)store_->list().size() + 1; }
void Ui::choose(uint32_t id) { picked_ = true; pickedId_ = id; open_ = false; message = "chosen " + std::to_string(id); }
// items: list page 0..n-1 = profiles, n = create, 1000 = delete key, 1001 = escape; name page 0 = accept, 1 = cancel; remove page 0 = yes, 1 = no
void Ui::activate(int item) {
    if (page_ == Page::List) {
        const int n = (int)store_->list().size();
        if (item == 1001) { if (cancel_) { open_ = false; message = "closed"; } return; }
        if (item == 1000) { if (focus_ < n) { removeId_ = store_->list()[focus_].id; page_ = Page::Remove; focus_ = 1; } return; }   // focus on "no"
        if (item >= 0 && item < n) { choose(store_->list()[item].id); return; }
        if (item == n) { page_ = Page::Name; name_.clear(); error_.clear(); focus_ = 0; }
        return;
    }
    if (page_ == Page::Name) {
        if (item == 1) { if (store_->list().empty()) { error_ = "a profile is needed to play"; return; } page_ = Page::List; focus_ = (int)store_->list().size(); error_.clear(); return; }
        std::string n = trim(name_); if (n.empty()) n = store_->freeName();   // Return alone goes on (25/12): a new player need not know that a name is asked for
        if (store_->byName(n)) { error_ = "this name is used already"; return; }
        const int id = store_->add(n); if (id < 0) { error_ = "this name cannot be used"; return; }
        store_->save(); message = "created " + std::to_string(id); choose((uint32_t)id); return;
    }
    // Remove
    if (item == 0) { const Profile* p = store_->find(removeId_); message = std::string("removed ") + (p ? p->name : "?"); store_->remove(removeId_); store_->save(); }
    page_ = store_->list().empty() ? Page::Name : Page::List; focus_ = 0; top_ = 0; name_.clear(); error_.clear();
}
void Ui::key(int vk) {
    if (!open_) return;
    if (page_ == Page::List) {
        const int n = rows();
        if (vk == VK_UP) focus_ = (focus_ + n - 1) % n; else if (vk == VK_DOWN) focus_ = (focus_ + 1) % n;
        else if (vk == VK_HOME) focus_ = 0; else if (vk == VK_END) focus_ = n - 1;
        else if (vk == VK_RETURN) activate(focus_); else if (vk == VK_ESCAPE) activate(1001); else if (vk == VK_DELETE) activate(1000);
        if (focus_ < top_) top_ = focus_; if (focus_ >= top_ + kRows) top_ = focus_ - kRows + 1;
        return;
    }
    if (page_ == Page::Name) {
        if (vk == VK_RETURN) activate(focus_ == 1 ? 1 : 0); else if (vk == VK_ESCAPE) activate(1);
        else if ((vk == VK_UP || vk == VK_DOWN || vk == VK_TAB) && !store_->list().empty()) focus_ ^= 1;
        return;
    }
    if (vk == VK_LEFT || vk == VK_RIGHT || vk == VK_UP || vk == VK_DOWN || vk == VK_TAB) focus_ ^= 1;
    else if (vk == VK_RETURN) activate(focus_); else if (vk == VK_ESCAPE) activate(1);
}
void Ui::chr(wchar_t c) {
    if (!open_ || page_ != Page::Name) return;
    if (c == 8) { if (!name_.empty()) name_.pop_back(); error_.clear(); return; }
    if (c < 32 || c > 126 || !nameChar((char)c)) return;
    if (name_.size() >= kNameMax) { error_ = "15 letters at most"; return; }
    if (c == ' ' && name_.empty()) return; name_ += (char)c; error_.clear();
}
void Ui::mouse(float x, float y, int down, int wheel) {
    if (!open_) return; mx_ = x; my_ = y;
    if (page_ == Page::List && wheel) { const int n = rows(); top_ = std::clamp(top_ - wheel, 0, std::max(0, n - kRows)); }
    int over = -1; for (const Hit& h : hits_) if (x >= h.x0 && x < h.x1 && y >= h.y0 && y < h.y1) over = h.item;
    if (over >= 0 && over < 1000 && page_ != Page::Name) focus_ = over;
    if (over >= 0 && over < 1000 && page_ == Page::Name && over <= 1) focus_ = over;
    if (down == 1 && over >= 0) activate(over);
}
void Ui::build(const Art& art, Draw& d, double t) {
    d.q.clear(); d.tex.clear(); hits_.clear(); if (!open_) return;
    Pen p{art, d}; const Font& v = art.viper(); const Font& a = art.arial();
    p.fill(-1.f, -0.05f, 2.f, 1.05f, {0, 0, 0, 0.5f});                                         // _dialogue.lua: the screen behind at half
    auto panel = [&](float y0, float y1, const char* title) {
        p.frame("common/framebox/framebox_06.tga", kPanelX0, y0, kPanelX1, y1);                   // _dialoguebox.lua dialog_BG_FrameBox
        p.text(v, title, 0.5f, y0 + 0.032f, 1.2f, Center, kTitle);                               // ViperTitle
        p.fill(kPanelX0 + 0.04f, y0 + 0.085f, kPanelX1 - 0.04f, y0 + 0.087f, {kGold.r, kGold.g, kGold.b, 0.6f});
    };
    auto item = [&](int id, const std::string& s, float x, float y, float w, Align al, bool on, float scale = 1.f) {   // a menu line: gold, the focused one white on the select box
        const float h = v.line * scale * PY;
        if (on) p.frame("common/framebox/framebox_text_select.tga", x - 0.012f, y - 0.008f, x + w + 0.012f, y + h + 0.004f, 0.01f, 0.012f);
        const float tx = al == Left ? x + 0.006f : al == Center ? x + w / 2 : x + w - 0.006f;
        p.text(v, s, tx, y, scale, al, on ? kWhite : kGold, w - 0.012f);
        hits_.push_back({x - 0.012f, y - 0.008f, x + w + 0.012f, y + h + 0.004f, id});
    };
    float barY = kPanelY1 + 0.03f;
    if (page_ == Page::List) {
        panel(kPanelY0, kPanelY1, "select profile");
        const auto& L = store_->list(); const int n = rows();
        for (int r = 0; r < kRows && top_ + r < n; ++r) {
            const int i = top_ + r; const float y = kRowY0 + r * kRowH, x = kPanelX0 + 0.05f, w = kPanelX1 - kPanelX0 - 0.10f; const bool on = i == focus_;
            if (i < (int)L.size()) {
                item(i, L[i].name, x, y, w, Left, on);
                p.text(a, when(L[i].lastPlayed), x + w - 0.006f, y + 0.006f, 0.8f, Right, on ? kWhite : kInfo);
            } else item(i, "+ create new profile", x, y, w, Left, on);
        }
        if (top_ > 0) p.icon("common/arrows/arrow_up.tga", 0.49f, kRowY0 - 0.03f, 0.51f, kRowY0 - 0.008f);
        if (top_ + kRows < n) p.icon("common/arrows/arrow_down.tga", 0.49f, kRowY0 + kRows * kRowH - 0.004f, 0.51f, kRowY0 + kRows * kRowH + 0.018f);
        p.text(a, "Each profile keeps its own campaign, options and saves.", 0.5f, kPanelY1 - 0.05f, 0.75f, Center, kInfo);
        p.frame("common/framebox/framebox_05.tga", kPanelX0 - 0.04f, barY, kPanelX1 + 0.04f, barY + 0.066f);   // _buttonhelp.lua button_FrameBox
        float x = kPanelX0 + 0.0f; const bool prof = focus_ < (int)L.size();
        const float kx = x; x += keycap(p, x, barY + 0.012f, "enter", "select", false); hits_.push_back({kx, barY, x, barY + 0.066f, focus_});
        if (prof) { const float k2 = x; x += keycap(p, x, barY + 0.012f, "del", "delete", false); hits_.push_back({k2, barY, x, barY + 0.066f, 1000}); }
        if (cancel_) { const float k3 = x; x += keycap(p, x, barY + 0.012f, "esc", "back", false); hits_.push_back({k3, barY, x, barY + 0.066f, 1001}); }
    } else if (page_ == Page::Name) {
        const float y0 = 0.27f, y1 = 0.70f; panel(y0, y1, "new profile");
        p.text(v, "type a name for the profile", 0.5f, y0 + 0.095f, 0.9f, Center, kGold);
        p.text(a, kWhy, 0.5f, y0 + 0.133f, 0.75f, Center, kInfo, kPanelX1 - kPanelX0 - 0.04f);
        const float fx0 = kPanelX0 + 0.06f, fx1 = kPanelX1 - 0.06f, fy0 = y0 + 0.17f, fy1 = fy0 + 0.062f;
        p.frame("common/framebox/framebox_07.tga", fx0, fy0, fx1, fy1, 0.012f, 0.016f);           // the input field: the blue framebox of the game
        const float tw = p.text(v, name_, fx0 + 0.02f, fy0 + 0.014f, 1.f, Left, kWhite);
        if (name_.empty()) p.text(v, store_->freeName(), fx0 + 0.034f, fy0 + 0.014f, 1.f, Left, kGray);
        if (std::fmod(t, 1.0) < 0.55) p.fill(fx0 + 0.022f + tw, fy0 + 0.014f, fx0 + 0.026f + tw, fy0 + 0.014f + v.line * PY * 0.85f, kWhite);   // caret
        char cnt[16]; snprintf(cnt, sizeof cnt, "%zu/%zu", name_.size(), kNameMax); p.text(a, cnt, fx1 - 0.012f, fy1 + 0.008f, 0.75f, Right, kInfo);
        if (!error_.empty()) p.text(v, error_, 0.5f, fy1 + 0.04f, 0.8f, Center, kRed);
        const float by = y1 - 0.1f, bw = 0.17f; const bool back = !store_->list().empty();   // the first profile cannot be skipped
        item(0, "accept", back ? 0.5f - bw - 0.03f : 0.5f - bw / 2, by, bw, Center, focus_ == 0);
        if (back) item(1, "cancel", 0.5f + 0.03f, by, bw, Center, focus_ == 1);
        barY = y1 + 0.03f; p.frame("common/framebox/framebox_05.tga", kPanelX0 - 0.04f, barY, kPanelX1 + 0.04f, barY + 0.066f);
        float x = kPanelX0; x += keycap(p, x, barY + 0.012f, "enter", "accept", false); if (back) keycap(p, x, barY + 0.012f, "esc", "cancel", false);
    } else {
        const float y0 = 0.30f, y1 = 0.67f; panel(y0, y1, "delete profile");
        const Profile* pr = store_->find(removeId_);
        p.text(v, pr ? pr->name : "?", 0.5f, y0 + 0.11f, 1.f, Center, kWhite);
        p.text(a, "The profile leaves this list. Its save folder stays on the disk.", 0.5f, y0 + 0.165f, 0.8f, Center, kInfo);
        const float by = y1 - 0.1f, bw = 0.15f;
        item(0, "yes", 0.5f - bw - 0.03f, by, bw, Center, focus_ == 0);
        item(1, "no", 0.5f + 0.03f, by, bw, Center, focus_ == 1);
    }
    if (mx_ >= -0.5f && my_ >= 0) {   // _mouse.lua: cursor.tga, Size 0.036458 x 0.0625, Pivot 0.4 0.3556
        const float w = 0.036458f, h = 0.0625f; p.icon("common/mouse/cursor.tga", mx_ - w * 0.4f, my_ - h * 0.355556f, mx_ + w * 0.6f, my_ + h * 0.644444f);
    }
}
}  // namespace picker
