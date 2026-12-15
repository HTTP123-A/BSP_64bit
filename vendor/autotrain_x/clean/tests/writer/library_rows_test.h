// library_rows_test.h - the generated tables library_*.inc as text: the test makes a fitting input for every row from its parameters.
#pragma once
#include "harness.h"
#include <cstdlib>

namespace test {
struct Row {
    u32 function;
    std::string name;
    std::vector<std::string> words;                                       // template arguments
    u32 number(size_t i) const { return i < words.size() ? static_cast<u32>(std::strtoul(words[i].c_str(), nullptr, 0)) : 0; }
};
inline std::vector<Row> readRows(const char* file) {                      // MEMBER(0x47A890, "linkNew", linkNew<0x14, 0x47A4C0>)
    std::vector<Row> rows;
    const char* folder = std::getenv("LIBRARY_ROWS");
    FILE* f = std::fopen((std::string(folder ? folder : ".") + "/" + file).c_str(), "r");
    char line[400];
    while (f && std::fgets(line, sizeof line, f)) {
        const std::string text = line;
        Row row;
        row.function = static_cast<u32>(std::strtoul(text.c_str() + text.find('(') + 1, nullptr, 16));
        const size_t q = text.find('"'), e = text.find('"', q + 1), open = text.find('<', e), close = text.rfind('>');
        row.name = text.substr(q + 1, e - q - 1);
        if (open != std::string::npos) {
            std::string word;
            int depth = 0;
            for (size_t i = open + 1; i <= close; ++i) {
                const char c = text[i];
                if ((c == ',' && depth == 0) || i == close) { row.words.push_back(word); word.clear(); ++i; if (i > close) break; continue; }
                depth += c == '<' ? 1 : c == '>' ? -1 : 0;
                word += c;
            }
        }
        rows.push_back(row);
    }
    if (f) std::fclose(f); else std::printf("cannot read %s: set LIBRARY_ROWS to the folder own/shared\n", file);
    return rows;
}
inline bool isOneOf(const std::string& name, std::initializer_list<const char*> names) {
    for (const char* n : names) if (name == n) return true;
    return false;
}
inline u32 nextBlock() { return addressOf(allocate(1)); }                 // tells how much was allocated before
}  // namespace test
