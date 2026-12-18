// lua_text.cpp - the Lua tables inside the archives: reader and writer.
// The reader takes constants and tables only: numbers, quoted strings, true / false / nil, [key] = value, name = value, plain list values
// and -- line comments. The writer gives the text of the exe's own writer, byte for byte.
#include "save_files.h"
#include "save_common.h"
#include <charconv>
#include <cmath>
#include <cstring>

namespace save {

// ---- values -----------------------------------------------------------------------------------------------------------------------

const Value* Value::Find(std::string_view name) const {
    for (size_t i = fields.size(); i-- > 0;)
        if (fields[i].kind == Field::Key::Name && fields[i].name == name) return &fields[i].value;
    return nullptr;
}

const Value* Value::Find(int32_t index) const {
    for (size_t i = fields.size(); i-- > 0;) {
        const Field& f = fields[i];
        // for Lua [2.000000] and [2] are the same key
        if ((f.kind == Field::Key::Index && f.index == index) || (f.kind == Field::Key::Number && f.number == index)) return &f.value;
    }
    return nullptr;
}

bool Value::operator==(const Value& o) const {
    if (type != o.type) return false;
    switch (type) {
    case Type::Nil: return true;
    case Type::Bool: return flag == o.flag;
    case Type::Int: return integer == o.integer;
    case Type::Float: return number == o.number;
    case Type::String: return text == o.text;
    case Type::Table: return fields == o.fields;
    }
    return false;
}

bool Field::operator==(const Field& o) const {
    if (kind != o.kind) return false;
    const bool sameKey = kind == Key::Name ? name == o.name : kind == Key::Index ? index == o.index : number == o.number;
    return sameKey && value == o.value;
}

const Value* LuaText::Global(std::string_view name) const {
    for (size_t i = globals.size(); i-- > 0;)
        if (globals[i].first == name) return &globals[i].second;
    return nullptr;
}

// ---- reader -----------------------------------------------------------------------------------------------------------------------
namespace {

constexpr int kMaxDepth = 64;
constexpr size_t kMaxNodes = 1000000;

bool IsDigit(char c) { return c >= '0' && c <= '9'; }
bool IsNameStart(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool IsNameChar(char c) { return IsNameStart(c) || IsDigit(c); }

struct Reader {
    std::string_view s;
    size_t pos = 0, nodes = 0;
    const char* error = "unexpected text";

    bool Bad(const char* why) { error = why; return false; }
    char Peek() const { return pos < s.size() ? s[pos] : '\0'; }

    void SkipBlanks() {
        for (; pos < s.size(); ++pos) {
            if (s[pos] == '-' && pos + 1 < s.size() && s[pos + 1] == '-') {
                pos = s.find('\n', pos);
                if (pos == std::string_view::npos) { pos = s.size(); return; }
            } else if (s[pos] != ' ' && (s[pos] < '\t' || s[pos] > '\r')) {
                return;
            }
        }
    }
    // Takes the character c when it is the next one
    bool Take(char c) {
        SkipBlanks();
        if (pos >= s.size() || s[pos] != c) return false;
        ++pos;
        return true;
    }
    std::string_view Name() {
        const size_t start = pos;
        while (pos < s.size() && IsNameChar(s[pos])) ++pos;
        return s.substr(start, pos - start);
    }

    bool String(std::string& out) {
        const char quote = s[pos++];
        while (pos < s.size()) {
            char c = s[pos++];
            if (c == quote) return true;
            if (c == '\n' || c == '\r') return Bad("line end inside a string");   // Lua refuses the file, although the exe's writer can make one
            if (c == '\\') {
                if (pos >= s.size()) break;
                c = s[pos++];
                if (IsDigit(c)) {   // \ddd
                    int v = c - '0';
                    for (int i = 0; i < 2 && IsDigit(Peek()); ++i) v = v * 10 + (s[pos++] - '0');
                    if (v > 255) return Bad("escape too large");
                    c = char(v);
                } else {
                    constexpr std::string_view letters = "abfnrtv", codes = "\a\b\f\n\r\t\v";
                    const size_t i = letters.find(c);
                    if (i != std::string_view::npos) c = codes[i];
                }
            }
            out += c;
        }
        return Bad("cut inside a string");
    }

    bool Number(Value& out) {
        const size_t start = pos;
        bool whole = true;
        if (Peek() == '-') ++pos;
        if (!IsDigit(Peek()) && Peek() != '.') return Bad("number expected");
        for (; pos < s.size(); ++pos) {
            const char c = s[pos];
            if (IsDigit(c)) continue;
            const bool exponentSign = (c == '-' || c == '+') && (s[pos - 1] == 'e' || s[pos - 1] == 'E');
            if (c != '.' && !IsNameChar(c) && !exponentSign) break;
            whole = false;
        }
        const char* from = s.data() + start;
        const char* to = s.data() + pos;
        if (whole) {
            const auto r = std::from_chars(from, to, out.integer);
            if (r.ec == std::errc()) { out.type = Value::Type::Int; return true; }
        }
        double v = 0;
        const auto r = std::from_chars(from, to, v);
        if (r.ptr != to || r.ec == std::errc::invalid_argument) return Bad("malformed number");
        if (r.ec != std::errc() || !(std::fabs(v) <= 3.4028234663852886e38)) return Bad("number out of range");
        out.type = Value::Type::Float;
        out.number = float(v);   // the game keeps a float32
        return true;
    }

    bool Any(Value& out, int depth) {
        if (++nodes > kMaxNodes) return Bad("too many values");
        SkipBlanks();
        const char c = Peek();
        if (c == '{') return Table(out, depth + 1);
        if (c == '"' || c == '\'') { out.type = Value::Type::String; return String(out.text); }
        if (!IsNameStart(c)) return Number(out);
        return Word(Name(), out);
    }
    bool Word(std::string_view name, Value& out) {
        if (name == "nil") return true;
        if (name != "true" && name != "false") return Bad("only numbers, strings, true, false, nil and tables are allowed");
        out.type = Value::Type::Bool;
        out.flag = name == "true";
        return true;
    }

    // "[12] = ", "["name"] = " and "[0.500000] = ", from behind the '['
    bool BracketKey(Field& f, int depth) {
        Value key;
        if (!Any(key, depth)) return false;
        if (key.type == Value::Type::String) {
            f.name = std::move(key.text);
        } else if (key.type == Value::Type::Int) {
            f.kind = Field::Key::Index;
            f.index = key.integer;
        } else if (key.type == Value::Type::Float) {
            f.kind = Field::Key::Number;
            f.number = key.number;
        } else {
            return Bad("a key must be a string or a number");
        }
        if (!Take(']')) return Bad("']' expected");
        return Take('=') || Bad("'=' expected");
    }

    // Calls itself through Any(), at most kMaxDepth deep
    bool Table(Value& out, int depth) {
        if (depth > kMaxDepth) return Bad("tables nested too deep");
        out.type = Value::Type::Table;
        ++pos;   // {
        int32_t listIndex = 0;
        while (!Take('}')) {
            if (pos >= s.size()) return Bad("cut inside a table");
            Field& f = out.fields.emplace_back();
            if (Take('[')) {
                if (!BracketKey(f, depth) || !Any(f.value, depth)) return false;
            } else if (IsNameStart(Peek())) {
                const std::string_view name = Name();
                if (Take('=')) {
                    f.name = name;
                    if (!Any(f.value, depth)) return false;
                } else {
                    f.kind = Field::Key::Index;
                    f.index = ++listIndex;
                    if (++nodes > kMaxNodes) return Bad("too many values");
                    if (!Word(name, f.value)) return false;
                }
            } else {
                f.kind = Field::Key::Index;
                f.index = ++listIndex;
                if (!Any(f.value, depth)) return false;
            }
            if (Take(',') || Take(';')) continue;
            if (!Take('}')) return Bad("',' or '}' expected");
            return true;
        }
        return true;
    }

    bool Document(LuaText& out) {
        for (SkipBlanks(); pos < s.size(); SkipBlanks()) {
            const std::string_view name = IsNameStart(s[pos]) ? Name() : std::string_view();
            if (name.empty()) return Bad("a name expected");
            if (!Take('=')) return Bad("'=' expected");
            out.globals.emplace_back(name, Value());
            if (!Any(out.globals.back().second, 0)) return false;
            Take(';');
        }
        return true;
    }

    int Line() const {
        int line = 1;
        for (size_t i = 0; i < pos && i < s.size(); ++i) line += s[i] == '\n';
        return line;
    }
};

}  // namespace

bool ParseLua(std::string_view text, LuaText& out, std::string& err) {
    out.globals.clear();
    err.clear();
    if (text.size() > kMaxTextBytes) return Fail(err, "text too big");
    try {
        Reader r{text};
        if (r.Document(out)) return true;
        err = r.error + (" (line " + std::to_string(r.Line()) + ")");
    } catch (...) {
        Fail(err, "out of memory");
    }
    out.globals.clear();
    return false;
}

// ---- writer -----------------------------------------------------------------------------------------------------------------------
namespace {

// printf("%f") as the exe's C library of 2008 prints it: 17 digits, then zeros; a half is rounded away from zero. Today's C library gives
// all digits and rounds a half to even (0.0078125 -> 0.007812 instead of 0.007813).
void PutFloat(std::string& out, double number) {
    const float v = float(number);   // 0xBD7F50 has a float32 here
    if (std::signbit(v)) out += '-';
    if (std::isnan(v)) {
        uint32_t bits;
        memcpy(&bits, &v, 4);
        out += bits == 0xFFC00000u ? "1.#IND00" : "1.#QNAN0";   // FFC00000 = what the processor makes of 0/0
        return;
    }
    if (std::isinf(v)) { out += "1.#INF00"; return; }
    char sci[32];                    // d.dddddddddddddddde+xx
    const auto r = std::to_chars(sci, sci + sizeof sci, std::fabs(double(v)), std::chars_format::scientific, 16);
    std::string digits(1, sci[0]);
    digits.append(sci + 2, 16);
    int exponent = 0;
    std::from_chars(sci + 20, r.ptr, exponent);
    if (sci[19] == '-') exponent = -exponent;

    const int keep = exponent + 7;   // digits in front of the 6th decimal place, that one included
    if (keep < 0) {
        digits.clear();
    } else if (keep >= 17) {
        digits.append(size_t(keep - 17), '0');
    } else {
        const bool up = digits[size_t(keep)] >= '5';
        digits.resize(size_t(keep));
        size_t i = digits.size();
        while (up && i > 0 && digits[i - 1] == '9') digits[--i] = '0';
        if (up && i > 0) ++digits[i - 1];
        if (up && i == 0) digits.insert(0, 1, '1');
    }
    if (digits.size() < 7) digits.insert(0, 7 - digits.size(), '0');
    digits.insert(digits.size() - 6, 1, '.');
    out += digits;
}

// 0xBD7F50: every \ becomes \\, then every " becomes \"; nothing else is changed
void PutString(std::string& out, std::string_view s) {
    out += '"';
    for (const char c : s) {
        if (c == '\\' || c == '"') out += '\\';
        out += c;
    }
    out += '"';
}

// 0xBD7B30: unlike a value, a name goes out as it is. One with \ or " in it would not read back; the game has no such name.
void PutKey(std::string& out, const Field& f) {
    out += '[';
    switch (f.kind) {
    case Field::Key::Name: out += '"'; out += f.name; out += '"'; break;
    case Field::Key::Index: out += std::to_string(f.index); break;
    case Field::Key::Number: PutFloat(out, f.number); break;
    }
    out += "] = ";
}

void PutPlainValue(std::string& out, const Value& v) {
    switch (v.type) {
    case Value::Type::Bool: out += v.flag ? "true" : "false"; break;
    case Value::Type::Int: out += std::to_string(v.integer); break;
    case Value::Type::Float: PutFloat(out, v.number); break;
    case Value::Type::String: PutString(out, v.text); break;
    case Value::Type::Nil: case Value::Type::Table: break;
    }
}

// One table with everything in it. The open tables are kept in a list, so a deep tree cannot overflow the stack.
void PutTable(std::string& out, const Value& table) {
    struct Open { const Value* table; size_t next; };
    std::vector<Open> open{{&table, 0}};
    out += "{\n";
    while (!open.empty()) {
        Open& top = open.back();
        if (top.next == top.table->fields.size()) {
            open.pop_back();
            out.append(open.size(), '\t');
            out += open.empty() ? "}" : "},\n";
            continue;
        }
        const Field& f = top.table->fields[top.next++];
        if (f.value.type == Value::Type::Nil) continue;   // nil = not there
        out.append(open.size(), '\t');
        PutKey(out, f);
        if (f.value.type == Value::Type::Table) {
            out += "{\n";
            open.push_back({&f.value, 0});
        } else {
            PutPlainValue(out, f.value);
            out += ",\n";
        }
    }
}

}  // namespace

// Out of memory gives an empty text
std::string WriteLua(const LuaText& doc) {
    try {
        std::string out;
        for (const auto& [name, value] : doc.globals) {
            if (value.type == Value::Type::Nil) continue;
            out += name;
            out += " = ";
            if (value.type == Value::Type::Table) PutTable(out, value);
            else PutPlainValue(out, value);
            out += '\n';
        }
        return out;
    } catch (...) {
        return {};
    }
}

}  // namespace save
