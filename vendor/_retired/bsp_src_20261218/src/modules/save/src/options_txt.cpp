// options_txt.cpp - options.txt: written one "Key value" per line, read as a plain row of words, exactly as the exe reads it.
#include "save_files.h"
#include "save_common.h"

namespace save {
namespace {

constexpr size_t kMaxOptionsBytes = 1u << 20;
constexpr size_t kMaxWord = 1023;             // the exe copies every word into a buffer of 0x400 bytes without a check (0x8D8A70)

// ---- the lines ---------------------------------------------------------------------------------------------------------------------

// How the exe reads the value (0x8D8190). Flag: only 0 and 1 are values. NotRead: the exe writes the line but passes over it.
enum class Read { Number, YesNo, Flag, NotRead };
struct Line { const char* key; Read read; int OptionsTxt::*value; int OptionsTxt::*second; bool written; };
// After Language, in the order the exe writes them (0x8D6170)
constexpr Line kLines[] = {
    {"Fullscreen", Read::YesNo, &OptionsTxt::fullscreen, nullptr, true},
    {"Resolution", Read::Number, &OptionsTxt::width, &OptionsTxt::height, true},
    {"Vsync", Read::Flag, &OptionsTxt::vsync, nullptr, true},
    {"ShaderModel", Read::Number, &OptionsTxt::shaderModel, nullptr, true},
    {"Antialias", Read::Number, &OptionsTxt::antialias, nullptr, true},
    {"Clouds", Read::Flag, &OptionsTxt::clouds, nullptr, true},
    {"Foliage", Read::Flag, &OptionsTxt::foliage, nullptr, true},
    {"Shadow", Read::Flag, &OptionsTxt::shadow, nullptr, true},
    {"Reflection", Read::Flag, &OptionsTxt::reflection, nullptr, true},
    {"TextureDetail", Read::Number, &OptionsTxt::textureDetail, nullptr, true},
    {"ObjectDetail", Read::Number, &OptionsTxt::objectDetail, nullptr, true},
    {"SoundEnabled", Read::NotRead, &OptionsTxt::soundEnabled, nullptr, true},
    {"Firewall", Read::Flag, &OptionsTxt::firewall, nullptr, true},
    {"HardwareReported", Read::NotRead, &OptionsTxt::hardwareReported, nullptr, true},
    {"HiResShadow", Read::YesNo, &OptionsTxt::hiResShadow, nullptr, false},
    {"NoLOD", Read::YesNo, &OptionsTxt::noLod, nullptr, false},
};

bool SameKey(std::string_view a, std::string_view b) {   // the exe writes "Vsync" and looks for "VSync"
    const auto lower = [](char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; };
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (lower(a[i]) != lower(b[i])) return false;
    return true;
}

// sscanf("%d") of the exe's C library: "12abc" is 12, too many digits wrap around. false = no digit at the start
bool ToNumber(std::string_view word, int& out) {
    size_t i = word.find_first_not_of(" \t\r\n");
    if (i == std::string_view::npos) return false;
    const bool minus = word[i] == '-';
    if (minus || word[i] == '+') ++i;
    const size_t first = i;
    uint32_t v = 0;
    for (; i < word.size() && word[i] >= '0' && word[i] <= '9'; ++i) v = v * 10 + uint32_t(word[i] - '0');
    if (i == first) return false;
    out = int(minus ? 0 - v : v);
    return true;
}

// ---- words -------------------------------------------------------------------------------------------------------------------------

// The exe's word reader (0x8D8A70), with one character of look-ahead. Blanks, commas and line ends separate words, // and /* */ are comments,
// ';' is a word of its own, "..." is one word. A word stays the next one until Drop(): a value that does not fit is then taken as a key.
class Words {
public:
    explicit Words(std::string_view text) : text_(text) { Load(); }

    const std::string& Next() {
        if (!waiting_) { word_.clear(); quoted_ = false; startedAtEnd_ = atEnd_; waiting_ = true; if (!atEnd_) Cut(); }
        return word_;
    }
    void Drop() { waiting_ = false; }
    bool Finished() { Next(); return startedAtEnd_ || (word_.empty() && !quoted_); }
    bool Number(int& out) {
        out = 0;
        if (!ToNumber(Next(), out)) { Refuse(); return false; }
        Drop();
        return true;
    }
    bool Flag(int& out) {
        if (!ToNumber(Next(), out) || (out != 0 && out != 1)) { out = 0; Refuse(); return false; }
        Drop();
        return true;
    }
    std::string Name() {                                  // 0x8D99F0
        const std::string name = Next();
        if (startedAtEnd_ || name.empty()) Refuse(); else Drop();
        return name;
    }
    bool TooLong() const { return tooLong_; }

private:
    static bool Blank(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ','; }
    void Load() {
        atEnd_ = pos_ >= text_.size();
        ahead_ = atEnd_ ? '\0' : text_[pos_++];
    }
    void Step() { now_ = ahead_; Load(); }
    void Add(char c) { if (word_.size() < kMaxWord) word_ += c; else tooLong_ = true; }
    // 0x8D8F70: the word stays, the blanks behind it go. When the file ends there, reading ends and the word is lost.
    void Refuse() {
        while (!atEnd_ && Blank(ahead_)) Step();
        startedAtEnd_ = atEnd_;
    }
    void Cut() {
        for (;;) {
            while (!atEnd_ && Blank(ahead_)) Step();
            if (atEnd_) return;
            Step();
            if (now_ == '/' && ahead_ == '/') {
                while (!atEnd_ && ahead_ != '\n') Step();
            } else if (now_ == '/' && ahead_ == '*') {
                while (!atEnd_ && !(now_ == '*' && ahead_ == '/')) Step();
            } else {
                break;
            }
            Step();
            if (atEnd_) return;
        }
        if (now_ == '"') {
            quoted_ = true;
            for (; !atEnd_ && ahead_ != '"'; Step()) Add(ahead_);
            Step();
            return;
        }
        Add(now_);
        if (now_ == ';') return;
        for (; !atEnd_ && !Blank(ahead_) && ahead_ != ';'; Step()) Add(ahead_);
    }

