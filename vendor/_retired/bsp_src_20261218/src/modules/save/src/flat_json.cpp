// flat_json.cpp - killcount.json and unlocked.json: one object with whole numbers or lists of whole numbers, nothing deeper.
#include "save_files.h"
#include "save_common.h"
#include <charconv>

namespace save {
namespace {

constexpr size_t kMaxJsonBytes = 16u << 20;
constexpr size_t kMaxJsonNumbers = 1000000;

struct Reader {
    std::string_view s;
    size_t pos = 0, count = 0;
    const char* error = "unexpected character";

    bool Bad(const char* why) { error = why; return false; }
    void SkipBlanks() {
        while (pos < s.size() && (s[pos] == ' ' || s[pos] == '\t' || s[pos] == '\r' || s[pos] == '\n')) ++pos;
    }
    // Takes the character c when it is the next one
    bool Take(char c) {
        SkipBlanks();
        if (pos >= s.size() || s[pos] != c) return false;
        ++pos;
        return true;
    }
    bool Name(std::string& out) {
        if (!Take('"')) return Bad("name expected");
        for (; pos < s.size(); ++pos) {
            char c = s[pos];
            if (c == '"') { ++pos; return true; }
            if (uint8_t(c) < 32) return Bad("control character in a name");
            if (c == '\\') {
                c = ++pos < s.size() ? s[pos] : '\0';
                if (c != '"' && c != '\\' && c != '/') return Bad("escape not supported");
            }
            out += c;
        }
        return Bad("cut inside a name");
    }
    bool Number(std::vector<int64_t>& out) {
        SkipBlanks();
        int64_t v = 0;
        const auto r = std::from_chars(s.data() + pos, s.data() + s.size(), v);
        if (r.ec != std::errc()) return Bad("whole number expected");
        if (++count > kMaxJsonNumbers) return Bad("too many numbers");
        pos = size_t(r.ptr - s.data());
        out.push_back(v);
        return true;
    }
    bool Item(FlatJson::Item& item) {
        if (!Name(item.name)) return false;
        if (!Take(':')) return Bad("':' expected");
        item.list = Take('[');
        if (!item.list) return Number(item.numbers);
        if (Take(']')) return ++count <= kMaxJsonNumbers || Bad("too many numbers");
        do {
            if (!Number(item.numbers)) return false;
        } while (Take(','));
        return Take(']') || Bad("']' expected");
    }
    bool Document(FlatJson& out) {
        if (!Take('{')) return Bad("'{' expected");
        if (!Take('}')) {
            do {
                out.items.emplace_back();
                if (!Item(out.items.back())) return false;
            } while (Take(','));
            if (!Take('}')) return Bad("'}' expected");
        }
        SkipBlanks();
        return pos == s.size() || Bad("text after the end");
    }
};

}  // namespace

bool ParseFlatJson(std::string_view text, FlatJson& out, std::string& err) {
    out.items.clear();
    err.clear();
    if (text.size() > kMaxJsonBytes) return Fail(err, "file too big");
    try {
        Reader r{text};
        if (r.Document(out)) return true;
        Fail(err, r.error);
    } catch (...) {
        Fail(err, "out of memory");
    }
    out.items.clear();
    return false;
}

std::string WriteFlatJson(const FlatJson& j) {
    try {
        std::string text = "{";
        for (const FlatJson::Item& item : j.items) {
            if (text.size() > 1) text += ',';
            text += '"';
            for (const char c : item.name) {
                if (c == '"' || c == '\\') text += '\\';
                text += c;
            }
            text += item.list ? "\":[" : "\":";
            if (item.list) {
                for (size_t i = 0; i < item.numbers.size(); ++i) {
                    if (i) text += ',';
                    text += std::to_string(item.numbers[i]);
                }
                text += ']';
            } else {
                text += std::to_string(item.numbers.empty() ? 0 : item.numbers[0]);
            }
        }
        return text + '}';
    } catch (...) {
        return {};
    }
}

}  // namespace save