    std::string_view text_;
    size_t pos_ = 0;
    char now_ = 0, ahead_ = 0;
    std::string word_;
    bool atEnd_ = false, waiting_ = false, quoted_ = false, startedAtEnd_ = false, tooLong_ = false;
};

void TakeValue(Words& words, const Line& line, OptionsTxt& o) {
    int v = 0;
    switch (line.read) {
    case Read::Number:
        words.Number(o.*line.value);
        if (line.second) words.Number(o.*line.second);
        break;
    case Read::YesNo:
        words.Number(v);
        o.*line.value = v != 0;
        break;
    case Read::Flag:
        words.Flag(o.*line.value);
        break;
    case Read::NotRead:                                   // for the exe the number is an unknown word without effect; here it is kept
        if (ToNumber(words.Next(), v)) { o.*line.value = v; words.Drop(); }
        break;
    }
}

}  // namespace

bool OptionsTxt::operator==(const OptionsTxt& o) const {
    for (const Line& n : kLines)
        if (this->*n.value != o.*n.value || (n.second && this->*n.second != o.*n.second)) return false;
    return language == o.language && unknownWords == o.unknownWords;
}

bool ParseOptionsTxt(std::string_view text, OptionsTxt& out, std::string& err) {
    err.clear();
    try {
        out = OptionsTxt{};
        if (text.size() > kMaxOptionsBytes) return Fail(err, "too big for options.txt");
        for (const char c : text)
            if (uint8_t(c) < 32 && c != '\r' && c != '\n' && c != '\t') return Fail(err, "not a text file");
        OptionsTxt read;
        Words words(text);
        while (!words.Finished()) {
            const std::string key = words.Next();
            words.Drop();
            if (SameKey(key, "Language")) { read.language = words.Name(); continue; }
            const Line* line = nullptr;
            for (const Line& n : kLines) if (SameKey(key, n.key)) line = &n;
            if (line) {
                TakeValue(words, *line, read);
                if (line->value == &OptionsTxt::width) read.resolutionRead = true;
                if (line->value == &OptionsTxt::shadow) read.shadowRead = true;
            }
            else read.unknownWords.push_back(key);
        }
        if (words.TooLong()) return Fail(err, "word too long");
        out = std::move(read);
        return true;
    } catch (...) {
        return Fail(err, "out of memory");
    }
}

std::string WriteOptionsTxt(const OptionsTxt& o) {
    try {
        std::string text = "Language " + o.language + "\r\n";
        for (const Line& n : kLines) {
            if (!n.written) continue;
            text += n.key;
            text += ' ';
            text += std::to_string(o.*n.value);
            if (n.second) text += ' ' + std::to_string(o.*n.second);
            text += "\r\n";
        }
        return text;
    } catch (...) {
        return {};
    }
}

bool FitOptions(const OptionsTxt& o, const CardLimits& card, GameSettings& out) {
    out = {};
    if (card.antialias.empty()) return false;
    for (size_t i = card.languages.size(); i-- > 0;)                                   // the first hit; an unknown name = the first language
        if (SameKey(card.languages[i], o.language)) out.language = int(i);

    const auto place = [&](int w, int h) {
        for (size_t i = card.resolutions.size(); i-- > 0;)                             // a size listed twice: the last one
            if (card.resolutions[i].first == w && card.resolutions[i].second == h) return int(i);
        return -1;
    };
    out.width = o.width;
    out.height = o.height;
    if (o.resolutionRead) out.resolutionIndex = place(o.width, o.height);
    if (o.resolutionRead && out.resolutionIndex < 0) {
        out.width = 640;
        out.height = 480;
        out.resolutionIndex = place(640, 480);
    }

    out.shaderModel = o.shaderModel < 1 || o.shaderModel > card.shaderCeiling ? card.shaderCeiling : o.shaderModel;
    for (size_t i = 0; i < card.antialias.size(); ++i)                                 // the last hit; none = off
        if (card.antialias[i] == o.antialias) out.antialiasIndex = int(i);
    out.antialias = card.antialias[size_t(out.antialiasIndex)];

    out.fullscreen = o.fullscreen != 0;
    out.vsync = o.vsync != 0;
    out.clouds = o.clouds != 0;
    out.foliage = o.foliage != 0;
    out.reflection = o.reflection != 0;
    out.firewall = o.firewall != 0;
    out.hiResShadow = o.hiResShadow != 0;
    out.noLod = o.noLod != 0;
    out.textureDetail = o.textureDetail;
    out.objectDetail = o.objectDetail;
    out.weakCard = card.maxTexture < 0x200;
    out.shadow = o.shadow != 0 && !out.weakCard;
    out.shadowSecond = o.shadowRead && out.shadow;
    return true;
}

}  // namespace save
